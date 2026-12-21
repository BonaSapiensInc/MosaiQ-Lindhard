/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 spin/charge channel map
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Includes Stage 3 TransverseSpin only. Does not include StructureFactor,
 * ZetaRPA, or Coulomb helpers.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/SpinChannelMap.hpp"

#include "engine/TransverseSpin.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

namespace mosaiq::lindhard::phase1 {

Phase1Field make_phase1_field(std::size_t norb, std::size_t rows, std::size_t cols)
{
    require_phase1_norb(norb);
    if (rows == 0 || cols == 0) {
        throw std::invalid_argument("Phase1Field: empty extents");
    }
    Phase1Field field;
    field.norb = norb;
    field.rows = rows;
    field.cols = cols;
    const std::size_t n = rows * cols * norb * norb;
    field.R.assign(n, std::complex<double>{});
    field.A.assign(n, std::complex<double>{});
    field.K.assign(n, std::complex<double>{});
    return field;
}

std::complex<double> evaluate_phase1_transverse_channel(
    const FeJelliumState& state,
    double q_absolute,
    double delta_exchange)
{
    state.require_physical();
    const auto transverse = mosaiq::make_transverse_spin_state(
        state.n_majority(),
        state.n_minority(),
        delta_exchange,
        0.0);
    return mosaiq::evaluate_transverse_bare_static(transverse, q_absolute);
}

}  // namespace mosaiq::lindhard::phase1
