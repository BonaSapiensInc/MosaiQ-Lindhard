/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkRowGates
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Audit-only row gates: the v4 gamma=1 baseline, the near-edge node count, and the
 * joint shift status. Checked at off-ladder points. It is not a T_min sweep and sets
 * no floor. Q-mu stays on HOLD.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using namespace mosaiq::lindhard::phase1;
using Unity = KkGammaUnityStatus;
using Shift = KkShiftStatus;

void require(bool cond, const char* label)
{
    if (!cond) {
        std::cerr << "FAIL " << label << '\n';
        std::exit(1);
    }
    std::cout << "pass " << label << '\n';
}

template<typename Error, typename F>
[[nodiscard]] bool throws(F f)
{
    try {
        f();
    } catch (const Error&) {
        return true;
    }
    return false;
}

[[nodiscard]] bool has(const std::string& text, const char* key)
{
    return text.find(key) != std::string::npos;
}

[[nodiscard]] KkSample electron(double tau)
{
    KkSample s;
    s.tau = tau;
    s.species = KkSpecies::ElectronMajority;
    return s;
}

void gamma_unity()
{
    const KkGrid grid = kk_production_grid();
    const auto text_of = [&](const KkSample& s) {
        return format_kk_diagnostic_row(
            make_kk_diagnostic_row(s, grid, KkDiagnosticPath::Excised));
    };
    for (const KkSpecies species : {KkSpecies::ElectronMajority, KkSpecies::ElectronMinority}) {
        const KkSample solved = kk_fixed_density_sample(species, 0.50, 0.30, 6.0e-4);
        const KkGammaUnityCheck good = evaluate_kk_gamma_unity(solved);
        std::cout << "unity species=" << kk_species_name(species) << " R=" << good.residual
                  << " R1=" << good.residual_unity << '\n';
        const std::string text = text_of(solved);
        require(good.status == Unity::Distinct &&
                    has(text, "\"gamma_unity_status\":\"distinct\"") &&
                    has(text, kk_species_name(species)) &&
                    has(text, "\"row_disposition\":\"audit_only\"") &&
                    has(text, "\"allow_promote\":0"),
                "solved electron gamma is distinct and stays non-promoting");

        // The case v4 was written for: gamma=1 passes tol_n but not the baseline test.
        KkSample kept = solved;
        kept.gamma = 1.0;
        const std::string wrong = text_of(kept);
        require(has(wrong, "\"within_tol_n\":1") &&
                    has(wrong, "\"gamma_unity_status\":\"not_distinct\"") &&
                    has(wrong, "\"row_disposition\":\"gamma_unity_excluded\"") &&
                    !kk_row_usable(make_kk_diagnostic_row(kept, grid, KkDiagnosticPath::Excised)),
                "electron row that kept gamma=1 is excluded");
    }

    // On either side of R = 0.01 R1. The residual is close to linear in gamma here.
    KkSample near = kk_fixed_density_sample(KkSpecies::ElectronMajority, 0.50, 0.30, 6.0e-4);
    const double root = near.gamma;
    near.gamma = root + 0.009 * (1.0 - root);
    require(evaluate_kk_gamma_unity(near).status == Unity::Distinct, "0.9% error passes");
    near.gamma = root + 0.011 * (1.0 - root);
    require(evaluate_kk_gamma_unity(near).status == Unity::NotDistinct, "1.1% error fails");

    KkSample s = kk_fixed_density_sample(KkSpecies::ElectronMajority, 0.50, 0.30, 0.0);
    require(evaluate_kk_gamma_unity(s).status == Unity::ExactZeroT, "tau=0 is exact");
    s.gamma = 0.9;
    require(evaluate_kk_gamma_unity(s).status == Unity::Unresolved,
            "tau=0 with another gamma does not pass");
    s = kk_fixed_density_sample(KkSpecies::ElectronMajority, 0.50, 0.30, 1.0e-6);
    require(evaluate_kk_gamma_unity(s).status == Unity::Unresolved &&
                has(text_of(s), "\"row_disposition\":\"gamma_unity_excluded\""),
            "a baseline below the floor is unresolved and excluded");
    s = kk_fixed_density_sample(KkSpecies::ElectronMajority, 0.50, 0.30, 6.0e-4);
    s.species.reset();
    require(evaluate_kk_gamma_unity(s).status == Unity::Unresolved &&
                has(text_of(s), "\"species\":\"n/a\""),
            "fixed_density without a species does not pass");

    const std::string fixed = text_of(electron(6.0e-4));
    require(has(fixed, "\"gamma_unity_status\":\"n/a\"") &&
                has(fixed, "\"density_residual_unity\":\"n/a\""),
            "fixed-gamma row is not judged");
    require(evaluate_kk_gamma_unity(
                kk_fixed_density_sample(KkSpecies::IonFe, 0.50, 0.30, 0.3))
                    .status == Unity::NotApplicable,
            "ion row is not judged");
}

