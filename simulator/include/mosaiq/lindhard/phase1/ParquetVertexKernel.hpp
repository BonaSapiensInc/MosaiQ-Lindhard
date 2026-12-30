/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 one-point parquet vertex kernel
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Coupled scalar parquet on the named s/t/u bubbles:
 *   F = Lambda + Phi_s + Phi_t + Phi_u
 *   Phi_r = I_r chi_r F
 *   I_r = F - Phi_r
 * The vertex-equation kernel uses the particle-hole irreducible I_t.
 * This is a diagnostic opening of the parquet structure. It is not Q-N1
 * close and not Parquet SC. claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include <cmath>
#include <complex>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

inline constexpr int parquet_one_point_max_iter = 24;
inline constexpr double parquet_one_point_tol = 1.0e-14;
inline constexpr int parquet_higher_order_max_iter = 96;
inline constexpr double parquet_higher_order_tol = 1.0e-16;
inline constexpr int parquet_higher_outer_order = 8;

struct ParquetOnePointInputs {
    std::complex<double> Lambda{};
    std::complex<double> chi_s{};
    std::complex<double> chi_t{};
    std::complex<double> chi_u{};
};

struct ParquetOnePointResult {
    ParquetOnePointInputs inputs{};
    std::complex<double> I_s{};
    std::complex<double> I_t{};
    std::complex<double> I_u{};
    std::complex<double> Phi_s{};
    std::complex<double> Phi_t{};
    std::complex<double> Phi_u{};
    std::complex<double> F{};
    int iterations{0};
    double residual{0.0};
};

[[nodiscard]] inline ParquetOnePointResult solve_one_point_parquet(
    const ParquetOnePointInputs& in,
    int max_iter = parquet_one_point_max_iter,
    double tol = parquet_one_point_tol)
{
    if (max_iter <= 0) {
        throw std::invalid_argument("parquet one-point: max_iter must be positive");
    }
    ParquetOnePointResult out;
    out.inputs = in;
    out.I_s = in.Lambda;
    out.I_t = in.Lambda;
    out.I_u = in.Lambda;

    for (int iter = 0; iter < max_iter; ++iter) {
        const std::complex<double> denom =
            std::complex<double>{1.0, 0.0} - out.I_s * in.chi_s - out.I_t * in.chi_t -
            out.I_u * in.chi_u;
        if (!(std::abs(denom) > 0.0) || !std::isfinite(denom.real()) ||
            !std::isfinite(denom.imag())) {
            throw std::runtime_error("parquet one-point: 1 - sum I chi is singular");
        }
        out.F = in.Lambda / denom;
        out.Phi_s = out.I_s * in.chi_s * out.F;
        out.Phi_t = out.I_t * in.chi_t * out.F;
        out.Phi_u = out.I_u * in.chi_u * out.F;
        const std::complex<double> I_s_new = out.F - out.Phi_s;
        const std::complex<double> I_t_new = out.F - out.Phi_t;
        const std::complex<double> I_u_new = out.F - out.Phi_u;
        out.residual = std::max(std::abs(I_s_new - out.I_s),
                                std::max(std::abs(I_t_new - out.I_t),
                                         std::abs(I_u_new - out.I_u)));
        out.I_s = I_s_new;
        out.I_t = I_t_new;
        out.I_u = I_u_new;
        out.iterations = iter + 1;
        if (!std::isfinite(out.F.real()) || !std::isfinite(out.F.imag()) ||
            !std::isfinite(out.residual)) {
            throw std::runtime_error("parquet one-point produced a non-finite vertex");
        }
        if (out.residual <= tol) {
            break;
        }
    }
    return out;
}

}  // namespace mosaiq::lindhard::phase1
