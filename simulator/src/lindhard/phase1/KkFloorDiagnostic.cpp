/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 ion floor diagnostics
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkFloorDiagnostic.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

namespace {

constexpr double production_cut = 40.0;
constexpr double no_cut = std::numeric_limits<double>::infinity();
constexpr std::size_t min_candidates = 2;

void check(bool ok, const char* message)
{
    if (!ok) {
        throw std::invalid_argument(message);
    }
}

[[nodiscard]] PrecisionRung next_rung(PrecisionRung rung)
{
    check(rung != PrecisionRung::Fp256, "Fp256 has no higher rung");
    return rung == PrecisionRung::Fp64 ? PrecisionRung::Fp128 : PrecisionRung::Fp256;
}

[[nodiscard]] KkGrid with_extent(KkGrid grid, long half_nodes)
{
    grid.half_nodes = half_nodes;
    return grid;
}

[[nodiscard]] KkGrid with_cut(KkGrid grid, double cut)
{
    grid.cut_multiplier = cut;
    return grid;
}

void require_row(const std::optional<KkDiagnosticRow>& row, const KkDiagnosticRow& base,
                 const KkGrid& grid, PrecisionRung rung)
{
    check(!row || (row->sample == base.sample && row->path == base.path && row->grid == grid &&
                   row->rung_request == rung && row->value.rung == rung),
          "floor diagnostic control does not match its grid");
}

void require_steps(const std::vector<KkFloorStep>& steps)
{
    check(!steps.empty(), "floor diagnostic needs at least one grid");
    const KkDiagnosticRow& first = steps.front().base;
    const double extent = first.grid.step * static_cast<double>(first.grid.half_nodes);
    double previous_step = std::numeric_limits<double>::infinity();
    for (const KkFloorStep& step : steps) {
        const KkDiagnosticRow& base = step.base;
        const KkGrid& grid = base.grid;
        const PrecisionRung rung = first.value.rung;
        check(base.sample == first.sample && base.path == first.path &&
                  base.rung_request == rung && base.value.rung == rung &&
                  grid.grid_shift == first.grid.grid_shift,
              "floor diagnostic needs one sample, path, rung, and shift");
        check(grid.step < previous_step, "floor diagnostic needs steps from coarse to fine");
        check(std::abs(grid.step * static_cast<double>(grid.half_nodes) - extent) <=
                      1.0e-12 * extent &&
                  grid.cut_multiplier == production_cut,
              "floor diagnostic needs one extent and the 40 tau cut");
        previous_step = grid.step;
        if (step.higher_rung) {
            require_row(step.higher_rung, base, grid, next_rung(rung));
        }
        require_row(step.extent_double, base, with_extent(grid, 2 * grid.half_nodes), rung);
        require_row(step.extent_half, base, with_extent(grid, grid.half_nodes / 2), rung);
        require_row(step.cut_80, base, with_cut(grid, 80.0), rung);
        require_row(step.cut_none, base, with_cut(grid, no_cut), rung);
        require_row(step.cut_20, base, with_cut(grid, 20.0), rung);
    }
}

/// std::max drops a NaN in its second argument. Here it must survive and fail the checks.
[[nodiscard]] double larger(double a, double b) noexcept
{
    return std::isnan(a) || std::isnan(b) ? std::numeric_limits<double>::quiet_NaN()
                                          : std::max(a, b);
}

[[nodiscard]] KkFloorLevels measure(const KkFloorStep& step)
{
    const auto distance = [&](const KkDiagnosticRow& row) {
        return std::isfinite(row.re) && std::isfinite(step.base.re)
                   ? fp256_abs_diff_fp64(row.value.re256, step.base.value.re256)
                   : std::numeric_limits<double>::quiet_NaN();
    };
    KkFloorLevels levels;
    if (step.higher_rung) {
        levels.rounding = distance(*step.higher_rung);
    }
    if (step.extent_double && step.cut_80 && step.cut_none) {
        levels.truncation =
            larger(larger(distance(*step.extent_double), distance(*step.cut_80)),
                   distance(*step.cut_none));
    }
    for (const auto* row : {&step.extent_double, &step.cut_80, &step.cut_none,
                            &step.extent_half, &step.cut_20}) {
        if (*row) {
            levels.eps_trunc = larger(levels.eps_trunc.value_or(0.0), distance(**row));
        }
    }
    levels.tightening_controls = step.extent_half && step.cut_20;
    return levels;
}

[[nodiscard]] bool any_held(const std::vector<KkFloorStep>& steps) noexcept
{
    for (const KkFloorStep& step : steps) {
        if (!kk_row_usable(step.base)) {
            return true;
        }
        for (const auto* row : {&step.higher_rung, &step.extent_double, &step.cut_80,
                                &step.cut_none, &step.extent_half, &step.cut_20}) {
            if (*row && !kk_row_usable(**row)) {
                return true;
            }
        }
    }
    return false;
}

using Level = std::optional<double> KkFloorChange::*;

[[nodiscard]] std::size_t count_candidates(const std::vector<KkFloorChange>& changes,
                                           Level level)
{
    std::size_t count = 0;
    for (auto it = changes.rbegin(); it != changes.rend(); ++it) {
        const std::optional<double>& limit = (*it).*level;
        if (!limit || !(it->change <= *limit)) {
            break;
        }
        ++count;
    }
    return count;
}

}  // namespace

