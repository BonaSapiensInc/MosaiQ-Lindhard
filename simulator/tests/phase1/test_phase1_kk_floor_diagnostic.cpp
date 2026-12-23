/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkFloorDiagnostic
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Ion floor labels of tolerance_draft_v6.md section 3. Mostly hand-built sequences, plus
 * one off-ladder sample. It is not a T_min sweep and labels no earlier run. Q-mu HOLD.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkFloorDiagnostic.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace mosaiq::lindhard::phase1;
using Label = KkFloorLabel;
using Why = KkFloorWithheld;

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

[[nodiscard]] bool withheld(const KkFloorCheck& check, Why reason)
{
    return std::find(check.withheld.begin(), check.withheld.end(), reason) !=
           check.withheld.end();
}

constexpr double origin = -0.75;
constexpr double shift = 0.1;

/// Offsets from -0.75, so that small differences stay exact in binary256.
struct Point {
    double value{0.0};
    double r{0.0};
    double t{0.0};
    double tight{0.0};
};

void set_value(KkDiagnosticRow& row, double offset)
{
    row.value.re256 =
        fp256_sub(encode_binary64_to_fp256(offset), encode_binary64_to_fp256(-origin));
    row.re = decode_fp256_to_binary64(row.value.re256);
    if (row.value.rung == PrecisionRung::Fp64) {
        row.value.re256 = encode_binary64_to_fp256(row.re);
    }
    row.value.re = row.re;
}

[[nodiscard]] std::vector<KkFloorStep> build(const std::vector<Point>& points,
                                             PrecisionRung rung = PrecisionRung::Fp64)
{
    std::vector<KkFloorStep> steps;
    long factor = 1;
    for (const Point& point : points) {
        KkDiagnosticRow base;
        base.sample.tau = 12.0;
        base.sample.species = KkSpecies::IonFe;
        base.grid = kk_refined_grid(factor);
        base.path = KkDiagnosticPath::FdOnly;
        base.rung_request = rung;
        base.value.rung = rung;
        set_value(base, point.value);
        const auto control = [&](double offset, long half_nodes, double cut) {
            KkDiagnosticRow row = base;
            row.grid.half_nodes = half_nodes;
            row.grid.cut_multiplier = cut;
            set_value(row, point.value + offset);
            return row;
        };
        const long nodes = base.grid.half_nodes;
        KkFloorStep step;
        step.base = base;
        if (rung != PrecisionRung::Fp256) {
            KkDiagnosticRow higher = base;
            higher.rung_request = rung == PrecisionRung::Fp64 ? PrecisionRung::Fp128
                                                              : PrecisionRung::Fp256;
            higher.value.rung = higher.rung_request;
            set_value(higher, point.value + point.r);
            step.higher_rung = higher;
        }
        step.extent_double = control(point.t, 2 * nodes, 40.0);
        step.cut_80 = control(0.0, nodes, 80.0);
        step.cut_none = control(0.0, nodes, std::numeric_limits<double>::infinity());
        step.extent_half = control(point.tight, nodes / 2, 40.0);
        step.cut_20 = control(0.0, nodes, 20.0);
        steps.push_back(step);
        factor *= 2;
    }
    return steps;
}

[[nodiscard]] KkFloorDiagnostic run(const std::vector<KkFloorStep>& steps,
                                    double reference = shift)
{
    return evaluate_kk_floor_diagnostic(steps, reference);
}

// Changes 1e-13, 2e-13, 3e-13: above the 1.4e-14 floor and rising, so v3 fails them.
const std::vector<Point> rising{{0.0, 4e-13}, {1e-13, 4e-13}, {3e-13, 4e-13}, {6e-13, 4e-13}};

