/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkVariableGridRungs
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Audit-only binary128 / binary256 sums on variable grids, checked at off-ladder
 * points. It is not a T_min sweep and sets no floor. Q-mu stays on HOLD.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace mosaiq::lindhard::phase1;

constexpr PrecisionRequest fp64{PrecisionRung::Fp64, false};
constexpr PrecisionRequest fp128{PrecisionRung::Fp128, false};
constexpr PrecisionRequest fp256{PrecisionRung::Fp256, false};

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

[[nodiscard]] KkSample sample_at(double tau, double gamma = 1.0)
{
    KkSample s;
    s.tau = tau;
    s.gamma = gamma;
    s.gamma_nonpositive_audit = gamma <= 0.0;
    return s;
}

KkRungComparison compare(const char* label,
                         const KkSample& s,
                         const KkGrid& grid,
                         KkDiagnosticPath path)
{
    const KkRungComparison c = compare_kk_rungs(make_kk_diagnostic_row(s, grid, path, fp64),
                                                make_kk_diagnostic_row(s, grid, path, fp128),
                                                make_kk_diagnostic_row(s, grid, path, fp256));
    std::cout << "rungs " << label << " half_nodes=" << grid.half_nodes
              << " shift=" << grid.grid_shift << " fp128_minus_fp64=" << c.fp128_minus_fp64
              << " fp256_minus_fp128=" << c.fp256_minus_fp128
              << " within=" << c.within_tol_rung << '\n';
    return c;
}

void rungs_share_a_grid()
{
    const KkSample warm = sample_at(0.3);
    const KkSample cold = sample_at(6.0e-4);
    for (const long factor : {1L, 2L, 4L}) {
        KkGrid grid = kk_refined_grid(factor);
        require(compare("fd_only", warm, grid, KkDiagnosticPath::FdOnly).within_tol_rung,
                "fd_only rungs agree on a refined grid");
        // Put a node on the edge so the residual sum is not empty.
        grid.grid_shift = 1.0 / grid.step - std::round(1.0 / grid.step);
        require(kk_surviving_nodes(cold, grid) > 0 &&
                    compare("excised", cold, grid, KkDiagnosticPath::Excised).within_tol_rung,
                "excised rungs agree on a shifted refined grid");
    }

    KkGrid half_extent = kk_production_grid();
    half_extent.half_nodes /= 2;
    require(compare("half_extent", warm, half_extent, KkDiagnosticPath::FdOnly).within_tol_rung,
            "extent can change at a fixed step");
    require(compare("gamma_negative", sample_at(5.0, -13.0), kk_refined_grid(2),
                    KkDiagnosticPath::FdOnly)
                .within_tol_rung,
            "gamma <= 0 works on every rung");
    require(compare("tau_zero", sample_at(0.0), kk_refined_grid(2), KkDiagnosticPath::Excised)
                .within_tol_rung,
            "tau=0 pole part agrees on every rung");
}

void controls_reach_high_rungs()
{
    const KkSample warm = sample_at(0.3);
    const auto re = [&](const PrecisionRequest& r, const KkSample& s, const KkGrid& g,
                        KkDiagnosticPath p) { return evaluate_kk_re_on_grid(r, s, g, p).re; };
    const KkGrid grid = kk_production_grid();
    KkGrid shifted = grid;
    shifted.grid_shift = 0.25;
    KkGrid narrow_cut = kk_refined_grid(4);
    KkGrid wide_cut = narrow_cut;
    narrow_cut.cut_multiplier = 1.0;
    for (const PrecisionRequest& r : {fp128, fp256}) {
        // The ladder rounds sqrt(7 pi/128) on its own rung, so allow the step rounding.
        const KkChi ladder = evaluate_kk_on_rung(r.rung_request, 0.50, 0.30, 0.3, 1.0);
        require(std::abs(re(r, warm, grid, KkDiagnosticPath::FdOnly) - ladder.re) < 1.0e-14,
                "production grid reproduces the ladder rung");
        require(std::abs(re(r, warm, shifted, KkDiagnosticPath::FdOnly) -
                         re(r, warm, grid, KkDiagnosticPath::FdOnly)) > 1.0e-4,
                "grid_shift reaches the high rung");
        require(re(r, sample_at(0.01), narrow_cut, KkDiagnosticPath::Excised) !=
                    re(r, sample_at(0.01), wide_cut, KkDiagnosticPath::Excised),
                "cut_multiplier reaches the high rung");
    }
}

