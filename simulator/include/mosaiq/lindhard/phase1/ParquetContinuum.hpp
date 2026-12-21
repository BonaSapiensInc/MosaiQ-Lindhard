/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 continuum Parquet smoke
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Continuum s/t/u bubbles on Fe jellium. Per-channel DX=C. alpha=1.0.
 * Records algebraic r_schur and r_parquet_axb. r_mix_G stays n/a.
 * No 676 Device Outer loop. physics_sc_claimed=false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/InteractionSmoke.hpp"

#include <complex>
#include <string>

namespace mosaiq::lindhard::phase1 {

inline constexpr double parquet_eta_e_default = 0.0;
inline constexpr double parquet_eta_i_default = 0.0;
inline constexpr double parquet_algebraic_gate = 1.0e-8;

struct ParquetContinuumOptions {
    double zeta_seed{0.05};
    double lambda{1.0};
    double temperature_kelvin{0.0};
    double eta_e{parquet_eta_e_default};
    double eta_i{parquet_eta_i_default};
};

struct ParquetContinuumResult {
    FeJelliumState fe{};
    ParquetContinuumOptions options{};
    std::complex<double> chi_s{};
    std::complex<double> chi_t{};
    std::complex<double> chi_u{};
    std::complex<double> chi_majority{};
    std::complex<double> chi_minority{};
    std::complex<double> chi_ion{};
    std::complex<double> T_s{};
    std::complex<double> T_t{};
    std::complex<double> T_u{};
    double r_schur{0.0};
    double r_parquet_axb{0.0};
    double r_dx_s{0.0};
    double r_dx_t{0.0};
    double r_dx_u{0.0};
    double eta_e{0.0};
    double eta_i{0.0};
    bool r_schur_recorded{false};
    bool ldlt_fallback{false};
    DxEqCSolver solver{DxEqCSolver::None};
    ConvergenceStamp stamp{ConvergenceStamp::make_physics_sc_nonclaim()};
    std::string log_line{};
};

[[nodiscard]] ParquetContinuumResult run_parquet_continuum_smoke(
    const ParquetContinuumOptions& options);

}  // namespace mosaiq::lindhard::phase1
