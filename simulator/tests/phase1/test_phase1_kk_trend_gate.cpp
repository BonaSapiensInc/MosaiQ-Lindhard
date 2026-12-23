/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkTrendGate
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Audit-only trend gate of tolerance_draft_v5.md sections 3 and 4. Mostly hand-built
 * sequences, plus two off-ladder samples. It is not a T_min sweep and does not re-score
 * any earlier run. Q-mu stays on HOLD.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace mosaiq::lindhard::phase1;
using Gate = KkTrendGateStatus;
using Shift = KkShiftStatus;
using Trend = KkTrendStatus;

void require(bool cond, const char* label)
{
    if (!cond) {
        std::cerr << "FAIL " << label << '\n';
        std::exit(1);
    }
    std::cout << "pass " << label << '\n';
}

template<typename F>
[[nodiscard]] bool refused(F f)
{
    try {
        f();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

[[nodiscard]] bool has(const std::string& text, const char* key)
{
    return text.find(key) != std::string::npos;
}

constexpr double reference = -0.8;
constexpr double reference_shift = 1.0e-3;

/// One step of a hand-built sequence. error is Re chi minus the reference.
struct Point {
    double error{0.0};
    Shift status{Shift::ShiftStable};
    int near_edge{3};
};

[[nodiscard]] std::vector<KkShiftSet> build(const std::vector<Point>& points,
                                            KkSpecies species = KkSpecies::ElectronMajority,
                                            KkDiagnosticPath path = KkDiagnosticPath::Excised,
                                            double shift_scale = reference_shift)
{
    std::vector<KkShiftSet> sets;
    long factor = 1;
    for (const Point& point : points) {
        KkShiftSet set;
        set.status = point.status;
        set.evidence.complete = true;
        set.evidence.reference_shift = shift_scale;
        set.evidence.residual_nodes_near_edge = point.near_edge;
        for (int i = 0; i < 7; ++i) {
            KkDiagnosticRow row;
            row.sample.tau = 0.01;
            row.sample.species = species;
            row.grid = kk_refined_grid(factor);
            row.grid.grid_shift = i < 5 ? 0.125 * i : (i == 5 ? 0.4 : -0.4);
            row.path = path;
            row.reference = reference;
            row.re = reference + point.error;
            row.value.re = row.re;
            row.value.re256 = encode_binary64_to_fp256(row.re);
            row.shift.kind = i < 5    ? KkShiftKind::Fixed
                             : i == 5 ? KkShiftKind::EdgePlus
                                      : KkShiftKind::EdgeMinus;
            row.shift.thermal_shift = shift_scale + point.error;
            row.shift.reference_shift = shift_scale;
            row.shift.status = point.status;
            set.rows.push_back(row);
        }
        sets.push_back(set);
        factor *= 2;
    }
    return sets;
}

[[nodiscard]] KkTrendGate gate_of(const std::vector<Point>& points)
{
    return evaluate_kk_trend_gate(build(points));
}

void origin()
{
    const Point missed{0.0, Shift::LayerMissed, 0};
    for (const Shift status :
         {Shift::AlignmentSensitive, Shift::StableButWrong, Shift::ShiftStable}) {
        const KkTrendGate gate =
            gate_of({missed, missed, {1e-6, status, 1}, {1e-7}, {1e-8}});
        require(gate.origin_rule && gate.origin == 2u && gate.status == Gate::Passes,
                "the first resolved step is the origin");
    }
    // unresolved with a positive count still does not qualify.
    require(gate_of({{0.0, Shift::Unresolved, 5}, {1e-6}, {1e-7}, {1e-8}}).origin == 1u,
            "unresolved is never the origin");
    require(gate_of({{0.0, Shift::LayerMissed, 5}, {1e-6}, {1e-7}, {1e-8}}).origin == 1u,
            "layer_missed is never the origin");
    require(gate_of({{0.0, Shift::ShiftStable, 0}, {1e-6}, {1e-7}, {1e-8}}).origin == 1u,
            "a zero near-edge count is never the origin");

    const KkTrendGate none = gate_of({missed, missed, missed});
    require(!none.origin && none.status == Gate::NoOrigin && none.steps.size() == 2 &&
                none.steps[0].pre_resolution && none.steps[1].pre_resolution &&
                !none.unresolved_at_floor &&
                has(format_kk_trend_gate(none), "\"trend_origin\":\"n/a\""),
            "identical unresolved grids give no origin and no pass");

    require(gate_of({missed, {1e-6}, {1e-7}}).status == Gate::TooFewGrids,
            "three grids are needed from the origin");
    for (const Shift lost : {Shift::LayerMissed, Shift::Unresolved}) {
        require(gate_of({{1e-6}, {1e-7}, {1e-8, lost, 0}, {1e-9}}).status ==
                    Gate::LayerLostAfterOrigin,
                "losing the layer after the origin blocks the gate");
    }
}

void pre_resolution()
{
    // Changes: 1e-9, 9e-8, 4e-7 (arrives at the origin), then 4e-7, 9e-8.
    const std::vector<Point> points{{0.0, Shift::LayerMissed, 0},
                                    {1e-9, Shift::LayerMissed, 0},
                                    {9.1e-8, Shift::LayerMissed, 0},
                                    {5e-7, Shift::AlignmentSensitive, 1},
                                    {1e-7},
                                    {1e-8}};
    const KkTrendGate gate = gate_of(points);
    require(gate.steps.size() == 5 && gate.steps[0].pre_resolution &&
                gate.steps[1].pre_resolution && gate.steps[2].pre_resolution &&
                !gate.steps[3].pre_resolution && !gate.steps[4].pre_resolution,
            "changes up to the origin are pre_resolution");
    require(gate.steps[2].trend.status == Trend::NotEvaluated &&
                gate.steps[2].trend.change > 0.0 && gate.steps[2].trend.floor > 0.0,
            "a pre_resolution change is logged but not judged");
    require(gate.steps[3].trend.status == Trend::Pending &&
                gate.steps[4].trend.status == Trend::Decreasing && gate.status == Gate::Passes,
            "the first change after the origin is pending");
    const std::string text = format_kk_trend_gate(gate);
    std::cout << text << '\n';
    require(has(text, "\"trend_status\":\"pre_resolution\"") && has(text, "\"trend_origin\":3") &&
                has(text, "\"t_min\":\"not_established\"") && has(text, "\"allow_promote\":0") &&
                has(text, "\"physics_sc_claimed\":0"),
            "the log line is non-promoting");

    // v3 still fails the same values from the coarsest grid.
    std::vector<double> values;
    for (const Point& point : points) {
        values.push_back(reference + point.error);
    }
    require(!kk_trend_passes(evaluate_kk_trend(values, false)), "the v3 functions are unchanged");
}

void failure()
{
    const KkTrendGate gate =
        gate_of({{0.0, Shift::LayerMissed, 0}, {1e-6}, {9e-7}, {1e-7}, {9e-8}, {8.9e-8}});
    require(gate.origin == 1u && gate.steps[2].trend.status == Trend::Failed &&
                gate.steps[3].trend.status == Trend::Failed &&
                gate.steps[4].trend.status == Trend::Failed &&
                gate.status == Gate::TrendNotPassed,
            "failed after the origin is permanent");

    std::vector<KkShiftSet> sets = build({{0.0, Shift::LayerMissed, 0}, {1e-6}, {1e-7}, {1e-8}});
    sets[0].rows[0].fallback_flag = true;
    require(evaluate_kk_trend_gate(sets).status == Gate::Passes,
            "a held row before the origin is not judged");
    sets[2].rows[0].fallback_flag = true;
    require(evaluate_kk_trend_gate(sets).status == Gate::RowExcluded,
            "a held row after the origin fails");
}

void at_floor()
{
    const KkSpecies ion = KkSpecies::IonFe;
    const auto fd = KkDiagnosticPath::FdOnly;
    const Point flat{0.0, Shift::NotApplicable, 0};
    const auto status = [](const std::vector<KkShiftSet>& sets) {
        const KkTrendGate gate = evaluate_kk_trend_gate(sets);
        require(gate.unresolved_at_floor, "a sequence that starts at the floor is tagged");
        return gate.status;
    };

    const std::vector<KkShiftSet> good = build({flat, flat, flat}, ion, fd);
    const KkTrendGate gate = evaluate_kk_trend_gate(good);
    require(!gate.origin_rule && gate.origin == 0u && gate.unresolved_at_floor &&
                gate.floor_conditions_met && gate.status == Gate::Passes &&
                gate.steps[1].trend.status == Trend::Unresolved &&
                has(format_kk_trend_gate(gate), "\"unresolved_at_floor\":1"),
            "all of 4.2 unblocks the trend gate and keeps the tag");

    require(status(build({flat, flat}, ion, fd)) == Gate::TooFewGrids, "4.2 needs three grids");
    // Agreement between grids does not replace accuracy.
    const Point biased{2e-6, Shift::NotApplicable, 0};
    require(status(build({biased, biased, biased}, ion, fd)) == Gate::UnresolvedAtFloor,
            "4.2 needs tol_abs");
    // error 5e-7 meets tol_abs. Relative limit is 1e-7 here.
    const Point small{5e-7, Shift::NotApplicable, 0};
    require(status(build({small, small, small}, ion, fd, 1e-6)) == Gate::UnresolvedAtFloor,
            "4.2 needs the relative part of tol_th");
    std::vector<KkShiftSet> sets = build({flat, flat, flat}, ion, fd, 1.0);
    sets[1].rows[0].shift.thermal_shift += 2e-5;
    require(status(sets) == Gate::UnresolvedAtFloor,
            "4.2 needs the absolute part of tol_th on every grid");
    sets = good;
    sets[2].rows[0].reference_error = 2e-6;
    require(status(sets) == Gate::UnresolvedAtFloor, "4.2 needs tol_ref");
    sets = good;
    sets[0].evidence.reference_shift_error = 2e-6;
    require(status(sets) == Gate::UnresolvedAtFloor, "4.2 needs a reference that can decide");
    require(status(build({flat, flat, flat}, ion, fd, 1e-13)) == Gate::UnresolvedAtFloor,
            "4.2 needs the floor well below the shift");
    sets = good;
    sets[1].rows[0].precision_hold = {true, PrecisionHoldReason::NonFinite};
    require(status(sets) == Gate::RowExcluded, "4.2 needs unheld rows");
    sets = good;
    sets[1].rows[0].reference = std::numeric_limits<double>::quiet_NaN();
    require(status(sets) == Gate::UnresolvedAtFloor, "a non-finite reference does not pass");

    // A later change above the floor returns the sequence to the v3 rule.
    const auto at = [](double e) { return Point{e, Shift::NotApplicable, 0}; };
    KkTrendGate later = evaluate_kk_trend_gate(build({flat, flat, at(1e-7)}, ion, fd));
    require(later.unresolved_at_floor && !later.floor_conditions_met &&
                later.status == Gate::TrendNotPassed,
            "4.2 cannot be used once a change is above the floor");
    later = evaluate_kk_trend_gate(build({flat, flat, at(1e-7), at(1.1e-7)}, ion, fd));
    require(later.unresolved_at_floor && later.status == Gate::Passes,
            "v3 judges from the first change above the floor");

    // Electrons: the tag looks at the first change after the origin only.
    const KkTrendGate electron =
        gate_of({{0.0, Shift::LayerMissed, 0}, {0.0, Shift::LayerMissed, 0}, {1e-6}, {1e-7}, {0.0}});
    require(electron.steps[0].trend.trend_floor_reached && !electron.unresolved_at_floor,
            "a floor change before the origin does not set the tag");

    later = evaluate_kk_trend_gate(
        build({at(1e-13), at(2e-14), at(2e-14)}, ion, fd, 1e-13));
    require(later.steps[1].trend.status == Trend::FloorReached &&
                later.status == Gate::FloorTooHigh,
            "floor_reached needs a floor well below the shift");
}

void refusals()
{
    const std::vector<KkShiftSet> good = build({{1e-6}, {1e-7}, {1e-8}});
    const auto bad = [&](auto change) {
        std::vector<KkShiftSet> sets = good;
        change(sets);
        return refused([&] { (void)evaluate_kk_trend_gate(sets); });
    };
    using Sets = std::vector<KkShiftSet>;
    require(bad([](Sets& s) { s.clear(); }) && bad([](Sets& s) { s[1].rows.pop_back(); }),
            "missing sets or shifts are refused");
    require(bad([](Sets& s) { std::swap(s[0], s[1]); }), "fine-to-coarse order is refused");
    require(bad([](Sets& s) {
                for (KkShiftSet& set : s) {
                    for (KkDiagnosticRow& row : set.rows) {
                        row.sample.species.reset();
                    }
                }
            }),
            "a missing species is refused");
    require(bad([](Sets& s) { s[1].rows[0].value.rung = PrecisionRung::Fp128; }) &&
                bad([](Sets& s) { s[1].rows[0].sample.tau = 0.02; }) &&
                bad([](Sets& s) {
                    for (KkDiagnosticRow& row : s[2].rows) {
                        row.grid.half_nodes *= 2;
                    }
                }),
            "mixed rungs, samples, or extents are refused");
    require(refused([&] { (void)evaluate_kk_trend_gate(good, 5); }),
            "an edge-aligned shift cannot carry the trend");
}

/// Real rows at one off-ladder tau.
[[nodiscard]] std::vector<KkShiftSet> sweep(const KkSample& sample, KkDiagnosticPath path,
                                            const std::vector<long>& factors,
                                            const PrecisionRequest& request = {})
{
    std::vector<KkShiftSet> sets;
    for (const long factor : factors) {
        sets.push_back(evaluate_kk_shift_set(sample, kk_refined_grid(factor), path, request));
    }
    return sets;
}

void off_ladder()
{
    KkSample electron;
    electron.tau = 0.01;
    electron.species = KkSpecies::ElectronMajority;
    const std::vector<KkShiftSet> sets =
        sweep(electron, KkDiagnosticPath::Excised, {1, 8, 16, 64, 256});
    const KkTrendGate gate = evaluate_kk_trend_gate(sets);
    std::cout << format_kk_trend_gate(gate) << '\n';
    std::vector<double> values;
    for (std::size_t i = 2; i < sets.size(); ++i) {
        values.push_back(sets[i].rows[0].re);
    }
    const std::vector<KkTrendStep> judged = evaluate_kk_trend(values, false);
    require(gate.origin == 2u && gate.steps[1].pre_resolution && !gate.steps[2].pre_resolution &&
                gate.steps[2].trend.status == judged[0].status &&
                gate.steps[3].trend.status == judged[1].status,
            "computed electron rows start at the first resolved step");

    const KkTrendGate high = evaluate_kk_trend_gate(
        sweep(electron, KkDiagnosticPath::Excised, {1, 8, 16}, {PrecisionRung::Fp128, false}));
    std::cout << format_kk_trend_gate(high) << '\n';
    require(high.rung == PrecisionRung::Fp128 && high.origin == 2u &&
                high.status == Gate::TooFewGrids,
            "the origin rule works on a high rung");

    KkSample ion;
    ion.tau = 12.0;
    ion.species = KkSpecies::IonFe;
    const KkTrendGate fd =
        evaluate_kk_trend_gate(sweep(ion, KkDiagnosticPath::FdOnly, {1, 2, 4}));
    const std::string text = format_kk_trend_gate(fd);
    std::cout << text << '\n';
    require(!fd.origin_rule && fd.origin == 0u &&
                fd.unresolved_at_floor == fd.steps[0].trend.trend_floor_reached &&
                has(text, "\"diagnostic_path\":\"fd_only\"") &&
                has(text, "\"t_min\":\"not_established\""),
            "fd_only rows keep the v3 starting point and set no floor");
}

}  // namespace

int main()
{
    std::cout << std::scientific << std::setprecision(6);
    origin();
    pre_resolution();
    failure();
    at_floor();
    refusals();
    off_ladder();
    std::cout << "Phase1KkTrendGate RUNNER_OK t_min=not_established"
                 " q_mu_full_ladder=HOLD allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
