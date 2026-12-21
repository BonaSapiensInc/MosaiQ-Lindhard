/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 DX=C contract
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Allowed inverse: linear solve only. LDLT, then LU fallback.
 * Per-block eta shield. Residual r_dx / r_schur stay separate from Mix/SC.
 * No D^{-1}, no (I-K)^{-1}, no log-det / SDet claim APIs.
 * ========================================================================== */

#pragma once

#include "core/LinalgUtils.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr double phase1_pivot_epsilon = 1.0e-14;

enum class DxEqCSolver {
    None,
    Ldlt,
    Lu,
};

enum class DxEqCRail {
    Retarded,
    Advanced,
    Plain,
};

/// Per-block eta. Electron and ion blocks are not forced to one number.
struct DxEqCEtaShield {
    double eta_e{0.0};
    double eta_i{0.0};
};

/// Algebraic residuals. Mix / SC residuals are not stored here.
struct DxEqCResidual {
    double r_dx{0.0};       ///< ||D_reg X - C|| / max(1, ||C||)
    double r_schur{0.0};    ///< Schur AX=B residual when a Schur solve is recorded
    bool r_schur_recorded{false};
    bool ldlt_fallback{false};
    DxEqCSolver solver{DxEqCSolver::None};
    double eta_used{0.0};
};

struct DxEqCSolveResult {
    DxEqCResidual residual{};
};

template<typename T>
[[nodiscard]] inline double frobenius_norm(std::span<const T> values)
{
    long double sum = 0.0L;
    for (const T& value : values) {
        const long double mag = static_cast<long double>(std::abs(value));
        sum += mag * mag;
    }
    return static_cast<double>(std::sqrt(sum));
}

template<typename T>
[[nodiscard]] inline double dx_eq_c_residual(std::span<const T> D,
                                             std::size_t n,
                                             std::span<const T> X,
                                             std::size_t nrhs,
                                             std::span<const T> C)
{
    if (D.size() != n * n || X.size() != n * nrhs || C.size() != n * nrhs) {
        throw std::invalid_argument("DxEqC: residual size mismatch");
    }
    std::vector<T> DX(n * nrhs, T{});
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < nrhs; ++j) {
            T sum{};
            for (std::size_t k = 0; k < n; ++k) {
                sum += D[i * n + k] * X[k * nrhs + j];
            }
            DX[i * nrhs + j] = sum - C[i * nrhs + j];
        }
    }
    const double denom = std::max(1.0, frobenius_norm<T>(C));
    return frobenius_norm<T>(DX) / denom;
}

template<typename Real>
inline void apply_eta_shield(std::span<std::complex<Real>> D,
                             std::size_t n,
                             Real eta,
                             DxEqCRail rail)
{
    if (eta < Real{0}) {
        throw std::invalid_argument("DxEqC: eta must be non-negative");
    }
    if (D.size() != n * n) {
        throw std::invalid_argument("DxEqC: D size mismatch");
    }
    if (eta == Real{0} || rail == DxEqCRail::Plain) {
        return;
    }
    const Real signed_eta = (rail == DxEqCRail::Advanced) ? -eta : eta;
    const std::complex<Real> i_eta{Real{0}, signed_eta};
    for (std::size_t i = 0; i < n; ++i) {
        D[i * n + i] += i_eta;
    }
}

template<typename T>
inline void apply_eta_shield_dispatch(std::span<T> D,
                                      std::size_t n,
                                      double eta,
                                      DxEqCRail rail)
{
    if constexpr (requires(T z) {
                      z.real();
                      z.imag();
                  }) {
        using Real = typename T::value_type;
        apply_eta_shield<Real>(D, n, static_cast<Real>(eta), rail);
    } else if (eta != 0.0) {
        throw std::invalid_argument(
            "DxEqC: eta shield requires a complex block");
    }
}

/// Solve D_reg X = C. Caller buffers are copied; inputs stay intact.
/// On return, X_out holds the solution. Residual r_dx is recorded.
/// r_schur is left unrecorded: Mix/SC residuals are a different stamp.
template<typename T>
[[nodiscard]] DxEqCSolveResult solve_dx_eq_c(std::span<const T> D,
                                             std::size_t n,
                                             std::span<const T> C,
                                             std::size_t nrhs,
                                             std::span<T> X_out,
                                             double eta = 0.0,
                                             DxEqCRail rail = DxEqCRail::Plain)
{
    if (n == 0 || nrhs == 0) {
        throw std::invalid_argument("DxEqC: empty system");
    }
    if (D.size() != n * n || C.size() != n * nrhs || X_out.size() != n * nrhs) {
        throw std::invalid_argument("DxEqC: size mismatch");
    }
    if (eta < 0.0) {
        throw std::invalid_argument("DxEqC: eta must be non-negative");
    }

    std::vector<T> D_reg(D.begin(), D.end());
    apply_eta_shield_dispatch<T>(D_reg, n, eta, rail);

    std::vector<T> D_work = D_reg;
    std::vector<T> X_work(C.begin(), C.end());

    DxEqCSolveResult out;
    out.residual.eta_used = eta;
    out.residual.r_schur_recorded = false;
    out.residual.r_schur = 0.0;

    if (mosaiq::linalg::solve_DX_eq_C(
            std::span<T>{D_work}, n, std::span<T>{X_work}, nrhs, true)) {
        out.residual.solver = DxEqCSolver::Ldlt;
        out.residual.ldlt_fallback = false;
    } else {
        D_work = D_reg;
        X_work.assign(C.begin(), C.end());
        if (!mosaiq::linalg::solve_DX_eq_C(
                std::span<T>{D_work}, n, std::span<T>{X_work}, nrhs, false)) {
            throw std::runtime_error(
                "DxEqC: LDLT and LU both failed; no pseudoinverse");
        }
        out.residual.solver = DxEqCSolver::Lu;
        out.residual.ldlt_fallback = true;
    }

    for (std::size_t i = 0; i < X_out.size(); ++i) {
        X_out[i] = X_work[i];
    }
    out.residual.r_dx =
        dx_eq_c_residual<T>(D_reg, n, X_out, nrhs, C);
    return out;
}