double kk_eps_trunc_limit(PrecisionRung rung) noexcept
{
    if (rung == PrecisionRung::Fp128) {
        return 1.0e-6;
    }
    return rung == PrecisionRung::Fp256 ? 1.0e-8 : 1.0e-4;
}

KkFloorStep make_kk_floor_step(const KkSample& sample,
                               const KkGrid& grid,
                               const PrecisionRequest& request)
{
    check(grid.cut_multiplier == production_cut && grid.half_nodes >= 2,
          "floor diagnostic needs the 40 tau cut and two half nodes");
    const auto row = [&](const KkGrid& used, PrecisionRung rung) {
        PrecisionRequest one = request;
        one.rung_request = rung;
        return make_kk_diagnostic_row(sample, used, KkDiagnosticPath::FdOnly, one);
    };
    const PrecisionRung rung = request.rung_request;
    KkFloorStep step;
    step.base = row(grid, rung);
    if (rung != PrecisionRung::Fp256) {
        step.higher_rung = row(grid, next_rung(rung));
    }
    step.extent_double = row(with_extent(grid, 2 * grid.half_nodes), rung);
    step.cut_80 = row(with_cut(grid, 80.0), rung);
    step.cut_none = row(with_cut(grid, no_cut), rung);
    step.extent_half = row(with_extent(grid, grid.half_nodes / 2), rung);
    step.cut_20 = row(with_cut(grid, 20.0), rung);
    return step;
}

double kk_reference_thermal_shift(const KkSample& sample)
{
    KkSample cold = sample;
    cold.tau = 0.0;
    if (sample.gamma_rule == KkGammaRule::FixedDensity) {
        cold.gamma = 1.0;
        cold.gamma_nonpositive_audit = false;
    }
    return kk_re_reference(sample, 3) - kk_re_reference(cold, 3);
}

const char* kk_floor_label_name(KkFloorLabel label) noexcept
{
    switch (label) {
    case KkFloorLabel::NotApplicable:
        return "n/a";
    case KkFloorLabel::RoundingFloorLimited:
        return "rounding_floor_limited";
    case KkFloorLabel::TruncationFloorLimited:
        return "truncation_floor_limited";
    case KkFloorLabel::NotMeasured:
        return "not_measured";
    case KkFloorLabel::None:
        return "none";
    }
    return "none";
}

const char* kk_floor_withheld_name(KkFloorWithheld reason) noexcept
{
    switch (reason) {
    case KkFloorWithheld::TooFewGrids:
        return "too_few_grids";
    case KkFloorWithheld::EarlierFailure:
        return "earlier_failure";
    case KkFloorWithheld::RowHeld:
        return "row_held";
    case KkFloorWithheld::LevelTooLarge:
        return "level_too_large";
    case KkFloorWithheld::TolRung:
        return "tol_rung";
    case KkFloorWithheld::EpsTrunc:
        return "eps_trunc";
    case KkFloorWithheld::TruncationNotResolved:
        return "truncation_not_resolved";
    }
    return "row_held";
}

