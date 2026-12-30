/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 numerical WTI residual on a minimal grid
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * R_WTI(k,q) = omega * Gamma^0 - q · Gamma_vec - [G^{-1}(k+q) - G^{-1}(k)]
 * G_a^{-1}(k) = epsilon - xi_a(k) - Sigma_a(k)
 * xi_a(k) = |k|^2 / (2 m), electron m = 1.
 * Sigma(k) and Sigma(k+q) and the Gamma components are inputs from the loop.
 * This header does not insert a bare spatial vertex.
 * Spatial Gamma may be complex after the vertex equation.
 * s_0 and epsilon_WTI are unassigned. r_WTI is not computed.
 * K_ep, CS flow, Moriya, and Keldysh are not used.
 * claim: plausibility_only. physics_sc_claimed=false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <cmath>
#include <complex>
#include <stdexcept>
#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr double wti_electron_mass = 1.0;
inline constexpr double wti_k_bar = 1.0;
inline constexpr double wti_epsilon_bar = 1.0;
inline constexpr double wti_qbar_floor = 1.0e-4;
inline constexpr double wti_omega_bar = 0.0;

struct WtiMomentum {
    double x{0.0};
    double y{0.0};
    double z{0.0};
};

/// Dressed spatial vertex components. Bare gamma_vec stays real.
struct WtiComplexMomentum {
    std::complex<double> x{};
    std::complex<double> y{};
    std::complex<double> z{};
};

struct WtiGridPoint {
    WtiMomentum k{};
    double epsilon{0.0};
    WtiMomentum q{};
    double omega{0.0};
};

struct WtiPointResidual {
    WtiGridPoint grid{};
    double xi_k{0.0};
    double xi_k_plus_q{0.0};
    std::complex<double> sigma_k{};
    std::complex<double> sigma_k_plus_q{};
    std::complex<double> ginv_k{};
    std::complex<double> ginv_k_plus_q{};
    std::complex<double> gamma0{};
    WtiComplexMomentum gamma_vec{};
    std::complex<double> residual{};
    double abs_residual{0.0};
};

struct WtiGridRecord {
    FeJelliumState fe{};
    double k_f{0.0};
    double e_f{0.0};
    std::string vertex_source{};
    std::string sigma_source{};
    std::vector<WtiPointResidual> points{};
    double max_abs_residual{0.0};
    bool r_wti_defined{false};
    const char* r_wti_status{"undefined_s0_unassigned"};
    const char* s0_status{"unassigned"};
    const char* epsilon_wti_status{"unassigned"};
    bool physics_sc_claimed_flag{physics_sc_claimed};
};

[[nodiscard]] inline double wti_dot(WtiMomentum a, WtiMomentum b) noexcept
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

[[nodiscard]] inline std::complex<double> wti_dot(WtiMomentum a,
                                                 WtiComplexMomentum b) noexcept
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

[[nodiscard]] inline WtiComplexMomentum wti_complex_momentum(WtiMomentum v) noexcept
{
    return WtiComplexMomentum{
        std::complex<double>{v.x, 0.0},
        std::complex<double>{v.y, 0.0},
        std::complex<double>{v.z, 0.0}};
}

[[nodiscard]] inline WtiMomentum wti_add(WtiMomentum a, WtiMomentum b) noexcept
{
    return WtiMomentum{a.x + b.x, a.y + b.y, a.z + b.z};
}

[[nodiscard]] inline double wti_xi(WtiMomentum k, double mass)
{
    if (!(mass > 0.0)) {
        throw std::invalid_argument("WTI grid: mass must be positive");
    }
    return wti_dot(k, k) / (2.0 * mass);
}

[[nodiscard]] inline std::complex<double> wti_ginv(double epsilon,
                                                  double xi,
                                                  std::complex<double> sigma)
{
    return std::complex<double>{epsilon - xi, 0.0} - sigma;
}

[[nodiscard]] inline WtiGridPoint make_minimum_wti_grid(double k_f, double e_f)
{
    if (!(k_f > 0.0) || !(e_f > 0.0)) {
        throw std::invalid_argument("WTI grid: k_F and E_F must be positive");
    }
    WtiGridPoint grid;
    grid.k = WtiMomentum{wti_k_bar * k_f, 0.0, 0.0};
    grid.epsilon = wti_epsilon_bar * e_f;
    grid.q = WtiMomentum{wti_qbar_floor * k_f, 0.0, 0.0};
    grid.omega = wti_omega_bar * e_f;
    return grid;
}

