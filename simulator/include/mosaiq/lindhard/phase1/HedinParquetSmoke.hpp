/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 M3 Hedin / Parquet smoke driver
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Runs the alpha=0.35 Hedin baseline and the alpha=1.0 Parquet smoke on the
 * Fe jellium context. Labels and residuals stay separated.
 * physics_sc_claimed remains false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/HedinLoop.hpp"
#include "mosaiq/lindhard/phase1/ParquetContinuum.hpp"

#include <string>

namespace mosaiq::lindhard::phase1 {

struct HedinParquetSmokeResult {
    HedinLoopResult hedin_lambda0{};
    HedinLoopResult hedin_polarized{};
    ParquetContinuumResult parquet{};
    bool labels_separated{false};
    bool lambda0_restored{false};
    bool precision_hold_blocks_g{false};
    bool physics_sc_claimed{false};
    int lindhard_jellium_dual_used{0};
    int dualres_reads{0};
    std::string hedin_log{};
    std::string parquet_log{};
};

[[nodiscard]] HedinParquetSmokeResult run_hedin_parquet_smoke();

}  // namespace mosaiq::lindhard::phase1