KkFloorDiagnostic evaluate_kk_floor_diagnostic(const std::vector<KkFloorStep>& steps,
                                               double reference_thermal_shift)
{
    require_steps(steps);
    const KkDiagnosticRow& first = steps.front().base;
    KkFloorDiagnostic out;
    out.sample = first.sample;
    out.path = first.path;
    out.rung = first.value.rung;
    out.grid_shift = first.grid.grid_shift;
    out.reference_shift = reference_thermal_shift;
    if (first.path != KkDiagnosticPath::FdOnly || first.sample.species != KkSpecies::IonFe) {
        return out;
    }

    std::vector<double> re;
    std::vector<UnpackedFP256> re256;
    bool all_measured = true;
    for (const KkFloorStep& step : steps) {
        re.push_back(step.base.re);
        re256.push_back(step.base.value.re256);
        out.levels.push_back(measure(step));
        all_measured =
            all_measured && out.levels.back().rounding && out.levels.back().truncation;
    }
    // Held rows are a separate condition, so they are not passed on as trend failures.
    const std::vector<KkTrendStep> trend = out.rung == PrecisionRung::Fp64
                                               ? evaluate_kk_trend(re, false)
                                               : evaluate_kk_trend(out.rung, re256, false);
    const auto sum = [](const std::optional<double>& a, const std::optional<double>& b) {
        return a && b ? std::optional<double>(*a + *b) : std::nullopt;
    };
    for (std::size_t i = 0; i < trend.size(); ++i) {
        out.changes.push_back({trend[i].change, trend[i].floor,
                               sum(out.levels[i].rounding, out.levels[i + 1].rounding),
                               sum(out.levels[i].truncation, out.levels[i + 1].truncation)});
    }

    const bool held = any_held(steps);
    const double reference = std::abs(reference_thermal_shift);
    // Comparisons are written so that a NaN fails.
    const auto judge = [&](Level level, bool rounding) {
        KkFloorCheck result;
        result.candidates = count_candidates(out.changes, level);
        const auto fail = [&](bool failed, KkFloorWithheld reason) {
            if (failed) {
                result.withheld.push_back(reason);
            }
        };
        fail(steps.size() < kk_trend_min_grids, KkFloorWithheld::TooFewGrids);
        fail(held, KkFloorWithheld::RowHeld);
        if (result.candidates < min_candidates) {
            return result;
        }
        const std::size_t start = out.changes.size() - result.candidates;
        bool earlier = false;
        bool large = false;
        for (std::size_t i = 0; i < out.changes.size(); ++i) {
            if (i < start) {
                earlier = earlier || trend[i].status == KkTrendStatus::Failed;
            } else {
                const double used = *(out.changes[i].*level);
                large = large || !(used <= kk_tol_abs) || !(used < 0.1 * reference);
            }
        }
        bool rung_fails = false;
        bool trunc_fails = false;
        bool below_rounding = false;
        const double tol_rung =
            out.rung == PrecisionRung::Fp64 ? kk_tol_rung_128_64 : kk_tol_rung_256_128;
        for (std::size_t i = start; i < steps.size(); ++i) {
            const KkFloorLevels& grid = out.levels[i];
            if (rounding) {
                rung_fails = rung_fails || !(*grid.rounding <= tol_rung);
                continue;
            }
            trunc_fails = trunc_fails || !(*grid.eps_trunc <= kk_eps_trunc_limit(out.rung)) ||
                          !(*grid.eps_trunc <= reference);
            const double resolution =
                larger(kk_trend_floor(out.rung, re[i], re[i]), grid.rounding.value_or(0.0));
            below_rounding = below_rounding || !(*grid.truncation > resolution);
        }
        fail(earlier, KkFloorWithheld::EarlierFailure);
        fail(large, KkFloorWithheld::LevelTooLarge);
        fail(rung_fails, KkFloorWithheld::TolRung);
        fail(trunc_fails, KkFloorWithheld::EpsTrunc);
        fail(below_rounding, KkFloorWithheld::TruncationNotResolved);
        return result;
    };
    out.rounding = judge(&KkFloorChange::rounding, true);
    out.truncation = judge(&KkFloorChange::truncation, false);

    const auto applies = [](const KkFloorCheck& result) {
        return result.candidates >= min_candidates && result.withheld.empty();
    };
    if (applies(out.rounding)) {
        out.label = KkFloorLabel::RoundingFloorLimited;
    } else if (applies(out.truncation)) {
        out.label = KkFloorLabel::TruncationFloorLimited;
    } else {
        out.label = all_measured ? KkFloorLabel::None : KkFloorLabel::NotMeasured;
    }
    return out;
}

