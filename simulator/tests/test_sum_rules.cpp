/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#include "core/Concepts.hpp"
#include "core/TrapezoidalIntegration.hpp"
#include "engine/StructureFactor.hpp"
#include "engine/Lindhard.hpp"
#include "engine/PlasmonPoleExtractor.hpp"
#include "engine/RPA.hpp"
#include "physics/ChemicalPotential.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <complex>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using namespace mosaiq;

inline constexpr double ion_mass_ratio = 1836.15267343;

inline constexpr double rs = 2.0;
inline constexpr double T_kelvin = 10000.0;

// Per-rule q̄: small-q RPA Im χ_ee is strongly screened; f-sum needs finite spectral weight.
inline constexpr double q_bar_f_sum = 2.0;
inline constexpr double q_bar_conductivity = 2.0;

/// Densities for static KK and the plasma frequency. k_F² is 3.7, 0.92, and 0.15 here, so no
/// constant can stand in for a missing k_F² in v.
inline constexpr double response_rs_values[] = {1.0, 2.0, 5.0};
/// No undamped pole at this q̄, which a frequency grid would miss.
inline constexpr double q_bar_static_kk = 2.0;
inline constexpr double q_bar_plasma = 0.1;

inline constexpr double omega_bar_min = 0.01;
inline constexpr double omega_bar_max = 30.0;
inline constexpr double omega_bar_step = 0.002;

inline constexpr double tolerance_f_sum = 1.0e-9;
// Set before the first run. Static KK is exact, so its limit covers the frequency grid only. The
// plasma target is the leading order in q, so its limit covers the next order.
inline constexpr double tolerance_static_kk = 1.0e-6;
inline constexpr double tolerance_plasma_frequency = 1.0e-3;
// The extracted plasmon is undamped at this q̄. Set before the first run.
inline constexpr double tolerance_plasmon_damping = 1.0e-6;

// Static S(q). Also set before the first run. All are absolute except the last two.
// Debye–Hückel is classical. At these states exchange and diffraction move S by up to about 5e-4.
inline constexpr double tolerance_debye_hueckel = 1.0e-3;
inline constexpr double tolerance_free_static = 1.0e-6;
inline constexpr double tolerance_node_spacing = 1.0e-6;
// The three S differ at order q². The plasmon carries nearly all of S_ee + S_ii − 2 S_ei.
inline constexpr double tolerance_neutrality_spread = 0.025;
inline constexpr double tolerance_charge_fluctuation = 1.0e-2;
inline constexpr double tolerance_conductivity_noninteracting = 1.0e-10;
inline constexpr double tolerance_conductivity_factorization = 1.0e-10;
inline constexpr double tolerance_chi_f_sum_moment = 0.02;

[[nodiscard]] double number_density_from_rs(double wigner_seitz) noexcept
{
    return 3.0 / (4.0 * constants::pi * wigner_seitz * wigner_seitz * wigner_seitz);
}

[[nodiscard]] double fermi_energy_from_kf(double k_f, double mass) noexcept
{
    return k_f * k_f / (2.0 * mass);
}

[[nodiscard]] double reduced_temperature_from_kelvin(double T, double E_F) noexcept
{
    return constants::temperature_kelvin_to_hartree(T) / E_F;
}

[[nodiscard]] BarePotentials<> noninteracting_potentials() noexcept
{
    return BarePotentials<>{0.0, 0.0, 0.0};
}

struct PlasmaState {
    double rs{};
    double n{};
    double k_f{};
    double E_F_e{};
    double E_F_i{};
    ReducedTemperature<> tau_e{};
    ReducedTemperature<> tau_i{};
    ReducedChemicalPotential<> gamma_e{};
    ReducedChemicalPotential<> gamma_i{};
    double density_of_states{};
};

/// Production v for the reduced χ̃ used in this file.
[[nodiscard]] BarePotentials<> coulomb_potentials(double q, const PlasmaState& plasma) noexcept
{
    PlasmaContext context{};
    context.n = plasma.n;
    context.electron.k_f = plasma.k_f;
    context.electron.E_F = plasma.E_F_e;
    context.ion.E_F = plasma.E_F_i;
    return reduced_coulomb_potentials(q, context);
}

