/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkShiftGammaAudit
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Audit-only controls: grid_shift, gamma <= 0, and the v3 trend status.
 * Checks the controls at single points. It is not a T_min sweep. Q-mu stays on HOLD.
 * ========================================================================== */

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using namespace mosaiq::lindhard::phase1;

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

[[nodiscard]] double production_re(const KkSample& s)
{
    return mosaiq::evaluate_lindhard(mosaiq::WaveVector<double>{s.q_bar},
                                     mosaiq::Frequency<double>{s.omega_bar},
                                     mosaiq::ReducedTemperature<double>{s.tau},
                                     mosaiq::ReducedChemicalPotential<double>{s.gamma})
        .real();
}

/// The former production value: the frozen legacy Fp64 rung.
[[nodiscard]] double legacy_re(const KkSample& s)
{
    return evaluate_kk_on_rung(PrecisionRung::Fp64, s.q_bar, s.omega_bar, s.tau, s.gamma).re;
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

void print(const KkDiagnosticRow& row)
{
    std::cout << format_kk_diagnostic_row(row) << '\n';
}

/// The audit grid is frozen. The first block pins it. Production Re chi left this grid at
/// tau > 0, so the ladder is a historical record. Im chi later took the prefactor pi/(4q), so
/// it is a quarter of the frozen one. The rest checks that relation and the tau = 0 real part
/// bit for bit, that the frozen rung still equals the
/// independently coded audit sums, and that production agrees with the reference.
/// Do not fix a failure here by changing the frozen values.
void legacy_grid_freeze()
{
    const KkGrid grid = kk_production_grid();
    require(kk_legacy_half_nodes == 128 && kk_legacy_strip_factor == 7.0 &&
                kk_legacy_cut_multiplier == 40.0 && kk_path_tau_threshold == 0.02,
            "frozen legacy audit constants");
    require(grid == KkGrid{std::sqrt(7.0 * mosaiq::constants::pi / 128.0), 128, 40.0, 0.0},
            "audit grid is the frozen legacy grid");

    require(mosaiq::constants::default_kk_sinc_nodes == 128 &&
                mosaiq::constants::sinc_strip_factor == 7.0 &&
                mosaiq::constants::singularity_excision_tau_threshold == 0.02,
            "legacy constants keep their locked values");
    std::vector<double> taus{0.0, 1.0e-3, 1.0e-2, std::nextafter(0.02, 0.0), 0.02, 0.05, 1.0};
    for (const KkSpecies species :
         {KkSpecies::ElectronMajority, KkSpecies::ElectronMinority, KkSpecies::IonFe}) {
        for (const double kelvin : kk_ladder_temperatures_k) {
            taus.push_back(tau_at(species, kelvin));
        }
    }
    const auto same_bits = [](double a, double b) {
        return std::bit_cast<std::uint64_t>(a) == std::bit_cast<std::uint64_t>(b);
    };
    const double aligned = 4.0 * grid.step * grid.step;
    bool same_im = true;
    bool same_cold = true;
    double worst_frozen = 0.0;
    double worst_production = 0.0;
    double worst_legacy = 0.0;
    int compared = 0;
    for (const auto& [q, omega] : {std::pair{0.5, 0.3}, {0.85, 0.15}, {0.5, -0.3}, {1.0, 0.0}}) {
        for (const double gamma : {1.0, aligned, 0.7455}) {
            for (const double tau : taus) {
                const auto production = mosaiq::evaluate_lindhard(
                    mosaiq::WaveVector<double>{q}, mosaiq::Frequency<double>{omega},
                    mosaiq::ReducedTemperature<double>{tau},
                    mosaiq::ReducedChemicalPotential<double>{gamma});
                const auto frozen = evaluate_kk_on_rung(PrecisionRung::Fp64, q, omega, tau, gamma);
                same_im = same_im && same_bits(0.25 * frozen.im, production.imag());
                KkSample s;
                s.q_bar = q;
                s.omega_bar = omega;
                s.gamma = gamma;
                s.tau = tau;
                const double audit = tau < kk_path_tau_threshold ? kk_re_excised(s, grid)
                                                                 : kk_re_fd_only(s, grid);
                worst_frozen = std::max(worst_frozen, std::abs(frozen.re - audit));
                if (tau == 0.0) {
                    same_cold = same_cold && same_bits(frozen.re, production.real());
                } else {
                    const double reference = kk_re_reference(s);
                    worst_production =
                        std::max(worst_production, std::abs(production.real() - reference));
                    worst_legacy = std::max(worst_legacy, std::abs(frozen.re - reference));
                }
                ++compared;
            }
        }
    }
    std::cout << "legacy_freeze compared=" << compared << " frozen_vs_audit=" << worst_frozen
              << " production_error=" << worst_production << " legacy_error=" << worst_legacy
              << '\n';
    require(same_im, "drift guard: Im chi equals a quarter of the frozen rung bit for bit");
    require(same_cold, "drift guard: Re chi at tau=0 equals the frozen rung bit for bit");
    require(worst_frozen < 1.0e-13, "frozen Fp64 rung equals the audit sums");
    require(worst_production < 1.0e-10, "production Re chi matches the reference at tau > 0");
    require(worst_legacy > 1.0e-2, "frozen legacy rung keeps its recorded grid error");
}

void grid_shift()
{
    const KkGrid grid = kk_production_grid();
    require(grid.grid_shift == 0.0 && KkGrid{}.grid_shift == 0.0, "grid_shift defaults to 0");
    KkSample ion;
    ion.tau = tau_at(KkSpecies::IonFe, 1.0);
    require(std::abs(kk_re_fd_only(ion, grid) - legacy_re(ion)) < 1.0e-14,
            "zero shift still reproduces the frozen legacy rung");
    require(std::abs(production_re(ion) - kk_re_reference(ion, 3)) < 1.0e-12,
            "production matches the reference at ion 1 K");
    for (const double bad : {0.51, -0.51, std::numeric_limits<double>::quiet_NaN()}) {
        KkGrid g = grid;
        g.grid_shift = bad;
        require(throws<std::invalid_argument>([&] { (void)kk_re_fd_only(ion, g); }),
                "out-of-range grid_shift is refused");
    }

    // A shifted sinc grid must converge onto the same integral.
    const double reference = kk_re_reference(ion, 3);
    KkSample ion_cold = ion;
    ion_cold.tau = 0.0;
    const double reversal = kk_re_reference(ion_cold, 3) - reference;
    const double unshifted_error = std::abs(kk_re_fd_only(ion, grid) - reference);
    double worst_error = unshifted_error;
    for (const double shift : {0.125, 0.25, 0.375, 0.5}) {
        KkGrid coarse = grid;
        coarse.grid_shift = shift;
        KkGrid fine = kk_refined_grid(8);
        fine.grid_shift = shift;
        print(make_kk_diagnostic_row(ion, coarse, KkDiagnosticPath::FdOnly));
        require(kk_re_fd_only(ion, coarse) != kk_re_fd_only(ion, grid),
                "nonzero shift moves the coarse ion value");
        worst_error = std::max(worst_error, std::abs(kk_re_fd_only(ion, coarse) - reference));
        require(std::abs(kk_re_fd_only(ion, fine) - reference) < 1.0e-13,
                "refined shifted ion value reaches the reference");
    }
    std::cout << "ion_1K_unshifted_error=" << unshifted_error
              << " worst_shifted_error=" << worst_error << " reversal=" << reversal << '\n';
    require(worst_error > 10.0 * unshifted_error,
            "the unshifted ion 1 K error understates the grid sensitivity");
    require(worst_error < 0.1 * std::abs(reversal),
            "no tested shift is large enough to remove the ion reversal");

    // gamma=1 electrons: node alignment without changing the electron state.
    KkSample electron;
    electron.tau = tau_at(KkSpecies::ElectronMajority, 80.0);
    KkSample cold = electron;
    cold.tau = 0.0;
    const double reference_shift =
        kk_re_reference(electron, 3) - kk_re_reference(cold, 3);
    for (const double shift : {0.0, 0.125, 0.25, 0.375, 0.5}) {
        KkGrid g = grid;
        g.grid_shift = shift;
        print(make_kk_diagnostic_row(electron, g, KkDiagnosticPath::Excised));
        require(kk_surviving_nodes(electron, g) == 0,
                "planned coarse shifts miss the gamma=1 thermal layer");
    }
    KkGrid aligned = grid;
    aligned.grid_shift = 1.0 / grid.step - 2.0;
    const KkDiagnosticRow row =
        make_kk_diagnostic_row(electron, aligned, KkDiagnosticPath::Excised);
    print(row);
    const double shift_value = row.re - kk_re_excised(cold, aligned);
    std::cout << "edge_aligned_shift=" << aligned.grid_shift
              << " audit_thermal_shift=" << shift_value
              << " reference_thermal_shift=" << reference_shift
              << " ratio=" << shift_value / reference_shift << '\n';
    require(row.surviving_nodes == 1, "edge-aligned shift puts one node in the layer");
    require(std::abs(shift_value) > 100.0 * std::abs(reference_shift),
            "one aligned node gives a wrong thermal shift at gamma=1");
    require(has(format_kk_diagnostic_row(row), "\"grid_shift\":4.12") &&
                has(format_kk_diagnostic_row(row), "\"trend_floor_reached\":\"n/a\""),
            "row logs grid_shift, and n/a where no trend was evaluated");
}

void gamma_nonpositive()
{
    const KkGrid grid = kk_production_grid();
    for (const double gamma : {0.0, -1.0, -50.0}) {
        KkSample s;
        s.gamma = gamma;
        s.tau = tau_at(KkSpecies::IonFe, 10.0);
        require(throws<std::invalid_argument>([&] { (void)kk_re_reference(s); }) &&
                    throws<std::invalid_argument>([&] { (void)kk_re_fd_only(s, grid); }) &&
                    throws<std::invalid_argument>([&] { (void)kk_re_excised(s, grid); }),
                "gamma <= 0 without the audit flag is refused");

        const long before = kk_kernel_evaluation_count();
        KkLadderConfig config;
        config.gamma = gamma;
        bool refused = false;
        try {
            (void)run_kk_precision_ladder(config);
        } catch (const KkInputRejected& error) {
            refused = error.gate() == KkInputGate::RejectedGammaNonPositive;
        }
        require(refused && kk_kernel_evaluation_count() == before,
                "ladder refuses gamma <= 0 before any kernel evaluation");

        s.gamma_nonpositive_audit = true;
        const KkDiagnosticRow row = make_kk_diagnostic_row(s, grid, KkDiagnosticPath::FdOnly);
        print(row);
        const std::string text = format_kk_diagnostic_row(row);
        require(has(text, "\"gamma_nonpositive_audit\":1") &&
                    has(text, "\"row_disposition\":\"gamma_nonpositive_non_promoting\"") &&
                    has(text, "\"allow_promote\":0") && has(text, "\"physics_sc_claimed\":0"),
                "gamma <= 0 row carries the non-promoting tag");
        require(throws<std::runtime_error>([&] { forbid_diagnostic_feed_into_g(row); }),
                "gamma <= 0 row cannot feed G");
        // Relative test: Re chi is small when gamma/tau is very negative.
        require(row.re < 0.0 && row.reference_error < 1.0e-12 * std::abs(row.reference),
                "gamma <= 0 reference is self-converged");
        require(std::abs(row.re - row.reference) < 1.0e-6 * std::abs(row.reference),
                "gamma <= 0 sinc sum agrees with the independent reference");
        KkSample zero = s;
        zero.tau = 0.0;
        require(kk_re_excised(zero, grid) == 0.0 && kk_re_reference(zero) == 0.0,
                "gamma <= 0 at tau=0 is empty");
    }
    KkSample below;
    below.tau = tau_at(KkSpecies::IonFe, 10.0);
    below.gamma = -1.0e-9;
    below.gamma_nonpositive_audit = true;
    KkSample above = below;
    above.gamma = 1.0e-9;
    above.gamma_nonpositive_audit = false;
    require(std::abs(kk_re_reference(below, 3) - kk_re_reference(above, 3)) < 1.0e-8,
            "reference is continuous through gamma=0");
    KkSample mislabeled;
    mislabeled.gamma_nonpositive_audit = true;
    require(throws<std::invalid_argument>([&] { (void)kk_re_reference(mislabeled); }),
            "audit flag on gamma > 0 is refused");
}

void trend()
{
    using enum KkTrendStatus;
    require(kk_trend_floor(PrecisionRung::Fp64, 0.0, 0.5) == std::ldexp(1.0, -46) &&
                kk_trend_floor(PrecisionRung::Fp128, 0.0, 0.5) == std::ldexp(1.0, -106) &&
                kk_trend_floor(PrecisionRung::Fp256, 0.0, 0.5) == std::ldexp(1.0, -230) &&
                kk_trend_floor(PrecisionRung::Fp64, -4.0, 0.5) == std::ldexp(1.0, -44),
            "trend floor matches tolerance draft v3");

    KkSample ion;
    ion.tau = tau_at(KkSpecies::IonFe, 1.0);
    std::vector<KkDiagnosticRow> rows;
    std::vector<double> values;
    for (const long factor : {1L, 2L, 4L, 8L, 16L}) {
        rows.push_back(
            make_kk_diagnostic_row(ion, kk_refined_grid(factor), KkDiagnosticPath::FdOnly));
        values.push_back(rows.back().re);
    }
    const auto steps = evaluate_kk_trend(values, false);
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (i > 0) {
            rows[i].trend = steps[i - 1];
        }
        print(rows[i]);
    }
    require(steps.size() == 4 && steps[0].status == Pending && steps[1].status == Decreasing &&
                steps[2].status == Decreasing && steps[3].status == FloorReached &&
                kk_trend_passes(steps),
            "ion 1 K trend decreases and then reaches the floor");
    require(has(format_kk_diagnostic_row(rows.back()), "\"trend_floor_reached\":1") &&
                has(format_kk_diagnostic_row(rows.back()),
                    "\"trend_status\":\"floor_reached\""),
            "floor flag and status are logged");
    require(!kk_trend_passes(evaluate_kk_trend(values, true)), "fallback fails the trend");

    const auto blind = evaluate_kk_trend({0.5, 0.5, 0.5}, false);
    require(blind[1].trend_floor_reached && blind[1].status == Unresolved &&
                !kk_trend_passes(blind),
            "zero change with no earlier resolved change is not a pass");
    const auto growing = evaluate_kk_trend({0.0, 0.0, 7.0e-8, 2.2e-7, 2.21e-7}, false);
    require(growing[0].status == Unresolved && growing[1].status == Pending &&
                growing[2].status == Failed && growing[3].status == Failed,
            "growing change fails and stays failed");
    require(!kk_trend_passes(evaluate_kk_trend({0.0, 1.0e-3, 1.0e-3, 2.0e-3}, false)),
            "leaving the floor again fails");
    require(!kk_trend_passes(evaluate_kk_trend({0.0, 1.0e-3}, false)) &&
                !kk_trend_passes(evaluate_kk_trend({0.0}, false)),
            "fewer than three grids cannot pass");
    require(!kk_trend_passes(evaluate_kk_trend(
                {0.0, std::numeric_limits<double>::quiet_NaN(), 0.0}, false)),
            "non-finite value fails the trend");
}

}  // namespace

int main()
{
    std::cout << std::scientific << std::setprecision(10);
    legacy_grid_freeze();
    grid_shift();
    gamma_nonpositive();
    trend();
    std::cout << "Phase1KkShiftGammaAudit RUNNER_OK t_min=not_established"
                 " q_mu_full_ladder=HOLD allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