std::string format_kk_floor_diagnostic(const KkFloorDiagnostic& d)
{
    std::ostringstream out;
    out << std::scientific << std::setprecision(16);
    const auto number = [&out](const char* key, const std::optional<double>& value) {
        out << '"' << key << "\":";
        if (value && std::isfinite(*value)) {
            out << *value;
        } else {
            out << "\"n/a\"";
        }
    };
    const auto check_fields = [&out](const char* name, const KkFloorCheck& result) {
        out << ",\"" << name << "_candidates\":" << result.candidates << ",\"" << name
            << "_withheld\":[";
        for (std::size_t i = 0; i < result.withheld.size(); ++i) {
            out << (i == 0 ? "" : ",") << '"' << kk_floor_withheld_name(result.withheld[i])
                << '"';
        }
        out << ']';
    };
    out << "{\"schema\":\"lindhard.phase1.kk_floor_diagnostic.v1\",\"audit_only\":1"
        << ",\"diagnostic_only\":1,\"tolerance\":\"v6\",\"species\":\""
        << (d.sample.species ? kk_species_name(*d.sample.species) : "n/a") << "\",";
    number("tau", d.sample.tau);
    out << ',';
    number("gamma", d.sample.gamma);
    out << ",\"gamma_nonpositive_audit\":" << (d.sample.gamma_nonpositive_audit ? 1 : 0)
        << ",\"diagnostic_path\":\""
        << (d.path == KkDiagnosticPath::FdOnly ? "fd_only" : "excised") << "\",\"rung\":\""
        << rung_name(d.rung) << "\",";
    number("grid_shift", d.grid_shift);
    out << ',';
    number("reference_thermal_shift", d.reference_shift);
    out << ",\"grids\":[";
    for (std::size_t i = 0; i < d.levels.size(); ++i) {
        const KkFloorLevels& grid = d.levels[i];
        out << (i == 0 ? "{" : ",{");
        number("r", grid.rounding);
        out << ',';
        number("t", grid.truncation);
        out << ',';
        number("eps_trunc", grid.eps_trunc);
        out << ",\"tightening_controls\":" << (grid.tightening_controls ? 1 : 0) << '}';
    }
    out << "],\"changes\":[";
    for (std::size_t i = 0; i < d.changes.size(); ++i) {
        const KkFloorChange& change = d.changes[i];
        out << (i == 0 ? "{" : ",{");
        number("trend_change", change.change);
        out << ',';
        number("trend_floor", change.trend_floor);
        out << ',';
        number("R", change.rounding);
        out << ',';
        number("T_tr", change.truncation);
        out << '}';
    }
    out << ']';
    check_fields("rounding", d.rounding);
    check_fields("truncation", d.truncation);
    out << ",\"floor_diagnostic\":\"" << kk_floor_label_name(d.label)
        << "\",\"changes_trend_gate\":0,\"changes_shift_status\":0,\"changes_mono_hold\":0"
        << ",\"t_min\":\"not_established\",\"allow_promote\":0,\"physics_sc_claimed\":0}";
    return out.str();
}

}  // namespace mosaiq::lindhard::phase1
