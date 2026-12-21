/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 M3 Hedin / Parquet smoke driver
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/HedinParquetSmoke.hpp"

#include "mosaiq/lindhard/phase1/KkPrecision.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

HedinParquetSmokeResult run_hedin_parquet_smoke()
{
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 M3 lock breached");
    }

    HedinParquetSmokeResult out;
    HedinLoopOptions lambda0;
    lambda0.zeta_seed = 0.05;
    lambda0.lambda = 0.0;
    out.hedin_lambda0 = run_hedin_sk_baseline(lambda0);

    HedinLoopOptions polarized;
    polarized.zeta_seed = 0.05;
    polarized.lambda = 1.0;
    out.hedin_polarized = run_hedin_sk_baseline(polarized);

    ParquetContinuumOptions parquet;
    parquet.zeta_seed = 0.05;
    parquet.lambda = 1.0;
    out.parquet = run_parquet_continuum_smoke(parquet);

    out.hedin_log = out.hedin_polarized.log_line;
    out.parquet_log = out.parquet.log_line;
    out.labels_separated =
        out.hedin_polarized.stamp.label() == ConvergenceLabel::HedinSkBaseline &&
        out.parquet.stamp.label() == ConvergenceLabel::SmokeOuterParquet &&
        !out.hedin_polarized.stamp.r_schur_recorded() &&
        out.parquet.stamp.r_schur_recorded() &&
        out.hedin_log.find("r_schur=n/a") != std::string::npos &&
        out.parquet_log.find("r_mix_G=n/a") != std::string::npos &&
        out.hedin_log.find("SMOKE_OUTER_PARQUET") == std::string::npos &&
        out.parquet_log.find("HEDIN_SK_BASELINE") == std::string::npos;
    out.lambda0_restored = out.hedin_lambda0.lambda0_restored;
    out.physics_sc_claimed = false;
    out.lindhard_jellium_dual_used = 0;
    out.dualres_reads = 0;

    UnpackedFP256 fallback = encode_binary64_to_fp256(out.hedin_polarized.G.real());
    fallback.flags |= unpacked_flag_fallback;
    const DowncastAudit audit = downcast_fp256_to_fp64(fallback);
    std::complex<double> held_G = out.hedin_polarized.G;
    bool held = false;
    try {
        feed_hedin_g_from_downcast(audit, std::complex<double>{0.0, 0.0}, held_G);
    } catch (const std::runtime_error&) {
        held = true;
    }
    out.precision_hold_blocks_g =
        held && audit.fallback_flag && held_G == out.hedin_polarized.G;
    if (!out.precision_hold_blocks_g) {
        throw std::logic_error(
            "PRECISION_HOLD: fallback_flag must not feed Hedin G");
    }
    return out;
}

}  // namespace mosaiq::lindhard::phase1
