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

/// Stage 5 Moriya SCR λ layer — off by default. Consumes Stage 4 spin-channel
/// response; does not call evaluate_rpa_response, Zeta-RPA, Coulomb, or the
/// charge static-S factor (3/(2π))·(7/40). Does not widen evaluate_lindhard /
/// LongitudinalSpin / TransverseSpin / StonerSpin.
/// Design: docs/spin_polarization/00_design_plan.md Stage 5.

#include "engine/LongitudinalSpin.hpp"
#include "engine/StonerSpin.hpp"
#include "engine/TransverseSpin.hpp"

#include <cmath>
#include <complex>
#include <string>

namespace mosaiq {

/// Explicit SCR control window. q_c and ω_c are required to claim SCR control.
struct ScrControlWindow {
    double q_c{};              ///< Required momentum cutoff (caller-consistent units)
    double q_bar_max{1.0};     ///< O(1) upper bound; default mesh to 50 is not SCR
    double omega_c{};          ///< Required frequency cutoff (caller-consistent units)
    double omega_bar_max{1.0}; ///< O(1) upper bound for ω_c; charge mesh ~30 is not SCR
    double zeta_abs_max{0.2};  ///< Small-magnetization ceiling |\zeta|
};

/// Result of an SCR evaluation / fluctuation probe.
struct ScrEvalResult {
    std::complex<double> chi{};
    double lambda{0.0};
    double q_c{0.0};
    double omega_c{0.0};
    double m2{0.0};  ///< ⟨m²⟩ in the control window (integral when available)
    bool outside_scr_control{false};
    std::string label{};  ///< "" or "outside SCR control"
};

/// Mesh sizes for the ScrLambda-owned (q, ω) trapezoid (not charge defaults).
struct ScrIntegralMesh {
    int n_q{12};
    int n_omega{24};
};

/// Channel / unit constant C = 1/π (Stage 5 design). Not (3/(2π))·(7/40).
[[nodiscard]] inline constexpr double scr_m2_prefactor() noexcept
{
    constexpr double pi = 3.14159265358979323846;
    return 1.0 / pi;
}

/// SCR Im-weight factor: always 1. Charge S uses (3/(2π))·(7/40) elsewhere — not here.
[[nodiscard]] inline constexpr double scr_im_weight_factor() noexcept
{
    return 1.0;
}

/// Charge static-S normalization (StructureFactor only). Exposed for Exit mismatch checks.
[[nodiscard]] inline constexpr double charge_static_s_normalization_factor() noexcept
{
    constexpr double pi = 3.14159265358979323846;
    return (3.0 / (2.0 * pi)) * (7.0 / 40.0);
}

/// λ defaults off.
[[nodiscard]] inline constexpr double scr_lambda_default() noexcept
{
    return 0.0;
}

/// Stable coth(ω/(2T)) for the SCR integrand. T ≤ 0 ⇒ sgn(ω) branch (ω > 0 → 1).
/// Small x = ω/(2T): coth x = 1/x + x/3 + O(x³). Does not use StructureFactor Bose weights.
[[nodiscard]] inline double scr_coth_stable(double omega, double T_hartree) noexcept
{
    if (!(omega > 0.0)) {
        return 0.0;
    }
    if (!(T_hartree > 0.0)) {
        return 1.0;  // T → 0: coth → sgn(ω)
    }
    const double x = omega / (2.0 * T_hartree);
    constexpr double x_small = 1.0e-4;
    if (x < x_small) {
        return 1.0 / x + x / 3.0;
    }
    // coth x = cosh/sinh; for large x → 1
    if (x > 20.0) {
        return 1.0;
    }
    const double e2 = std::exp(-2.0 * x);
    return (1.0 + e2) / (1.0 - e2);
}

/// Effective ω_c: prefer omega_c; fall back to omega_bar_max for older callers.
[[nodiscard]] inline double scr_effective_omega_c(const ScrControlWindow& window) noexcept
{
    if (window.omega_c > 0.0) {
        return window.omega_c;
    }
    return window.omega_bar_max;
}

/// Whether (q, ω, ζ) lies inside the declared SCR window (requires q_c, ω_c > 0).
[[nodiscard]] inline bool scr_in_control_window(
    double q,
    double omega,
    double zeta,
    const ScrControlWindow& window) noexcept
{
    const double omega_c = scr_effective_omega_c(window);
    if (!(window.q_c > 0.0) || !(omega_c > 0.0)) {
        return false;
    }
    if (!(q >= 0.0) || !(q <= window.q_c) || !(q <= window.q_bar_max)) {
        return false;
    }
    if (!(omega >= 0.0) || !(omega <= omega_c) || !(omega_c <= window.omega_bar_max)) {
        return false;
    }
    if (!(std::abs(zeta) <= window.zeta_abs_max)) {
        return false;
    }
    return true;
}

/// q, ζ only (ω = 0): still requires a valid ω_c on the window.
[[nodiscard]] inline bool scr_in_control_window(
    double q,
    double zeta,
    const ScrControlWindow& window) noexcept
{
    return scr_in_control_window(q, 0.0, zeta, window);
}

/// Oversized / charge-default-scale window (not Moriya-controlled).
[[nodiscard]] inline bool scr_window_oversized(const ScrControlWindow& window) noexcept
{
    const double omega_c = scr_effective_omega_c(window);
    constexpr double charge_omega_mesh = 30.0;
    constexpr double charge_q_mesh = 50.0;
    if (window.q_c > window.q_bar_max) {
        return true;
    }
    if (omega_c > window.omega_bar_max) {
        return true;
    }
    if (window.q_c >= charge_q_mesh || omega_c >= charge_omega_mesh) {
        return true;
    }
    return false;
}

/// Apply λ to a Stage 4 transverse (χ > 0) response: χ⁻¹ → χ⁻¹ + λ.
/// χ_scr = χ / (1 + λ χ). λ = 0 returns Stage 4 unchanged.
[[nodiscard]] inline std::complex<double> evaluate_scr_transverse_from_stage4(
    std::complex<double> chi_stage4,
    double lambda) noexcept
{
    if (!(lambda > 0.0)) {
        return chi_stage4;
    }
    const double re = chi_stage4.real();
    const double denom = 1.0 + lambda * re;
    if (!(std::abs(denom) > 0.0)) {
        return {0.0, 0.0};
    }
    return {re / denom, chi_stage4.imag() / denom};
}

/// Apply λ to Stage 4 longitudinal density-response (χ < 0) via magnetic map:
/// χ_mag = −χ_L, dress with χ_mag/(1+λ χ_mag), map back. λ = 0 restores Stage 4.
[[nodiscard]] inline std::complex<double> evaluate_scr_longitudinal_from_stage4(
    std::complex<double> chi_stage4,
    double lambda) noexcept
{
    if (!(lambda > 0.0)) {
        return chi_stage4;
    }
    const std::complex<double> chi_mag{-chi_stage4.real(), -chi_stage4.imag()};
    const auto dressed_mag = evaluate_scr_transverse_from_stage4(chi_mag, lambda);
    return {-dressed_mag.real(), -dressed_mag.imag()};
}

/// Stage 4 longitudinal χ(q, ω) then SCR λ (1st Im supply path).
[[nodiscard]] inline std::complex<double> evaluate_scr_longitudinal_dynamic(
    const LongitudinalSpinPair& pair,
    double q_absolute,
    double omega_absolute,
    double I,
    double lambda) noexcept
{
    const auto chi_up =
        evaluate_longitudinal_spin_lindhard(pair.up, q_absolute, omega_absolute);
    const auto chi_down =
        evaluate_longitudinal_spin_lindhard(pair.down, q_absolute, omega_absolute);
    const auto chi0 = natural_longitudinal_charge_sum(
        chi_up,
        density_of_states_spin(pair.up),
        chi_down,
        density_of_states_spin(pair.down));
    const auto chi4 = evaluate_stoner_longitudinal(chi0, I);
    return evaluate_scr_longitudinal_from_stage4(chi4, lambda);
}

/// Magnetic spectral weight −Im χ_L^SCR (ω > 0). Clamped at zero for noise.
[[nodiscard]] inline double scr_longitudinal_im_magnetic(
    const LongitudinalSpinPair& pair,
    double q_absolute,
    double omega_absolute,
    double I,
    double lambda) noexcept
{
    const auto chi = evaluate_scr_longitudinal_dynamic(
        pair, q_absolute, omega_absolute, I, lambda);
    const double im_mag = -chi.imag();
    return (im_mag > 0.0) ? im_mag : 0.0;
}

/// Deprecated static stand-in. Prefer scr_mean_square_moment_integral.
[[nodiscard]] inline double scr_mean_square_moment_proxy(
    std::complex<double> chi,
    double q_c) noexcept
{
    if (!(q_c > 0.0)) {
        return 0.0;
    }
    const double weight = scr_im_weight_factor();
    const double vol = (q_c * q_c * q_c) / 3.0;
    return weight * vol * std::abs(chi.real());
}

/// ⟨m²⟩ = (1/π) ∫_0^{q_c} q² dq ∫_0^{ω_c} dω coth(ω/(2T)) Im χ_SCR (magnetic).
/// ScrLambda-owned mesh; no 7/40; no evaluate_rpa_response.
[[nodiscard]] inline double scr_mean_square_moment_integral(
    const LongitudinalSpinPair& pair,
    double I,
    double lambda,
    double q_c,
    double omega_c,
    double T_hartree,
    ScrIntegralMesh mesh = {}) noexcept
{
    if (!(q_c > 0.0) || !(omega_c > 0.0) || mesh.n_q < 2 || mesh.n_omega < 2) {
        return 0.0;
    }
    const double C = scr_m2_prefactor() * scr_im_weight_factor();
    const double dq = q_c / static_cast<double>(mesh.n_q);
    const double dw = omega_c / static_cast<double>(mesh.n_omega);

    double sum = 0.0;
    for (int iq = 0; iq <= mesh.n_q; ++iq) {
        const double q = dq * static_cast<double>(iq);
        const double q_w = (iq == 0 || iq == mesh.n_q) ? 0.5 : 1.0;
        double omega_row = 0.0;
        for (int iw = 1; iw <= mesh.n_omega; ++iw) {  // skip ω=0 endpoint (measure zero)
            const double omega = dw * static_cast<double>(iw);
            const double w_w = (iw == mesh.n_omega) ? 0.5 : 1.0;
            const double im = scr_longitudinal_im_magnetic(pair, q, omega, I, lambda);
            const double coth = scr_coth_stable(omega, T_hartree);
            omega_row += w_w * coth * im;
        }
        omega_row *= dw;
        sum += q_w * (q * q) * omega_row;
    }
    sum *= dq;
    return C * sum;
}

/// Apply outside-control label from (q, ω, ζ, window).
inline void scr_apply_control_label(
    ScrEvalResult& out,
    double q,
    double omega,
    double zeta,
    const ScrControlWindow& window) noexcept
{
    out.q_c = window.q_c;
    out.omega_c = scr_effective_omega_c(window);
    const bool in_window = scr_in_control_window(q, omega, zeta, window);
    if (!in_window || scr_window_oversized(window)) {
        out.outside_scr_control = true;
        out.label = "outside SCR control";
    }
}

/// Stage 4 transverse χ_⊥(q,ω) then SCR λ (2nd Im supply path).
/// Bare: evaluate_transverse_bare_dynamic → evaluate_stoner_transverse → SCR.
[[nodiscard]] inline std::complex<double> evaluate_scr_transverse_dynamic(
    const TransverseSpinState& state,
    double q_absolute,
    double omega_absolute,
    double I,
    double lambda) noexcept
{
    const auto chi0 =
        evaluate_transverse_bare_dynamic(state, q_absolute, omega_absolute);
    const auto chi4 = evaluate_stoner_transverse(chi0, I);
    return evaluate_scr_transverse_from_stage4(chi4, lambda);
}

/// Transverse magnetic spectral weight Im χ_⊥^SCR (ω > 0). Clamped at zero.
[[nodiscard]] inline double scr_transverse_im(
    const TransverseSpinState& state,
    double q_absolute,
    double omega_absolute,
    double I,
    double lambda) noexcept
{
    const auto chi = evaluate_scr_transverse_dynamic(
        state, q_absolute, omega_absolute, I, lambda);
    return (chi.imag() > 0.0) ? chi.imag() : 0.0;
}

/// ⟨m²⟩_⊥ = (1/π) ∫_0^{q_c} q² dq ∫_0^{ω_c} dω coth(ω/(2T)) Im χ_⊥^SCR.
/// 2nd Im path; ScrLambda-owned mesh; no 7/40; no evaluate_rpa_response.
[[nodiscard]] inline double scr_mean_square_moment_integral_transverse(
    const TransverseSpinState& state,
    double I,
    double lambda,
    double q_c,
    double omega_c,
    double T_hartree,
    ScrIntegralMesh mesh = {}) noexcept
{
    if (!(q_c > 0.0) || !(omega_c > 0.0) || mesh.n_q < 2 || mesh.n_omega < 2) {
        return 0.0;
    }
    const double C = scr_m2_prefactor() * scr_im_weight_factor();
    const double dq = q_c / static_cast<double>(mesh.n_q);
    const double dw = omega_c / static_cast<double>(mesh.n_omega);

    double sum = 0.0;
    for (int iq = 0; iq <= mesh.n_q; ++iq) {
        const double q = dq * static_cast<double>(iq);
        const double q_w = (iq == 0 || iq == mesh.n_q) ? 0.5 : 1.0;
        double omega_row = 0.0;
        for (int iw = 1; iw <= mesh.n_omega; ++iw) {
            const double omega = dw * static_cast<double>(iw);
            const double w_w = (iw == mesh.n_omega) ? 0.5 : 1.0;
            const double im = scr_transverse_im(state, q, omega, I, lambda);
            const double coth = scr_coth_stable(omega, T_hartree);
            omega_row += w_w * coth * im;
        }
        omega_row *= dw;
        sum += q_w * (q * q) * omega_row;
    }
    sum *= dq;
    return C * sum;
}

/// Transverse Stage 4 dress + control label. m2 left as static proxy (pointwise).
/// Prefer evaluate_scr_transverse_fluctuation_probe for integral ⟨m²⟩_⊥.
[[nodiscard]] inline ScrEvalResult evaluate_scr_transverse_probe(
    std::complex<double> chi_stage4,
    double lambda,
    double q,
    double zeta,
    const ScrControlWindow& window,
    double omega = 0.0) noexcept
{
    ScrEvalResult out{};
    out.lambda = lambda;
    out.chi = evaluate_scr_transverse_from_stage4(chi_stage4, lambda);
    out.m2 = scr_mean_square_moment_proxy(out.chi, window.q_c);
    scr_apply_control_label(out, q, omega, zeta, window);
    return out;
}

/// Transverse fluctuation probe: SCR-dressed χ_⊥ at a sample + integral ⟨m²⟩_⊥.
[[nodiscard]] inline ScrEvalResult evaluate_scr_transverse_fluctuation_probe(
    const TransverseSpinState& state,
    double I,
    double lambda,
    double q_sample,
    double omega_sample,
    double zeta,
    double T_hartree,
    const ScrControlWindow& window,
    ScrIntegralMesh mesh = {}) noexcept
{
    ScrEvalResult out{};
    out.lambda = lambda;
    out.chi = evaluate_scr_transverse_dynamic(
        state, q_sample, omega_sample, I, lambda);
    const double omega_c = scr_effective_omega_c(window);
    out.m2 = scr_mean_square_moment_integral_transverse(
        state, I, lambda, window.q_c, omega_c, T_hartree, mesh);
    scr_apply_control_label(out, q_sample, omega_sample, zeta, window);
    return out;
}

/// Longitudinal fluctuation probe: SCR-dressed χ at a sample point + integral ⟨m²⟩.
[[nodiscard]] inline ScrEvalResult evaluate_scr_longitudinal_fluctuation_probe(
    const LongitudinalSpinPair& pair,
    double I,
    double lambda,
    double q_sample,
    double omega_sample,
    double zeta,
    double T_hartree,
    const ScrControlWindow& window,
    ScrIntegralMesh mesh = {}) noexcept
{
    ScrEvalResult out{};
    out.lambda = lambda;
    out.chi = evaluate_scr_longitudinal_dynamic(
        pair, q_sample, omega_sample, I, lambda);
    const double omega_c = scr_effective_omega_c(window);
    out.m2 = scr_mean_square_moment_integral(
        pair, I, lambda, window.q_c, omega_c, T_hartree, mesh);
    scr_apply_control_label(out, q_sample, omega_sample, zeta, window);
    return out;
}

/// Deprecated: proxy-based λ solve (static |χ|). Prefer integral overload.
[[nodiscard]] inline double scr_solve_lambda_for_m2_target(
    std::complex<double> chi_stage4,
    double q_c,
    double m2_target,
    double lambda_max = 1.0) noexcept
{
    const double m2_0 = scr_mean_square_moment_proxy(chi_stage4, q_c);
    if (!(m2_target < m2_0) || !(q_c > 0.0)) {
        return 0.0;
    }
    double lo = 0.0;
    double hi = lambda_max;
    for (int it = 0; it < 48; ++it) {
        const double mid = 0.5 * (lo + hi);
        const auto chi = evaluate_scr_transverse_from_stage4(chi_stage4, mid);
        const double m2 = scr_mean_square_moment_proxy(chi, q_c);
        if (m2 > m2_target) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return hi;
}

/// Solve λ so longitudinal integral ⟨m²⟩(λ) approaches a target below ⟨m²⟩(0).
[[nodiscard]] inline double scr_solve_lambda_for_m2_target(
    const LongitudinalSpinPair& pair,
    double I,
    double q_c,
    double omega_c,
    double T_hartree,
    double m2_target,
    double lambda_max = 1.0,
    ScrIntegralMesh mesh = {}) noexcept
{
    const double m2_0 = scr_mean_square_moment_integral(
        pair, I, 0.0, q_c, omega_c, T_hartree, mesh);
    if (!(m2_target < m2_0) || !(q_c > 0.0) || !(omega_c > 0.0)) {
        return 0.0;
    }
    double lo = 0.0;
    double hi = lambda_max;
    for (int it = 0; it < 48; ++it) {
        const double mid = 0.5 * (lo + hi);
        const double m2 = scr_mean_square_moment_integral(
            pair, I, mid, q_c, omega_c, T_hartree, mesh);
        if (m2 > m2_target) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return hi;
}

/// Solve λ so transverse integral ⟨m²⟩_⊥(λ) approaches a target below ⟨m²⟩_⊥(0).
[[nodiscard]] inline double scr_solve_lambda_for_m2_target_transverse(
    const TransverseSpinState& state,
    double I,
    double q_c,
    double omega_c,
    double T_hartree,
    double m2_target,
    double lambda_max = 1.0,
    ScrIntegralMesh mesh = {}) noexcept
{
    const double m2_0 = scr_mean_square_moment_integral_transverse(
        state, I, 0.0, q_c, omega_c, T_hartree, mesh);
    if (!(m2_target < m2_0) || !(q_c > 0.0) || !(omega_c > 0.0)) {
        return 0.0;
    }
    double lo = 0.0;
    double hi = lambda_max;
    for (int it = 0; it < 48; ++it) {
        const double mid = 0.5 * (lo + hi);
        const double m2 = scr_mean_square_moment_integral_transverse(
            state, I, mid, q_c, omega_c, T_hartree, mesh);
        if (m2 > m2_target) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return hi;
}

}  // namespace mosaiq
