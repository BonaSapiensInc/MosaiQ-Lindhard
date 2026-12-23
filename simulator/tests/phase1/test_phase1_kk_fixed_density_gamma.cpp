/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkFixedDensityGamma
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Audit-only fixed-density gamma(T) solver. Checks the solver only: no fixed-density
 * Re chi is evaluated at a ladder temperature, and no T_min is set. Q-mu stays on HOLD.
 * ========================================================================== */

#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"
#include "physics/ChemicalPotential.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using namespace mosaiq::lindhard::phase1;

constexpr double pi = mosaiq::constants::pi;

void require(bool cond, const char* label)
{
    if (!cond) {
        std::cerr << "FAIL " << label << '\n';
        std::exit(1);
    }
    std::cout << "pass " << label << '\n';
}

template<typename Error, typename F>
[[nodiscard]] bool throws(F f)
{
    try {
        f();
    } catch (const Error&) {
        return true;
    }
    return false;
}

[[nodiscard]] double tau_at(KkSpecies species, double kelvin)
{
    const double n = mosaiq::number_density_from_rs(hodge_bcc_fe_rs_seed);
    return mosaiq::constants::temperature_kelvin_to_hartree(kelvin) /
           species_fermi_energy_hartree(species, n, kk_q_mu_zeta_default);
}

[[nodiscard]] bool has(const std::string& text, const char* key)
{
    return text.find(key) != std::string::npos;
}

void limits()
{
    const KkFixedDensityGamma cold = solve_kk_fixed_density_gamma(0.0);
    require(cold.gamma == 1.0 && cold.density_residual == 0.0 && cold.within_tol_n,
            "gamma(0) is exactly 1");

    for (const double tau : {1.0e-5, 1.0e-4, 1.0e-3, 1.0e-2}) {
        const double shift = solve_kk_fixed_density_gamma(tau).gamma - 1.0;
        const double t2 = tau * tau;
        const double sommerfeld = -pi * pi / 12.0 * t2 - std::pow(pi, 4) / 80.0 * t2 * t2;
        // Next order is O(tau^6); the second term is the binary64 spacing below 1.
        require(std::abs(shift - sommerfeld) < 100.0 * t2 * t2 * t2 + 3.0e-16,
                "low-tau shift matches the Sommerfeld expansion");
    }

    // High tau: (sqrt(pi)/2) tau^{3/2} sum (-1)^{k+1} z^k / k^{3/2} = 2/3.
    for (const double tau : {5.0, 40.0, 1.0e4}) {
        const double gamma = solve_kk_fixed_density_gamma(tau, true).gamma;
        double series = 0.0;
        for (int k = 1; k <= 60; ++k) {
            series += (k % 2 == 1 ? 1.0 : -1.0) * std::exp(k * gamma / tau) / std::pow(k, 1.5);
        }
        require(std::abs(0.5 * std::sqrt(pi) * std::pow(tau, 1.5) * series - 2.0 / 3.0) < 1.0e-12,
                "high-tau root satisfies the fugacity series");
    }

    // gamma=0 at tau0 = [(2/3) / ((sqrt(pi)/2)(1-2^{-1/2}) zeta(3/2))]^{2/3}.
    const double f0 = 0.5 * std::sqrt(pi) * (1.0 - std::sqrt(0.5)) * 2.6123753486854883;
    const double tau0 = std::pow(2.0 / 3.0 / f0, 2.0 / 3.0);
    std::cout << "tau_gamma_zero=" << tau0 << '\n';
    require(std::abs(kk_density_residual(0.0, tau0)) < 1.0e-14,
            "gamma=0 crossing matches the closed form");
    require(solve_kk_fixed_density_gamma(tau0 * 0.999).gamma > 0.0 &&
                solve_kk_fixed_density_gamma(tau0 * 1.001, true).gamma < 0.0,
            "gamma changes sign at the crossing");
}

void residual()
{
    // The two integral forms meet at gamma = 60 tau.
    const double tau = 1.0 / 60.0;
    const double below = std::nextafter(1.0, 0.0);
    require(std::abs(kk_density_residual(1.0, tau) - kk_density_residual(below, tau)) < 1.0e-14,
            "the two integral forms agree where they meet");

    double previous = 1.0;
    for (double t = 1.0e-3; t < 100.0; t *= 1.7) {
        const KkFixedDensityGamma s = solve_kk_fixed_density_gamma(t, true);
        require(s.within_tol_n && std::abs(s.density_residual) < 1.0e-14 &&
                    s.quadrature_error < 1.0e-14 && s.gamma < previous,
                "root is converged and falls with tau");
        previous = s.gamma;
    }

    for (const double bad : {-1.0, std::numeric_limits<double>::quiet_NaN(),
                             std::numeric_limits<double>::infinity()}) {
        require(throws<std::invalid_argument>([&] { (void)solve_kk_fixed_density_gamma(bad); }),
                "tau outside the domain is refused");
    }
    require(throws<std::invalid_argument>([] { (void)kk_density_residual(1.0, 0.1, 0); }),
            "zero subdivisions are refused");
}