/// Schur Ã = A − B X after D_pp X = C_pe. Records r_schur separately from Mix/SC.
/// Does not compute or return SDet / log-det.
template<typename T>
struct SchurDxEqCResult {
    std::vector<T> X{};
    std::vector<T> A_tilde{};
    DxEqCResidual residual{};
};

template<typename T>
[[nodiscard]] SchurDxEqCResult<T> compute_schur_dx_eq_c(
    std::span<const T> A_ee,
    std::span<const T> B_ep,
    std::span<const T> C_pe,
    std::span<const T> D_pp,
    std::size_t n_e,
    std::size_t n_p,
    double eta_i = 0.0,
    DxEqCRail rail = DxEqCRail::Plain)
{
    if (n_e == 0 || n_p == 0) {
        throw std::invalid_argument("DxEqC Schur: empty block");
    }
    if (A_ee.size() != n_e * n_e || B_ep.size() != n_e * n_p ||
        C_pe.size() != n_p * n_e || D_pp.size() != n_p * n_p) {
        throw std::invalid_argument("DxEqC Schur: size mismatch");
    }

    SchurDxEqCResult<T> out;
    out.X.assign(n_p * n_e, T{});
    out.A_tilde.assign(n_e * n_e, T{});

    const DxEqCSolveResult solved = solve_dx_eq_c<T>(
        D_pp, n_p, C_pe, n_e, std::span<T>{out.X}, eta_i, rail);

    mosaiq::linalg::schur_from_BX<T>(
        n_e, n_p, A_ee, B_ep, std::span<const T>{out.X}, std::span<T>{out.A_tilde});

    out.residual = solved.residual;
    out.residual.r_schur = solved.residual.r_dx;
    out.residual.r_schur_recorded = true;
    return out;
}

/// Owning R/A/K block for a Langreth DX=C smoke cell.
template<typename T>
struct LangrethTriad {
    std::size_t rows{0};
    std::size_t cols{0};
    std::vector<T> R{};
    std::vector<T> A{};
    std::vector<T> K{};

    void resize(std::size_t n_rows, std::size_t n_cols)
    {
        rows = n_rows;
        cols = n_cols;
        const std::size_t n = rows * cols;
        R.assign(n, T{});
        A.assign(n, T{});
        K.assign(n, T{});
    }
};

template<typename T>
struct LangrethSolveResult {
    LangrethTriad<T> X{};
    DxEqCResidual residual_R{};
    DxEqCResidual residual_A{};
    DxEqCResidual residual_K{};
};

/// Langreth DX=C: D^R X^R = C^R, D^A X^A = C^A, D^R X^K = C^K − D^K X^A.
template<typename T>
[[nodiscard]] LangrethSolveResult<T> solve_langreth_dx_eq_c(
    const LangrethTriad<T>& D,
    const LangrethTriad<T>& C,
    double eta = 0.0)
{
    if (D.rows == 0 || D.rows != D.cols || C.rows != D.rows) {
        throw std::invalid_argument("Langreth DxEqC: D must be square");
    }
    const std::size_t n = D.rows;
    const std::size_t nrhs = C.cols;
    if (D.R.size() != n * n || D.A.size() != n * n || D.K.size() != n * n ||
        C.R.size() != n * nrhs || C.A.size() != n * nrhs ||
        C.K.size() != n * nrhs) {
        throw std::invalid_argument("Langreth DxEqC: storage size mismatch");
    }

    LangrethSolveResult<T> out;
    out.X.resize(n, nrhs);

    const auto solved_R = solve_dx_eq_c<T>(
        D.R, n, C.R, nrhs, std::span<T>{out.X.R}, eta, DxEqCRail::Retarded);
    const auto solved_A = solve_dx_eq_c<T>(
        D.A, n, C.A, nrhs, std::span<T>{out.X.A}, eta, DxEqCRail::Advanced);
    out.residual_R = solved_R.residual;
    out.residual_A = solved_A.residual;

    std::vector<T> rhs_K = C.K;
    mosaiq::linalg::gemm(n,
                         nrhs,
                         n,
                         T{-1},
                         std::span<const T>{D.K},
                         std::span<const T>{out.X.A},
                         T{1},
                         std::span<T>{rhs_K});
    const auto solved_K = solve_dx_eq_c<T>(
        D.R, n, rhs_K, nrhs, std::span<T>{out.X.K}, eta, DxEqCRail::Retarded);
    out.residual_K = solved_K.residual;
    return out;
}

}  // namespace mosaiq::lindhard::phase1
