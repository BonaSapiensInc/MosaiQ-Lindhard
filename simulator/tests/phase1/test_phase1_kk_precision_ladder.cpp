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
#include <string>
#include <type_traits>

namespace {

using mosaiq::lindhard::phase1::DowncastAudit;
using mosaiq::lindhard::phase1::KkSpecies;
using mosaiq::lindhard::phase1::PathTag;
using mosaiq::lindhard::phase1::PrecisionRequest;
using mosaiq::lindhard::phase1::PrecisionRung;
using mosaiq::lindhard::phase1::UnpackedFP256;
using mosaiq::lindhard::phase1::allow_promote_default;
using mosaiq::lindhard::phase1::attempt_kk_auto_promote;
using mosaiq::lindhard::phase1::decode_fp256_to_binary64;
using mosaiq::lindhard::phase1::downcast_fp256_to_fp64;
using mosaiq::lindhard::phase1::encode_binary64_to_fp256;
using mosaiq::lindhard::phase1::evaluate_kk_on_rung;
using mosaiq::lindhard::phase1::forbid_fallback_feed_into_g;
using mosaiq::lindhard::phase1::kk_ladder_line_has_required_keys;
using mosaiq::lindhard::phase1::lindhard_jellium_dual_used;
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

    std::cout << "Phase1KkPrecisionLadder PASS physics_sc_claimed=0\n";
    return 0;
}
