/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK quadrature / cutoff sensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Diagnostics for Re chi: binary64, or binary128 / binary256 on request. Audit only; nothing
 * here feeds evaluate_lindhard. The sinc sums describe the frozen legacy grid (N=128, 40 tau
 * cut), which production Re chi no longer uses at tau > 0.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "mosaiq/lindhard/phase1/KkPrecision.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <cstddef>
#include <optional>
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
    /// Label for the v4 electron gate; it is not checked against tau. A FixedDensity
    /// sample without it is treated as unresolved.
    std::optional<KkSpecies> species{};

    friend bool operator==(const KkSample&, const KkSample&) = default;
};

/// tolerance_draft_v4.md tol_n: absolute residual of the density integral.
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
[[nodiscard]] KkSample kk_fixed_density_sample(KkSpecies species, double q_bar,
                                               double omega_bar, double tau,
                                               bool allow_gamma_nonpositive_audit = false);

/// tolerance_draft_v4.md section 3: gamma=1 baseline comparison for electron rows.
inline constexpr double kk_density_floor = 0x1.0p-46;  // 64 * 2^-52
inline constexpr double kk_gamma_unity_ratio = 0.01;

enum class KkGammaUnityStatus {
    NotApplicable,
    ExactZeroT,
    Unresolved,
    Distinct,
    NotDistinct,
};

[[nodiscard]] const char* kk_gamma_unity_status_name(KkGammaUnityStatus status) noexcept;

struct KkGammaUnityCheck {
    /// |residual(gamma)| plus its quadrature error.
    double residual{0.0};
    /// |residual(1)| minus its quadrature error.
    double residual_unity{0.0};
    KkGammaUnityStatus status{KkGammaUnityStatus::NotApplicable};
};

[[nodiscard]] KkGammaUnityCheck evaluate_kk_gamma_unity(const KkSample& sample);

/// NotApplicable, ExactZeroT, and Distinct do not block a row.
[[nodiscard]] bool kk_gamma_unity_allows(KkGammaUnityStatus status) noexcept;

/// Sinc grid: nodes (k+grid_shift)*step for |k| <= half_nodes, residual cut at
/// cut_multiplier*tau. grid_shift is a fraction of one step in [-0.5, 0.5]. It is
/// audit only; the legacy grid is always unshifted.
struct KkGrid {
    double step{0.0};
    long half_nodes{0};
    double cut_multiplier{40.0};
    double grid_shift{0.0};

    friend bool operator==(const KkGrid&, const KkGrid&) = default;
};

/// Frozen legacy grid: N=128, step=sqrt(7 pi / N), cut 40 tau. The name is historical.
[[nodiscard]] KkGrid kk_production_grid() noexcept;

/// Same extent as the legacy grid with step divided by factor.
[[nodiscard]] KkGrid kk_refined_grid(long factor) noexcept;

/// Full-kernel sinc sum (path tag fd_only). Requires tau > 0.
[[nodiscard]] double kk_re_fd_only(const KkSample& sample, const KkGrid& grid);

/// Analytic T=0 part plus the cut residual sinc sum (path tag mixed / pole_only).
[[nodiscard]] double kk_re_excised(const KkSample& sample, const KkGrid& grid);

/// Residual nodes with |gamma-node^2| <= cut_multiplier*tau, one xi branch.
[[nodiscard]] int kk_surviving_nodes(const KkSample& sample, const KkGrid& grid);

/// Kept nodes with |gamma-node^2| <= 4 tau at each Fermi edge. The factor 4 is a
/// criterion of sinc_quadrature_fp_plan.md section 4.4, not a tolerance.
inline constexpr double kk_near_edge_window = 4.0;
struct KkEdgeNodes {
    int minus{0};
    int plus{0};

    [[nodiscard]] int smaller() const noexcept { return minus < plus ? minus : plus; }
};

/// Needs tau > 0 and gamma > 0; other samples have no thermal edge layer and throw.
[[nodiscard]] KkEdgeNodes kk_residual_nodes_near_edge(const KkSample& sample,
                                                      const KkGrid& grid);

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

/// sinc_quadrature_fp_plan.md section 4.4.
enum class KkShiftKind {
    None,
    Fixed,
    EdgePlus,
    EdgeMinus,
};

enum class KkShiftStatus {
    NotApplicable,
    Unresolved,
    LayerMissed,
    AlignmentSensitive,
    StableButWrong,
    ShiftStable,
};

[[nodiscard]] const char* kk_shift_kind_name(KkShiftKind kind) noexcept;
[[nodiscard]] const char* kk_shift_status_name(KkShiftStatus status) noexcept;

/// tolerance_draft_v4.md tol_th. Both parts are required.
inline constexpr double kk_tol_th_relative = 0.1;
inline constexpr double kk_tol_th_absolute = 1.0e-5;
/// tolerance_draft_v4.md tol_ref.
inline constexpr double kk_tol_ref = 1.0e-6;

/// What the joint decision reads. Shifts are Re chi(T) - Re chi(0).
struct KkShiftEvidence {
    /// Every planned shift is present and no row is held or excluded.
    bool complete{false};
    double reference_shift{0.0};
    double reference_shift_error{0.0};
    /// Smallest near-edge count over all shifts and both edges.
    int residual_nodes_near_edge{0};
    double spread{0.0};
    double worst_deviation{0.0};
};

