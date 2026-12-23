/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#pragma once

#include "core/BrentRootFinder.hpp"
#include "core/Concepts.hpp"
#include "engine/Lindhard.hpp"
#include "engine/PolyLogRPA.hpp"
#include "engine/RPA.hpp"
#include "engine/ZetaRPA.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <complex>
#include <concepts>
#include <cstddef>
#include <limits>
#include <optional>
#include <vector>

namespace mosaiq {

/// Complex dielectric function ε(q, ω) at fixed q.
template<typename F>
concept DielectricFunction = std::invocable<F, double> && requires(F f, double omega) {
    { f(omega) } -> std::convertible_to<std::complex<double>>;
};

/// Bracket [ω_low, ω_high] for Re[ε(q, ω)] = 0.
template<ScalarPhysical T = double>
struct FrequencyBracket {
    Frequency<T> low{};
    Frequency<T> high{};

    [[nodiscard]] constexpr T width() const noexcept { return high.raw() - low.raw(); }
};

/// Extracted plasmon pole on the Re[ε] = 0 manifold.
template<ScalarPhysical T = double>
struct PlasmonState {
    WaveVector<T> q{};
    Frequency<T> omega_p{};
    T landau_damping{};  ///< Im[ε(q, ω_p)] — dissipation at the pole

    [[nodiscard]] constexpr T q_raw() const noexcept { return q.raw(); }
    [[nodiscard]] constexpr T omega_raw() const noexcept { return omega_p.raw(); }
};

/// Per-species thermodynamic state for two-component ε(q, ω) evaluation.
template<ScalarPhysical T = double>
struct PlasmonSpeciesParams {
    ReducedTemperature<T> tau{};
    ReducedChemicalPotential<T> gamma{};
    T fermi_energy{};  ///< E_F [Ha] — maps electron ω to ion ω via ω_i = ω_e E_F,e / E_F,i
    T mass{constants::electron_mass_amu};
};

/// Inputs for deterministic plasmon-pole extraction at fixed q (StandardRPA / two-component).
template<ScalarPhysical T = double>
struct PlasmonPoleInputs {
    WaveVector<T> q{};
    PlasmonSpeciesParams<T> electron{};
    PlasmonSpeciesParams<T> ion{};
    BarePotentials<T> potentials{};  ///< for reduced χ̃: use reduced_coulomb_potentials
    T wigner_seitz_radius{};  ///< r_s [a_0] — Bohm–Gross bracket anchor
};

/// Opt-in **scalar** dielectric root inputs (Phase Z2 diagnostic; isolated from manuscript
/// two-component RPA). Supports `StandardRPA` (ε = 1 − v χ^L), PolyLog-RPA (ε^(s)), and
/// Zeta pathways (ε^ζ).
template<ScalarPhysical T = double>
struct PlasmonPoleZetaInputs {
    WaveVector<T> q{};
    ReducedTemperature<T> tau{};
    ReducedChemicalPotential<T> gamma{};  ///< chemical potential γ = μ/E_F
    T bare_potential{};                   ///< scalar D_e v(q), for reduced χ̃
    T wigner_seitz_radius{};
    CouplingRegime<T> regime{};
    ResponsePathway pathway{ResponsePathway::ZetaRPA};
    bool force_pathway{true};
    BorweinPolicy borwein{};
    ZetaWeightParameters weight_params{};
};

/// Geometric frequency scan, relative to the Bohm–Gross estimate ω_BG.
template<ScalarPhysical T = double>
struct PlasmonBracketPolicy {
    /// Above every ion mode, which lies near ω_BG √(m_e/m_i) ≈ 0.02 ω_BG, and below the electron
    /// plasmon at any q̄ ≥ 0.001, where softening of v starts to lower it.
    T scan_floor_factor{T{0.1}};
    T scan_ceiling_factor{T{3.0}};  ///< Passed only while Re ε is still negative there
    std::size_t scan_nodes{512};
};

template<ScalarPhysical T = double>
struct PlasmonPolePolicy {
    BrentRootFinderPolicy<T> root_finder{};
    PlasmonBracketPolicy<T> bracket{};
};

/// Stateless, deterministic plasmon-pole engine (MosaiQ-Lindhard Phase 6 + Phase Z2 scalar Zeta).
struct PlasmonPoleExtractor final {
    PlasmonPoleExtractor() = delete;

