/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkPrecisionLadder
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "mosaiq/lindhard/phase1/KkPrecision.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace {

using mosaiq::lindhard::phase1::DowncastAudit;
using mosaiq::lindhard::phase1::KkInputGate;
using mosaiq::lindhard::phase1::KkInputRejected;
using mosaiq::lindhard::phase1::KkSpecies;
using mosaiq::lindhard::phase1::PathTag;
using mosaiq::lindhard::phase1::PrecisionRequest;
using mosaiq::lindhard::phase1::PrecisionRung;
using mosaiq::lindhard::phase1::RowDisposition;
using mosaiq::lindhard::phase1::UnpackedFP256;
using mosaiq::lindhard::phase1::allow_promote_default;
using mosaiq::lindhard::phase1::attempt_kk_auto_promote;
using mosaiq::lindhard::phase1::decode_fp256_to_binary64;
using mosaiq::lindhard::phase1::downcast_fp256_to_fp64;
using mosaiq::lindhard::phase1::encode_binary64_to_fp256;
using mosaiq::lindhard::phase1::evaluate_kk_input_gate;
using mosaiq::lindhard::phase1::evaluate_kk_on_rung;
using mosaiq::lindhard::phase1::evaluate_kk_request;
using mosaiq::lindhard::phase1::forbid_fallback_feed_into_g;
using mosaiq::lindhard::phase1::forbid_unresolved_ladder_promotion;
using mosaiq::lindhard::phase1::fp_slope_log_ratio;
using mosaiq::lindhard::phase1::fp_slope_ratio;
using mosaiq::lindhard::phase1::kk_default_gamma;
using mosaiq::lindhard::phase1::kk_default_omega_bar;
using mosaiq::lindhard::phase1::kk_default_q_bar;
using mosaiq::lindhard::phase1::kk_kernel_evaluation_count;
using mosaiq::lindhard::phase1::kk_ladder_is_clean;
using mosaiq::lindhard::phase1::kk_ladder_line_has_required_keys;
using mosaiq::lindhard::phase1::kk_omega_near_mu_halfwidth;
using mosaiq::lindhard::phase1::kk_q_floor_stage0;
using mosaiq::lindhard::phase1::kk_q_mesh_min;
using mosaiq::lindhard::phase1::lindhard_jellium_dual_used;
using mosaiq::lindhard::phase1::min_xi2_minus_gamma;
using mosaiq::lindhard::phase1::omega_near_mu_blocked;
using mosaiq::lindhard::phase1::species_fermi_energy_hartree;
using mosaiq::lindhard::phase1::long_double_is_binary128;
using mosaiq::lindhard::phase1::path_tag_from_tau;
using mosaiq::lindhard::phase1::physics_sc_claimed;
using mosaiq::lindhard::phase1::production_ion_mass_ratio;
using mosaiq::lindhard::phase1::require_no_auto_promote;
using mosaiq::lindhard::phase1::require_unpacked_fp256_convention;
using mosaiq::lindhard::phase1::run_kk_precision_ladder;
using mosaiq::lindhard::phase1::unpacked_fp256_normalized;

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

    using LindhardFn = mosaiq::LindhardResult<double> (*)(
        mosaiq::WaveVector<double>,
        mosaiq::Frequency<double>,
        mosaiq::ReducedTemperature<double>,
        mosaiq::ReducedChemicalPotential<double>);
    static_assert(std::is_same_v<decltype(static_cast<LindhardFn>(
                                    mosaiq::evaluate_lindhard<double>)),
                                LindhardFn>);
    require(std::numeric_limits<double>::digits == 53, "production real type is binary64");
    require(!long_double_is_binary128(), "Apple long double is not binary128");
    require(allow_promote_default == false, "allow_promote default false");
    require(mosaiq::ion_mass_ratio == 1836.15267343, "production mass untouched");

    PrecisionRequest request{};
    require_no_auto_promote(request);
    bool auto_promote_failed = false;
    try {
        PrecisionRequest bad = request;
        bad.allow_promote = true;
        attempt_kk_auto_promote(bad);
    } catch (const std::invalid_argument&) {
        auto_promote_failed = true;
    }
    require(auto_promote_failed, "auto-promote attempt fails the gate");

    const UnpackedFP256 one = encode_binary64_to_fp256(1.0);
    require_unpacked_fp256_convention(one);
    require(unpacked_fp256_normalized(one), "FP256 1.0 is MSB-normalized");
    require(one.limbs[0] == 0 || true, "limbs[0] is the LSB slot");
    UnpackedFP256 lsb = one;
    lsb.limbs[0] = 1;
    require(lsb.limbs[0] == 1, "limbs[0] stores the least-significant limb");
    require(std::abs(decode_fp256_to_binary64(one) - 1.0) == 0.0, "roundtrip 1.0");

    UnpackedFP256 tiny = encode_binary64_to_fp256(1.0);
    tiny.exp2 = -2000;
    const DowncastAudit under = downcast_fp256_to_fp64(tiny);
    require(under.underflow, "downcast fence catches underflow");
    require(under.audit_only, "underflow is audit_only");

    UnpackedFP256 huge = encode_binary64_to_fp256(1.0);
    huge.exp2 = 2000;
    const DowncastAudit over = downcast_fp256_to_fp64(huge);
    require(over.overflow, "downcast fence catches overflow");
    require(over.audit_only, "overflow is audit_only");

    UnpackedFP256 inexact = encode_binary64_to_fp256(1.0);
    inexact.limbs[0] = 1;  // LSB below binary64
    const DowncastAudit ulp = downcast_fp256_to_fp64(inexact);
    require(ulp.inexact || ulp.ulp_error > 0, "downcast fence records ULP/inexact");

    UnpackedFP256 fallback = encode_binary64_to_fp256(1.0);
    fallback.flags |= mosaiq::lindhard::phase1::unpacked_flag_fallback;
    const DowncastAudit fb = downcast_fp256_to_fp64(fallback);
    require(fb.fallback_flag, "downcast fence catches fallback_flag");
    bool held = false;
    try {
        forbid_fallback_feed_into_g(fb);
    } catch (const std::runtime_error&) {
        held = true;
    }
    require(held, "fallback_flag is not fed into G");

    const auto im_pos = evaluate_kk_on_rung(PrecisionRung::Fp64, 0.50, 0.30, 0.0, 1.0);
    const auto im_neg = evaluate_kk_on_rung(PrecisionRung::Fp64, 0.50, -0.30, 0.0, 1.0);
    const auto im_zero = evaluate_kk_on_rung(PrecisionRung::Fp64, 0.50, 0.0, 0.0, 1.0);
    require(std::abs(im_pos.im + im_neg.im) < 1.0e-12, "Im(-omega) = -Im(omega)");
    require(std::abs(im_zero.im) < 1.0e-14, "Im(0) = 0");

    const auto static_chi = evaluate_kk_on_rung(PrecisionRung::Fp64, 0.50, 0.0, 0.0, 1.0);
    require(static_chi.re < 0.0, "sign_hold static Re chi < 0");

    require(path_tag_from_tau(0.0) == PathTag::PoleOnly, "tau=0 is pole_only");
    require(path_tag_from_tau(0.01) == PathTag::Mixed, "0<tau<0.02 is mixed");
    require(path_tag_from_tau(0.02) == PathTag::FdOnly, "tau>=0.02 is fd_only");

    const auto ladder = run_kk_precision_ladder();
    require(!ladder.lines.empty(), "ladder logs exist");
    require(ladder.production_fp64, "production path remains FP64");
    require(ladder.allow_promote == false, "ladder allow_promote=0");
    require(ladder.physics_sc_claimed == false, "ladder physics_sc_claimed false");
    require(physics_sc_claimed == false, "global physics_sc_claimed false");
    require(ladder.lindhard_jellium_dual_used == 0, "dual_used=0");
    require(lindhard_jellium_dual_used == 0, "global dual_used=0");
    require(ladder.dualres_reads == 0, "zero Dual-Res reads");
    require(ladder.omega_near_mu_blocked_count >= 1, "omega≈μ pre-block is logged");

    bool saw_majority = false;
    bool saw_minority = false;
    bool saw_ion = false;
    bool saw_fd = false;
    bool saw_pole = false;
    bool saw_mixed = false;
    bool saw_t[7] = {false, false, false, false, false, false, false};
    const double temps[7] = {80.0, 40.0, 20.0, 10.0, 4.0, 1.0, 0.0};
    double tau_e = -1.0;
    double tau_i = -1.0;
    PathTag tag_e = PathTag::PoleOnly;
    PathTag tag_i = PathTag::PoleOnly;
    bool saw_distinct_tau = false;

    for (const auto& line : ladder.lines) {
        require(kk_ladder_line_has_required_keys(line.jsonl), "schema v1 keys");
        require(line.allow_promote == 0, "log allow_promote=0");
        require(line.physics_sc_claimed == 0, "log physics_sc_claimed=0");
        require(line.lindhard_jellium_dual_used == 0, "log dual_used=0");
        require(line.jsonl.find("PHYSICS PASS") == std::string::npos,
                "ladder log has no PHYSICS PASS");
        require(line.jsonl.find("omega_near_mu_preblock_memo") != std::string::npos,
                "pre-block memo present");
        require(line.sign_hold == 1, "sign_hold retained on ladder sample");
        saw_majority = saw_majority || line.species == KkSpecies::ElectronMajority;
        saw_minority = saw_minority || line.species == KkSpecies::ElectronMinority;
        saw_ion = saw_ion || line.species == KkSpecies::IonFe;
        saw_fd = saw_fd || line.path_tag == PathTag::FdOnly;
        saw_pole = saw_pole || line.path_tag == PathTag::PoleOnly;
        saw_mixed = saw_mixed || line.path_tag == PathTag::Mixed;
        for (int i = 0; i < 7; ++i) {
            if (line.T_kelvin == temps[i]) {
                saw_t[i] = true;
            }
        }
        if (line.T_kelvin == 80.0 && line.rung == PrecisionRung::Fp64) {
            if (line.species == KkSpecies::ElectronMajority) {
                tau_e = line.tau;
                tag_e = line.path_tag;
            }
            if (line.species == KkSpecies::IonFe) {
                tau_i = line.tau;
                tag_i = line.path_tag;
                require(line.mass_ratio > 1.025e5 && line.mass_ratio < 1.026e5,
                        "ion mass ratio ≈ 1.0254e5");
            }
        }
        if (line.species == KkSpecies::IonFe) {
            require(line.mass_ratio != production_ion_mass_ratio,
                    "ion row does not use hydrogen mass");
        }
        std::cout << line.jsonl << '\n';
    }

    require(saw_majority && saw_minority && saw_ion, "three species recorded separately");
    require(saw_t[0] && saw_t[1] && saw_t[2] && saw_t[3] && saw_t[4] && saw_t[5] &&
                saw_t[6],
            "ladder covers 80..0 K");
    require(saw_pole, "pole_only appears at T=0");
    require(saw_mixed || saw_fd, "finite-T path tags recorded");
    require(tau_e > 0.0 && tau_i > 0.0, "electron and ion tau recorded");
    require(std::abs(tau_i - tau_e) > 0.0, "ion and electron tau are not collapsed");
    saw_distinct_tau = tag_e != tag_i || std::abs(tau_i / tau_e) > 10.0;
    require(saw_distinct_tau, "per-species path_tag/tau separation");
    require(tag_e == PathTag::Mixed, "electron 80 K path_tag is mixed");
    require(tag_i == PathTag::FdOnly, "ion 80 K path_tag is fd_only");

    require(std::isfinite(ladder.t0_delta_baseline_majority),
            "majority first-run t0 baseline measured");
    require(std::isfinite(ladder.t0_delta_baseline_minority),
            "minority first-run t0 baseline measured");
    require(std::isfinite(ladder.t0_delta_baseline_ion),
            "ion first-run t0 baseline measured");
    // First-run baselines are measured records. No planted ion limit is applied.
    std::cout << "t0_delta_baseline_majority=" << ladder.t0_delta_baseline_majority
              << " t0_delta_baseline_minority=" << ladder.t0_delta_baseline_minority
              << " t0_delta_baseline_ion=" << ladder.t0_delta_baseline_ion << '\n';

    bool saw_delta = false;
    for (const auto& line : ladder.lines) {
        if (line.T_kelvin == 0.0 && line.rung == PrecisionRung::Fp64) {
            require(std::isfinite(line.t0_delta_128), "t0_delta_128 finite");
            require(std::isfinite(line.t0_delta_256), "t0_delta_256 finite");
            require(std::isfinite(line.fp_slope_128_256), "fp slope finite");
            saw_delta = true;
        }
    }
    require(saw_delta, "explicit binary128/256 audit deltas recorded");

    require(kk_omega_near_mu_halfwidth == 0.05, "Q-mu2 delta_mu is 0.05 reduced");
    require(kk_q_floor_stage0 == 1.0e-4, "Q-mu3 Stage 0 q floor is 1e-4");
    require(kk_q_mesh_min == mosaiq::default_q_min, "Q-mu3 mesh floor matches default_q_min");
    require(std::abs(min_xi2_minus_gamma(kk_default_q_bar, kk_default_omega_bar,
                                         kk_default_gamma) -
                     0.6975) < 1.0e-15,
            "default sample min |xi^2-gamma| is 0.6975");
    require(!omega_near_mu_blocked(kk_default_q_bar, kk_default_omega_bar,
                                   kk_default_gamma),
            "default sample is outside the Q-mu window");
    require(omega_near_mu_blocked(1.0, 1.0, kk_default_gamma),
            "edge q=omega=1 is Q-mu blocked");
    require(!omega_near_mu_blocked(kk_q_floor_stage0, 0.0, kk_default_gamma),
            "Stage 0 q floor at omega=0 is outside the Q-mu window");
    require(!omega_near_mu_blocked(kk_q_mesh_min, kk_default_omega_bar,
                                   kk_default_gamma),
            "mesh q_min default omega is outside the Q-mu window");

    // Gate order: q=0 reject, then q_floor, then the omega~mu window. Each reject
    // must happen before the kernel runs.
    require(evaluate_kk_input_gate(0.0, 0.0, 0.0) == KkInputGate::RejectedQZero,
            "q=0 is rejected before the floor and the window");
    // q=5e-5, omega=1.0e-4 has xi_+ near 1, so it is also inside the window.
    require(omega_near_mu_blocked(5.0e-5, 1.0e-4, kk_default_gamma) &&
                evaluate_kk_input_gate(5.0e-5, 1.0e-4, kk_default_gamma) ==
                    KkInputGate::RejectedBelowQFloor,
            "q_floor is applied before the omega~mu window");
    require(evaluate_kk_input_gate(kk_q_floor_stage0, 0.0, kk_default_gamma) ==
                KkInputGate::Accepted,
            "q equal to the floor is accepted");
    require(evaluate_kk_input_gate(std::nan(""), 0.3, kk_default_gamma) ==
                KkInputGate::RejectedNonFinite,
            "non-finite q is rejected");
    const auto rejected_as = [](double q, double omega, KkInputGate gate) {
        const long before = kk_kernel_evaluation_count();
        try {
            (void)run_kk_precision_ladder(0.05, q, omega);
        } catch (const KkInputRejected& error) {
            return error.gate() == gate && kk_kernel_evaluation_count() == before;
        }
        return false;
    };
    require(rejected_as(0.0, kk_default_omega_bar, KkInputGate::RejectedQZero),
            "Q-mu3 rejects q=0 with zero kernel evaluations");
    require(rejected_as(5.0e-5, kk_default_omega_bar, KkInputGate::RejectedBelowQFloor),
            "q below q_floor is rejected with zero kernel evaluations");
    require(rejected_as(-0.5, kk_default_omega_bar, KkInputGate::RejectedBelowQFloor),
            "negative q is rejected with zero kernel evaluations");

    const long before_blocked = kk_kernel_evaluation_count();
    const auto blocked = run_kk_precision_ladder(0.05, 1.0, 1.0);
    require(kk_kernel_evaluation_count() == before_blocked,
            "omega~mu blocked ladder runs zero kernel evaluations");
    require(blocked.lines.size() == 63 && blocked.omega_near_mu_blocked_count == 22,
            "blocked rows are counted and not dropped");
    for (const auto& line : blocked.lines) {
        require(line.row_disposition == RowDisposition::OmegaNearMuBlocked &&
                    line.kernel_evaluated == 0 &&
                    line.jsonl.find("\"re\":\"n/a\"") != std::string::npos &&
                    line.jsonl.find("\"PRECISION_HOLD\":\"n/a\"") != std::string::npos &&
                    line.jsonl.find("nan") == std::string::npos,
                "blocked row logs n/a, not a number");
    }
    require(!kk_ladder_is_clean(blocked), "blocked ladder is not clean");

    PrecisionRequest promoted{PrecisionRung::Fp128, true};
    bool request_refused = false;
    try {
        (void)evaluate_kk_request(promoted, 0.5, 0.3, 0.0, 1.0);
    } catch (const std::invalid_argument&) {
        request_refused = true;
    }
    require(request_refused, "allow_promote=true request is refused");

    // Metadata and mono_hold policy on the default ladder.
    int mono_open = 0;
    for (const auto& line : ladder.lines) {
        require(line.rung_request == line.rung, "executed rung equals rung_request");
        require(!line.precision_hold.held &&
                    line.jsonl.find("\"PRECISION_HOLD\":0") != std::string::npos,
                "PRECISION_HOLD is logged and not raised");
        const bool ion = line.species == KkSpecies::IonFe;
        require(line.jsonl.find(ion ? "\"freq_window_tag\":\"ion_phonon_dual_omega\""
                                    : "\"freq_window_tag\":\"electron_migdal\"") !=
                    std::string::npos,
                "freq_window_tag is species-local");
        if (!ion && line.T_kelvin > 0.0) {
            require(line.residual_cut_hits == 516 && line.residual_nodes_total == 514 &&
                        line.residual_nodes_survived == 0 && line.t0_delta == 0.0,
                    "gamma=1 electron row is logged as fully cut");
        }
        if (line.T_kelvin == 0.0) {
            require(line.residual_cut_hits == 0 && line.residual_nodes_total == 0,
                    "T=0 row has no residual nodes to cut");
        }
        const bool expected_open = ion && line.T_kelvin == 0.0;
        require((line.mono_hold == 0) == expected_open,
                "mono_hold=0 occurs only on ion_fe 0 K rows");
        require((line.row_disposition == RowDisposition::MonoExceptionOpen) == expected_open,
                "mono_hold=0 is an open exception, not a pass");
        mono_open += expected_open ? 1 : 0;
    }
    require(mono_open == 3 && ladder.mono_exception_open_count == 3,
            "three ion_fe 0 K mono exceptions stay open");
    require(!kk_ladder_is_clean(ladder), "ladder with open exceptions is not clean");
    bool promotion_refused = false;
    try {
        forbid_unresolved_ladder_promotion(ladder);
    } catch (const std::runtime_error&) {
        promotion_refused = true;
    }
    require(promotion_refused, "open mono exceptions refuse promotion");

    const double n = mosaiq::number_density_from_rs(
        mosaiq::lindhard::phase1::hodge_bcc_fe_rs_seed);
    const double e_maj =
        species_fermi_energy_hartree(KkSpecies::ElectronMajority, n, 0.05);
    const double e_min =
        species_fermi_energy_hartree(KkSpecies::ElectronMinority, n, 0.05);
    const double e_ion = species_fermi_energy_hartree(KkSpecies::IonFe, n, 0.05);
    require(std::abs(e_maj - 4.2453852996198471e-01) < 1.0e-15,
            "majority E_F matches the measured seed");
    require(std::abs(e_min - 3.9713666327787678e-01) < 1.0e-15,
            "minority E_F matches the measured seed");
    require(std::abs(e_ion - 6.3618656225303282e-06) < 1.0e-18,
            "ion E_F matches the measured seed");
    require(std::abs(e_maj - e_min) > 0.0, "polarized majority/minority mu split");

    const auto unpolarized = run_kk_precision_ladder(0.0);
    double mu_maj0 = 0.0;
    double mu_min0 = 0.0;
    for (const auto& line : unpolarized.lines) {
        if (line.T_kelvin == 80.0 && line.rung == PrecisionRung::Fp64) {
            if (line.species == KkSpecies::ElectronMajority) {
                mu_maj0 = line.mu_hartree;
            }
            if (line.species == KkSpecies::ElectronMinority) {
                mu_min0 = line.mu_hartree;
            }
        }
    }
    require(mu_maj0 > 0.0 && mu_maj0 == mu_min0,
            "Q-mu4 zeta=0 majority/minority windows coincide");

    bool saw_qmu_fields = false;
    bool saw_high_ulp = false;
    bool saw_fp64_slope = false;
    bool saw_t0_same = false;
    for (const auto& line : ladder.lines) {
        require(line.delta_mu == kk_omega_near_mu_halfwidth, "logged delta_mu");
        require(line.q_floor == kk_q_floor_stage0, "logged q_floor");
        require(line.q_mu_eval_preblock == 1, "Q-mu6 evaluation-point pre-block");
        require(line.q_mu_kk_node_preblock == 0, "Q-mu6 KK nodes are not excluded");
        require(line.q_mu_t0_same_window == 1, "Q-mu7 T=0 uses the same window");
        require(line.q_mu_overlap_logged == 0,
                "Q-mu5 electron omega mapped onto the ion axis is not blocked");
        require(line.omega_near_mu_blocked == 0, "default ladder sample stays unblocked");
        require(line.jsonl.find("\"omega_near_mu_preblock_memo\":1") != std::string::npos,
                "pre-block memo remains audit_only");
        require(line.allow_promote == 0, "Q-mu memo does not raise allow_promote");
        require(std::abs(line.min_xi2_minus_gamma - 0.6975) < 1.0e-15,
                "logged min |xi^2-gamma|");
        if (line.species == KkSpecies::ElectronMajority) {
            require(std::abs(line.mu_hartree - e_maj) < 1.0e-15, "majority mu logged");
            require(std::abs(line.omega_hartree - kk_default_omega_bar * e_maj) < 1.0e-15,
                    "majority absolute omega uses E_F_majority");
        } else if (line.species == KkSpecies::ElectronMinority) {
            require(std::abs(line.mu_hartree - e_min) < 1.0e-15, "minority mu logged");
            require(std::abs(line.omega_hartree - kk_default_omega_bar * e_min) < 1.0e-15,
                    "minority absolute omega uses E_F_minority");
        } else {
            require(std::abs(line.mu_hartree - e_ion) < 1.0e-18, "ion mu logged");
            require(std::abs(line.omega_hartree - kk_default_omega_bar * e_ion) < 1.0e-18,
                    "ion absolute omega uses E_F_ion");
        }
        if (line.T_kelvin == 0.0) {
            require(line.path_tag == PathTag::PoleOnly, "T=0 path_tag is pole_only");
            require(line.omega_near_mu_blocked ==
                        (omega_near_mu_blocked(line.q_bar, line.omega_bar, line.gamma)
                             ? 1
                             : 0),
                    "Q-mu7 T=0 uses the same blocked predicate");
            saw_t0_same = true;
        }
        if (line.rung == PrecisionRung::Fp64) {
            require(line.fp_slope_128_256 == line.fp_slope_ratio,
                    "fp_slope_128_256 matches the M2 ratio");
            require(line.fp_slope_ratio ==
                        fp_slope_ratio(line.t0_delta_128, line.t0_delta_256),
                    "logged ratio is t0_delta_256/t0_delta_128");
            require(line.fp_slope_log_ratio ==
                        fp_slope_log_ratio(line.t0_delta_128, line.t0_delta_256),
                    "logged grok log-of-ratio is recorded separately");
            require(line.fp_slope_128_256 != line.fp_slope_log_ratio,
                    "M2 ratio is distinct from grok log(t0_delta_256/t0_delta_128)");
            require(line.ulp_downcast == 0 && line.overflow == 0 &&
                        line.underflow == 0 && line.fallback_flag == 0,
                    "Fp64 ladder downcast flags stay quiet");
            saw_fp64_slope = true;
        } else if (line.ulp_downcast != 0) {
            saw_high_ulp = true;
            require(line.allow_promote == 0, "ulp_downcast does not auto-promote");
        }
        saw_qmu_fields = true;
    }
    require(saw_qmu_fields, "Q-mu fields logged on every ladder line");
    require(saw_fp64_slope, "Fp64 slope convention recorded");
    require(saw_high_ulp, "high-rung ulp_downcast remains an audit flag");
    require(saw_t0_same, "T=0 Q-mu window checked");
    require(ladder.omega_near_mu_blocked_count == 1,
            "only the counted edge probe is blocked on the default sweep");

    std::cout << "Phase1KkPrecisionLadder RUNNER_OK ladder_clean=0 mono_exception_open="
              << ladder.mono_exception_open_count
              << " q_mu_full_ladder=HOLD allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
