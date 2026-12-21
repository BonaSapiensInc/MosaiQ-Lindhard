/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 SK Hedin baseline loop
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Short alpha=0.35 Mix loop on spin-polarized Fe jellium.
 * CS is tree_level_stub. WT projection is diagnostic only. Migdal K_ep=0.
 * Mix residual is recorded. r_schur stays n/a. physics_sc_claimed=false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/InteractionSmoke.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <complex>
#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr int hedin_sk_default_max_iter = 3;
inline constexpr double hedin_eta_e_default = 0.0;
inline constexpr double hedin_eta_i_default = 0.0;

struct HedinLoopOptions {
    double zeta_seed{0.05};
    double lambda{1.0};
    double temperature_kelvin{0.0};
    int max_iter{hedin_sk_default_max_iter};
    double alpha{hedin_sk_baseline_alpha};
    bool cs_tree_level_stub{true};
    bool wt_projection{false};
    double K_ep{0.0};
    double eta_e{hedin_eta_e_default};
    double eta_i{hedin_eta_i_default};
};

struct HedinLoopResult {
    FeJelliumState fe{};
    HedinLoopOptions options{};
    std::complex<double> P_majority{};
    std::complex<double> P_minority{};
    std::complex<double> P_ion{};
    std::complex<double> W{};
    std::complex<double> Gamma{1.0, 0.0};
    std::complex<double> Sigma{};
    std::complex<double> G0{1.0, 0.0};
    std::complex<double> G{1.0, 0.0};
    std::complex<double> D0{1.0, 0.0};
    std::complex<double> D{1.0, 0.0};
    double W_norm{0.0};
    double Sigma_norm{0.0};
    double G_minus_G0_norm{0.0};
    double r_mix_G{0.0};
    double r_mix_D{0.0};
    double wt_residual_before{0.0};
    double wt_residual_after{0.0};
    int iterations{0};
    bool lambda0_restored{false};
    bool cs_stub_held{false};
    bool wt_projection_off{false};
    bool migdal_held{false};
    bool precision_hold{false};
    ConvergenceStamp stamp{ConvergenceStamp::make_physics_sc_nonclaim()};
    std::vector<std::string> stage_ledger{};
    std::string log_line{};
};

[[nodiscard]] HedinLoopResult run_hedin_sk_baseline(const HedinLoopOptions& options);

/// A KK fallback_flag=1 value is PRECISION_HOLD and is not mixed into G.
void feed_hedin_g_from_downcast(const DowncastAudit& audit,
                                std::complex<double> candidate,
                                std::complex<double>& G_out);

}  // namespace mosaiq::lindhard::phase1