void near_edge()
{
    const KkSample s = electron(6.0e-4);
    KkGrid grid = kk_production_grid();
    const double edge = 1.0 / grid.step;
    grid.grid_shift = edge - std::round(edge);
    KkEdgeNodes n = kk_residual_nodes_near_edge(s, grid);
    require(n.plus == 1 && n.minus == 0 && n.smaller() == 0,
            "one aligned shift covers only one edge");
    grid.grid_shift = -grid.grid_shift;
    n = kk_residual_nodes_near_edge(s, grid);
    require(n.plus == 0 && n.minus == 1, "the mirrored shift covers the other edge");

    // Inside the 40 tau cut but outside 4 tau.
    KkGrid fine = kk_refined_grid(16);
    require(kk_surviving_nodes(s, fine) > 0 &&
                kk_residual_nodes_near_edge(s, fine).smaller() == 0,
            "a node near the cut is not counted as near the edge");

    KkGrid dense = kk_refined_grid(1024);
    const int full = kk_residual_nodes_near_edge(s, dense).smaller();
    dense.cut_multiplier = 1.0;
    require(kk_residual_nodes_near_edge(s, dense).smaller() < full,
            "nodes removed by the cut are not counted");

    KkSample negative = s;
    negative.gamma = -1.0;
    negative.gamma_nonpositive_audit = true;
    for (const KkSample& bad : {negative, electron(0.0)}) {
        require(throws<std::invalid_argument>(
                    [&] { (void)kk_residual_nodes_near_edge(bad, dense); }) &&
                    has(format_kk_diagnostic_row(make_kk_diagnostic_row(
                            bad, kk_production_grid(), KkDiagnosticPath::Excised)),
                        "\"residual_nodes_near_edge\":\"n/a\""),
                "no count at gamma <= 0 or tau = 0");
    }
}

void classifier()
{
    const KkShiftEvidence good{true, 1.0e-5, 1.0e-15, 3, 1.0e-7, 1.0e-7};
    require(classify_kk_shift(good) == Shift::ShiftStable, "good evidence is shift_stable");
    KkShiftEvidence e = good;
    e.worst_deviation = 2.0e-6;
    require(classify_kk_shift(e) == Shift::StableButWrong, "agreeing but wrong shifts fail");
    e.spread = 2.0e-6;
    require(classify_kk_shift(e) == Shift::AlignmentSensitive, "spread is tested first");
    e.residual_nodes_near_edge = 0;
    require(classify_kk_shift(e) == Shift::LayerMissed, "a missed layer is tested before spread");
    e.complete = false;
    require(classify_kk_shift(e) == Shift::Unresolved, "missing evidence is tested first");

    e = good;
    e.spread = 0.0;
    e.residual_nodes_near_edge = 0;
    require(classify_kk_shift(e) == Shift::LayerMissed, "zero spread does not hide a missed layer");
    // Relative part holds, absolute part does not.
    e = {true, 1.0, 1.0e-15, 3, 0.0, 2.0e-5};
    require(classify_kk_shift(e) == Shift::StableButWrong, "both parts of tol_th are required");
    e = good;
    e.reference_shift_error = 2.0e-7;
    require(classify_kk_shift(e) == Shift::Unresolved, "a loose reference cannot decide");
    e = good;
    e.reference_shift = 0.0;
    require(classify_kk_shift(e) == Shift::Unresolved, "a zero reference shift cannot decide");
    e = good;
    e.spread = std::numeric_limits<double>::quiet_NaN();
    require(classify_kk_shift(e) == Shift::Unresolved, "non-finite evidence cannot decide");
}

