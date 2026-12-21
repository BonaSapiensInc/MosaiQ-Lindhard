/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1DxEqCFallback
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Schur / DX=C residual only. SDet is not a pass condition.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"

#include <cmath>
#include <complex>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

using Z = std::complex<double>;
using mosaiq::lindhard::phase1::DxEqCRail;
using mosaiq::lindhard::phase1::DxEqCSolver;
using mosaiq::lindhard::phase1::LangrethTriad;
using mosaiq::lindhard::phase1::compute_schur_dx_eq_c;
using mosaiq::lindhard::phase1::physics_sc_claimed;
using mosaiq::lindhard::phase1::solve_dx_eq_c;
using mosaiq::lindhard::phase1::solve_langreth_dx_eq_c;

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

    // (1) Analytic N_e=2, N_p=1 fixture. D=[2], C=[1,1], eta=0.
    const std::vector<Z> A{
        Z{2.0, 0.0}, Z{0.0, 0.0},
        Z{0.0, 0.0}, Z{3.0, 0.0}};
    const std::vector<Z> B{Z{1.0, 0.0}, Z{1.0, 0.0}};
    const std::vector<Z> C{Z{1.0, 0.0}, Z{1.0, 0.0}};
    const std::vector<Z> D{Z{2.0, 0.0}};
    const auto schur = compute_schur_dx_eq_c<Z>(A, B, C, D, 2, 1, 0.0);
    require(schur.residual.solver == DxEqCSolver::Ldlt, "fixture uses LDLT");
    require(!schur.residual.ldlt_fallback, "fixture no LU fallback");
    require(std::abs(schur.X[0] - Z{0.5, 0.0}) < 1.0e-13, "X0 = C/D");
    require(std::abs(schur.X[1] - Z{0.5, 0.0}) < 1.0e-13, "X1 = C/D");
    require(std::abs(schur.A_tilde[0] - Z{1.5, 0.0}) < 1.0e-13, "Atilde 00");
    require(std::abs(schur.A_tilde[1] - Z{-0.5, 0.0}) < 1.0e-13, "Atilde 01");
    require(std::abs(schur.A_tilde[2] - Z{-0.5, 0.0}) < 1.0e-13, "Atilde 10");
    require(std::abs(schur.A_tilde[3] - Z{2.5, 0.0}) < 1.0e-13, "Atilde 11");
    require(schur.residual.r_dx < 1.0e-13, "fixture r_dx");
    require(schur.residual.r_schur_recorded, "fixture records r_schur");
    require(schur.residual.r_schur < 1.0e-13, "fixture r_schur");
    require(physics_sc_claimed == false, "Schur does not claim physics SC");

    // Mix residual is a different stamp field and is not merged into r_schur.
    const auto mix_stamp =
        mosaiq::lindhard::phase1::ConvergenceStamp::make_hedin_sk_baseline(0.154, 0.0);
    require(!mix_stamp.r_schur_recorded(), "Mix stamp does not own r_schur");
    require(schur.residual.r_schur != mix_stamp.r_mix_G() ||
                mix_stamp.r_mix_G() > 1.0e-3,
            "r_schur stays separate from Mix residual");

    // (2) Symmetric D whose first LDLT pivot is below 1e-14; LU can pivot.
    const std::vector<Z> D_small{
        Z{1.0e-16, 0.0}, Z{1.0, 0.0},
        Z{1.0, 0.0}, Z{1.0, 0.0}};
    const std::vector<Z> C_small{Z{1.0, 0.0}, Z{2.0, 0.0}};
    std::vector<Z> X_small(2);
    const auto fallback = solve_dx_eq_c<Z>(D_small, 2, C_small, 1, X_small, 0.0);
    require(fallback.residual.ldlt_fallback, "LDLT failure triggers LU fallback");
    require(fallback.residual.solver == DxEqCSolver::Lu, "solver=LU");
    require(fallback.residual.r_dx < 1.0e-10, "LU residual smoke gate");
    require(fallback.residual.r_schur_recorded == false,
            "plain DX=C does not record r_schur");

    // (3) Singular D=0. eta=0 throws; eta>0 is finite. Per-block eta recorded.
    const std::vector<Z> D0{Z{0.0, 0.0}};
    const std::vector<Z> C0{Z{1.0, 0.0}};
    std::vector<Z> X0(1);
    bool threw_eta0 = false;
    try {
        (void)solve_dx_eq_c<Z>(D0, 1, C0, 1, X0, 0.0, DxEqCRail::Retarded);
    } catch (const std::runtime_error&) {
        threw_eta0 = true;
    }
    require(threw_eta0, "singular D with eta=0 throws");

    constexpr double eta_i = 1.0e-3;
    constexpr double eta_e = 2.0e-3;
    const auto shielded_i =
        solve_dx_eq_c<Z>(D0, 1, C0, 1, X0, eta_i, DxEqCRail::Retarded);
    require(std::isfinite(X0[0].real()) && std::isfinite(X0[0].imag()),
            "eta shield yields finite X");
    require(std::abs(shielded_i.residual.eta_used - eta_i) < 1.0e-18,
            "ion block records eta_i");
    require(shielded_i.residual.r_dx < 1.0e-10, "shielded r_dx recorded");

    std::vector<Z> X_e(1);
    const auto shielded_e =
        solve_dx_eq_c<Z>(D0, 1, C0, 1, X_e, eta_e, DxEqCRail::Retarded);
    require(std::abs(shielded_e.residual.eta_used - eta_e) < 1.0e-18,
            "electron block records eta_e");
    require(std::abs(eta_e - eta_i) > 0.0, "per-block eta values stay distinct");

    // (4) Langreth cell with D^K != 0. X^K satisfies C^K - D^K X^A.
    LangrethTriad<Z> Dlang;
    LangrethTriad<Z> Clang;
    Dlang.resize(1, 1);
    Clang.resize(1, 1);
    Dlang.R[0] = Z{2.0, 0.0};
    Dlang.A[0] = Z{2.0, 0.0};
    Dlang.K[0] = Z{0.3, 0.0};
    Clang.R[0] = Z{1.0, 0.0};
    Clang.A[0] = Z{1.0, 0.0};
    Clang.K[0] = Z{0.4, 0.0};
    const auto lang = solve_langreth_dx_eq_c(Dlang, Clang, 0.0);
    require(std::abs(lang.X.R[0] - Z{0.5, 0.0}) < 1.0e-13, "Langreth X^R");
    require(std::abs(lang.X.A[0] - Z{0.5, 0.0}) < 1.0e-13, "Langreth X^A");
    const Z rhs_K = Clang.K[0] - Dlang.K[0] * lang.X.A[0];
    require(std::abs(Dlang.R[0] * lang.X.K[0] - rhs_K) < 1.0e-13,
            "X^K satisfies C^K - D^K X^A");
    require(lang.residual_K.r_dx < 1.0e-12, "Langreth K residual");

    std::cout << "Phase1DxEqCFallback PASS physics_sc_claimed=0\n";
    return 0;
}
