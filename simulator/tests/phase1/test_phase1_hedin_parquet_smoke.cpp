/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1HedinParquetSmoke
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/HedinParquetSmoke.hpp"
#include "mosaiq/lindhard/phase1/ParquetContinuum.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <cmath>
#include <complex>
#include <cstdlib>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

namespace {

using Z = std::complex<double>;
using mosaiq::lindhard::phase1::ConvergenceLabel;
using mosaiq::lindhard::phase1::DxEqCRail;
using mosaiq::lindhard::phase1::DxEqCSolver;
using mosaiq::lindhard::phase1::ParquetContinuumOptions;
using mosaiq::lindhard::phase1::fe_ion_mass_ratio;
using mosaiq::lindhard::phase1::run_parquet_continuum_smoke;
using mosaiq::lindhard::phase1::solve_dx_eq_c;
using mosaiq::lindhard::phase1::hedin_sk_baseline_alpha;
using mosaiq::lindhard::phase1::lindhard_jellium_dual_used;
using mosaiq::lindhard::phase1::parquet_algebraic_gate;
using mosaiq::lindhard::phase1::physics_sc_claimed;
using mosaiq::lindhard::phase1::production_ion_mass_ratio;
using mosaiq::lindhard::phase1::require_smoke_log_firewall;
using mosaiq::lindhard::phase1::run_hedin_parquet_smoke;
using mosaiq::lindhard::phase1::smoke_log_contains_physics_pass;
using mosaiq::lindhard::phase1::smoke_outer_parquet_alpha;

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

    require(mosaiq::ion_mass_ratio == 1836.15267343, "production mass untouched");
    require(production_ion_mass_ratio == 1836.15267343, "Phase 1 records production mass");
    require(fe_ion_mass_ratio > 1.025e5 && fe_ion_mass_ratio < 1.026e5,
            "M_Fe/m_e ≈ 1.0254e5");
    require(lindhard_jellium_dual_used == 0, "dual_used=0");
    require(physics_sc_claimed == false, "global physics_sc_claimed false");

    const auto smoke = run_hedin_parquet_smoke();
    std::cout << smoke.hedin_lambda0.log_line << '\n';
    std::cout << smoke.hedin_log << '\n';
    std::cout << smoke.parquet_log << '\n';
    std::cout << "hedin_r_mix_G=" << smoke.hedin_polarized.r_mix_G
              << " hedin_r_mix_D=" << smoke.hedin_polarized.r_mix_D << '\n';
    std::cout << "parquet_r_schur=" << smoke.parquet.r_schur
              << " parquet_r_axb=" << smoke.parquet.r_parquet_axb << '\n';

    require_smoke_log_firewall(smoke.hedin_lambda0.log_line);
    require_smoke_log_firewall(smoke.hedin_log);
    require_smoke_log_firewall(smoke.parquet_log);
    require(!smoke_log_contains_physics_pass(smoke.hedin_log),
            "Hedin log has no PHYSICS PASS");
    require(!smoke_log_contains_physics_pass(smoke.parquet_log),
            "Parquet log has no PHYSICS PASS");

    require(smoke.hedin_lambda0.stamp.label() == ConvergenceLabel::HedinSkBaseline,
            "lambda=0 Hedin label");
    require(std::abs(smoke.hedin_lambda0.stamp.alpha() - hedin_sk_baseline_alpha) <
                1.0e-15,
            "Hedin alpha=0.35");
    require(smoke.hedin_lambda0.W_norm == 0.0, "lambda=0 W=0");
    require(smoke.hedin_lambda0.Sigma_norm == 0.0, "lambda=0 Sigma=0");
    require(smoke.hedin_lambda0.G_minus_G0_norm == 0.0, "lambda=0 G=G0");
    require(smoke.lambda0_restored, "lambda=0 restoration holds");
    require(!smoke.hedin_lambda0.stamp.r_schur_recorded(),
            "Hedin stamp does not record r_schur");
    require(smoke.hedin_lambda0.log_line.find("r_schur=n/a") != std::string::npos,
            "Hedin log keeps r_schur separate");

    require(smoke.hedin_polarized.stamp.label() == ConvergenceLabel::HedinSkBaseline,
            "polarized Hedin label");
    require(std::abs(smoke.hedin_polarized.stamp.alpha() - 0.35) < 1.0e-15,
            "polarized Hedin alpha=0.35");
    require(smoke.hedin_polarized.iterations == 3, "short Hedin loop is 3 iterations");
    require(std::isfinite(smoke.hedin_polarized.r_mix_G), "Mix r_G finite");
    require(std::isfinite(smoke.hedin_polarized.r_mix_D), "Mix r_D finite");
    require(smoke.hedin_polarized.W_norm > 0.0, "lambda=1 Hedin W is on");
    require(smoke.hedin_polarized.cs_stub_held, "CS tree_level_stub held");
    require(smoke.hedin_polarized.wt_projection_off, "WT projection stays off");
    require(smoke.hedin_polarized.migdal_held, "Migdal K_ep=0 held");
    require(smoke.hedin_polarized.fe.ion_mass_ratio_fe == fe_ion_mass_ratio,
            "Hedin uses Fe mass");
    require(smoke.hedin_polarized.fe.k_f_majority() >
                smoke.hedin_polarized.fe.k_f_minority(),
            "zeta=0.05 splits majority/minority k_F");
    require(!smoke.hedin_polarized.stamp.r_schur_recorded(),
            "polarized Hedin does not record r_schur");
    require(smoke.hedin_log.find("HEDIN_SK_BASELINE") != std::string::npos,
            "Hedin log label");
    require(smoke.hedin_log.find("r_schur=n/a") != std::string::npos,
            "polarized Hedin log keeps r_schur=n/a");
    require(smoke.hedin_log.find("SMOKE_OUTER_PARQUET") == std::string::npos,
            "Hedin log is not cross-labeled");
    require(smoke.hedin_polarized.stamp.physics_sc_claimed() == false,
            "Hedin physics_sc_claimed false");