    /// Bohm–Gross long-wavelength estimate in electron reduced units:
    /// ω̄² ≈ ω̄_p² + 6 τ q̄² with ω̄_p = ω_p / E_F.
    template<ScalarPhysical T>
    [[nodiscard]] static T bohm_gross_frequency(WaveVector<T> q,
                                                ReducedTemperature<T> tau,
                                                T rs,
                                                T mass = constants::electron_mass_amu) noexcept;

    /// Brackets of every upward zero of Re ε, where Re ε goes from negative to positive as ω
    /// rises, from low to high ω. The plasmon is an upward zero. The strongly damped zero inside
    /// the particle–hole continuum is a downward one and is never returned.
    template<ScalarPhysical T>
    [[nodiscard]] static std::vector<FrequencyBracket<T>> bracket_upward_zeros(
        T bohm_gross,
        DielectricFunction auto epsilon,
        PlasmonBracketPolicy<T> policy = {});

    /// Root of Re ε for each upward zero, then the one with the smallest |Im ε|. Equal damping,
    /// as when Im ε underflows, goes to the highest. Empty when no plasmon exists at this q.
    template<ScalarPhysical T>
    [[nodiscard]] static std::optional<PlasmonState<T>> weakly_damped_zero(
        WaveVector<T> q,
        T bohm_gross,
        DielectricFunction auto epsilon,
        PlasmonPolePolicy<T> policy = {});

    /// Electron plasmon of **two-component StandardRPA**. Ion modes are not returned.
    template<ScalarPhysical T>
    [[nodiscard]] static std::optional<PlasmonState<T>> extract(
        PlasmonPoleInputs<T> inputs,
        PlasmonPolePolicy<T> policy = {}) noexcept;

    /// Plasmon of the scalar ε (StandardRPA or Zeta; opt-in diagnostic). For PolyLog the result is
    /// only a zero of Re ε, not a plasmon. See PolyLogDiagnostic.hpp.
    template<ScalarPhysical T>
    [[nodiscard]] static std::optional<PlasmonState<T>> extract(
        PlasmonPoleZetaInputs<T> inputs,
        PlasmonPolePolicy<T> policy = {}) noexcept;

    /// Evaluate ε(q, ω) for the two-component RPA stack at electron frequency ω_e.
    template<ScalarPhysical T>
    [[nodiscard]] static std::complex<T> evaluate_epsilon(PlasmonPoleInputs<T> inputs,
                                                          Frequency<T> omega_e) noexcept;

    /// Evaluate scalar dielectric: StandardRPA → 1 − v χ^L; Zeta → ε^ζ via locked W_ζ.
    template<ScalarPhysical T>
    [[nodiscard]] static std::complex<T> evaluate_epsilon_scalar(PlasmonPoleZetaInputs<T> inputs,
                                                                 Frequency<T> omega) noexcept;

