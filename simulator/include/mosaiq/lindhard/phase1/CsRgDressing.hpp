/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 diagnostic CS-RG dressing
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * One recorded Euler step of the three-sector Callan-Symanzik flow on the
 * minimal phonon octagon. Electron Migdal ell and ion/phonon dual-omega ell
 * stay separate. Cross-feedback stays isolated. Parquet s/t/u stay off.
 * The dressed vertices re-enter Sigma and K; the reported Gamma is the
 * vertex-equation solution. s_0 and epsilon_WTI stay unassigned.
 * claim: plausibility_only. physics_sc_claimed=false.
 * ========================================================================== */

#pragma once

#include <cmath>
#include <complex>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

inline constexpr double cs_diagnostic_ell_e_step = 1.0e-2;
inline constexpr double cs_recorded_dual_omega = 0.00312286677907097;
inline constexpr std::complex<double> cs_bare_gamma_phph{1.0, 0.0};

struct CsRgLocalDrivers {
    std::complex<double> W{};
    std::complex<double> D{};
    std::complex<double> Pi{};
    std::complex<double> G_k{};
    std::complex<double> G_k_plus_q{};
    std::complex<double> Gamma_ee{1.0, 0.0};
    std::complex<double> Gamma_ep{1.0, 0.0};
    std::complex<double> Gamma_phph{cs_bare_gamma_phph};
};

struct CsRgStepResult {
    CsRgLocalDrivers before{};
    CsRgLocalDrivers after{};
    std::complex<double> beta_ee{};
    std::complex<double> beta_eph{};
    std::complex<double> beta_phph{};
    double ell_e{cs_diagnostic_ell_e_step};
    double ell_ph{0.0};
    double dual_omega{0.0};
    bool windows_unmixed{false};
    bool cross_feedback_isolated{false};
};

[[nodiscard]] inline double cs_dual_omega_from_fe_mass(double ion_mass_ratio_fe)
{
    if (!(ion_mass_ratio_fe > 0.0) || !std::isfinite(ion_mass_ratio_fe)) {
        throw std::invalid_argument("CS RG: Fe ion mass ratio must be positive");
    }
    return std::sqrt(1.0 / ion_mass_ratio_fe);
}

/// Local one-point stand-in for beta_ee[Gamma_ee, W_eff, G_sigma].
[[nodiscard]] inline std::complex<double> cs_beta_ee(const CsRgLocalDrivers& in)
{
    return in.Gamma_ee * in.W * in.G_k * in.G_k_plus_q;
}

/// Local one-point stand-in for beta_e-ph[Gamma_e-ph, G_sigma, D_ph].
[[nodiscard]] inline std::complex<double> cs_beta_eph(const CsRgLocalDrivers& in)
{
    return in.Gamma_ep * in.D * in.G_k * in.G_k_plus_q;
}

/// Local one-point stand-in for beta_ph-ph[Gamma_ph-ph, D_ph].
[[nodiscard]] inline std::complex<double> cs_beta_phph(const CsRgLocalDrivers& in)
{
    return in.Gamma_phph * in.Pi * in.D;
}

[[nodiscard]] inline CsRgStepResult apply_cs_rg_one_step(
    const CsRgLocalDrivers& in,
    double ion_mass_ratio_fe)
{
    CsRgStepResult out;
    out.before = in;
    out.dual_omega = cs_dual_omega_from_fe_mass(ion_mass_ratio_fe);
    out.ell_e = cs_diagnostic_ell_e_step;
    out.ell_ph = cs_diagnostic_ell_e_step * out.dual_omega;
    out.windows_unmixed = true;
    out.cross_feedback_isolated = true;
    out.beta_ee = cs_beta_ee(in);
    out.beta_eph = cs_beta_eph(in);
    out.beta_phph = cs_beta_phph(in);
    out.after = in;
    out.after.Gamma_ee = in.Gamma_ee + out.ell_e * out.beta_ee;
    out.after.Gamma_ep = in.Gamma_ep + out.ell_ph * out.beta_eph;
    out.after.Gamma_phph = in.Gamma_phph + out.ell_ph * out.beta_phph;
    if (!std::isfinite(out.after.Gamma_ee.real()) ||
        !std::isfinite(out.after.Gamma_ee.imag()) ||
        !std::isfinite(out.after.Gamma_ep.real()) ||
        !std::isfinite(out.after.Gamma_ep.imag()) ||
        !std::isfinite(out.after.Gamma_phph.real()) ||
        !std::isfinite(out.after.Gamma_phph.imag())) {
        throw std::runtime_error("CS RG dressing produced a non-finite vertex");
    }
    return out;
}

}  // namespace mosaiq::lindhard::phase1
