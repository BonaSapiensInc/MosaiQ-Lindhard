/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK quadrature / cutoff sensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Diagnostics for Re chi: binary64, or binary128 / binary256 on request. Audit only. Production evaluate_lindhard keeps
 * N=128 and the 40 tau cut; nothing here feeds it.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/KkPrecision.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

/// How gamma was chosen. Fixed is logged as fixed_unity for gamma=1, else fixed_probe.
enum class KkGammaRule {
    Fixed,
    FixedDensity,
};

/// Reduced sample. gamma is an input. Use kk_fixed_density_sample to solve for it.
struct KkSample {
    double q_bar{0.50};
    double omega_bar{0.30};
    double tau{0.0};
    double gamma{1.0};
    /// Must be true for gamma <= 0, and only then. Otherwise the sample is refused.
    bool gamma_nonpositive_audit{false};
    KkGammaRule gamma_rule{KkGammaRule::Fixed};

    friend bool operator==(const KkSample&, const KkSample&) = default;
};

/// tolerance_draft_v3.md tol_n: absolute residual of the density integral.
inline constexpr double kk_density_target = 2.0 / 3.0;
inline constexpr double kk_tol_n = 1.0e-6;

/// int_0^inf sqrt(x)/(exp((x-gamma)/tau)+1) dx - 2/3, in units of the species' own E_F.
/// Accepts any finite gamma; it is a density, not a response. subdivisions >= 1.
[[nodiscard]] double kk_density_residual(double gamma, double tau, int subdivisions = 1);

struct KkFixedDensityGamma {
    double tau{0.0};
    double gamma{1.0};
    double density_residual{0.0};
    /// Change of the residual when every quadrature panel is halved.
    double quadrature_error{0.0};
    /// |density_residual| + quadrature_error <= kk_tol_n.
    bool within_tol_n{false};
};

/// Solves the residual for gamma by bisection to adjacent binary64 values, not to
/// tol_n: at low tau, gamma=1 itself is inside tol_n. Audit only. A root gamma <= 0
/// throws unless allow_gamma_nonpositive_audit is true.
[[nodiscard]] KkFixedDensityGamma solve_kk_fixed_density_gamma(
    double tau, bool allow_gamma_nonpositive_audit = false);

/// Sample at the solved gamma, tagged FixedDensity. gamma_nonpositive_audit is set
/// only when the root is <= 0. The omega~mu window is not checked here.
[[nodiscard]] KkSample kk_fixed_density_sample(double q_bar, double omega_bar, double tau,
                                               bool allow_gamma_nonpositive_audit = false);

/// Sinc grid: nodes (k+grid_shift)*step for |k| <= half_nodes, residual cut at
/// cut_multiplier*tau. grid_shift is a fraction of one step in [-0.5, 0.5]. It is
/// audit only; the production grid is always unshifted.
struct KkGrid {
    double step{0.0};
    long half_nodes{0};
    double cut_multiplier{40.0};
    double grid_shift{0.0};

    friend bool operator==(const KkGrid&, const KkGrid&) = default;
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

/// Same rule on one rung, with changes taken in binary256 and the floor of that rung.
[[nodiscard]] std::vector<KkTrendStep> evaluate_kk_trend(
    PrecisionRung rung, const std::vector<UnpackedFP256>& re_values, bool any_fallback);

/// True only when the last status is Decreasing or FloorReached.
[[nodiscard]] bool kk_trend_passes(const std::vector<KkTrendStep>& steps) noexcept;

enum class KkDiagnosticPath {
    FdOnly,
    Excised,
};

/// Re chi from one rung on one grid.
struct KkGridValue {
    PrecisionRung rung{PrecisionRung::Fp64};
    double re{0.0};
    UnpackedFP256 re256{};
    DowncastAudit audit{};
};

/// Runs exactly the requested rung on the given grid. allow_promote=true throws, and a
/// failed rung is never replaced by another. grid.step is the same binary64 value on
/// every rung. High rungs cost far more per node; there is no node limit.
[[nodiscard]] KkGridValue evaluate_kk_re_on_grid(const PrecisionRequest& request,
                                                 const KkSample& sample,
                                                 const KkGrid& grid,
                                                 KkDiagnosticPath path);

/// Audit-only row. It is never an input to G. The reference is always binary64.
struct KkDiagnosticRow {
    KkSample sample{};
    KkGrid grid{};
    KkDiagnosticPath path{KkDiagnosticPath::Excised};
    PrecisionRung rung_request{PrecisionRung::Fp64};
    KkGridValue value{};
    double re{0.0};
    double reference{0.0};
    double reference_error{0.0};
    /// -1 on the fd_only path, which has no residual cut. Logged as "n/a".
    int surviving_nodes{-1};
    bool fallback_flag{false};
    PrecisionHold precision_hold{};
    /// Recomputed from (gamma, tau) for FixedDensity samples. Logged as "n/a" otherwise.
    double density_residual{0.0};
    /// False excludes a FixedDensity row from any decision.
    bool within_tol_n{true};
    KkTrendStep trend{};
};

[[nodiscard]] KkDiagnosticRow make_kk_diagnostic_row(const KkSample& sample,
                                                     const KkGrid& grid,
                                                     KkDiagnosticPath path,
                                                     const PrecisionRequest& request = {});

/// tolerance_draft_v4.md tol_rung.
inline constexpr double kk_tol_rung_128_64 = 1.0e-12;
inline constexpr double kk_tol_rung_256_128 = 1.0e-30;

struct KkRungComparison {
    double fp128_minus_fp64{0.0};
    double fp256_minus_fp128{0.0};
    /// Both limits hold and no row is held. Rung agreement is not quadrature accuracy.
    bool within_tol_rung{false};
};

/// Throws unless the rows are Fp64, Fp128, Fp256 at one sample, grid, and path.
[[nodiscard]] KkRungComparison compare_kk_rungs(const KkDiagnosticRow& fp64,
                                                const KkDiagnosticRow& fp128,
                                                const KkDiagnosticRow& fp256);

/// Schema lindhard.phase1.kk_quadrature_diag.v1.
[[nodiscard]] std::string format_kk_diagnostic_row(const KkDiagnosticRow& row);

/// Always throws. Diagnostic rows have no route into a production G.
[[noreturn]] void forbid_diagnostic_feed_into_g(const KkDiagnosticRow& row);

}  // namespace mosaiq::lindhard::phase1
