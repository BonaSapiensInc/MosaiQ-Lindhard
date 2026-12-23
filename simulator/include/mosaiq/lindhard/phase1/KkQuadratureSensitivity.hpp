/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK quadrature / cutoff sensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * binary64 diagnostics for Re chi. Audit only. Production evaluate_lindhard keeps
 * N=128 and the 40 tau cut; nothing here feeds it.
 * ========================================================================== */

#pragma once

namespace mosaiq::lindhard::phase1 {

/// Reduced sample. gamma is held fixed; it is not solved at fixed density.
struct KkSample {
    double q_bar{0.50};
    double omega_bar{0.30};
    double tau{0.0};
    double gamma{1.0};
};

/// Sinc grid: nodes k*step for |k| <= half_nodes, residual cut at cut_multiplier*tau.
struct KkGrid {
    double step{0.0};
    long half_nodes{0};
    double cut_multiplier{40.0};
};

/// Production grid: N=128, step=sqrt(7 pi / N), cut 40 tau.
[[nodiscard]] KkGrid kk_production_grid() noexcept;

/// Same extent as the production grid with step divided by factor.
[[nodiscard]] KkGrid kk_refined_grid(long factor) noexcept;

/// Full-kernel sinc sum (path tag fd_only). Requires tau > 0.
[[nodiscard]] double kk_re_fd_only(const KkSample& sample, const KkGrid& grid);

/// Analytic T=0 part plus the cut residual sinc sum (path tag mixed / pole_only).
[[nodiscard]] double kk_re_excised(const KkSample& sample, const KkGrid& grid);

/// Residual nodes with |gamma-(k step)^2| <= cut_multiplier*tau, one xi branch.
[[nodiscard]] int kk_surviving_nodes(const KkSample& sample, const KkGrid& grid);

/// Grid-independent reference: principal-value integral by composite Gauss-Legendre
/// with panels graded onto the Fermi edges. No sinc grid and no 40 tau cut.
/// subdivisions >= 1 refines every panel, for a self-convergence check.
[[nodiscard]] double kk_re_reference(const KkSample& sample, int subdivisions = 1);

}  // namespace mosaiq::lindhard::phase1
