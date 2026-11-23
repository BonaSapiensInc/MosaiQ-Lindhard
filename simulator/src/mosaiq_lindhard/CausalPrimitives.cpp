/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — public ODR-safe bridge implementation
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq_lindhard/CausalPrimitives.hpp"

#include "core/SincQuadrature.hpp"

#include <cmath>

namespace mosaiq::lindhard {

double fermi_dirac_stratonovich(double energy, double mu, double kT) noexcept
{
    if (!(kT > 0.0) || !std::isfinite(kT) || !std::isfinite(energy)
        || !std::isfinite(mu)) {
        // T→0 step with Stratonovich midpoint at equality.
        if (!std::isfinite(energy) || !std::isfinite(mu)) {
            return 0.0;
        }
        if (energy < mu) {
            return 1.0;
        }
        if (energy > mu) {
            return 0.0;
        }
        return 0.5;
    }
    const double y = (energy - mu) / kT;
    return mosaiq::fermi_dirac_occupation_stable(y);
}

double lindhard_static_divided_difference(
    double eps_n,
    double eps_m,
    double mu,
    double kT,
    double omega_eval) noexcept
{
    if (!std::isfinite(eps_n) || !std::isfinite(eps_m) || !std::isfinite(mu)
        || !std::isfinite(omega_eval) || !std::isfinite(kT) || !(kT > 0.0)) {
        return 0.0;
    }

    const double denom = omega_eval + eps_n - eps_m;
    const double abs_omega = std::abs(omega_eval);
    const double degeneracy_tol = 1.0e-12 * kT;

    if (abs_omega <= 1.0e-15 && std::abs(denom) <= degeneracy_tol) {
        // ∂f/∂ε = −f(1−f)/kT = −(1/(4 kT)) sech²((ε−μ)/(2 kT)).
        const double f = fermi_dirac_stratonovich(eps_n, mu, kT);
        return -(f * (1.0 - f)) / kT;
    }

    const double fn = fermi_dirac_stratonovich(eps_n, mu, kT);
    const double fm = fermi_dirac_stratonovich(eps_m, mu, kT);
    return (fn - fm) / denom;
}

double cauchy_principal_value_kernel_step(double x_minus_kh_over_h) noexcept
{
    // K = [1 − cos(π u)] / (π u), u = (x−kh)/h; L'Hôpital → 0 at u=0.
    // Match internal cauchy_principal_value_kernel(diff=x−kh, pi_over_h=π/h):
    // argument = (π/h)·(x−kh) = π u.
    constexpr double pi = 3.141592653589793238462643383279502884;
    constexpr double resonance = 1.0e-13;
    if (std::abs(x_minus_kh_over_h) <= resonance) {
        return 0.0;
    }
    const double argument = pi * x_minus_kh_over_h;
    return (1.0 - std::cos(argument)) / argument;
}

double sinc_hilbert_transform(
    const std::function<double(double)>& im_func,
    double omega_eval,
    double h,
    int n_half_nodes)
{
    if (!(h > 0.0) || n_half_nodes < 1 || !im_func) {
        return 0.0;
    }
    double sum = 0.0;
    for (int k = -n_half_nodes; k <= n_half_nodes; ++k) {
        const double kh = static_cast<double>(k) * h;
        const double g = im_func(kh);
        const double u = (omega_eval - kh) / h;
        sum += g * cauchy_principal_value_kernel_step(u);
    }
    return sum;
}

}  // namespace mosaiq::lindhard
