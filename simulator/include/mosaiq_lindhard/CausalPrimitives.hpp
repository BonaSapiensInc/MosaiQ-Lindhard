/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — public ODR-safe bridge for sibling consumers
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Exposed ONLY via <mosaiq_lindhard/...> under namespace mosaiq::lindhard.
 * Does not pull MosaiQ-Lindhard's mosaiq::constants into consumer TUs.
 * ========================================================================== */

#pragma once

#include <functional>

namespace mosaiq::lindhard {

/// Overflow-free Fermi–Dirac occupation with Stratonovich midpoint
/// f(μ, μ, kT) = 1/2. Uses softplus / exp(-|x|) identities internally.
[[nodiscard]] double fermi_dirac_stratonovich(double energy,
                                              double mu,
                                              double kT) noexcept;

/// Exact η ≡ 0 grand-canonical Lindhard pair weight factor
/// (f(ε_n) − f(ε_m)) / (ω + ε_n − ε_m), with analytic thermal derivative
/// −(1/(4 kT)) sech²((ε_n−μ)/(2 kT)) = −f(1−f)/kT at degeneracy.
[[nodiscard]] double lindhard_static_divided_difference(
    double eps_n,
    double eps_m,
    double mu,
    double kT,
    double omega_eval = 0.0) noexcept;

/// Eq. (46) single-node CPV kernel in reduced abscissa u = (x − k h)/h:
/// (1 − cos(π u))/(π u) with L'Hôpital limit 0 at u → 0.
[[nodiscard]] double cauchy_principal_value_kernel_step(
    double x_minus_kh_over_h) noexcept;

/// Discrete Stenger sinc Hilbert transform (Eq. 46), η ≡ 0:
/// (H g)(x) ≈ Σ_{k=-N}^{N} g(k h) · K_CPV(x − k h, h).
[[nodiscard]] double sinc_hilbert_transform(
    const std::function<double(double)>& im_func,
    double omega_eval,
    double h,
    int n_half_nodes);

}  // namespace mosaiq::lindhard
