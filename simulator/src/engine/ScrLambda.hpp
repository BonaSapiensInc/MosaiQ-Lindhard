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

#include <cmath>
#include <complex>
#include <string>

namespace mosaiq {

/// Explicit SCR control window. q_c is required to claim SCR control.
struct ScrControlWindow {
    double q_c{};              ///< Required cutoff (absolute or reduced; caller-consistent)
    double q_bar_max{1.0};     ///< O(1) upper bound; default mesh to 50 is not SCR
    double omega_bar_max{1.0}; ///< Low-frequency window
    double zeta_abs_max{0.2};  ///< Small-magnetization ceiling |\zeta|
};

/// Result of an SCR evaluation / fluctuation probe.
struct ScrEvalResult {
    std::complex<double> chi{};
    double lambda{0.0};
    double q_c{0.0};
    double m2{0.0};  ///< ⟨m²⟩ proxy in the control window
    bool outside_scr_control{false};
    std::string label{};  ///< "" or "outside SCR control"
};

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

/// Whether (q, ζ) lies inside the declared SCR window (requires q_c > 0).
[[nodiscard]] inline bool scr_in_control_window(
    double q,
    double zeta,
    const ScrControlWindow& window) noexcept
{
    if (!(window.q_c > 0.0)) {
        return false;
    }
    if (!(q >= 0.0) || !(q <= window.q_c) || !(q <= window.q_bar_max)) {
        return false;
    }
    if (!(std::abs(zeta) <= window.zeta_abs_max)) {
        return false;
    }
    return true;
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

/// ⟨m²⟩ proxy ~ ∫_0^{q_c} q² dq × scr_im_weight_factor × |χ| (static spectral stand-in).
/// No coth/Im mesh yet; direction matches mode-coupling: λ↑ ⇒ |χ|↓ (transverse) ⇒ m2↓.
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

/// Full SCR probe: dresses Stage 4 χ, records q_c, m2, and outside-control label.
[[nodiscard]] inline ScrEvalResult evaluate_scr_transverse_probe(
    std::complex<double> chi_stage4,
    double lambda,
    double q,
    double zeta,
    const ScrControlWindow& window) noexcept
{
    ScrEvalResult out{};
    out.lambda = lambda;
    out.q_c = window.q_c;
    out.chi = evaluate_scr_transverse_from_stage4(chi_stage4, lambda);
    out.m2 = scr_mean_square_moment_proxy(out.chi, window.q_c);

    const bool in_window = scr_in_control_window(q, zeta, window);
    // Oversized relative to O(1) bound or missing/invalid q_c also marks outside.
    const bool oversized = (q > window.q_bar_max) || (window.q_c > window.q_bar_max);
    if (!in_window || oversized) {
        out.outside_scr_control = true;
        out.label = "outside SCR control";
    }
    return out;
}

/// Solve a positive λ in (0, λ_max] so that m2(λ) approaches a target below m2(0)
/// (mode-coupling suppresses Stoner enhancement). Returns 0 if no move is needed.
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
            lo = mid;  // still too large |χ| / m2 → increase λ
        } else {
            hi = mid;
        }
    }
    return hi;
}

}  // namespace mosaiq
