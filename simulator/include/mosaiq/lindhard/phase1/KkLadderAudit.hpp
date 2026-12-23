/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK ladder audit
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Schema lindhard.phase1.kk_ladder.v1. Production evaluate_lindhard stays FP64.
 * Every rung runs on the frozen legacy grid below, not on the production constants.
 * Auto-promote is forbidden. physics_sc_claimed remains false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/KkPrecision.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <stdexcept>
#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr const char* kk_ladder_schema = "lindhard.phase1.kk_ladder.v1";
inline constexpr double kk_ladder_temperatures_k[7] = {80.0, 40.0, 20.0, 10.0,
                                                       4.0,  1.0,  0.0};
/// Frozen legacy audit grid: step sqrt(7 pi/128), |k| <= 128, cut 40 tau, path switch
/// tau = 0.02. Recorded audit logs depend on these values. They equaled the production
/// settings at the freeze. Production Re chi has since left this grid. Do not retune.
inline constexpr long kk_legacy_half_nodes = 128;
inline constexpr double kk_legacy_strip_factor = 7.0;
inline constexpr double kk_legacy_cut_multiplier = 40.0;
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

[[nodiscard]] constexpr const char* precision_hold_reason_name(
    PrecisionHoldReason reason) noexcept
{
    switch (reason) {
    case PrecisionHoldReason::None:
        return "none";
    case PrecisionHoldReason::Overflow:
        return "overflow";
    case PrecisionHoldReason::Underflow:
        return "underflow";
    case PrecisionHoldReason::SignFlip:
        return "sign_flip";
    case PrecisionHoldReason::Fallback:
        return "fallback";
    case PrecisionHoldReason::NonFinite:
        return "non_finite";
    case PrecisionHoldReason::AutoPromote:
        return "auto_promote";
    }
    return "non_finite";
}

/// Species-local label only. The ladder evaluates neither a Migdal vertex nor a
/// dual-omega kernel; K_ep stays 0 and Q-EP1 stays OPEN.
[[nodiscard]] constexpr const char* freq_window_tag(KkSpecies species) noexcept
{
    return species == KkSpecies::IonFe ? "ion_phonon_dual_omega"
                                       : "electron_migdal";
}

/// Input gate, checked in this order before any kernel evaluation:
/// q=0 reject -> q_floor -> omega_near_mu_delta.
enum class KkInputGate {
    Accepted,
    RejectedQZero,
    RejectedBelowQFloor,
    RejectedNonFinite,
    RejectedGammaNonPositive,
    BlockedOmegaNearMu,
};

/// A q below the floor is rejected. It is not clamped onto the floor.
/// gamma <= 0 is rejected here; only the KkQuadratureSensitivity audit path takes it.
[[nodiscard]] KkInputGate evaluate_kk_input_gate(double q_bar,
                                                 double omega_bar,
                                                 double gamma) noexcept;

class KkInputRejected : public std::invalid_argument {
public:
    KkInputRejected(KkInputGate gate, const char* what)
        : std::invalid_argument(what), gate_{gate}
    {
    }
    [[nodiscard]] KkInputGate gate() const noexcept { return gate_; }

private:
    KkInputGate gate_;
};

/// Row status. MonoExceptionOpen is an unresolved exception, not a pass.
enum class RowDisposition {
    AuditOnly,
    MonoExceptionOpen,
    PrecisionHold,
    OmegaNearMuBlocked,
};

[[nodiscard]] constexpr const char* row_disposition_name(RowDisposition d) noexcept
{
    switch (d) {
    case RowDisposition::AuditOnly:
        return "audit_only";
    case RowDisposition::MonoExceptionOpen:
        return "mono_exception_open";
    case RowDisposition::PrecisionHold:
        return "precision_hold";
    case RowDisposition::OmegaNearMuBlocked:
        return "omega_near_mu_blocked";
    }
    return "precision_hold";
}

[[nodiscard]] PathTag path_tag_from_tau(double tau) noexcept;

struct KkChi {
    double re{0.0};
    double im{0.0};
    UnpackedFP256 re256{};
    UnpackedFP256 im256{};
    DowncastAudit re_audit{};
    DowncastAudit im_audit{};
    bool fallback_flag{false};
    PrecisionRung rung_executed{PrecisionRung::Fp64};
    /// Re residual nodes visited on the excised (mixed) path, and those cut.
    int re_residual_nodes{0};
    int re_cut_hits{0};
    /// Im softplus terms cut by |x| > 40 tau (at most 2).
    int im_cut_hits{0};
};

[[nodiscard]] KkChi evaluate_kk_on_rung(PrecisionRung rung,
                                       double q_bar,
                                       double omega_bar,
                                       double tau,
                                       double gamma);

/// Explicit-request entry point. allow_promote=true throws.
[[nodiscard]] KkChi evaluate_kk_request(const PrecisionRequest& request,
                                       double q_bar,
                                       double omega_bar,
                                       double tau,
                                       double gamma);

/// Process-wide count of evaluate_kk_on_rung calls. Lets a test show that a
/// rejected or blocked sample never reached the kernel.
[[nodiscard]] long kk_kernel_evaluation_count() noexcept;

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
    int sinc_nodes{static_cast<int>(kk_legacy_half_nodes)};
    double eta_shield{0.0};
    int lindhard_jellium_dual_used{0};
    int physics_sc_claimed{0};
    double cpv_tol{1.0e-13};
    /// Re and Im |x| > 40 tau cuts on this rung, summed.
    int residual_cut_hits{0};
    int residual_nodes_total{0};
    int residual_nodes_survived{0};
    PrecisionRung rung_request{PrecisionRung::Fp64};
    PrecisionHold precision_hold{};
    const char* freq_window_tag{"electron_migdal"};
    RowDisposition row_disposition{RowDisposition::AuditOnly};
    /// 0 only on an omega_near_mu_blocked row. Kernel fields then log "n/a".
    int kernel_evaluated{1};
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
    int mono_exception_open_count{0};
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

/// True only when no row is blocked, on PRECISION_HOLD, or a mono exception.
/// A clean ladder is still plausibility_only and does not lift Q-mu HOLD.
[[nodiscard]] bool kk_ladder_is_clean(const KkLadderAuditResult& result) noexcept;

/// Throws while any row is unresolved. Never enables promotion.
void forbid_unresolved_ladder_promotion(const KkLadderAuditResult& result);

struct KkLadderConfig {
    double zeta{kk_q_mu_zeta_default};
    double q_bar{kk_default_q_bar};
    double omega_bar{kk_default_omega_bar};
    double gamma{kk_default_gamma};
    std::vector<KkSpecies> species{KkSpecies::ElectronMajority,
                                   KkSpecies::ElectronMinority,
                                   KkSpecies::IonFe};
    const char* git_lindhard{"f17b350ea93f316396ec59a94d43247da676a582"};
};

[[nodiscard]] KkLadderAuditResult run_kk_precision_ladder(
    const KkLadderConfig& config);

[[nodiscard]] KkLadderAuditResult run_kk_precision_ladder(
    double zeta = 0.05,
    double q_bar = kk_default_q_bar,
    double omega_bar = kk_default_omega_bar,
    const char* git_lindhard = "f17b350ea93f316396ec59a94d43247da676a582");

[[nodiscard]] bool kk_ladder_line_has_required_keys(const std::string& jsonl);

}  // namespace mosaiq::lindhard::phase1