void rounding()
{
    const std::vector<KkFloorStep> steps = build(rising);
    const KkFloorDiagnostic d = run(steps);
    require(d.label == Label::RoundingFloorLimited && d.rounding.candidates == 3 &&
                d.rounding.withheld.empty() && d.truncation.candidates == 0,
            "changes within R are rounding_floor_limited");
    require(d.levels.size() == 4 && d.changes.size() == 3 &&
                *d.changes[0].rounding == *d.levels[0].rounding + *d.levels[1].rounding,
            "R is the plain sum of r on the two grids");

    std::vector<double> values;
    for (const KkFloorStep& step : steps) {
        values.push_back(step.base.re);
    }
    const std::vector<KkTrendStep> trend = evaluate_kk_trend(values, false);
    require(!kk_trend_passes(trend) && trend[2].status == KkTrendStatus::Failed,
            "the labeled sequence still fails the trend");

    const std::string text = format_kk_floor_diagnostic(d);
    std::cout << text << '\n';
    for (const char* key :
         {"\"floor_diagnostic\":\"rounding_floor_limited\"", "\"diagnostic_only\":1",
          "\"changes_trend_gate\":0", "\"changes_shift_status\":0", "\"changes_mono_hold\":0",
          "\"t_min\":\"not_established\"", "\"allow_promote\":0", "\"physics_sc_claimed\":0"}) {
        require(has(text, key), key);
    }
    require(!has(text, "passes") && !has(text, "shift_stable") && !has(text, "mono_hold\":1"),
            "the log line reports no pass");

    // Changes 1e-6, 1e-13, 2e-13. The first is real convergence and is not a candidate.
    const KkFloorDiagnostic tail =
        run(build({{1e-6, 4e-13}, {0.0, 4e-13}, {1e-13, 4e-13}, {3e-13, 4e-13}}));
    require(tail.label == Label::RoundingFloorLimited && tail.rounding.candidates == 2,
            "a larger earlier change does not block the label");
    // Only the last change is within R.
    require(run(build({{0.0, 1e-14}, {1e-12, 1e-14}, {3e-12, 1e-14}, {3.005e-12, 1e-14}}))
                    .label == Label::None,
            "one candidate change is not enough");
    // A margin factor of two would label this sequence.
    require(run(build({{0.0, 6e-14}, {2e-13, 6e-14}, {5e-13, 6e-14}})).label == Label::None,
            "no margin factor is applied");
    require(run(build({{0.0, 4e-13}, {0.0, 4e-13}, {0.0, 4e-13}})).label ==
                Label::RoundingFloorLimited,
            "identical values count as candidates");

    // The same rule on Fp128, with r from Fp256.
    const KkFloorDiagnostic high = run(build(
        {{0.0, 4e-31}, {1e-31, 4e-31}, {3e-31, 4e-31}}, PrecisionRung::Fp128));
    require(high.label == Label::RoundingFloorLimited && high.rung == PrecisionRung::Fp128,
            "Fp128 is measured against Fp256");
}

void truncation()
{
    // Fp128, r=1e-32. Changes 1e-28, 2e-28.
    const std::vector<Point> points{
        {0.0, 1e-32, 5e-28}, {1e-28, 1e-32, 5e-28}, {3e-28, 1e-32, 5e-28}};
    const KkFloorDiagnostic d = run(build(points, PrecisionRung::Fp128));
    std::cout << format_kk_floor_diagnostic(d) << '\n';
    require(d.label == Label::TruncationFloorLimited && d.rounding.candidates == 0 &&
                d.truncation.candidates == 2 &&
                *d.changes[1].truncation == *d.levels[1].truncation + *d.levels[2].truncation,
            "changes within T_tr are truncation_floor_limited");

    // Tightening controls are large enough to cover the changes, but are not part of t(N).
    std::vector<Point> tight = points;
    for (Point& point : tight) {
        point.t = 1e-30;
        point.tight = 5e-28;
    }
    const KkFloorDiagnostic excluded = run(build(tight, PrecisionRung::Fp128));
    require(excluded.label == Label::None && excluded.truncation.candidates == 0 &&
                *excluded.levels[0].truncation < 1e-29 && *excluded.levels[0].eps_trunc > 1e-28,
            "L/2 and 20 tau count toward eps_trunc but not t(N)");

    // Both levels cover the changes.
    require(run(build({{0.0, 4e-13, 5e-13}, {1e-13, 4e-13, 5e-13}, {3e-13, 4e-13, 5e-13}}))
                    .label == Label::RoundingFloorLimited,
            "rounding is decided first");
}

void fp256()
{
    const std::vector<Point> points{{0.0, 0.0, 5e-28}, {1e-28, 0.0, 5e-28}, {3e-28, 0.0, 5e-28}};
    const KkFloorDiagnostic d = run(build(points, PrecisionRung::Fp256));
    require(d.label == Label::TruncationFloorLimited && !d.levels[0].rounding &&
                !d.changes[0].rounding &&
                has(format_kk_floor_diagnostic(d), "\"r\":\"n/a\""),
            "Fp256 has no r(N) but can be truncation_floor_limited");
    std::vector<Point> none = points;
    for (Point& point : none) {
        point.t = 1e-30;
    }
    require(run(build(none, PrecisionRung::Fp256)).label == Label::NotMeasured,
            "an unlabeled Fp256 sequence is not_measured, never none");
    require(refused([&] {
                std::vector<KkFloorStep> steps = build(points, PrecisionRung::Fp256);
                steps[0].higher_rung = steps[0].base;
                (void)run(steps);
            }),
            "a higher rung on Fp256 is refused");
}

