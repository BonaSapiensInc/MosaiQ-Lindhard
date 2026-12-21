/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK ladder audit
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Schema lindhard.phase1.kk_ladder.v1. Production evaluate_lindhard stays FP64.
 * Auto-promote is forbidden. physics_sc_claimed remains false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/KkPrecision.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr const char* kk_ladder_schema = "lindhard.phase1.kk_ladder.v1";
inline constexpr double kk_ladder_temperatures_k[7] = {80.0, 40.0, 20.0, 10.0,
                                                       4.0,  1.0,  0.0};
inline constexpr double kk_path_tau_threshold = 0.02;
inline constexpr double kk_default_q_bar = 0.50;
inline constexpr double kk_default_omega_bar = 0.30;
inline constexpr double kk_default_gamma = 1.0;
/// Measured Q-μ2 half-width on |ξ_±² − γ| in reduced coordinates.
inline constexpr double kk_omega_near_mu_halfwidth = 0.05;
/// Stage 0 q→0 check sample. q=0 itself is not a ladder state.
inline constexpr double kk_q_floor_stage0 = 1.0e-4;
/// StructureFactor mesh floor. Default ladder q_bar sits above this value.
inline constexpr double kk_q_mesh_min = 0.1;
inline constexpr double kk_q_mu_zeta_default = 0.05;

enum class PathTag {
    FdOnly,
    PoleOnly,
    Mixed,
};

enum class KkSpecies {
    ElectronMajority,
    ElectronMinority,
    IonFe,
};

[[nodiscard]] constexpr const char* path_tag_name(PathTag tag) noexcept
{
    switch (tag) {
    case PathTag::FdOnly:
        return "fd_only";
    case PathTag::PoleOnly:
        return "pole_only";
    case PathTag::Mixed:
        return "mixed";
    }
    return "mixed";
}

[[nodiscard]] constexpr const char* kk_species_name(KkSpecies species) noexcept
{
    switch (species) {
    case KkSpecies::ElectronMajority:
        return "electron_majority";
    case KkSpecies::ElectronMinority:
        return "electron_minority";
    case KkSpecies::IonFe:
        return "ion_fe";
    }
    return "ion_fe";
}

[[nodiscard]] constexpr const char* rung_name(PrecisionRung rung) noexcept
{
    switch (rung) {
    case PrecisionRung::Fp64:
        return "Fp64";
    case PrecisionRung::Fp128:
        return "Fp128";
    case PrecisionRung::Fp256:
        return "Fp256";
    }
    return "Fp64";
}

[[nodiscard]] PathTag path_tag_from_tau(double tau) noexcept;

struct KkChi {
    double re{0.0};
    double im{0.0};
    UnpackedFP256 re256{};
    UnpackedFP256 im256{};
    DowncastAudit re_audit{};
    bool fallback_flag{false};
};

[[nodiscard]] KkChi evaluate_kk_on_rung(PrecisionRung rung,
                                       double q_bar,
                                       double omega_bar,
                                       double tau,
                                       double gamma);

struct KkLadderLogLine {
    std::string schema{kk_ladder_schema};
    std::string git_lindhard{};
    std::string branch{"feat/lindhard-phase1-port"};
    KkSpecies species{KkSpecies::ElectronMajority};
    double mass_ratio{1.0};
    double T_kelvin{0.0};
    double tau{0.0};
    PathTag path_tag{PathTag::PoleOnly};
    double q_bar{kk_default_q_bar};
    double omega_bar{kk_default_omega_bar};
    double gamma{kk_default_gamma};
    int omega_near_mu_blocked{0};
    PrecisionRung rung{PrecisionRung::Fp64};
    double re{0.0};
    double im{0.0};
    int sign_hold{0};
    int mono_hold{0};
    double t0_delta{0.0};
    double t0_delta_128{0.0};
    double t0_delta_256{0.0};
    double fp_slope_128_256{0.0};
    int ulp_downcast{0};
    int overflow{0};
    int underflow{0};
    int fallback_flag{0};
    int allow_promote{0};
    int sinc_nodes{128};
    double eta_shield{0.0};
    int lindhard_jellium_dual_used{0};
    int physics_sc_claimed{0};
    double cpv_tol{1.0e-13};
    int residual_cut_hits{0};
    double mu_hartree{0.0};
    double E_F_hartree{0.0};
    double omega_hartree{0.0};
    double min_xi2_minus_gamma{0.0};
    double delta_mu{kk_omega_near_mu_halfwidth};
    double q_floor{kk_q_floor_stage0};
    int q_mu_eval_preblock{1};
    int q_mu_kk_node_preblock{0};
    int q_mu_t0_same_window{1};
    int q_mu_overlap_logged{0};
    double fp_slope_ratio{0.0};
    double fp_slope_log_ratio{0.0};
    std::string jsonl{};
};

struct KkLadderAuditResult {
    std::vector<KkLadderLogLine> lines{};
    double t0_delta_baseline_majority{0.0};
    double t0_delta_baseline_minority{0.0};
    double t0_delta_baseline_ion{0.0};
    int omega_near_mu_blocked_count{0};
    bool precision_hold{false};
    bool production_fp64{true};
    bool allow_promote{false};
    bool physics_sc_claimed{false};
    int lindhard_jellium_dual_used{0};
    int dualres_reads{0};
};

[[nodiscard]] bool omega_near_mu_blocked(double q_bar,
                                         double omega_bar,
                                         double gamma) noexcept;

[[nodiscard]] double min_xi2_minus_gamma(double q_bar,
                                         double omega_bar,
                                         double gamma) noexcept;

[[nodiscard]] double species_fermi_energy_hartree(KkSpecies species,
                                                  double n,
                                                  double zeta);

/// Historical M2 key `fp_slope_128_256` is the ratio t0_delta_256 / t0_delta_128.
/// grok_port_report.md §3.3.2 writes slope = log(t0_delta_256 / t0_delta_128).
/// That log-of-ratio is recorded separately and does not replace the M2 key.
[[nodiscard]] double fp_slope_ratio(double t0_delta_128, double t0_delta_256) noexcept;
[[nodiscard]] double fp_slope_log_ratio(double t0_delta_128,
                                        double t0_delta_256) noexcept;

[[nodiscard]] KkLadderAuditResult run_kk_precision_ladder(
    double zeta = 0.05,
    double q_bar = kk_default_q_bar,
    double omega_bar = kk_default_omega_bar,
    const char* git_lindhard = "f17b350ea93f316396ec59a94d43247da676a582");

[[nodiscard]] bool kk_ladder_line_has_required_keys(const std::string& jsonl);

}  // namespace mosaiq::lindhard::phase1
