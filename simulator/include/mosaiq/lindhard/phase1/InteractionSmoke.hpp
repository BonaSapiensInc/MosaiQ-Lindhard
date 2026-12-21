/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 interaction-on / λ=0 smoke
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Continuum Fe jellium smoke. Charge and spin continuation stay separate.
 * Label is HEDIN_SK_BASELINE. physics_sc_claimed remains false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"

#include <complex>
#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr double smoke_charge_coupling = 0.40;
inline constexpr double smoke_spin_coupling = 0.20;
inline constexpr double smoke_q_bar = 0.50;
inline constexpr double smoke_omega_bar = 0.30;

struct InteractionSmokeResult {
    FeJelliumState fe{};
    double lambda{0.0};
    std::complex<double> P{};
    std::complex<double> W_charge{};
    std::complex<double> W_spin{};
    std::complex<double> Sigma{};
    std::complex<double> G0{};
    std::complex<double> G{};
    double charge_scale{0.0};
    double spin_scale{0.0};
    double W_norm{0.0};
    double Sigma_norm{0.0};
    double G_minus_G0_norm{0.0};
    ConvergenceStamp stamp{ConvergenceStamp::make_physics_sc_nonclaim()};
    std::vector<std::string> stage_ledger{};
    std::string log_line{};
};

[[nodiscard]] InteractionSmokeResult run_interaction_on_smoke(
    double zeta_seed,
    double lambda,
    double temperature_kelvin = 0.0);

}  // namespace mosaiq::lindhard::phase1