void missing()
{
    // Converging changes that neither level covers.
    const std::vector<Point> points{{1e-6, 1e-15, 1e-14}, {1e-8, 1e-15, 1e-14}, {0.0, 1e-15, 1e-14}};
    require(run(build(points)).label == Label::None, "none needs both levels on every grid");
    for (auto control : {&KkFloorStep::extent_double, &KkFloorStep::cut_80,
                         &KkFloorStep::cut_none}) {
        std::vector<KkFloorStep> steps = build(points);
        for (std::size_t i = 1; i < steps.size(); ++i) {
            (steps[i].*control).reset();
        }
        const KkFloorDiagnostic d = run(steps);
        require(d.label == Label::NotMeasured && d.levels[0].truncation &&
                    !d.levels[1].truncation && !d.changes[0].truncation,
                "controls at the coarsest step only are not_measured");
    }
    std::vector<KkFloorStep> steps = build(points);
    steps[1].higher_rung.reset();
    require(run(steps).label == Label::NotMeasured, "a missing higher rung is not_measured");

    steps = build(rising);
    for (KkFloorStep& step : steps) {
        step.extent_double.reset();
    }
    require(run(steps).label == Label::RoundingFloorLimited,
            "the rounding label does not need t(N)");
    steps = build(points);
    for (KkFloorStep& step : steps) {
        step.extent_half.reset();
    }
    const KkFloorDiagnostic d = run(steps);
    require(d.label == Label::None && !d.levels[0].tightening_controls,
            "missing tightening controls are logged and do not block t(N)");
}

void conditions()
{
    const auto rounding_reason = [](const KkFloorDiagnostic& d, Why reason) {
        return d.label != Label::RoundingFloorLimited && withheld(d.rounding, reason);
    };
    // r = 2e-12 is above tol_rung but would cover every change.
    std::vector<Point> points = rising;
    points[2].r = 2e-12;
    const KkFloorDiagnostic rung = run(build(points));
    require(rounding_reason(rung, Why::TolRung) && rung.label == Label::None &&
                has(format_kk_floor_diagnostic(rung), "\"rounding_withheld\":[\"tol_rung\"]"),
            "a tol_rung failure withholds the rounding label");

    // L/2 breaks the Fp256 limit of 1e-8 while t(N) still covers the changes.
    std::vector<Point> trunc{{0.0, 0.0, 5e-28}, {1e-28, 0.0, 5e-28}, {3e-28, 0.0, 5e-28, 2e-8}};
    const KkFloorDiagnostic eps = run(build(trunc, PrecisionRung::Fp256));
    require(eps.label == Label::NotMeasured && withheld(eps.truncation, Why::EpsTrunc) &&
                has(format_kk_floor_diagnostic(eps), "\"truncation_withheld\":[\"eps_trunc\"]"),
            "an eps_trunc failure withholds the truncation label");
    trunc[2].tight = 5e-9;
    const std::vector<KkFloorStep> below = build(trunc, PrecisionRung::Fp256);
    require(run(below).label == Label::TruncationFloorLimited &&
                withheld(run(below, 1e-9).truncation, Why::EpsTrunc),
            "eps_trunc above the reference shift also withholds it");

    require(withheld(run(build({{0.0, 4e-13}, {1e-13, 4e-13}})).rounding, Why::TooFewGrids),
            "three grids are needed");
    // Changes 1e-9, 2e-9 (failed), then two within R.
    require(rounding_reason(run(build({{0.0, 4e-13}, {1e-9, 4e-13}, {3e-9, 4e-13},
                                       {3.0001e-9, 4e-13}, {3.0003e-9, 4e-13}})),
                            Why::EarlierFailure),
            "a failure before the candidates withholds the label");
    require(rounding_reason(run(build(rising), 1e-12), Why::LevelTooLarge) &&
                rounding_reason(run(build(rising), std::nan("")), Why::LevelTooLarge),
            "the level must be below 0.1 times the reference shift");
    // Fp64, t = 1e-6 per grid: T_tr = 2e-6 is above tol_abs.
    const KkFloorDiagnostic large =
        run(build({{0.0, 1e-15, 1e-6}, {1e-9, 1e-15, 1e-6}, {3e-9, 1e-15, 1e-6}}), 1.0);
    require(large.label == Label::None && withheld(large.truncation, Why::LevelTooLarge),
            "the level must be within tol_abs");
    // t(N) is below r(N), so the control shows rounding.
    const KkFloorDiagnostic noise =
        run(build({{0.0, 2e-12, 1e-12}, {1e-13, 2e-12, 1e-12}, {3e-13, 2e-12, 1e-12}}));
    require(noise.label == Label::None &&
                withheld(noise.truncation, Why::TruncationNotResolved),
            "t(N) at or below r(N) is not a truncation level");

    for (int which = 0; which < 3; ++which) {
        std::vector<KkFloorStep> steps = build(rising);
        KkDiagnosticRow& row = which == 0   ? steps[1].base
                               : which == 1 ? *steps[1].higher_rung
                                            : *steps[1].cut_none;
        row.fallback_flag = true;
        require(rounding_reason(run(steps), Why::RowHeld),
                "a held base, higher rung, or control withholds the label");
    }
}