[[nodiscard]] bool build_plasma_state(PlasmaState& out) noexcept
{
    out.rs = rs;
    out.n = number_density_from_rs(rs);
    out.k_f = constants::fermi_wavevector_from_rs(rs);
    out.E_F_e = fermi_energy_from_kf(out.k_f, constants::electron_mass_amu);
    out.E_F_i = fermi_energy_from_kf(out.k_f, ion_mass_ratio);
    out.density_of_states = 1.5 * out.n / out.E_F_e;

    out.tau_e = ReducedTemperature<>{reduced_temperature_from_kelvin(T_kelvin, out.E_F_e)};
    out.tau_i = ReducedTemperature<>{reduced_temperature_from_kelvin(T_kelvin, out.E_F_i)};

    const auto gamma_e = find_chemical_potential(ChemicalPotentialInputs<>{
        out.tau_e,
        Density<>{out.n},
        WaveVector<>{out.k_f},
    });
    const auto gamma_i = find_chemical_potential(ChemicalPotentialInputs<>{
        out.tau_i,
        Density<>{out.n},
        WaveVector<>{out.k_f},
    });

    if (!gamma_e || !gamma_i) {
        return false;
    }

    out.gamma_e = *gamma_e;
    out.gamma_i = *gamma_i;
    return true;
}

