/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 ion floor diagnostics
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * tolerance_draft_v6.md section 3, for runs started after v6 only. Audit only: a label
 * names a likely reason for a trend failure. It changes no gate and sets no T_min.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

/// tolerance_draft_v4.md eps_trunc, kept by v6.
[[nodiscard]] double kk_eps_trunc_limit(PrecisionRung rung) noexcept;

/// One grid of a trend sequence with its comparison rows. Each row must sit on the same
/// step, half_nodes, and shift as base, except for the one setting it changes.
struct KkFloorStep {
    KkDiagnosticRow base{};
    /// Next higher rung on the same grid. Must be empty on Fp256.
    std::optional<KkDiagnosticRow> higher_rung{};
    /// Relaxing controls. t(N) needs all three. The cut has no effect on fd_only rows.
    std::optional<KkDiagnosticRow> extent_double{};
    std::optional<KkDiagnosticRow> cut_80{};
    std::optional<KkDiagnosticRow> cut_none{};
    /// Tightening controls. Never part of t(N); they count toward eps_trunc if present.
    std::optional<KkDiagnosticRow> extent_half{};
    std::optional<KkDiagnosticRow> cut_20{};
};

/// Evaluates every row above on one fd_only grid with the 40 tau cut. The higher rung is
/// a separate comparison row and never replaces base.
[[nodiscard]] KkFloorStep make_kk_floor_step(const KkSample& sample,
                                             const KkGrid& grid,
                                             const PrecisionRequest& request = {});

/// Reference Re chi(T) - Re chi(0). The 0 K baseline of a FixedDensity sample is gamma=1.
[[nodiscard]] double kk_reference_thermal_shift(const KkSample& sample);

enum class KkFloorLabel {
    NotApplicable,
    RoundingFloorLimited,
    TruncationFloorLimited,
    NotMeasured,
    None,
};

/// Conditions 1 to 6 of section 3.3.
enum class KkFloorWithheld {
    TooFewGrids,
    EarlierFailure,
    RowHeld,
    LevelTooLarge,
    TolRung,
    EpsTrunc,
    TruncationNotResolved,
};

[[nodiscard]] const char* kk_floor_label_name(KkFloorLabel label) noexcept;
[[nodiscard]] const char* kk_floor_withheld_name(KkFloorWithheld reason) noexcept;

struct KkFloorLevels {
    /// r(N). Empty on Fp256 or without the higher rung.
    std::optional<double> rounding{};
    /// t(N). Empty if a relaxing control is missing.
    std::optional<double> truncation{};
    /// Largest change of any supplied control, tightening ones included.
    std::optional<double> eps_trunc{};
    /// Both tightening controls were supplied.
    bool tightening_controls{false};
};

struct KkFloorChange {
    double change{0.0};
    /// v3 section 3.1 floor. Logged for comparison; a measured level never replaces it.
    double trend_floor{0.0};
    /// R and T_tr: plain sums over the two grids, with no margin factor.
    std::optional<double> rounding{};
    std::optional<double> truncation{};
};

struct KkFloorCheck {
    /// Consecutive changes, ending at the finest grid, at or below the level.
    std::size_t candidates{0};
    /// Every failed condition. Filled only for two or more candidates, or if the
    /// sequence is too short or has a held row.
    std::vector<KkFloorWithheld> withheld{};
};

struct KkFloorDiagnostic {
    KkSample sample{};
    KkDiagnosticPath path{KkDiagnosticPath::FdOnly};
    PrecisionRung rung{PrecisionRung::Fp64};
    double grid_shift{0.0};
    double reference_shift{0.0};
    std::vector<KkFloorLevels> levels{};
    /// changes[i] is from grid i to grid i+1.
    std::vector<KkFloorChange> changes{};
    KkFloorCheck rounding{};
    KkFloorCheck truncation{};
    KkFloorLabel label{KkFloorLabel::NotApplicable};
};

/// steps run from coarse to fine for one sample, path, rung, shift, extent, and the 40 tau
/// cut. Sequences other than ion_fe on fd_only are "n/a". NotMeasured means that no label
/// applies and a level is missing on some grid, so it is the outcome of every unlabeled
/// Fp256 sequence. Throws on mismatched rows.
[[nodiscard]] KkFloorDiagnostic evaluate_kk_floor_diagnostic(
    const std::vector<KkFloorStep>& steps, double reference_thermal_shift);

/// Schema lindhard.phase1.kk_floor_diagnostic.v1. A separate line; no other log changes.
[[nodiscard]] std::string format_kk_floor_diagnostic(const KkFloorDiagnostic& diagnostic);

}  // namespace mosaiq::lindhard::phase1