void scope()
{
    for (const KkSpecies species : {KkSpecies::ElectronMajority, KkSpecies::ElectronMinority}) {
        std::vector<KkFloorStep> steps = build(rising);
        for (KkFloorStep& step : steps) {
            step.base.sample.species = species;
            for (auto* row : {&step.higher_rung, &step.extent_double, &step.cut_80,
                              &step.cut_none, &step.extent_half, &step.cut_20}) {
                (*row)->sample.species = species;
            }
        }
        const KkFloorDiagnostic d = run(steps);
        require(d.label == Label::NotApplicable &&
                    has(format_kk_floor_diagnostic(d), "\"floor_diagnostic\":\"n/a\""),
                "electron sequences are n/a");
    }
    std::vector<KkFloorStep> excised;
    for (const KkFloorStep& step : build(rising)) {
        KkFloorStep bare;
        bare.base = step.base;
        bare.base.path = KkDiagnosticPath::Excised;
        excised.push_back(bare);
    }
    require(run(excised).label == Label::NotApplicable, "excised ion sequences are n/a");

    require(refused([] { (void)run({}); }), "an empty sequence is refused");
    const auto broken = [](auto edit) {
        std::vector<KkFloorStep> steps = build(rising);
        edit(steps);
        return refused([&] { (void)run(steps); });
    };
    require(broken([](auto& s) { std::swap(s[0], s[1]); }), "steps must run coarse to fine");
    require(broken([](auto& s) { s[1].base.sample.q_bar = 0.6; }), "mixed samples are refused");
    require(broken([](auto& s) { s[1].extent_double->grid.half_nodes += 1; }),
            "a control with the wrong extent is refused");
    require(broken([](auto& s) { s[1].cut_80 = s[1].cut_20; }),
            "a control with the wrong cut is refused");
    require(broken([](auto& s) { s[1].higher_rung->value.rung = PrecisionRung::Fp256; }),
            "r(N) skips no rung");
    require(broken([](auto& s) { s[1].higher_rung = s[0].higher_rung; }),
            "r(N) needs the same grid");
}

void computed()
{
    KkSample ion;
    ion.q_bar = 0.7;
    ion.omega_bar = 0.45;
    ion.tau = 12.0;
    ion.species = KkSpecies::IonFe;
    for (const PrecisionRung rung :
         {PrecisionRung::Fp64, PrecisionRung::Fp128, PrecisionRung::Fp256}) {
        std::vector<KkFloorStep> steps;
        for (const long factor : {1L, 2L, 4L}) {
            steps.push_back(make_kk_floor_step(ion, kk_refined_grid(factor), {rung, false}));
        }
        const KkFloorDiagnostic d = run(steps, kk_reference_thermal_shift(ion));
        const std::string text = format_kk_floor_diagnostic(d);
        std::cout << text << '\n';
        bool measured = d.rung == rung;
        for (std::size_t i = 0; i < steps.size(); ++i) {
            measured = measured && d.levels[i].truncation && d.levels[i].tightening_controls &&
                       d.levels[i].rounding.has_value() == (rung != PrecisionRung::Fp256) &&
                       steps[i].cut_80->re == steps[i].base.re &&
                       steps[i].cut_none->re == steps[i].base.re;
        }
        require(measured && has(text, "\"t_min\":\"not_established\""),
                "computed rows carry every level, and the cut does not act on fd_only");
    }
    require(refused([&] { (void)make_kk_floor_step(ion, kk_refined_grid(1),
                                                   {PrecisionRung::Fp64, true}); }),
            "allow_promote=true is refused");

    const KkSample dense = kk_fixed_density_sample(KkSpecies::IonFe, 0.7, 0.45, 12.0, true);
    KkSample cold = ion;
    cold.tau = 0.0;
    require(dense.gamma < 0.0 &&
                kk_reference_thermal_shift(dense) ==
                    kk_re_reference(dense, 3) - kk_re_reference(cold, 3),
            "the fixed-density shift uses the gamma=1 baseline at 0 K");
}

}  // namespace

int main()
{
    rounding();
    truncation();
    fp256();
    missing();
    conditions();
    scope();
    computed();
    std::cout << "Phase1KkFloorDiagnostic RUNNER_OK t_min=not_established"
                 " q_mu_full_ladder=HOLD allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