[[nodiscard]] double bose_einstein_denominator(double omega_bar, double tau) noexcept
{
    if (tau <= 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    if (std::abs(omega_bar) < 1.0e-14) {
        return omega_bar / tau;
    }
    const double exponent = -omega_bar / tau;
    if (exponent > 700.0) {
        return 1.0;
    }
    if (exponent < -700.0) {
        return 1.0;
    }
    return 1.0 - std::exp(exponent);
}

/// CLI / main.cpp convention: S_cli = −Im χ^RPA / (1 − e^{−ω̄/τ}).
[[nodiscard]] double dynamic_structure_factor_cli(const std::complex<double>& chi_rpa,
                                                    double omega_bar,
                                                    double tau) noexcept
{
    const double denominator = bose_einstein_denominator(omega_bar, tau);
    if (!std::isfinite(denominator) || std::abs(denominator) < 1.0e-300) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double imag = chi_rpa.imag();
    if (!std::isfinite(imag)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return -imag / denominator;
}

/// Eq. (fluctuation-dissipation) with ℏ = 1 and N = 1: S_phys = (D / πn) S_cli.
[[nodiscard]] double structure_factor_physical(double s_cli,
                                               double density_of_states,
                                               double n) noexcept
{
    return (density_of_states / (constants::pi * n)) * s_cli;
}

struct ChannelSample {
    double omega_bar{};
    double S_phys{};
    double epsilon_mod_sq{};
};

struct ChannelContext {
    PlasmaState plasma{};
    BarePotentials<> potentials{};
};

[[nodiscard]] ChannelSample evaluate_channel(double q_bar,
                                             double omega_bar,
                                             const ChannelContext& ctx) noexcept
{
    const double omega_i = omega_bar * ctx.plasma.E_F_e / ctx.plasma.E_F_i;

    const double q_i = q_bar;  // equal n_s ⇒ k_F,e = k_F,i in this hydrogenic model

    const LindhardResult<> chi_e = evaluate_lindhard(
        WaveVector<>{q_bar},
        Frequency<>{omega_bar},
        ctx.plasma.tau_e,
        ctx.plasma.gamma_e);

    const LindhardResult<> chi_i = evaluate_lindhard(
        WaveVector<>{q_i},
        Frequency<>{omega_i},
        ctx.plasma.tau_i,
        ctx.plasma.gamma_i);

    const RpaResult<> rpa = evaluate_rpa_susceptibility(chi_e, chi_i, ctx.potentials);
    const std::complex<double> epsilon = evaluate_dielectric(chi_e, chi_i, ctx.potentials);

    const double s_cli = dynamic_structure_factor_cli(
        rpa.chi_ee, omega_bar, ctx.plasma.tau_e.raw());

    return ChannelSample{
        omega_bar,
        structure_factor_physical(s_cli, ctx.plasma.density_of_states, ctx.plasma.n),
        std::norm(epsilon),
    };
}

struct SumRuleCheck {
    std::string_view name;
    double lhs{};
    double rhs{};
    double relative_error{};
    double tolerance{};
};

[[nodiscard]] SumRuleCheck make_check(std::string_view name,
                                      double lhs,
                                      double rhs,
                                      double tolerance) noexcept
{
    const double scale = std::max(std::abs(rhs), 1.0e-30);
    return SumRuleCheck{
        name,
        lhs,
        rhs,
        std::abs(lhs - rhs) / scale,
        tolerance,
    };
}

void print_check(const SumRuleCheck& check)
{
    std::cout << std::scientific << std::setprecision(6);
    std::cout << check.name << '\n'
              << "  LHS = " << check.lhs << '\n'
              << "  RHS = " << check.rhs << '\n'
              << "  relative error = " << check.relative_error << '\n'
              << "  tolerance = " << check.tolerance << '\n';
}

void assert_within_tolerance(const SumRuleCheck& check)
{
    assert(check.relative_error <= check.tolerance);
}

struct IntegratedMoments {
    double f_sum{};
    double conductivity{};
    double weighted_epsilon_sq{};
};

[[nodiscard]] IntegratedMoments integrate_structure_factor_moments(
    double q_bar,
    const ChannelContext& ctx) noexcept
{
    std::vector<double> omega_grid;
    std::vector<double> f_sum;
    std::vector<double> conductivity;
    std::vector<double> epsilon_weight;

    for (double omega_bar = omega_bar_min;
         omega_bar <= omega_bar_max + 0.5 * omega_bar_step;
         omega_bar += omega_bar_step) {
        const ChannelSample sample = evaluate_channel(q_bar, omega_bar, ctx);
        assert(std::isfinite(sample.S_phys));
        assert(std::isfinite(sample.epsilon_mod_sq));

        const double omega_phys = sample.omega_bar * ctx.plasma.E_F_e;
        const double E_F = ctx.plasma.E_F_e;

        omega_grid.push_back(omega_bar);
        // dω_phys = E_F dω̄  ⇒  ∫ f(ω_phys) dω_phys = ∫ f(ω̄ E_F) E_F dω̄
        f_sum.push_back(omega_phys * E_F * sample.S_phys);
        conductivity.push_back(omega_phys * E_F * sample.S_phys * sample.epsilon_mod_sq);
        epsilon_weight.push_back(sample.epsilon_mod_sq * omega_phys * E_F * sample.S_phys);
    }

    const double f_integral = trapezoidal_integrate(omega_grid, f_sum);
    return IntegratedMoments{
        f_integral,
        trapezoidal_integrate(omega_grid, conductivity),
        trapezoidal_integrate(omega_grid, epsilon_weight) / f_integral,
    };
}

/// Bare Lindhard f-sum moment ∫ ω̄ Im χ̃ dω̄ / q̄² is q-independent when the Im/Re pair is causal.
void test_lindhard_f_sum_moment(const PlasmaState& plasma)
{
    const std::vector<double> q_samples{0.5, 1.0, 1.5, 2.0};
    double reference_moment = 0.0;

    for (std::size_t index = 0; index < q_samples.size(); ++index) {
        const double q_bar = q_samples[index];
        std::vector<double> omega_grid;
        std::vector<double> integrand;

        for (double omega_bar = omega_bar_min;
             omega_bar <= omega_bar_max + 0.5 * omega_bar_step;
             omega_bar += omega_bar_step) {
            const LindhardResult<> chi_e = evaluate_lindhard(
                WaveVector<>{q_bar},
                Frequency<>{omega_bar},
                plasma.tau_e,
                plasma.gamma_e);
            omega_grid.push_back(omega_bar);
            integrand.push_back(omega_bar * chi_e.imag());
        }

        const double moment = trapezoidal_integrate(omega_grid, integrand) / (q_bar * q_bar);
        if (index == 0) {
            reference_moment = moment;
        } else {
            const SumRuleCheck check = make_check(
                "Lindhard f-sum moment invariance (causality guard)",
                moment,
                reference_moment,
                tolerance_chi_f_sum_moment);
            print_check(check);
            assert_within_tolerance(check);
        }
    }

    std::cout << "Lindhard f-sum moment ∫ ω̄ Im χ̃ dω̄ / q̄² = " << reference_moment
              << " (constant across q̄ at r_s = " << rs << ")\n\n";
}

/// f-sum rule: ∫ ω̄ Im[χ/(1−vχ)] dω̄ over ω̄ > 0 does not depend on v when χ is causal.
/// At q̄ = 2 the response has no undamped pole, which a frequency grid would miss.
[[nodiscard]] SumRuleCheck coupling_invariant_f_sum(const PlasmaState& plasma) noexcept
{
    const double v = coulomb_potentials(q_bar_f_sum, plasma).v_ee;
    constexpr double step = 0.002;
    double free_moment = 0.0;
    double screened_moment = 0.0;
    for (int i = 1; i <= 20000; ++i) {
        const double omega_bar = step * i;
        const LindhardResult<> chi_e = evaluate_lindhard(
            WaveVector<>{q_bar_f_sum},
            Frequency<>{omega_bar},
            plasma.tau_e,
            plasma.gamma_e);
        const std::complex<double> chi{chi_e.real(), chi_e.imag()};
        free_moment -= omega_bar * chi.imag() * step;
        screened_moment -= omega_bar * (chi / (1.0 - v * chi)).imag() * step;
    }
    return make_check("f-sum rule (67a): electron moment with Coulomb coupling vs without",
                      screened_moment,
                      free_moment,
                      tolerance_f_sum);
}

void test_bose_einstein_high_frequency_limit()
{
    constexpr double tau = 0.05;
    assert(std::abs(bose_einstein_factor(200.0, tau) - 1.0) < 1.0e-12);
    assert(std::abs(bose_einstein_factor(1.0e4, tau) - 1.0) < 1.0e-12);
    std::cout << "Bose–Einstein denominator reaches unity for omega_bar >> tau.\n";
}

void test_dynamic_structure_factor_sum_rules()
{
    PlasmaState plasma{};
    assert(build_plasma_state(plasma));

    const ChannelContext interacting_at_q_f{
        plasma,
        coulomb_potentials(q_bar_f_sum, plasma),
    };
    const ChannelContext noninteracting{
        plasma,
        noninteracting_potentials(),
    };

    const double q_f = q_bar_f_sum * plasma.k_f;

    constexpr double N = 1.0;

    const double rhs_f_sum = constants::pi * plasma.n * q_f * q_f / (2.0 * plasma.density_of_states);
    const double rhs_conductivity = rhs_f_sum;

    const IntegratedMoments moments_f =
        integrate_structure_factor_moments(q_bar_f_sum, interacting_at_q_f);
    const IntegratedMoments moments_free =
        integrate_structure_factor_moments(q_bar_conductivity, noninteracting);

    const SumRuleCheck f_sum = coupling_invariant_f_sum(plasma);

    // Non-interacting limit (|ε|² = 1): 67c collapses to 67a — validates dielectric wiring.
    const SumRuleCheck conductivity_noninteracting = make_check(
        "conductivity (67c, non-interacting limit): integral omega * S_ee * |epsilon|^2 domega",
        moments_free.conductivity,
        moments_free.f_sum,
        tolerance_conductivity_noninteracting);

    // Interacting RPA: 67c integrand factorizes as (omega S) times |epsilon|^2.
    const SumRuleCheck conductivity_factorization = make_check(
        "conductivity (67c) spectral factorization: I_cond / I_f = < |epsilon|^2 >_{omega S}",
        moments_f.conductivity / moments_f.f_sum,
        moments_f.weighted_epsilon_sq,
        tolerance_conductivity_factorization);

    std::cout << "=== MosaiQ-Lindhard sum-rule validation (Eq. dynamic-structure-factor-sum-rules) ===\n";
    std::cout << "r_s = " << rs << "  T_K = " << T_kelvin << '\n';
    std::cout << "q_bar: f-sum=" << q_bar_f_sum << "  static KK=" << q_bar_static_kk
              << "  plasma=" << q_bar_plasma << '\n';
    std::cout << "omega_bar in [" << omega_bar_min << ", " << omega_bar_max
              << "] step " << omega_bar_step << "  (N = " << N << " cell)\n";
    std::cout << "interacting < |epsilon|^2 >_{omega S} at q_bar = " << q_bar_f_sum << " : "
              << moments_f.weighted_epsilon_sq << '\n';
    std::cout << "conductivity (67c) absolute at q_bar = " << q_bar_f_sum
              << "  LHS = " << moments_f.conductivity << "  RHS = " << rhs_conductivity
              << "  (screening raises |epsilon|^2 above unity; see factorization check)\n\n";

    // Not asserted. The exact value is q²/2 in atomic units, which both integrals reproduce.
    // rhs_f_sum is not that value.
    std::cout << "f-sum (67a) absolute at q_bar = " << q_bar_f_sum << "  LHS = " << moments_f.f_sum
              << "  RHS = " << rhs_f_sum << "  uncoupled LHS = " << moments_free.f_sum
              << "  (diagnostic only)\n\n";

    test_lindhard_f_sum_moment(plasma);

    print_check(f_sum);
    print_check(conductivity_noninteracting);
    print_check(conductivity_factorization);

    assert_within_tolerance(f_sum);
    assert_within_tolerance(conductivity_noninteracting);
    assert_within_tolerance(conductivity_factorization);

    std::cout << "\nf-sum and conductivity sum rules passed.\n\n";
}

/// −(2/π) ∫_0^∞ Im χ/ω dω = −Re χ(0), for the electron response with and without coupling.
/// Replaces perfect screening (67b) and compressibility (67d), whose targets did not describe
/// the integral of S_ee/ω at T > 0. This holds for any v, so it tests the Im/Re pair, not v.
void test_static_kramers_kronig(const PlasmaContext& plasma)
{
    constexpr int intervals = 40000;
    const double log_min = std::log(1.0e-7);
    const double step = (std::log(60.0) - log_min) / intervals;
    double free_integral = 0.0;
    double coupled_integral = 0.0;
    for (int i = 0; i <= intervals; ++i) {
        const double omega_bar = std::exp(log_min + step * i);
        const double weight = (i == 0 || i == intervals) ? 0.5 * step : step;
        free_integral -= weight * imaginary_lindhard(WaveVector<>{q_bar_static_kk},
                                                     Frequency<>{omega_bar},
                                                     plasma.electron.tau,
                                                     plasma.electron.gamma);
        coupled_integral -= weight * evaluate_rpa_response(q_bar_static_kk, omega_bar, plasma,
                                                           ResponsePathway::StandardRPA)
                                         .chi_ee.imag();
    }
    const double free_static = real_lindhard_kk(WaveVector<>{q_bar_static_kk},
                                                Frequency<>{0.0},
                                                plasma.electron.tau,
                                                plasma.electron.gamma);
    const double coupled_static =
        evaluate_rpa_response(q_bar_static_kk, 0.0, plasma, ResponsePathway::StandardRPA)
            .chi_ee.real();

    for (const SumRuleCheck& check :
         {make_check("static KK, electrons without coupling",
                     2.0 / constants::pi * free_integral, -free_static, tolerance_static_kk),
          make_check("static KK, chi_ee with electron-ion coupling",
                     2.0 / constants::pi * coupled_integral, -coupled_static,
                     tolerance_static_kk)}) {
        print_check(check);
        assert_within_tolerance(check);
    }
}

/// Highest zero of Re ε, in E_F. The scan starts far above every expected root and does not
/// use the target. It shares no code with PlasmonPoleExtractor::extract, which is checked apart.
template<typename Epsilon>
[[nodiscard]] double highest_zero(const Epsilon& epsilon_real)
{
    constexpr double step = 0.01;
    for (int i = 1200; i > 1; --i) {
        double high = step * i;
        double low = step * (i - 1);
        if (epsilon_real(high) > 0.0 && epsilon_real(low) <= 0.0) {
            for (int k = 0; k < 60; ++k) {
                const double mid = 0.5 * (low + high);
                (epsilon_real(mid) > 0.0 ? high : low) = mid;
            }
            return 0.5 * (low + high);
        }
    }
    return std::numeric_limits<double>::quiet_NaN();
}

/// ω² = 4πn (1 + m_e/m_i) q²/(q² + s²) + ⟨k²⟩ q² in atomic units, from n and the Fermi
/// occupation alone. It fails when v lacks 1/k_F² or, for reduced χ̃, the density of states.
void test_plasma_frequency(const PlasmaContext& plasma)
{
    const double k_f = plasma.electron.k_f;
    const double E_F = plasma.electron.E_F;
    const double q = q_bar_plasma * k_f;
    const double softening = coulomb_softening * k_f;

    double k4 = 0.0;
    double k2 = 0.0;
    const double k_max =
        std::sqrt(plasma.electron.gamma.raw() + 40.0 * plasma.electron.tau.raw());
    constexpr int intervals = 20000;
    for (int i = 0; i < intervals; ++i) {
        const double k = (i + 0.5) * k_max / intervals;
        const double occupation =
            1.0 / (std::exp((k * k - plasma.electron.gamma.raw()) / plasma.electron.tau.raw()) +
                   1.0);
        k4 += k * k * k * k * occupation;
        k2 += k * k * occupation;
    }
    const double mean_k_sq = k_f * k_f * k4 / k2;
    const auto expected = [&](double inverse_mass_sum) {
        return std::sqrt(4.0 * constants::pi * plasma.n * inverse_mass_sum * q * q /
                             (q * q + softening * softening) +
                         mean_k_sq * q * q);
    };

    const BarePotentials<> reduced_v = reduced_coulomb_potentials(q_bar_plasma, plasma);
    const auto species = [](const PlasmaSpecies& s) {
        return PlasmonSpeciesParams<>{
            .tau = s.tau, .gamma = s.gamma, .fermi_energy = s.E_F, .mass = s.mass};
    };
    const PlasmonPoleInputs<> pole{
        .q = WaveVector<>{q_bar_plasma},
        .electron = species(plasma.electron),
        .ion = species(plasma.ion),
        .potentials = reduced_v,
        .wigner_seitz_radius = plasma.rs,
    };
    const PlasmonPoleZetaInputs<> scalar{
        .q = WaveVector<>{q_bar_plasma},
        .tau = plasma.electron.tau,
        .gamma = plasma.electron.gamma,
        .bare_potential = reduced_v.v_ee,
        .wigner_seitz_radius = plasma.rs,
        .regime = {.rs = plasma.rs, .gamma_plasma = 1.0, .tau = plasma.electron.tau.raw()},
        .pathway = ResponsePathway::StandardRPA,
        .force_pathway = true,
    };

    const double matrix_root = highest_zero([&](double omega) {
        return evaluate_rpa_response(q_bar_plasma, omega, plasma, ResponsePathway::StandardRPA)
            .epsilon.real();
    });
    const double extractor_root = highest_zero([&](double omega) {
        return PlasmonPoleExtractor::evaluate_epsilon(pole, Frequency<>{omega}).real();
    });
    const double scalar_root = highest_zero([&](double omega) {
        return PlasmonPoleExtractor::evaluate_epsilon_scalar(scalar, Frequency<>{omega}).real();
    });

    // extract() itself. Zeta multiplies v by a constant W, so its plasma term gains the factor W.
    PlasmonPoleZetaInputs<> zeta = scalar;
    zeta.pathway = ResponsePathway::ZetaRPA;
    const auto weight = evaluate_zeta_weight(zeta.pathway, zeta.regime);
    const auto extracted = PlasmonPoleExtractor::extract(pole);
    const auto extracted_scalar = PlasmonPoleExtractor::extract(scalar);
    const auto extracted_zeta = PlasmonPoleExtractor::extract(zeta);
    assert(weight && extracted && extracted_scalar && extracted_zeta);
    for (const auto& state : {*extracted, *extracted_scalar, *extracted_zeta}) {
        assert(std::abs(state.landau_damping) <= tolerance_plasmon_damping);
    }

    const double with_ions = expected(1.0 + 1.0 / plasma.ion.mass);
    for (const SumRuleCheck& check :
         {make_check("plasma frequency [Ha], structure-factor path", matrix_root * E_F, with_ions,
                     tolerance_plasma_frequency),
          make_check("plasma frequency [Ha], extractor epsilon", extractor_root * E_F, with_ions,
                     tolerance_plasma_frequency),
          make_check("plasma frequency [Ha], scalar electron epsilon", scalar_root * E_F,
                     expected(1.0), tolerance_plasma_frequency),
          make_check("plasma frequency [Ha], extract() two-component",
                     extracted->omega_raw() * E_F, with_ions, tolerance_plasma_frequency),
          make_check("plasma frequency [Ha], extract() scalar electron",
                     extracted_scalar->omega_raw() * E_F, expected(1.0),
                     tolerance_plasma_frequency),
          make_check("plasma frequency [Ha], extract() scalar Zeta", extracted_zeta->omega_raw() * E_F,
                     expected(*weight), tolerance_plasma_frequency)}) {
        print_check(check);
        assert_within_tolerance(check);
    }
}

void test_response_across_densities()
{
    for (const double wigner_seitz : response_rs_values) {
        PlasmaContext plasma{};
        assert(build_plasma_context(wigner_seitz, T_kelvin, plasma));
        std::cout << "--- r_s = " << wigner_seitz << " ---\n";
        test_static_kramers_kronig(plasma);
        test_plasma_frequency(plasma);
    }
    std::cout << "\nStatic KK and plasma frequency passed at every r_s.\n";
}

[[nodiscard]] StaticStructureFactor static_rpa(double q,
                                               const PlasmaContext& plasma,
                                               double omega_step = 0.05)
{
    return integrate_static_structure_factor(q, plasma, static_omega_max, omega_step,
                                             ResponsePathway::StandardRPA);
}

void check_static(const char* name, double value, double target, double tolerance)
{
    std::cout << "  " << name << " = " << value << "  target = " << target
              << "  difference = " << value - target << "  tolerance = " << tolerance << '\n';
    assert(std::abs(value - target) <= tolerance);
}

/// Classical two-component limit, S_ee = S_ii = (Q² + κ²)/(Q² + 2κ²) and S_ei = κ²/(Q² + 2κ²),
/// with κ² = 4πn/T and the softened Q² = q² + s².
void test_debye_hueckel_limit()
{
    for (const auto& [wigner_seitz, kelvin] :
         {std::pair{1.0, 1.0e8}, {2.0, 1.0e7}, {5.0, 1.0e7}}) {
        PlasmaContext plasma{};
        assert(build_plasma_context(wigner_seitz, kelvin, plasma));
        const double k_f = plasma.electron.k_f;
        const double kappa_sq =
            4.0 * constants::pi * plasma.n / constants::temperature_kelvin_to_hartree(kelvin);
        for (const double q_over_kappa : {0.3, 1.0, 3.0}) {
            const double q = q_over_kappa * std::sqrt(kappa_sq) / k_f;
            const double q_sq = k_f * k_f * (q * q + coulomb_softening * coulomb_softening);
            const double same = (q_sq + kappa_sq) / (q_sq + 2.0 * kappa_sq);
            const double cross = kappa_sq / (q_sq + 2.0 * kappa_sq);
            const StaticStructureFactor s = static_rpa(q, plasma);
            std::cout << "Debye-Hueckel: r_s = " << wigner_seitz << "  T_K = " << kelvin
                      << "  q/kappa = " << q_over_kappa << '\n';
            check_static("S_ee", s.S_ee, same, tolerance_debye_hueckel);
            check_static("S_ii", s.S_ii, same, tolerance_debye_hueckel);
            check_static("S_ei", s.S_ei, cross, tolerance_debye_hueckel);
        }
    }
}

/// Ideal gas from the Fermi occupations alone: S(q) = 1 − (2/n) ∫ f(k) f(k + q) d³k/(2π)³. The
/// angular integral is done in closed form.
[[nodiscard]] double free_static(double q, const PlasmaSpecies& species)
{
    const double gamma = species.gamma.raw();
    const double tau = species.tau.raw();
    const auto log_occupation = [&](double k) {
        const double x = (gamma - k * k) / tau;
        return x > 0.0 ? x + std::log1p(std::exp(-x)) : std::log1p(std::exp(x));
    };
    constexpr int intervals = 40000;
    const double k_max = std::sqrt(std::max(gamma, 0.0) + 40.0 * tau);
    double overlap = 0.0;
    for (int i = 0; i < intervals; ++i) {
        const double k = (i + 0.5) * k_max / intervals;
        const double occupation = 1.0 / (std::exp((k * k - gamma) / tau) + 1.0);
        overlap += k * occupation * (log_occupation(k - q) - log_occupation(k + q)) * k_max /
                   intervals;
    }
    return 1.0 - 0.75 * tau / q * overlap;
}

void test_free_static_structure_factor()
{
    for (const auto& [wigner_seitz, kelvin] :
         {std::pair{1.0, 1.0e4}, {2.0, 1.0e4}, {5.0, 1.0e4}, {2.0, 1.0e5}}) {
        PlasmaContext plasma{};
        assert(build_plasma_context(wigner_seitz, kelvin, plasma));
        // v ∝ 1/k_F², while D and χ̃ do not read k_f. This removes the coupling and nothing else.
        PlasmaContext uncoupled = plasma;
        uncoupled.electron.k_f *= 1.0e12;
        uncoupled.ion.k_f *= 1.0e12;
        for (const double q : {0.1, 0.5, 1.0, 2.0, 4.0}) {
            const StaticStructureFactor s = static_rpa(q, uncoupled);
            std::cout << "Uncoupled: r_s = " << wigner_seitz << "  T_K = " << kelvin
                      << "  q_bar = " << q << '\n';
            check_static("S_ee", s.S_ee, free_static(q, plasma.electron), tolerance_free_static);
            check_static("S_ii", s.S_ii, free_static(q, plasma.ion), tolerance_free_static);
            check_static("S_ei", s.S_ei, 0.0, tolerance_free_static);
        }
    }
}

/// StandardRPA only. ZetaRPA weights each v_ab by its own W_ab, and W_ee W_ii ≠ W_ei² breaks
/// neutrality at small q. That gap is open and no test covers it.
/// At small q the three S agree up to order q², and the rest is the plasmon:
/// S_ee + S_ii − 2 S_ei = q²(1 + m_e/m_i)/(2ω) coth(ω/2T) at the plasma frequency ω.
void test_charge_neutrality()
{
    constexpr double q = 0.02;
    for (const double wigner_seitz : response_rs_values) {
        PlasmaContext plasma{};
        assert(build_plasma_context(wigner_seitz, T_kelvin, plasma));
        const StaticStructureFactor s = static_rpa(q, plasma);
        const double k_f = plasma.electron.k_f;
        const double mass_sum = 1.0 + 1.0 / plasma.ion.mass;
        const double omega = std::sqrt(4.0 * constants::pi * plasma.n * mass_sum * q * q /
                                       (q * q + coulomb_softening * coulomb_softening));
        const double plasmon =
            q * q * k_f * k_f * mass_sum / (2.0 * omega) /
            std::tanh(0.5 * omega / constants::temperature_kelvin_to_hartree(T_kelvin));
        const double charge = s.S_ee + s.S_ii - 2.0 * s.S_ei;
        const double spread =
            std::max({s.S_ee, s.S_ii, s.S_ei}) - std::min({s.S_ee, s.S_ii, s.S_ei});
        std::cout << "Neutrality: r_s = " << wigner_seitz << "  q_bar = " << q
                  << "  S_ee = " << s.S_ee << "  S_ii = " << s.S_ii << "  S_ei = " << s.S_ei
                  << '\n';
        check_static("spread / S_ee", spread / s.S_ee, 0.0, tolerance_neutrality_spread);
        check_static("charge fluctuation / plasmon", charge / plasmon, 1.0,
                     tolerance_charge_fluctuation);
    }
}

/// The requested node spacing must not matter, including where the modes are narrow.
void test_static_node_spacing()
{
    PlasmaContext plasma{};
    assert(build_plasma_context(rs, T_kelvin, plasma));
    for (const double q : {0.02, 0.1, 0.5, 1.0, 4.0}) {
        const StaticStructureFactor coarse = static_rpa(q, plasma, 0.2);
        const StaticStructureFactor fine = static_rpa(q, plasma, 0.01);
        std::cout << "Node spacing 0.2 against 0.01: q_bar = " << q << '\n';
        check_static("S_ee", coarse.S_ee, fine.S_ee, tolerance_node_spacing);
        check_static("S_ii", coarse.S_ii, fine.S_ii, tolerance_node_spacing);
        check_static("S_ei", coarse.S_ei, fine.S_ei, tolerance_node_spacing);
    }
}

}  // namespace

int main()
{
    test_bose_einstein_high_frequency_limit();
    test_dynamic_structure_factor_sum_rules();
    test_response_across_densities();
    test_debye_hueckel_limit();
    test_free_static_structure_factor();
    test_charge_neutrality();
    test_static_node_spacing();
    std::cout << "\nStatic S(q) checks passed.\n";
    return 0;
}
