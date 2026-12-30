/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 vertex equation on the minimal WTI grid
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Gamma_a = gamma_a + sum_b K_ab G_b G_b Gamma_b
 * K_ab = delta Sigma_a / delta G_b
 * Bare vertex: gamma^0 = 1, gamma_vec = (k + q/2) / m.
 * One-transfer Sigma_a(p) = lambda * G_a(p+q) * W * Gamma_a^0
 * with lattice G_a(p+q) = 1 / (eps_{p+q} - xi(p+q) - Sigma_a(p+q)).
 * Local one-transfer closure keeps the solve on the current minimal nodes.
 * Then K_aa = delta Sigma_a / delta G_a = lambda * W * Gamma_a^0.
 * The vertex-equation solution is the independent Gamma used for R_WTI.
 * Distinguishable ions keep K_ei = 0.
 * The current minimal grid has one (k,q) and one vertex species (majority).
 * G_b G_b is the lattice pair G_b(k) G_b(k+q) from G^{-1} = eps - xi - Sigma.
 * s_0 and epsilon_WTI stay unassigned. claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/WtiGridResidual.hpp"

#include <cmath>
#include <complex>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

struct VertexEquationInputs {
    WtiGridPoint grid{};
    std::complex<double> gamma0{1.0, 0.0};
    WtiMomentum gamma_vec{};
    std::complex<double> K_majority{};
    std::complex<double> G_k{};
    std::complex<double> G_k_plus_q{};
    std::complex<double> G0_k_plus_q{};
    const char* species_a{"electron_majority"};
    const char* species_sum{"electron_majority"};
    const char* kernel_source{"delta_Sigma_over_delta_G_one_transfer"};
    const char* propagator_source{"lattice_G_from_loop_Sigma"};
};