void trend_on_high_rungs()
{
    const KkSample s = sample_at(0.3);
    for (const PrecisionRequest& r : {fp128, fp256}) {
        std::vector<UnpackedFP256> values;
        for (const long factor : {1L, 2L, 4L, 8L, 16L, 32L, 64L}) {
            const auto start = std::chrono::steady_clock::now();
            const KkGrid grid = kk_refined_grid(factor);
            const KkGridValue v = evaluate_kk_re_on_grid(r, s, grid, KkDiagnosticPath::FdOnly);
            const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
            require(!precision_hold_from_audit(v.audit).held, "high-rung value is not held");
            values.push_back(v.re256);
            std::cout << "cost rung=" << rung_name(r.rung_request)
                      << " half_nodes=" << grid.half_nodes << " seconds=" << elapsed.count() << '\n';
        }
        const std::vector<KkTrendStep> steps = evaluate_kk_trend(r.rung_request, values, false);
        for (const KkTrendStep& step : steps) {
            std::cout << "trend rung=" << rung_name(r.rung_request) << " change=" << step.change
                      << " floor=" << step.floor << " status=" << kk_trend_status_name(step.status)
                      << '\n';
        }
        // The error roughly squares at each halving, so h/16 to h/32 is already below
        // binary64 resolution and h/32 to h/64 is below the binary128 floor.
        require(kk_trend_passes(steps) && steps[4].change < 1.0e-20 &&
                    steps[4].status == KkTrendStatus::Decreasing,
                "high-rung changes keep falling below binary64 resolution");
        require(steps[5].status == (r.rung_request == PrecisionRung::Fp128
                                        ? KkTrendStatus::FloorReached
                                        : KkTrendStatus::Decreasing),
                "each rung is judged against its own floor");
        require(!kk_trend_passes(evaluate_kk_trend(r.rung_request, values, true)),
                "a fallback fails the high-rung trend");
    }
}

void gates()
{
    const KkSample s = sample_at(0.3);
    const KkGrid grid = kk_production_grid();
    const auto path = KkDiagnosticPath::FdOnly;
    for (const PrecisionRung rung :
         {PrecisionRung::Fp64, PrecisionRung::Fp128, PrecisionRung::Fp256}) {
        require(throws<std::invalid_argument>(
                    [&] { (void)evaluate_kk_re_on_grid({rung, true}, s, grid, path); }),
                "allow_promote=true is refused");
        KkGrid bad = grid;
        bad.half_nodes = 0;
        require(throws<std::invalid_argument>(
                    [&] { (void)evaluate_kk_re_on_grid({rung, false}, s, bad, path); }) &&
                    throws<std::invalid_argument>([&] {
                        (void)evaluate_kk_re_on_grid({rung, false}, sample_at(0.0), grid, path);
                    }),
                "invalid grids and fd_only at tau=0 are refused");
    }

    const KkDiagnosticRow low = make_kk_diagnostic_row(s, grid, path);
    const KkDiagnosticRow mid = make_kk_diagnostic_row(s, grid, path, fp128);
    KkDiagnosticRow high = make_kk_diagnostic_row(s, grid, path, fp256);
    const std::string text = format_kk_diagnostic_row(high);
    std::cout << text << '\n';
    require(low.value.rung == PrecisionRung::Fp64 && low.re == kk_re_fd_only(s, grid),
            "default request stays binary64");
    require(has(text, "\"rung_request\":\"Fp256\"") && has(text, "\"rung\":\"Fp256\"") &&
                has(text, "\"fallback_flag\":0") && has(text, "\"PRECISION_HOLD\":0") &&
                has(text, "\"allow_promote\":0") && has(text, "\"physics_sc_claimed\":0"),
            "high-rung row logs its rung and stays non-promoting");
    require(throws<std::runtime_error>([&] { forbid_diagnostic_feed_into_g(high); }),
            "high-rung row cannot feed G");
    require(throws<std::invalid_argument>([&] { (void)compare_kk_rungs(low, high, mid); }) &&
                throws<std::invalid_argument>([&] {
                    (void)compare_kk_rungs(
                        low, mid, make_kk_diagnostic_row(s, kk_refined_grid(2), path, fp256));
                }),
            "rungs are compared only in order and on one grid");

    require(compare_kk_rungs(low, mid, high).within_tol_rung, "unheld rows compare");
    high.precision_hold = {true, PrecisionHoldReason::Fallback};
    high.fallback_flag = true;
    require(!compare_kk_rungs(low, mid, high).within_tol_rung &&
                has(format_kk_diagnostic_row(high), "\"PRECISION_HOLD\":1") &&
                has(format_kk_diagnostic_row(high),
                    "\"row_disposition\":\"precision_hold_excluded\""),
            "a held row is excluded and fails the comparison");
}

}  // namespace

int main()
{
    std::cout << std::scientific << std::setprecision(6);
    rungs_share_a_grid();
    controls_reach_high_rungs();
    trend_on_high_rungs();
    gates();
    std::cout << "Phase1KkVariableGridRungs RUNNER_OK t_min=not_established"
                 " q_mu_full_ladder=HOLD allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