/// gamma and the input window only. No response is evaluated.
void ladder_gamma()
{
    double worst_production = 0.0;
    for (const KkSpecies species :
         {KkSpecies::ElectronMajority, KkSpecies::ElectronMinority, KkSpecies::IonFe}) {
        for (const double kelvin : kk_ladder_temperatures_k) {
            const double tau = tau_at(species, kelvin);
            const KkFixedDensityGamma s = solve_kk_fixed_density_gamma(tau, true);
            const double unity_residual = kk_density_residual(1.0, tau);
            double production = std::numeric_limits<double>::quiet_NaN();
            if (tau > 0.0) {
                // Unpolarized contract with k_F=1: n = 1/(3 pi^2).
                const auto g = mosaiq::find_chemical_potential(mosaiq::ChemicalPotentialInputs<>{
                    mosaiq::ReducedTemperature<>{tau},
                    mosaiq::Density<>{1.0 / (3.0 * pi * pi)}, mosaiq::WaveVector<>{1.0}});
                if (g) {
                    production = g->raw();
                    worst_production = std::max(worst_production, std::abs(production - s.gamma));
                }
            }
            std::cout << "gamma_row species=" << static_cast<int>(species) << " T=" << kelvin
                      << " tau=" << tau << " gamma=" << std::setprecision(16) << s.gamma
                      << std::setprecision(10) << " shift=" << s.gamma - 1.0
                      << " residual=" << s.density_residual << " qerr=" << s.quadrature_error
                      << " unity_residual=" << unity_residual << " production_gamma=" << production
                      << " omega_near_mu_blocked="
                      << omega_near_mu_blocked(0.50, 0.30, s.gamma) << '\n';
            require(s.within_tol_n && std::abs(s.density_residual) < 1.0e-14,
                    "ladder gamma meets tol_n");
            if (species != KkSpecies::IonFe) {
                require(unity_residual <= kk_tol_n && (tau == 0.0 || s.gamma < 1.0),
                        "tol_n alone cannot tell electron gamma=1 from the solved root");
            }
        }
    }
    std::cout << "worst_production_gamma_difference=" << worst_production << '\n';
    require(worst_production < 1.0e-10,
            "solver agrees with the separate Fermi-Dirac inversion in the engine");
}

void rows()
{
    require(throws<std::invalid_argument>([] { (void)solve_kk_fixed_density_gamma(5.0); }) &&
                throws<std::invalid_argument>([] {
                    (void)kk_fixed_density_sample(KkSpecies::IonFe, 0.5, 0.3, 5.0);
                }),
            "gamma <= 0 root without the audit permission is refused");

    // Off-ladder tau, so no Stage 3 comparison is made here.
    const KkGrid grid = kk_production_grid();
    const KkSample warm =
        kk_fixed_density_sample(KkSpecies::IonFe, 0.50, 0.30, 5.0, true);
    const KkDiagnosticRow warm_row = make_kk_diagnostic_row(warm, grid, KkDiagnosticPath::FdOnly);
    const std::string warm_text = format_kk_diagnostic_row(warm_row);
    std::cout << warm_text << '\n';
    require(warm.gamma < 0.0 && warm.gamma_nonpositive_audit &&
                has(warm_text, "\"gamma_rule\":\"fixed_density\"") &&
                has(warm_text, "\"within_tol_n\":1") &&
                has(warm_text, "\"gamma_nonpositive_audit\":1") &&
                has(warm_text, "\"row_disposition\":\"gamma_nonpositive_non_promoting\"") &&
                has(warm_text, "\"allow_promote\":0") && has(warm_text, "\"physics_sc_claimed\":0"),
            "gamma <= 0 fixed-density row is tagged and non-promoting");
    require(throws<std::runtime_error>([&] { forbid_diagnostic_feed_into_g(warm_row); }),
            "fixed-density row cannot feed G");

    // The permission does not mark a positive root as nonpositive.
    KkSample cool = kk_fixed_density_sample(KkSpecies::IonFe, 0.50, 0.30, 0.3, true);
    const std::string cool_text =
        format_kk_diagnostic_row(make_kk_diagnostic_row(cool, grid, KkDiagnosticPath::FdOnly));
    require(cool.gamma > 0.0 && !cool.gamma_nonpositive_audit &&
                has(cool_text, "\"gamma_nonpositive_audit\":0") &&
                has(cool_text, "\"row_disposition\":\"audit_only\""),
            "gamma > 0 fixed-density row is audit_only");

    cool.gamma = 1.0;
    const std::string wrong =
        format_kk_diagnostic_row(make_kk_diagnostic_row(cool, grid, KkDiagnosticPath::FdOnly));
    require(has(wrong, "\"within_tol_n\":0") &&
                has(wrong, "\"row_disposition\":\"density_residual_excluded\""),
            "a wrong gamma tagged fixed_density is excluded");

    KkSample plain;
    plain.tau = 0.3;
    const std::string unity =
        format_kk_diagnostic_row(make_kk_diagnostic_row(plain, grid, KkDiagnosticPath::FdOnly));
    require(has(unity, "\"gamma_rule\":\"fixed_unity\"") &&
                has(unity, "\"density_residual\":\"n/a\"") && has(unity, "\"within_tol_n\":\"n/a\""),
            "fixed-gamma row logs no density residual");
}

}  // namespace

int main()
{
    std::cout << std::scientific << std::setprecision(10);
    limits();
    residual();
    ladder_gamma();
    rows();
    std::cout << "Phase1KkFixedDensityGamma RUNNER_OK t_min=not_established"
                 " q_mu_full_ladder=HOLD allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