    require(smoke.parquet.stamp.label() == ConvergenceLabel::SmokeOuterParquet,
            "Parquet label");
    require(std::abs(smoke.parquet.stamp.alpha() - smoke_outer_parquet_alpha) <
                1.0e-15,
            "Parquet alpha=1.0");
    require(smoke.parquet.stamp.r_schur_recorded(), "Parquet records r_schur");
    require(smoke.parquet.r_schur_recorded, "Schur residual recorded");
    require(std::isfinite(smoke.parquet.r_schur), "r_schur finite");
    require(std::isfinite(smoke.parquet.r_parquet_axb), "r_parquet_axb finite");
    require(smoke.parquet.r_schur < parquet_algebraic_gate,
            "algebraic r_schur smoke gate");
    require(smoke.parquet.stamp.algebraic_ok(), "r_schur is algebraic only");
    require(smoke.parquet_log.find("SMOKE_OUTER_PARQUET") != std::string::npos,
            "Parquet log label");
    require(smoke.parquet_log.find("r_mix_G=n/a") != std::string::npos,
            "Parquet log keeps Mix separate");
    require(smoke.parquet_log.find("HEDIN_SK_BASELINE") == std::string::npos,
            "Parquet log is not cross-labeled");
    require(smoke.parquet.stamp.physics_sc_claimed() == false,
            "Parquet physics_sc_claimed false");
    require(smoke.parquet.fe.ion_mass_ratio_fe != mosaiq::ion_mass_ratio,
            "Parquet Fe mass is not hydrogen 1836");
    require(smoke.parquet.eta_e == 0.0 && smoke.parquet.eta_i == 0.0,
            "default per-block eta_e and eta_i are recorded as inputs");

    ParquetContinuumOptions shielded;
    shielded.zeta_seed = 0.05;
    shielded.lambda = 1.0;
    shielded.eta_e = 2.0e-3;
    shielded.eta_i = 1.0e-3;
    const auto parquet_shielded = run_parquet_continuum_smoke(shielded);
    std::cout << parquet_shielded.log_line << '\n';
    require(std::abs(parquet_shielded.eta_e - 2.0e-3) < 1.0e-18,
            "electron block records eta_e");
    require(std::abs(parquet_shielded.eta_i - 1.0e-3) < 1.0e-18,
            "ion block records eta_i");
    require(std::abs(parquet_shielded.eta_e - parquet_shielded.eta_i) > 0.0,
            "per-block eta values stay distinct");
    require(parquet_shielded.stamp.physics_sc_claimed() == false,
            "shielded Parquet physics_sc_claimed false");

    const std::vector<Z> D_small{
        Z{1.0e-16, 0.0}, Z{1.0, 0.0},
        Z{1.0, 0.0}, Z{1.0, 0.0}};
    const std::vector<Z> C_small{Z{1.0, 0.0}, Z{2.0, 0.0}};
    std::vector<Z> X_small(2);
    const auto fallback = solve_dx_eq_c<Z>(D_small, 2, C_small, 1, X_small, 0.0);
    require(fallback.residual.ldlt_fallback, "Parquet DX=C uses LDLT to LU fallback");
    require(fallback.residual.solver == DxEqCSolver::Lu, "fallback solver=LU");
    require(fallback.residual.r_dx < 1.0e-10, "LU residual stays algebraic");

    const std::vector<Z> D0{Z{0.0, 0.0}};
    const std::vector<Z> C0{Z{1.0, 0.0}};
    std::vector<Z> X_i(1);
    std::vector<Z> X_e(1);
    const auto shielded_i =
        solve_dx_eq_c<Z>(D0, 1, C0, 1, X_i, 1.0e-3, DxEqCRail::Retarded);
    const auto shielded_e =
        solve_dx_eq_c<Z>(D0, 1, C0, 1, X_e, 2.0e-3, DxEqCRail::Retarded);
    require(std::isfinite(X_i[0].real()) && std::isfinite(X_e[0].real()),
            "eta shield yields finite X");
    require(std::abs(shielded_i.residual.eta_used - 1.0e-3) < 1.0e-18,
            "ion shield records eta_i");
    require(std::abs(shielded_e.residual.eta_used - 2.0e-3) < 1.0e-18,
            "electron shield records eta_e");
    require(std::isfinite(smoke.parquet.chi_s.real()) &&
                std::isfinite(smoke.parquet.chi_t.real()) &&
                std::isfinite(smoke.parquet.chi_u.real()),
            "continuum s/t/u bubbles are finite");

    require(smoke.labels_separated, "Hedin and Parquet labels stay separated");
    require(smoke.precision_hold_blocks_g,
            "fallback_flag=1 triggers PRECISION_HOLD without feeding G");
    require(smoke.physics_sc_claimed == false, "M3 physics_sc_claimed false");
    require(smoke.lindhard_jellium_dual_used == 0, "M3 dual_used=0");
    require(smoke.dualres_reads == 0, "zero Dual-Res reads");

    bool saw_P = false;
    bool saw_W = false;
    bool saw_Mix = false;
    for (const auto& stage : smoke.hedin_polarized.stage_ledger) {
        saw_P = saw_P || stage == "P";
        saw_W = saw_W || stage == "W";
        saw_Mix = saw_Mix || stage == "Mix";
    }
    require(saw_P && saw_W && saw_Mix, "Hedin stage ledger records P, W, Mix");

    std::cout << "Phase1HedinParquetSmoke PASS physics_sc_claimed=0\n";
    return 0;
}
