/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1LabelFirewall
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using mosaiq::lindhard::phase1::ConvergenceLabel;
using mosaiq::lindhard::phase1::ConvergenceStamp;
using mosaiq::lindhard::phase1::format_convergence_log;
using mosaiq::lindhard::phase1::hedin_sk_baseline_alpha;
using mosaiq::lindhard::phase1::physics_sc_claimed;
using mosaiq::lindhard::phase1::require_smoke_log_firewall;
using mosaiq::lindhard::phase1::smoke_log_contains_physics_pass;
using mosaiq::lindhard::phase1::smoke_outer_parquet_alpha;

void require(bool cond, const char* label)
{
    if (!cond) {
        std::cerr << "FAIL " << label << '\n';
        std::exit(1);
    }
    std::cout << "pass " << label << '\n';
}

}  // namespace

int main()
{
    std::cout << std::scientific;

    const auto hedin = ConvergenceStamp::make_hedin_sk_baseline(1.0e-4, 0.0);
    hedin.require_firewall();
    require(hedin.label() == ConvergenceLabel::HedinSkBaseline, "hedin label");
    require(std::abs(hedin.alpha() - 0.35) < 1.0e-15, "hedin alpha=0.35");
    require(std::abs(hedin_sk_baseline_alpha - 0.35) < 1.0e-15, "hedin alpha constant");
    require(!hedin.r_schur_recorded(), "hedin does not record r_schur");
    require(hedin.physics_sc_claimed() == false, "hedin physics_sc_claimed false");

    const auto smoke = ConvergenceStamp::make_smoke_outer_parquet(1.2e-15);
    smoke.require_firewall();
    require(smoke.label() == ConvergenceLabel::SmokeOuterParquet, "smoke label");
    require(std::abs(smoke.alpha() - 1.0) < 1.0e-15, "smoke alpha=1.0");
    require(std::abs(smoke_outer_parquet_alpha - 1.0) < 1.0e-15, "smoke alpha constant");
    require(smoke.r_schur_recorded(), "smoke records algebraic r_schur");
    require(smoke.algebraic_ok(), "r_schur~1e-15 is algebraic only");
    require(smoke.physics_sc_claimed() == false, "smoke physics_sc_claimed false");
    require(physics_sc_claimed == false, "global physics_sc_claimed false");

    const std::string hedin_log = format_convergence_log(hedin);
    const std::string smoke_log = format_convergence_log(smoke);
    std::cout << hedin_log << '\n' << smoke_log << '\n';
    require_smoke_log_firewall(hedin_log);
    require_smoke_log_firewall(smoke_log);
    require(hedin_log.find("HEDIN_SK_BASELINE") != std::string::npos, "hedin log label");
    require(smoke_log.find("SMOKE_OUTER_PARQUET") != std::string::npos, "smoke log label");
    require(hedin_log.find("r_schur=n/a") != std::string::npos, "hedin log keeps r_schur separate");
    require(smoke_log.find("r_mix_G=n/a") != std::string::npos, "smoke log keeps Mix separate");
    require(!smoke_log_contains_physics_pass(hedin_log), "hedin log has no PHYSICS PASS");
    require(!smoke_log_contains_physics_pass(smoke_log), "smoke log has no PHYSICS PASS");

    bool rejected = false;
    try {
        require_smoke_log_firewall("track=SMOKE_OUTER_PARQUET PHYSICS PASS");
    } catch (const std::logic_error&) {
        rejected = true;
    }
    require(rejected, "PHYSICS PASS string is rejected");

    const auto nonclaim = ConvergenceStamp::make_physics_sc_nonclaim();
    nonclaim.require_firewall();
    require(nonclaim.physics_sc_claimed() == false, "PHYSICS_SC remains false");

    std::cout << "Phase1LabelFirewall PASS physics_sc_claimed=0\n";
    return 0;
}