struct VertexEquationResult {
    VertexEquationInputs inputs{};
    std::complex<double> kernel_product{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> residual0{};
    WtiComplexMomentum residual_vec{};
    double abs_residual{0.0};
};

[[nodiscard]] inline WtiMomentum make_bare_spatial_vertex(const WtiGridPoint& grid,
                                                          double mass)
{
    if (!(mass > 0.0)) {
        throw std::invalid_argument("vertex equation: mass must be positive");
    }
    return WtiMomentum{
        (grid.k.x + 0.5 * grid.q.x) / mass,
        (grid.k.y + 0.5 * grid.q.y) / mass,
        (grid.k.z + 0.5 * grid.q.z) / mass};
}

[[nodiscard]] inline std::complex<double> lattice_propagator(
    double epsilon,
    double xi,
    std::complex<double> sigma)
{
    const std::complex<double> ginv = wti_ginv(epsilon, xi, sigma);
    if (!(std::abs(ginv) > 0.0) || !std::isfinite(ginv.real()) ||
        !std::isfinite(ginv.imag())) {
        throw std::runtime_error("vertex equation: lattice G^{-1} is singular");
    }
    const std::complex<double> g = std::complex<double>{1.0, 0.0} / ginv;
    if (!std::isfinite(g.real()) || !std::isfinite(g.imag())) {
        throw std::runtime_error("vertex equation: lattice G is non-finite");
    }
    return g;
}

/// Local fixed point of Sigma = coupling * G, G = 1 / (g0inv - Sigma).
/// The root continuous with coupling -> 0 is selected.
[[nodiscard]] inline std::complex<double> self_consistent_one_transfer_sigma(
    double g0inv,
    std::complex<double> coupling)
{
    if (coupling == std::complex<double>{}) {
        return {};
    }
    const std::complex<double> d{g0inv, 0.0};
    const std::complex<double> disc = std::sqrt(d * d - 4.0 * coupling);
    const std::complex<double> s_plus = 0.5 * (d + disc);
    const std::complex<double> s_minus = 0.5 * (d - disc);
    std::complex<double> sigma = s_plus;
    if (std::abs(s_minus) < std::abs(s_plus) ||
        (std::abs(s_minus) == std::abs(s_plus) && s_minus.imag() > s_plus.imag())) {
        sigma = s_minus;
    }
    if (!std::isfinite(sigma.real()) || !std::isfinite(sigma.imag())) {
        throw std::runtime_error("vertex equation: self-consistent Sigma is non-finite");
    }
    return sigma;
}

/// K_aa = delta Sigma_a(k) / delta G_a(k+q) for
/// Sigma_a(k) = lambda * G_a(k+q) * W * Gamma_a^0.
[[nodiscard]] inline std::complex<double> irreducible_kernel_one_transfer(
    double lambda,
    std::complex<double> W,
    std::complex<double> gamma0)
{
    return lambda * W * gamma0;
}

/// One-transfer kernel with the phonon channel:
/// Sigma_a(k) = lambda * G_a(k+q) * (W * Gamma_a^0 + D * Gamma_ep).
/// On the CS diagnostic path, Gamma_a^0, Gamma_ep, and D may carry the
/// recorded CS dressing. The reported Gamma remains the vertex-equation
/// solution.
[[nodiscard]] inline std::complex<double> irreducible_kernel_one_transfer_phonon(
    double lambda,
    std::complex<double> W,
    std::complex<double> gamma0,
    std::complex<double> D,
    std::complex<double> gamma_ep)
{
    return lambda * (W * gamma0 + D * gamma_ep);
}

[[nodiscard]] inline VertexEquationInputs make_minimum_vertex_inputs(
    const WtiGridPoint& grid,
    std::complex<double> sigma_k,
    std::complex<double> sigma_k_plus_q,
    std::complex<double> W,
    std::complex<double> gamma0_in,
    double lambda,
    std::complex<double> G0_k_plus_q)
{
    VertexEquationInputs in;
    in.grid = grid;
    in.gamma0 = std::complex<double>{1.0, 0.0};
    in.gamma_vec = make_bare_spatial_vertex(grid, wti_electron_mass);
    in.K_majority = irreducible_kernel_one_transfer(lambda, W, gamma0_in);
    const double xi_k = wti_xi(grid.k, wti_electron_mass);
    const double xi_kq = wti_xi(wti_add(grid.k, grid.q), wti_electron_mass);
    in.G_k = lattice_propagator(grid.epsilon, xi_k, sigma_k);
    in.G_k_plus_q =
        lattice_propagator(grid.epsilon + grid.omega, xi_kq, sigma_k_plus_q);
    in.G0_k_plus_q = G0_k_plus_q;
    return in;
}

[[nodiscard]] inline VertexEquationInputs make_minimum_vertex_inputs_from_kernel(
    const WtiGridPoint& grid,
    std::complex<double> sigma_k,
    std::complex<double> sigma_k_plus_q,
    std::complex<double> K_majority,
    std::complex<double> G0_k_plus_q,
    const char* kernel_source)
{
    VertexEquationInputs in;
    in.grid = grid;
    in.gamma0 = std::complex<double>{1.0, 0.0};
    in.gamma_vec = make_bare_spatial_vertex(grid, wti_electron_mass);
    in.K_majority = K_majority;
    in.kernel_source = kernel_source;
    const double xi_k = wti_xi(grid.k, wti_electron_mass);
    const double xi_kq = wti_xi(wti_add(grid.k, grid.q), wti_electron_mass);
    in.G_k = lattice_propagator(grid.epsilon, xi_k, sigma_k);
    in.G_k_plus_q =
        lattice_propagator(grid.epsilon + grid.omega, xi_kq, sigma_k_plus_q);
    in.G0_k_plus_q = G0_k_plus_q;
    return in;
}

/// Higher-order ladder insertion on the same pair G(k) G(k+q):
/// K^{(2)} = K + K (G G) K.
/// The vertex equation itself stays Gamma = gamma + K^{(2)} G G Gamma.
[[nodiscard]] inline std::complex<double> higher_order_vertex_kernel(
    std::complex<double> K,
    std::complex<double> G_k,
    std::complex<double> G_k_plus_q)
{
    return K + K * (G_k * G_k_plus_q) * K;
}

/// One-point majority reduction of Gamma = gamma + K G G Gamma.
[[nodiscard]] inline VertexEquationResult solve_minimum_vertex_equation(
    const VertexEquationInputs& in)
{
    VertexEquationResult out;
    out.inputs = in;
    out.kernel_product = in.K_majority * in.G_k * in.G_k_plus_q;
    const std::complex<double> denom =
        std::complex<double>{1.0, 0.0} - out.kernel_product;
    if (!(std::abs(denom) > 0.0) || !std::isfinite(denom.real()) ||
        !std::isfinite(denom.imag())) {
        throw std::runtime_error("vertex equation: 1 - K G G is singular");
    }
    out.Gamma0 = in.gamma0 / denom;
    out.Gamma_vec = WtiComplexMomentum{
        std::complex<double>{in.gamma_vec.x, 0.0} / denom,
        std::complex<double>{in.gamma_vec.y, 0.0} / denom,
        std::complex<double>{in.gamma_vec.z, 0.0} / denom};
    const WtiComplexMomentum gamma_c = wti_complex_momentum(in.gamma_vec);
    out.residual0 = out.Gamma0 - in.gamma0 - out.kernel_product * out.Gamma0;
    out.residual_vec = WtiComplexMomentum{
        out.Gamma_vec.x - gamma_c.x - out.kernel_product * out.Gamma_vec.x,
        out.Gamma_vec.y - gamma_c.y - out.kernel_product * out.Gamma_vec.y,
        out.Gamma_vec.z - gamma_c.z - out.kernel_product * out.Gamma_vec.z};
    out.abs_residual = std::max(
        std::abs(out.residual0),
        std::max(std::abs(out.residual_vec.x),
                 std::max(std::abs(out.residual_vec.y),
                          std::abs(out.residual_vec.z))));
    if (!std::isfinite(out.Gamma0.real()) || !std::isfinite(out.Gamma0.imag()) ||
        !std::isfinite(out.abs_residual)) {
        throw std::runtime_error("vertex equation produced a non-finite vertex");
    }
    return out;
}

}  // namespace mosaiq::lindhard::phase1