    /// Evaluate scalar ε^ζ(q, ω) via locked W_ζ Lindhard dressing (Zeta pathways only).
    template<ScalarPhysical T>
    [[nodiscard]] static std::complex<T> evaluate_epsilon_zeta(PlasmonPoleZetaInputs<T> inputs,
                                                               Frequency<T> omega) noexcept;
};

// --- template definitions (header-only hot path) ---

template<ScalarPhysical T>
std::vector<FrequencyBracket<T>> PlasmonPoleExtractor::bracket_upward_zeros(
    T bohm_gross,
    DielectricFunction auto epsilon,
    PlasmonBracketPolicy<T> policy)
{
    std::vector<FrequencyBracket<T>> brackets;
    if (!std::isfinite(bohm_gross) || bohm_gross <= T{0} || policy.scan_nodes == 0 ||
        !(policy.scan_floor_factor > T{0}) ||
        !(policy.scan_ceiling_factor > policy.scan_floor_factor)) {
        return brackets;
    }
    const auto real_part = [&epsilon](T omega) {
        return static_cast<T>(std::complex<double>{epsilon(static_cast<double>(omega))}.real());
    };
    const T ratio = std::pow(policy.scan_ceiling_factor / policy.scan_floor_factor,
                             T{1} / static_cast<T>(policy.scan_nodes));

    T omega_before = std::numeric_limits<T>::quiet_NaN();
    T f_before = omega_before;
    T omega = bohm_gross * policy.scan_floor_factor;
    T f = real_part(omega);
    // ε → 1 at high ω, so a negative Re ε at the ceiling means that a zero lies above it.
    for (std::size_t node = 1;
         node <= policy.scan_nodes || (f < T{0} && node <= 3 * policy.scan_nodes); ++node) {
        const T omega_next = omega * ratio;
        const T f_next = real_part(omega_next);
        if (f < T{0} && f_next >= T{0}) {
            brackets.push_back({Frequency<T>{omega}, Frequency<T>{omega_next}});
        } else if (f > T{0} && f < T{1} && f <= f_before && f < f_next) {
            // The plasmon and the damped zero meet at the largest q. Just before that, both can
            // lie between two nodes, so look for a negative minimum.
            T low = omega_before;
            T high = omega_next;
            for (int k = 0; k < 60; ++k) {
                const T a = low + (high - low) / T{3};
                const T b = high - (high - low) / T{3};
                if (real_part(a) < real_part(b)) {
                    high = b;
                } else {
                    low = a;
                }
            }
            const T lowest = (low + high) / T{2};
            if (real_part(lowest) < T{0}) {
                brackets.push_back({Frequency<T>{lowest}, Frequency<T>{omega_next}});
            }
        }
        omega_before = omega;
        f_before = f;
        omega = omega_next;
        f = f_next;
    }
    return brackets;
}

template<ScalarPhysical T>
std::optional<PlasmonState<T>> PlasmonPoleExtractor::weakly_damped_zero(
    WaveVector<T> q,
    T bohm_gross,
    DielectricFunction auto epsilon,
    PlasmonPolePolicy<T> policy)
{
    constexpr double residual_max = 1.0e-8;
    const auto real_part = [&epsilon](double omega) {
        return std::complex<double>{epsilon(omega)}.real();
    };

    std::optional<PlasmonState<T>> selected;
    for (const auto& bracket : bracket_upward_zeros(bohm_gross, epsilon, policy.bracket)) {
        double low = static_cast<double>(bracket.low.raw());
        double high = static_cast<double>(bracket.high.raw());
        // Scaled so that Brent's absolute tolerance suits any |Re ε|.
        const double scale = std::max(std::abs(real_part(low)), std::abs(real_part(high)));
        if (!(scale > 0.0) || !std::isfinite(scale)) {
            continue;
        }
        const auto root = brent_root<T>(
            [&real_part, scale](double omega) noexcept { return real_part(omega) / scale; },
            bracket.low.raw(),
            bracket.high.raw(),
            policy.root_finder);
        if (!root) {
            continue;
        }

        // A steep crossing can leave a residual even when Brent has converged in ω.
        double omega = static_cast<double>(*root);
        for (int polish = 0; polish < 64 && std::abs(real_part(omega)) > residual_max; ++polish) {
            const double mid = 0.5 * (low + high);
            (real_part(mid) < 0.0 ? low : high) = mid;
            omega = 0.5 * (low + high);
        }
        const std::complex<double> at_root = epsilon(omega);
        // Fails for a sign change through a pole of ε.
        if (!(std::abs(at_root.real()) <= residual_max) || !std::isfinite(at_root.imag())) {
            continue;
        }
        if (!selected || std::abs(at_root.imag()) <= std::abs(selected->landau_damping)) {
            selected = PlasmonState<T>{
                q,
                Frequency<T>{static_cast<T>(omega)},
                static_cast<T>(at_root.imag()),
            };
        }
    }
    return selected;
}

template<ScalarPhysical T>
std::complex<T> PlasmonPoleExtractor::evaluate_epsilon(PlasmonPoleInputs<T> inputs,
                                                       Frequency<T> omega_e) noexcept
{
    const T omega_e_raw = omega_e.raw();
    const T scale = inputs.electron.fermi_energy / inputs.ion.fermi_energy;
    const T omega_i_raw = omega_e_raw * scale;

    const T k_f_e = std::sqrt(T{2} * inputs.electron.mass * inputs.electron.fermi_energy);
    const T k_f_i = std::sqrt(T{2} * inputs.ion.mass * inputs.ion.fermi_energy);
    const T q_i_raw = inputs.q.raw() * (k_f_e / k_f_i);

    const LindhardResult<T> chi_e = evaluate_lindhard(
        inputs.q,
        omega_e,
        inputs.electron.tau,
        inputs.electron.gamma);

    const LindhardResult<T> chi_i = evaluate_lindhard(
        WaveVector<T>{q_i_raw},
        Frequency<T>{omega_i_raw},
        inputs.ion.tau,
        inputs.ion.gamma);

    return evaluate_dielectric(chi_e, chi_i, inputs.potentials);
}

template<ScalarPhysical T>
std::complex<T> PlasmonPoleExtractor::evaluate_epsilon_scalar(PlasmonPoleZetaInputs<T> inputs,
                                                              Frequency<T> omega) noexcept
{
    if (inputs.pathway == ResponsePathway::StandardRPA) {
        const LindhardResult<T> chi_l =
            evaluate_lindhard(inputs.q, omega, inputs.tau, inputs.gamma);
        const std::complex<T> one{T{1}, T{0}};
        return one - inputs.bare_potential * as_complex(chi_l);
    }
    if (inputs.pathway == ResponsePathway::PolyLogRPA) {
        const LindhardResult<T> chi_l =
            evaluate_lindhard(inputs.q, omega, inputs.tau, inputs.gamma);
        PolyLogRpaInputs<double> pl_in{
            .q = WaveVector<double>{static_cast<double>(inputs.q.raw())},
            .omega = Frequency<double>{static_cast<double>(omega.raw())},
            .chi_lindhard =
                LindhardResult<double>{
                    static_cast<double>(chi_l.real()),
                    static_cast<double>(chi_l.imag()),
                },
            .bare_potential = static_cast<double>(inputs.bare_potential),
            .regime =
                CouplingRegime<double>{
                    static_cast<double>(inputs.regime.rs),
                    static_cast<double>(inputs.regime.gamma_plasma),
                    static_cast<double>(inputs.regime.tau),
                },
            .weight_params = inputs.weight_params,
        };
        const auto pl = evaluate_polylog_rpa(pl_in);
        if (!pl) {
            return {std::numeric_limits<T>::quiet_NaN(), std::numeric_limits<T>::quiet_NaN()};
        }
        return {static_cast<T>(pl->epsilon.real()), static_cast<T>(pl->epsilon.imag())};
    }
    return evaluate_epsilon_zeta(inputs, omega);
}

template<ScalarPhysical T>
std::complex<T> PlasmonPoleExtractor::evaluate_epsilon_zeta(PlasmonPoleZetaInputs<T> inputs,
                                                            Frequency<T> omega) noexcept
{
    if (inputs.pathway != ResponsePathway::ZetaRPA &&
        inputs.pathway != ResponsePathway::ZetaRPA_Experimental) {
        return {std::numeric_limits<T>::quiet_NaN(), std::numeric_limits<T>::quiet_NaN()};
    }

    const LindhardResult<T> chi_l =
        evaluate_lindhard(inputs.q, omega, inputs.tau, inputs.gamma);

    ZetaRpaInputs<double> zeta_in{
        .q = WaveVector<double>{static_cast<double>(inputs.q.raw())},
        .omega = Frequency<double>{static_cast<double>(omega.raw())},
        .chi_lindhard =
            LindhardResult<double>{
                static_cast<double>(chi_l.real()),
                static_cast<double>(chi_l.imag()),
            },
        .bare_potential = static_cast<double>(inputs.bare_potential),
        .regime =
            CouplingRegime<double>{
                static_cast<double>(inputs.regime.rs),
                static_cast<double>(inputs.regime.gamma_plasma),
                static_cast<double>(inputs.regime.tau),
            },
        .borwein = inputs.borwein,
        .pathway = inputs.pathway,
        .force_pathway = inputs.force_pathway,
        .weight_params = inputs.weight_params,
    };

    const auto zeta = evaluate_zeta_rpa(zeta_in);
    if (!zeta) {
        return {std::numeric_limits<T>::quiet_NaN(), std::numeric_limits<T>::quiet_NaN()};
    }
    return {static_cast<T>(zeta->epsilon.real()), static_cast<T>(zeta->epsilon.imag())};
}

template<ScalarPhysical T>
std::optional<PlasmonState<T>> PlasmonPoleExtractor::extract(
    PlasmonPoleInputs<T> inputs,
    PlasmonPolePolicy<T> policy) noexcept
{
    return weakly_damped_zero(
        inputs.q,
        bohm_gross_frequency(inputs.q, inputs.electron.tau, inputs.wigner_seitz_radius),
        [&inputs](double omega) -> std::complex<double> {
            return evaluate_epsilon(inputs, Frequency<T>{static_cast<T>(omega)});
        },
        policy);
}

template<ScalarPhysical T>
std::optional<PlasmonState<T>> PlasmonPoleExtractor::extract(
    PlasmonPoleZetaInputs<T> inputs,
    PlasmonPolePolicy<T> policy) noexcept
{
    return weakly_damped_zero(
        inputs.q,
        bohm_gross_frequency(inputs.q, inputs.tau, inputs.wigner_seitz_radius),
        [&inputs](double omega) -> std::complex<double> {
            return evaluate_epsilon_scalar(inputs, Frequency<T>{static_cast<T>(omega)});
        },
        policy);
}

}  // namespace mosaiq