inline constexpr double wti_small_k_bar[] = {0.90, 1.00, 1.10};
inline constexpr double wti_small_q_bar[] = {1.0e-4, 5.0e-4, 1.0e-3};
inline constexpr int wti_small_k_count = 3;
inline constexpr int wti_small_q_count = 3;

/// Minimal expansion: three on-shell k points and three q values at or above
/// q_floor. q=0 stays excluded. k+q is formed exactly, without interpolation.
[[nodiscard]] inline std::vector<WtiGridPoint> make_small_wti_grid(double k_f,
                                                                  double e_f)
{
    if (!(k_f > 0.0) || !(e_f > 0.0)) {
        throw std::invalid_argument("WTI grid: k_F and E_F must be positive");
    }
    std::vector<WtiGridPoint> grid;
    grid.reserve(static_cast<std::size_t>(wti_small_k_count * wti_small_q_count));
    for (int iq = 0; iq < wti_small_q_count; ++iq) {
        if (!(wti_small_q_bar[iq] >= wti_qbar_floor)) {
            throw std::logic_error("WTI small grid: q below the floor");
        }
        for (int ik = 0; ik < wti_small_k_count; ++ik) {
            WtiGridPoint point;
            point.k = WtiMomentum{wti_small_k_bar[ik] * k_f, 0.0, 0.0};
            point.epsilon = wti_xi(point.k, wti_electron_mass);
            point.q = WtiMomentum{wti_small_q_bar[iq] * k_f, 0.0, 0.0};
            point.omega = 0.0;
            if (!(point.q.x > 0.0)) {
                throw std::logic_error("WTI small grid rejected a non-positive q");
            }
            grid.push_back(point);
        }
    }
    return grid;
}

[[nodiscard]] inline WtiPointResidual evaluate_wti_point(
    const WtiGridPoint& grid,
    std::complex<double> sigma_k,
    std::complex<double> sigma_k_plus_q,
    std::complex<double> gamma0,
    WtiComplexMomentum gamma_vec)
{
    WtiPointResidual point;
    point.grid = grid;
    point.xi_k = wti_xi(grid.k, wti_electron_mass);
    point.xi_k_plus_q =
        wti_xi(wti_add(grid.k, grid.q), wti_electron_mass);
    point.sigma_k = sigma_k;
    point.sigma_k_plus_q = sigma_k_plus_q;
    point.ginv_k = wti_ginv(grid.epsilon, point.xi_k, sigma_k);
    point.ginv_k_plus_q = wti_ginv(grid.epsilon + grid.omega,
                                   point.xi_k_plus_q,
                                   sigma_k_plus_q);
    point.gamma0 = gamma0;
    point.gamma_vec = gamma_vec;
    const std::complex<double> vertex_contraction =
        grid.omega * gamma0 - wti_dot(grid.q, gamma_vec);
    point.residual =
        vertex_contraction - (point.ginv_k_plus_q - point.ginv_k);
    point.abs_residual = std::abs(point.residual);
    if (!std::isfinite(point.abs_residual) ||
        !std::isfinite(point.residual.real()) ||
        !std::isfinite(point.residual.imag())) {
        throw std::runtime_error("WTI residual is non-finite");
    }
    return point;
}

[[nodiscard]] inline WtiGridRecord evaluate_minimum_wti_grid(
    const FeJelliumState& fe,
    std::complex<double> sigma_k,
    std::complex<double> sigma_k_plus_q,
    std::complex<double> gamma0,
    WtiComplexMomentum gamma_vec,
    const char* vertex_source,
    const char* sigma_source)
{
    if (physics_sc_claimed) {
        throw std::logic_error("WTI grid refuses a physics claim");
    }
    fe.require_physical();
    WtiGridRecord record;
    record.fe = fe;
    record.k_f = fe.k_f_majority();
    record.e_f = 0.5 * record.k_f * record.k_f;
    record.vertex_source = vertex_source;
    record.sigma_source = sigma_source;
    const WtiGridPoint grid = make_minimum_wti_grid(record.k_f, record.e_f);
    record.points.push_back(evaluate_wti_point(
        grid, sigma_k, sigma_k_plus_q, gamma0, gamma_vec));
    record.max_abs_residual = record.points.front().abs_residual;
    record.r_wti_defined = false;
    return record;
}

}  // namespace mosaiq::lindhard::phase1
