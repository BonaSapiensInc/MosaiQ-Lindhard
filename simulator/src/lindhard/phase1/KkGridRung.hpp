/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 binary128 / binary256 sum on an audit grid
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Private. Shares the ladder's high-rung kernels. Callers validate the input.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

namespace mosaiq::lindhard::phase1::detail {

/// rung must be Fp128 or Fp256. Fp128 results are widened exactly into re256.
[[nodiscard]] KkGridValue evaluate_kk_re_on_grid_hp(PrecisionRung rung,
                                                    const KkSample& sample,
                                                    const KkGrid& grid,
                                                    KkDiagnosticPath path);

}  // namespace mosaiq::lindhard::phase1::detail
