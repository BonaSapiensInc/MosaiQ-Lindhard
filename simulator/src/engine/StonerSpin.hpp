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

/// Stage 4 production spin-channel Stoner wrap.
/// Does not widen evaluate_lindhard. Does not own Stage 3 test-local Goldstone wrap.
/// Does not call Zeta-RPA, Coulomb, or static-S normalization.
/// Design: docs/spin_polarization/00_design_plan.md Stage 4.

#include <cmath>
#include <complex>
#include <limits>

namespace mosaiq {

/// Longitudinal density-response Stoner: χ = χ⁰ / (1 + I χ⁰), I ≥ 0, χ⁰ < 0.
/// I = 0 returns χ⁰. Critical when 1 + I χ⁰ → 0 ⇒ I_c = 1/|χ⁰|.
[[nodiscard]] inline std::complex<double> evaluate_stoner_longitudinal(
    std::complex<double> chi0,
    double I) noexcept
{
    if (!(I >= 0.0)) {
        return chi0;
    }
    if (I == 0.0) {
        return chi0;
    }
    const double re0 = chi0.real();
    const double denom = 1.0 + I * re0;
    if (!(std::abs(denom) > 0.0)) {
        constexpr double huge = 1.0e16;
        return {std::copysign(huge, re0 == 0.0 ? -1.0 : re0), 0.0};
    }
    return {re0 / denom, chi0.imag() / denom};
}

/// Transverse Stoner on bare χ_⊥⁰ > 0: χ = χ⁰ / (1 − I χ⁰), I ≥ 0.
/// I = 0 returns bare χ⁰ (evaluate_transverse_bare_static), not Stage 3 test-local wrap.
/// I_c = 1/χ⁰ when χ⁰ > 0.
[[nodiscard]] inline std::complex<double> evaluate_stoner_transverse(
    std::complex<double> chi0,
    double I) noexcept
{
    if (!(I >= 0.0)) {
        return chi0;
    }
    if (I == 0.0) {
        return chi0;
    }
    const double re0 = chi0.real();
    const double denom = 1.0 - I * re0;
    if (!(std::abs(denom) > 0.0)) {
        constexpr double huge = 1.0e16;
        return {std::copysign(huge, re0 == 0.0 ? 1.0 : re0), 0.0};
    }
    return {re0 / denom, chi0.imag() / denom};
}

/// Wrong density-response transplant: χ⁰ / (1 − I χ⁰) with χ⁰ < 0 → suppression.
/// Not a production path; used by Stage4StonerTest to prove the §2.2 failure mode.
[[nodiscard]] inline std::complex<double> evaluate_stoner_longitudinal_wrong_sign(
    std::complex<double> chi0,
    double I) noexcept
{
    if (!(I >= 0.0) || I == 0.0) {
        return chi0;
    }
    const double re0 = chi0.real();
    const double denom = 1.0 - I * re0;  // with re0 < 0 ⇒ 1 + I|re0| > 1
    return {re0 / denom, chi0.imag() / denom};
}

/// I_c for longitudinal density-response bare χ⁰ < 0: 1 / |Re χ⁰|.
[[nodiscard]] inline double stoner_critical_I_longitudinal(
    std::complex<double> chi0) noexcept
{
    const double abs_re = std::abs(chi0.real());
    if (!(abs_re > 0.0)) {
        return std::numeric_limits<double>::infinity();
    }
    return 1.0 / abs_re;
}

/// I_c for transverse bare χ⁰ > 0: 1 / Re χ⁰.
[[nodiscard]] inline double stoner_critical_I_transverse(
    std::complex<double> chi0) noexcept
{
    const double re = chi0.real();
    if (!(re > 0.0)) {
        return std::numeric_limits<double>::infinity();
    }
    return 1.0 / re;
}

}  // namespace mosaiq