/// First matching rule of section 4.4.3. Never returns NotApplicable.
[[nodiscard]] KkShiftStatus classify_kk_shift(const KkShiftEvidence& evidence) noexcept;

/// Shift data attached to a row by evaluate_kk_shift_set. Logged as "n/a" for kind None.
struct KkShiftRecord {
    KkShiftKind kind{KkShiftKind::None};
    double thermal_shift{0.0};
    double reference_shift{0.0};
    double deviation{0.0};
    double spread{0.0};
    KkShiftStatus status{KkShiftStatus::NotApplicable};
};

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
    KkGammaUnityCheck gamma_unity{};
    /// Empty on fd_only rows, at tau=0, and for gamma <= 0. Logged as "n/a".
    std::optional<KkEdgeNodes> near_edge{};
    KkShiftRecord shift{};
    KkTrendStep trend{};
};

/// The row is not held and passes both parts of the density gate.
[[nodiscard]] bool kk_row_usable(const KkDiagnosticRow& row) noexcept;

[[nodiscard]] KkDiagnosticRow make_kk_diagnostic_row(const KkSample& sample,
                                                     const KkGrid& grid,
                                                     KkDiagnosticPath path,
                                                     const PrecisionRequest& request = {});

/// One row per shift of section 4.4.1 at one step: five fixed shifts, plus the two
/// edge-aligned shifts when gamma > 0. grid.grid_shift must be 0.
struct KkShiftSet {
    std::vector<KkDiagnosticRow> rows{};
    KkShiftEvidence evidence{};
    /// NotApplicable where near_edge is empty. The spread and deviations are still filled.
    KkShiftStatus status{KkShiftStatus::NotApplicable};
};

/// Needs tau > 0. The status covers this step only and never promotes a row.
[[nodiscard]] KkShiftSet evaluate_kk_shift_set(const KkSample& sample,
                                               const KkGrid& grid,
                                               KkDiagnosticPath path,
                                               const PrecisionRequest& request = {});

/// tolerance_draft_v5.md sections 3 and 4, for runs started after v5 only. This is the
/// trend gate alone: every other limit, including tol_abs and tol_th on the production
/// row, must still be checked. evaluate_kk_trend and kk_trend_passes stay on v3.
inline constexpr double kk_tol_abs = 1.0e-6;
inline constexpr std::size_t kk_trend_min_grids = 3;

enum class KkTrendGateStatus {
    Passes,
    /// No step resolves the thermal layer.
    NoOrigin,
    /// A step finer than the origin is layer_missed or unresolved.
    LayerLostAfterOrigin,
    TooFewGrids,
    /// A judged row is held or excluded.
    RowExcluded,
    /// The v3 rule fails or has no decreasing or floor_reached end.
    TrendNotPassed,
    /// Every judged change is at the floor and section 4.2 does not hold.
    UnresolvedAtFloor,
    /// A floor_reached end whose floor is not below 0.1 times the reference shift (v3 3.3).
    FloorTooHigh,
};

[[nodiscard]] const char* kk_trend_gate_status_name(KkTrendGateStatus status) noexcept;

struct KkTrendGateStep {
    /// The status is NotEvaluated where pre_resolution is set.
    KkTrendStep trend{};
    /// The change ends at or before the origin. It counts neither for nor against.
    bool pre_resolution{false};
};

struct KkTrendGate {
    KkSpecies species{KkSpecies::ElectronMajority};
    double tau{0.0};
    KkDiagnosticPath path{KkDiagnosticPath::Excised};
    PrecisionRung rung{PrecisionRung::Fp64};
    double grid_shift{0.0};
    /// True for electrons on the excised path. Other sequences start at the first grid.
    bool origin_rule{false};
    /// Index of the first judged grid. Empty if no step qualifies.
    std::optional<std::size_t> origin{};
    /// steps[i] is the change from grid i to grid i+1.
    std::vector<KkTrendGateStep> steps{};
    /// The first judged change is at or below the floor. Stays set even if the gate passes.
    bool unresolved_at_floor{false};
    /// All of section 4.2 holds. Evaluated only when every judged change is at the floor.
    bool floor_conditions_met{false};
    KkTrendGateStatus status{KkTrendGateStatus::NoOrigin};
};

/// The near-edge count is positive at every shift, and the status is alignment_sensitive,
/// stable_but_wrong, or shift_stable.
[[nodiscard]] bool kk_layer_resolved(const KkShiftSet& set) noexcept;

/// sets holds one full shift set per step, coarsest first, for one sample, path, rung,
/// extent, and cut. fixed_shift (0 to 4) picks the fixed shift the trend follows. The
/// sample needs a species. Throws on a set that breaks these rules.
[[nodiscard]] KkTrendGate evaluate_kk_trend_gate(const std::vector<KkShiftSet>& sets,
                                                 std::size_t fixed_shift = 0);

/// Schema lindhard.phase1.kk_trend_gate.v1. A separate line; the row schema is unchanged.
[[nodiscard]] std::string format_kk_trend_gate(const KkTrendGate& gate);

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
