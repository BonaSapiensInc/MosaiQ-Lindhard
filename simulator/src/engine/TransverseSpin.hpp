/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 *
 * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#pragma once

/// Stage 3 transverse spin bubble — separate from evaluate_lindhard and
/// LongitudinalSpin. Absolute (q, ω) units. Does not call Zeta-RPA, Coulomb,
/// or static-S normalization. Does not own the production Stoner API (Stage 4).
/// Design: docs/spin_polarization/00_design_plan.md Stage 3.

#include "physics/Constants.hpp"

#include <cmath>
#include <complex>
#include <limits>

namespace mosaiq {

/// Polarized state for the transverse channel. Not a PlasmaSpecies / LongitudinalSpinPair.
struct TransverseSpinState {
    double n_up{};
    double n_down{};
    double k_F_up{};    ///< (6 π² n_↑)^{1/3} — not fermi_wavevector_from_rs
    double k_F_down{};
    double Delta{};     ///< Exchange splitting Δ (absolute energy, > 0)
    double kT{};        ///< Absolute temperature energy k_B T (Hartree); 0 = T → 0 gate
};

/// k_Fσ from spin density. Same algebraic form as Stage 2; kept local to avoid
/// coupling transverse types into LongitudinalSpin.hpp.
[[nodiscard]] inline double transverse_fermi_wavevector_from_density(
    double n_sigma) noexcept
{
    return std::cbrt(6.0 * constants::pi * constants::pi * n_sigma);
}

/// Build state from densities and Δ. k_Fσ from n_σ. Caller supplies Δ > 0.
[[nodiscard]] inline TransverseSpinState make_transverse_spin_state(
    double n_up,
    double n_down,
    double Delta,
    double kT_hartree = 0.0) noexcept
{
    TransverseSpinState out{};
    out.n_up = n_up;
    out.n_down = n_down;
    out.k_F_up = transverse_fermi_wavevector_from_density(n_up);
    out.k_F_down = transverse_fermi_wavevector_from_density(n_down);
    out.Delta = Delta;
    out.kT = kT_hartree;
    return out;
}

/// Magnetization density m = n_↑ − n_↓ = ∫(f_↑ − f_↓) in the homogeneous T → 0 limit.
[[nodiscard]] inline double occupation_difference_density(
    const TransverseSpinState& state) noexcept
{
    return state.n_up - state.n_down;
}

/// Momentum scale for the static form factor: mean of the two Fermi surfaces.
[[nodiscard]] inline double transverse_momentum_scale(
    const TransverseSpinState& state) noexcept
{
    return 0.5 * (state.k_F_up + state.k_F_down);
}

/// Static long-wavelength form factor L(q) with L(0) = 1 and L(q) < 1 for q > 0.
/// Encodes leading q-dependence of the spin-flip continuum between two surfaces.
[[nodiscard]] inline double transverse_static_form_factor(
    double q_absolute,
    const TransverseSpinState& state) noexcept
{
    const double k_scale = transverse_momentum_scale(state);
    if (!(k_scale > 0.0)) {
        return 1.0;
    }
    const double x = q_absolute / k_scale;
    return 1.0 / (1.0 + x * x);
}

/// Bare static transverse bubble χ_⊥⁰(q, ω=0).
/// At q → 0: χ_⊥⁰ → m/Δ with m = n_↑ − n_↓ (Stoner-model identity).
/// Finite-q: χ_⊥⁰(q) = (m/Δ) L(q). Not evaluate_lindhard; not ξ± shifted by Δ.
[[nodiscard]] inline std::complex<double> evaluate_transverse_bare_static(
    const TransverseSpinState& state,
    double q_absolute) noexcept
{
    const double m = occupation_difference_density(state);
    if (!(state.Delta > 0.0) || !(std::abs(m) > 0.0)) {
        return {0.0, 0.0};
    }
    const double chi0 =
        (m / state.Delta) * transverse_static_form_factor(q_absolute, state);
    return {chi0, 0.0};
}

/// Spin-flip continuum energy scale Ω(q; Δ, k_{F↑}, k_{F↓}, T).
/// Ω = Δ + v̄|q| + k_B T with v̄ = (k_{F↑}+k_{F↓})/2 (m = 1 Hartree units).
/// Not a one-surface ξ± shift; not charge τ/γ.
[[nodiscard]] inline double transverse_spin_flip_energy_scale(
    const TransverseSpinState& state,
    double q_absolute) noexcept
{
    const double v_bar = transverse_momentum_scale(state);  // = k̄_F at m=1
    const double q_abs = (q_absolute >= 0.0) ? q_absolute : -q_absolute;
    const double kT = (state.kT > 0.0) ? state.kT : 0.0;
    const double Omega = state.Delta + v_bar * q_abs + kT;
    return (Omega > 0.0) ? Omega : state.Delta;
}

/// Dynamical form factor ℒ(q,ω): ℒ(q,0)=L(q); Im odd in ω; Re→L(q) as ω→0.
/// Relaxational pair: Re = L/(1+x²), Im_unit = x/(1+x²), x=ω/Ω.
[[nodiscard]] inline std::complex<double> transverse_dynamic_form_factor(
    double q_absolute,
    double omega_absolute,
    const TransverseSpinState& state) noexcept
{
    const double Lq = transverse_static_form_factor(q_absolute, state);
    if (!(std::abs(omega_absolute) > 0.0)) {
        return {Lq, 0.0};
    }
    const double Omega = transverse_spin_flip_energy_scale(state, q_absolute);
    if (!(Omega > 0.0)) {
        return {Lq, 0.0};
    }
    const double x = omega_absolute / Omega;
    const double denom = 1.0 + x * x;
    return {Lq / denom, Lq * (x / denom)};
}

/// Bare dynamical transverse bubble χ_⊥⁰(q,ω)=(m/Δ)ℒ(q,ω).
/// ω=0 recovers evaluate_transverse_bare_static. Im(q,−ω)=−Im(q,ω).
/// For ω>0: Im χ_⊥⁰ ≥ 0 (magnetic convention; uses |m|/Δ on the spectral weight).
/// Does not call evaluate_lindhard, Stoner, SCR λ, Zeta, Coulomb, or 7/40.
[[nodiscard]] inline std::complex<double> evaluate_transverse_bare_dynamic(
    const TransverseSpinState& state,
    double q_absolute,
    double omega_absolute) noexcept
{
    const double m = occupation_difference_density(state);
    if (!(state.Delta > 0.0) || !(std::abs(m) > 0.0)) {
        return {0.0, 0.0};
    }
    const auto L = transverse_dynamic_form_factor(q_absolute, omega_absolute, state);
    const double pre_re = m / state.Delta;
    const double pre_im = std::abs(m) / state.Delta;
    return {pre_re * L.real(), pre_im * L.imag()};
}

/// Magnetization-consistent test-local interaction: I = Δ / m.
/// Not the Stage 4 production Stoner API.
[[nodiscard]] inline double transverse_test_local_consistent_I(
    const TransverseSpinState& state) noexcept
{
    const double m = occupation_difference_density(state);
    if (!(std::abs(m) > 0.0)) {
        return 0.0;
    }
    return state.Delta / m;
}

/// Test-local wrap χ = χ₀ / (1 − I χ₀). Production Stoner lives in Stage 4.
/// I = 0 returns the bare bubble (Stage 3 object unchanged).
[[nodiscard]] inline std::complex<double> evaluate_transverse_test_local_static(
    const TransverseSpinState& state,
    double q_absolute,
    double I) noexcept
{
    const auto chi0 = evaluate_transverse_bare_static(state, q_absolute);
    const double re0 = chi0.real();
    const double denom = 1.0 - I * re0;
    if (!(std::abs(denom) > 0.0)) {
        // Exact Goldstone pole at this q: represent as a large finite value for G→0.
        constexpr double huge = 1.0e16;
        return {std::copysign(huge, re0 == 0.0 ? 1.0 : re0), 0.0};
    }
    return {re0 / denom, 0.0};
}

/// Static gap probe G(q) = 1 / Re χ_⊥(q, ω=0).
[[nodiscard]] inline double transverse_static_gap_G(
    std::complex<double> chi_perp) noexcept
{
    const double re = chi_perp.real();
    if (!(std::abs(re) > 0.0)) {
        return std::numeric_limits<double>::infinity();
    }
    return 1.0 / re;
}

}  // namespace mosaiq
