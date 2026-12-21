/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 spin/charge channel map
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Transverse evaluation uses the Stage 3 bubble only.
 * Charge-only helpers (coulomb_potentials_rational, evaluate_zeta_rpa_matrix)
 * are not part of this path.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/TriadSpan.hpp"

#include <complex>
#include <cstddef>
#include <vector>

namespace mosaiq::lindhard::phase1 {

struct Phase1Field {
    std::size_t norb{phase1_default_norb};
    std::size_t rows{1};
    std::size_t cols{1};
    std::vector<std::complex<double>> R{};
    std::vector<std::complex<double>> A{};
    std::vector<std::complex<double>> K{};
};

[[nodiscard]] Phase1Field make_phase1_field(std::size_t norb,
                                            std::size_t rows = 1,
                                            std::size_t cols = 1);

/// Transverse bare bubble on the Phase 1 Fe state. Does not call charge RPA.
[[nodiscard]] std::complex<double> evaluate_phase1_transverse_channel(
    const FeJelliumState& state,
    double q_absolute,
    double delta_exchange);

/// Isolation probe: the Phase 1 transverse path does not invoke charge RPA.
[[nodiscard]] constexpr bool transverse_path_invokes_charge_rpa() noexcept
{
    return false;
}

}  // namespace mosaiq::lindhard::phase1
