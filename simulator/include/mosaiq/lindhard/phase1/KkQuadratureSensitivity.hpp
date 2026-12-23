/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK quadrature / cutoff sensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * binary64 diagnostics for Re chi. Audit only. Production evaluate_lindhard keeps
 * N=128 and the 40 tau cut; nothing here feeds it.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

/// Reduced sample. gamma is an input; it is not solved at fixed density here.
struct KkSample {
    double q_bar{0.50};
    double omega_bar{0.30};
    double tau{0.0};
    double gamma{1.0};
    /// Must be true for gamma <= 0, and only then. Otherwise the sample is refused.
    bool gamma_nonpositive_audit{false};
};

/// Sinc grid: nodes (k+grid_shift)*step for |k| <= half_nodes, residual cut at
/// cut_multiplier*tau. grid_shift is a fraction of one step in [-0.5, 0.5]. It is
/// audit only; the production grid is always unshifted.
struct KkGrid {
    double step{0.0};
    long half_nodes{0};
    double cut_multiplier{40.0};
    double grid_shift{0.0};
};

/// Production grid: N=128, step=sqrt(7 pi / N), cut 40 tau.
[[nodiscard]] KkGrid kk_production_grid() noexcept;

/// Same extent as the production grid with step divided by factor.
[[nodiscard]] KkGrid kk_refined_grid(long factor) noexcept;

/// Full-kernel sinc sum (path tag fd_only). Requires tau > 0.
[[nodiscard]] double kk_re_fd_only(const KkSample& sample, const KkGrid& grid);

/// Analytic T=0 part plus the cut residual sinc sum (path tag mixed / pole_only).
[[nodiscard]] double kk_re_excised(const KkSample& sample, const KkGrid& grid);

/// Residual nodes with |gamma-node^2| <= cut_multiplier*tau, one xi branch.
[[nodiscard]] int kk_surviving_nodes(const KkSample& sample, const KkGrid& grid);

/// Grid-independent reference: principal-value integral by composite Gauss-Legendre
/// with panels graded onto the Fermi edges. No sinc grid and no 40 tau cut.
/// subdivisions >= 1 refines every panel, for a self-convergence check.
[[nodiscard]] double kk_re_reference(const KkSample& sample, int subdivisions = 1);

/// tolerance_draft_v3.md section 3. Fixed before any sweep; not fitted to output.
inline constexpr double kk_trend_floor_factor = 64.0;
[[nodiscard]] double kk_trend_floor(PrecisionRung rung, double re_previous, double re_next);

enum class KkTrendStatus {
    NotEvaluated,
    Unresolved,
    Pending,
    Decreasing,
    FloorReached,
    Failed,
};

[[nodiscard]] const char* kk_trend_status_name(KkTrendStatus status) noexcept;

/// One grid-to-grid change of Re chi on a single rung.
struct KkTrendStep {
    double change{0.0};
    double floor{0.0};
    /// Set for every change at or below the floor. Not a pass by itself.
    bool trend_floor_reached{false};
    KkTrendStatus status{KkTrendStatus::NotEvaluated};
};

/// binary64 values on successively refined grids. The first failure is sticky.
/// Any fallback, or a non-finite value, fails every step.
[[nodiscard]] std::vector<KkTrendStep> evaluate_kk_trend(
    const std::vector<double>& re_values, bool any_fallback);

/// True only when the last status is Decreasing or FloorReached.
[[nodiscard]] bool kk_trend_passes(const std::vector<KkTrendStep>& steps) noexcept;

enum class KkDiagnosticPath {
    FdOnly,
    Excised,
};

/// Audit-only binary64 row. It is never an input to G.
struct KkDiagnosticRow {
    KkSample sample{};
    KkGrid grid{};
    KkDiagnosticPath path{KkDiagnosticPath::Excised};
    double re{0.0};
    double reference{0.0};
    double reference_error{0.0};
    /// -1 on the fd_only path, which has no residual cut. Logged as "n/a".
    int surviving_nodes{-1};
    bool fallback_flag{false};
    KkTrendStep trend{};
};

[[nodiscard]] KkDiagnosticRow make_kk_diagnostic_row(const KkSample& sample,
                                                     const KkGrid& grid,
                                                     KkDiagnosticPath path);

/// Schema lindhard.phase1.kk_quadrature_diag.v1.
[[nodiscard]] std::string format_kk_diagnostic_row(const KkDiagnosticRow& row);

/// Always throws. Diagnostic rows have no route into a production G.
[[noreturn]] void forbid_diagnostic_feed_into_g(const KkDiagnosticRow& row);

}  // namespace mosaiq::lindhard::phase1