KkShiftSet run(const char* label, const KkSample& s, long factor, KkDiagnosticPath path,
               const PrecisionRequest& request = {})
{
    const KkShiftSet set = evaluate_kk_shift_set(s, kk_refined_grid(factor), path, request);
    std::cout << "shift_set " << label << " factor=" << factor << " shifts=" << set.rows.size()
              << " near_edge=" << set.evidence.residual_nodes_near_edge
              << " spread=" << set.evidence.spread
              << " worst_deviation=" << set.evidence.worst_deviation
              << " reference_shift=" << set.evidence.reference_shift
              << " reference_error=" << set.evidence.reference_shift_error
              << " status=" << kk_shift_status_name(set.status) << '\n';
    return set;
}

void shift_sets()
{
    const auto excised = KkDiagnosticPath::Excised;
    const KkSample s = electron(0.01);
    const KkShiftSet coarse = run("electron", s, 1, excised);
    require(coarse.rows.size() == 7 && coarse.status == Shift::LayerMissed,
            "production step misses the layer at some shift");
    require(coarse.rows[5].shift.kind == KkShiftKind::EdgePlus &&
                coarse.rows[5].near_edge->plus > 0 &&
                coarse.rows[6].shift.kind == KkShiftKind::EdgeMinus &&
                coarse.rows[6].near_edge->minus > 0,
            "each aligned shift puts a node on its own edge");
    for (const long factor : {8L, 16L, 32L, 64L, 128L}) {
        (void)run("electron", s, factor, excised);
    }
    const KkShiftSet fine = run("electron", s, 256, excised);
    require(fine.status == Shift::ShiftStable, "a fine step is shift_stable");
    const std::string text = format_kk_diagnostic_row(fine.rows[5]);
    std::cout << text << '\n';
    require(has(text, "\"shift_kind\":\"edge_plus\"") &&
                has(text, "\"shift_status\":\"shift_stable\"") && has(text, "\"audit_only\":1") &&
                has(text, "\"allow_promote\":0") && has(text, "\"physics_sc_claimed\":0"),
            "shift_stable row is logged and stays non-promoting");
    require(throws<std::runtime_error>([&] { forbid_diagnostic_feed_into_g(fine.rows[5]); }),
            "shift_stable row cannot feed G");

    KkSample wrong = kk_fixed_density_sample(KkSpecies::ElectronMajority, 0.50, 0.30, 6.0e-4);
    wrong.gamma = 1.0;
    require(run("excluded_density", wrong, 1, excised).status == Shift::Unresolved,
            "rows that fail the density gate leave the set unresolved");

    require(run("fp128", s, 8, excised, {PrecisionRung::Fp128, false}).status ==
                evaluate_kk_shift_set(s, kk_refined_grid(8), excised).status,
            "the status works on a high rung");

    KkSample ion;
    ion.tau = 0.3;
    ion.species = KkSpecies::IonFe;
    const KkShiftSet fd = run("ion_fd_only", ion, 1, KkDiagnosticPath::FdOnly);
    const std::string fd_text = format_kk_diagnostic_row(fd.rows[1]);
    require(fd.status == Shift::NotApplicable && fd.evidence.spread > 0.0 &&
                has(fd_text, "\"residual_nodes_near_edge\":\"n/a\"") &&
                has(fd_text, "\"shift_status\":\"n/a\"") &&
                !has(fd_text, "\"shift_spread\":\"n/a\""),
            "fd_only keeps n/a but still logs the spread");
    const std::string single = format_kk_diagnostic_row(
        make_kk_diagnostic_row(s, kk_production_grid(), excised));
    require(has(single, "\"shift_kind\":\"n/a\"") && has(single, "\"shift_status\":\"n/a\"") &&
                has(single, "\"shift_spread\":\"n/a\""),
            "a row outside a shift set has no shift status");

    KkGrid shifted = kk_production_grid();
    shifted.grid_shift = 0.25;
    require(throws<std::invalid_argument>(
                [&] { (void)evaluate_kk_shift_set(s, shifted, excised); }) &&
                throws<std::invalid_argument>([&] {
                    (void)evaluate_kk_shift_set(electron(0.0), kk_production_grid(), excised);
                }) &&
                throws<std::invalid_argument>([&] {
                    (void)evaluate_kk_shift_set(s, kk_production_grid(), excised,
                                                {PrecisionRung::Fp64, true});
                }),
            "shifted base, tau=0, and allow_promote=true are refused");
}

}  // namespace

int main()
{
    std::cout << std::scientific << std::setprecision(6);
    gamma_unity();
    near_edge();
    classifier();
    shift_sets();
    std::cout << "Phase1KkRowGates RUNNER_OK t_min=not_established"
                 " q_mu_full_ladder=HOLD allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
