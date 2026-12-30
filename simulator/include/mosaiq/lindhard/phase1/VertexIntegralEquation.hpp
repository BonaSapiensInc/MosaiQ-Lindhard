/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 integral vertex equation
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Gamma_a(k,q) = gamma_a + sum_b int K_ab(k,k';q) G_b(k') G_b(k'+q) Gamma_b(k',q) dk'
 * Single-point contraction is not used. The momentum integral is
 * int d^3k' / (2 pi)^3 on a Gauss-Legendre (k, mu) grid.
 * Frequency stays on the static slice epsilon = E_F, omega = 0.
 * K remains the existing scalar parquet+CS+phonon kernel.
 * s_0 and epsilon_WTI stay unassigned. claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "core/LinalgUtils.hpp"
#include "core/SincQuadrature.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/VertexEquation.hpp"

#include <cmath>
#include <complex>
#include <numbers>
#include <span>
#include <stdexcept>
#include <vector>

namespace mosaiq::lindhard::phase1 {

struct VertexIntegralNode {
    double k{0.0};
    double mu{0.0};
    double weight{0.0};
    WtiMomentum momentum{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> G_k{};
    std::complex<double> G_k_plus_q{};
};

struct VertexIntegralSolveResult {
    std::vector<VertexIntegralNode> nodes{};
    std::complex<double> K{};
    std::complex<double> pair_integral{};
    std::complex<double> source0{};
    WtiComplexMomentum source_vec{};
    std::complex<double> denom{};
    int n_k{0};
    int n_mu{0};
    double k_cut{0.0};
    double epsilon{0.0};
    WtiMomentum q{};
};

inline void gauss_legendre_nodes(int n,
                                               std::vector<double>& nodes,
                                               std::vector<double>& weights)
{
    if (n <= 0) {
        throw std::invalid_argument("Gauss-Legendre: node count must be positive");
    }
    nodes.assign(static_cast<std::size_t>(n), 0.0);
    weights.assign(static_cast<std::size_t>(n), 0.0);
    const int half = (n + 1) / 2;
    for (int i = 0; i < half; ++i) {
        double z = std::cos(std::numbers::pi * (static_cast<double>(i) + 0.75) /
                            (static_cast<double>(n) + 0.5));
        double pp = 0.0;
        for (int iter = 0; iter < 64; ++iter) {
            double p1 = 1.0;
            double p2 = 0.0;
            for (int j = 1; j <= n; ++j) {
                const double p3 = p2;
                p2 = p1;
                p1 = ((2.0 * static_cast<double>(j) - 1.0) * z * p2 -
                      (static_cast<double>(j) - 1.0) * p3) /
                     static_cast<double>(j);
            }
            pp = static_cast<double>(n) * (z * p1 - p2) / (z * z - 1.0);
            const double z_next = z - p1 / pp;
            if (std::abs(z_next - z) <= 1.0e-15) {
                z = z_next;
                break;
            }
            z = z_next;
        }
        const double weight = 2.0 / ((1.0 - z * z) * pp * pp);
        nodes[static_cast<std::size_t>(i)] = -z;
        nodes[static_cast<std::size_t>(n - 1 - i)] = z;
        weights[static_cast<std::size_t>(i)] = weight;
        weights[static_cast<std::size_t>(n - 1 - i)] = weight;
    }
}

[[nodiscard]] inline std::vector<VertexIntegralNode> make_momentum_quadrature(
    int n_k,
    int n_mu,
    double k_cut)
{
    if (!(k_cut > 0.0)) {
        throw std::invalid_argument("vertex integral: k_cut must be positive");
    }
    std::vector<double> k_nodes;
    std::vector<double> k_weights;
    std::vector<double> mu_nodes;
    std::vector<double> mu_weights;
    gauss_legendre_nodes(n_k, k_nodes, k_weights);
    gauss_legendre_nodes(n_mu, mu_nodes, mu_weights);

    const double measure = 1.0 / (4.0 * std::numbers::pi * std::numbers::pi);
    std::vector<VertexIntegralNode> nodes;
    nodes.reserve(static_cast<std::size_t>(n_k * n_mu));
    for (int ik = 0; ik < n_k; ++ik) {
        const double k = 0.5 * k_cut * (k_nodes[static_cast<std::size_t>(ik)] + 1.0);
        const double wk = 0.5 * k_cut * k_weights[static_cast<std::size_t>(ik)];
        for (int imu = 0; imu < n_mu; ++imu) {
            const double mu = mu_nodes[static_cast<std::size_t>(imu)];
            const double wmu = mu_weights[static_cast<std::size_t>(imu)];
            const double transverse = k * std::sqrt(std::max(0.0, 1.0 - mu * mu));
            VertexIntegralNode node;
            node.k = k;
            node.mu = mu;
            node.weight = measure * k * k * wk * wmu;
            node.momentum = WtiMomentum{k * mu, transverse, 0.0};
            nodes.push_back(node);
        }
    }
    return nodes;
}

/// Radial map and weights are the existing GV sinc rule:
/// x = asinh(exp(kh)), weight = dx/d(kh), h = sqrt(7 pi / N).
/// The angular interval uses the same sinc step with mu = tanh(s).
[[nodiscard]] inline std::vector<VertexIntegralNode> make_sinc_momentum_quadrature(
    std::size_t half_nodes,
    double k_scale)
{
    if (half_nodes == 0 || !(k_scale > 0.0)) {
        throw std::invalid_argument("sinc momentum quadrature: invalid nodes or scale");
    }
    mosaiq::SincQuadratureParams<> params;
    params.half_nodes = half_nodes;
    const double h = params.step();
    const mosaiq::SincQuadrature<> radial(params);
    const double measure = 1.0 / (4.0 * std::numbers::pi * std::numbers::pi);
    const long extent = static_cast<long>(half_nodes);
    std::vector<VertexIntegralNode> nodes;
    nodes.reserve(static_cast<std::size_t>((2 * extent + 1) * (2 * extent + 1)));
    for (long ik = -extent; ik <= extent; ++ik) {
        const mosaiq::SincSample<> sample = radial.sample_at(ik);
        const double k = k_scale * sample.x;
        const double wk = k_scale * sample.weight * h;
        for (long imu = -extent; imu <= extent; ++imu) {
            const double s = h * static_cast<double>(imu);
            const double mu = std::tanh(s);
            const double wmu = h * (1.0 - mu * mu);
            const double transverse = k * std::sqrt(std::max(0.0, 1.0 - mu * mu));
            VertexIntegralNode node;
            node.k = k;
            node.mu = mu;
            node.weight = measure * k * k * wk * wmu;
            node.momentum = WtiMomentum{k * mu, transverse, 0.0};
            nodes.push_back(node);
        }
    }
    return nodes;
}

[[nodiscard]] inline double sinc_momentum_map_relative_error(std::size_t half_nodes,
                                                            double k_scale)
{
    const auto nodes = make_sinc_momentum_quadrature(half_nodes, k_scale);
    double sum = 0.0;
    for (const VertexIntegralNode& node : nodes) {
        const double scaled = node.k / k_scale;
        sum += node.weight * std::exp(-scaled * scaled);
    }
    const double analytic =
        (k_scale * k_scale * k_scale) /
        (8.0 * std::pow(std::numbers::pi, 1.5));
    return std::abs(sum - analytic) / analytic;
}

inline void dress_integral_nodes(std::vector<VertexIntegralNode>& nodes,
                                 double epsilon,
                                 WtiMomentum q,
                                 std::complex<double> coupling,
                                 double omega = 0.0)
{
    for (VertexIntegralNode& node : nodes) {
        const WtiMomentum k_plus_q = wti_add(node.momentum, q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, q);
        const double g0inv_k_plus_q =
            (epsilon + omega) - wti_xi(k_plus_q, wti_electron_mass);
        const double g0inv_k_plus_2q =
            (epsilon + 2.0 * omega) - wti_xi(k_plus_2q, wti_electron_mass);
        node.Sigma_k =
            self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
        node.Sigma_k_plus_q =
            self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
        node.G_k = lattice_propagator(
            epsilon, wti_xi(node.momentum, wti_electron_mass), node.Sigma_k);
        node.G_k_plus_q = lattice_propagator(
            epsilon + omega,
            wti_xi(k_plus_q, wti_electron_mass),
            node.Sigma_k_plus_q);
    }
}

[[nodiscard]] inline std::complex<double> integral_pair_weight(
    const std::vector<VertexIntegralNode>& nodes)
{
    std::complex<double> pair{};
    for (const VertexIntegralNode& node : nodes) {
        pair += node.weight * node.G_k * node.G_k_plus_q;
    }
    return pair;
}

[[nodiscard]] inline std::complex<double> integral_higher_order_kernel(
    std::complex<double> K_first,
    std::complex<double> pair_integral)
{
    return K_first + K_first * pair_integral * K_first;
}

[[nodiscard]] inline VertexIntegralSolveResult solve_integral_vertex_equation(
    std::vector<VertexIntegralNode> nodes,
    std::complex<double> K,
    double epsilon,
    WtiMomentum q,
    int n_k,
    int n_mu,
    double k_cut)
{
    VertexIntegralSolveResult solved;
    solved.nodes = std::move(nodes);
    solved.K = K;
    solved.n_k = n_k;
    solved.n_mu = n_mu;
    solved.k_cut = k_cut;
    solved.epsilon = epsilon;
    solved.q = q;
    solved.pair_integral = integral_pair_weight(solved.nodes);

    std::complex<double> bare0{};
    WtiComplexMomentum bare_vec{};
    for (const VertexIntegralNode& node : solved.nodes) {
        WtiGridPoint grid;
        grid.k = node.momentum;
        grid.epsilon = epsilon;
        grid.q = q;
        grid.omega = 0.0;
        const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
        const std::complex<double> pair =
            node.weight * node.G_k * node.G_k_plus_q;
        bare0 += pair;
        bare_vec.x += pair * bare.x;
        bare_vec.y += pair * bare.y;
        bare_vec.z += pair * bare.z;
    }
    solved.denom = std::complex<double>{1.0, 0.0} - K * solved.pair_integral;
    if (!(std::abs(solved.denom) > 0.0) || !std::isfinite(solved.denom.real()) ||
        !std::isfinite(solved.denom.imag())) {
        throw std::runtime_error("integral vertex equation is singular");
    }
    solved.source0 = bare0 / solved.denom;
    solved.source_vec = WtiComplexMomentum{
        bare_vec.x / solved.denom,
        bare_vec.y / solved.denom,
        bare_vec.z / solved.denom};
    (void)bare0;
    return solved;
}

inline void integral_vertex_at(const VertexIntegralSolveResult& solved,
                               const WtiGridPoint& grid,
                               std::complex<double>& Gamma0,
                               WtiComplexMomentum& Gamma_vec)
{
    const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
    Gamma0 = std::complex<double>{1.0, 0.0} + solved.K * solved.source0;
    Gamma_vec = WtiComplexMomentum{
        std::complex<double>{bare.x, 0.0} + solved.K * solved.source_vec.x,
        std::complex<double>{bare.y, 0.0} + solved.K * solved.source_vec.y,
        std::complex<double>{bare.z, 0.0} + solved.K * solved.source_vec.z};
}

/// Separable momentum kernel used by the stage-1 shape loop:
/// K(k,k';q) = I_t * phi(k) * phi(k') + K_phonon.
/// phi = 1 recovers the previous scalar kernel. K_phonon stays the frozen scalar.
[[nodiscard]] inline std::complex<double> momentum_kernel_value(
    std::complex<double> I_t,
    std::complex<double> K_phonon,
    std::complex<double> phi_k,
    std::complex<double> phi_kp)
{
    return I_t * phi_k * phi_kp + K_phonon;
}

inline void dress_integral_nodes_diagonal_kernel(
    std::vector<VertexIntegralNode>& nodes,
    const std::vector<std::complex<double>>& phi,
    double epsilon,
    WtiMomentum q,
    std::complex<double> I_t,
    std::complex<double> K_phonon,
    double omega = 0.0)
{
    if (phi.size() != nodes.size()) {
        throw std::invalid_argument("momentum kernel: phi size mismatch");
    }
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        VertexIntegralNode& node = nodes[i];
        const std::complex<double> coupling =
            momentum_kernel_value(I_t, K_phonon, phi[i], phi[i]);
        const WtiMomentum k_plus_q = wti_add(node.momentum, q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, q);
        const double g0inv_k_plus_q =
            (epsilon + omega) - wti_xi(k_plus_q, wti_electron_mass);
        const double g0inv_k_plus_2q =
            (epsilon + 2.0 * omega) - wti_xi(k_plus_2q, wti_electron_mass);
        node.Sigma_k =
            self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
        node.Sigma_k_plus_q =
            self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
        node.G_k = lattice_propagator(
            epsilon, wti_xi(node.momentum, wti_electron_mass), node.Sigma_k);
        node.G_k_plus_q = lattice_propagator(
            epsilon + omega,
            wti_xi(k_plus_q, wti_electron_mass),
            node.Sigma_k_plus_q);
    }
}

struct VertexMomentumKernelSolveResult {
    std::vector<VertexIntegralNode> nodes{};
    std::vector<std::complex<double>> phi{};
    std::complex<double> I_t{};
    std::complex<double> K_phonon{};
    std::complex<double> pair_integral{};
    std::complex<double> kernel_pair_at_k{};
    std::complex<double> moment_pair{};
    std::complex<double> moment_pair_phi{};
    std::complex<double> moment_pair_phi2{};
    std::complex<double> source0{};
    std::complex<double> source0_phi{};
    WtiComplexMomentum source_vec{};
    WtiComplexMomentum source_vec_phi{};
    double r_dx{0.0};
    double epsilon{0.0};
    WtiMomentum q{};
};

[[nodiscard]] inline VertexMomentumKernelSolveResult solve_integral_vertex_momentum_kernel(
    std::vector<VertexIntegralNode> nodes,
    std::vector<std::complex<double>> phi,
    std::complex<double> I_t,
    std::complex<double> K_phonon,
    double epsilon,
    WtiMomentum q,
    std::complex<double> phi_at_k)
{
    if (phi.size() != nodes.size() || nodes.empty()) {
        throw std::invalid_argument("momentum kernel: node/phi size mismatch");
    }
    VertexMomentumKernelSolveResult solved;
    solved.nodes = std::move(nodes);
    solved.phi = std::move(phi);
    solved.I_t = I_t;
    solved.K_phonon = K_phonon;
    solved.epsilon = epsilon;
    solved.q = q;

    std::complex<double> bare0{};
    std::complex<double> bare0_phi{};
    WtiComplexMomentum bare_vec{};
    WtiComplexMomentum bare_vec_phi{};
    for (std::size_t i = 0; i < solved.nodes.size(); ++i) {
        const VertexIntegralNode& node = solved.nodes[i];
        WtiGridPoint grid;
        grid.k = node.momentum;
        grid.epsilon = epsilon;
        grid.q = q;
        grid.omega = 0.0;
        const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
        const std::complex<double> pair =
            node.weight * node.G_k * node.G_k_plus_q;
        const std::complex<double> pair_phi = pair * solved.phi[i];
        solved.pair_integral += pair;
        solved.moment_pair += pair;
        solved.moment_pair_phi += pair_phi;
        solved.moment_pair_phi2 += pair_phi * solved.phi[i];
        bare0 += pair;
        bare0_phi += pair_phi;
        bare_vec.x += pair * bare.x;
        bare_vec.y += pair * bare.y;
        bare_vec.z += pair * bare.z;
        bare_vec_phi.x += pair_phi * bare.x;
        bare_vec_phi.y += pair_phi * bare.y;
        bare_vec_phi.z += pair_phi * bare.z;
    }
    solved.kernel_pair_at_k =
        I_t * phi_at_k * solved.moment_pair_phi + K_phonon * solved.pair_integral;

    const std::complex<double> one{1.0, 0.0};
    const std::complex<double> D[4] = {
        one - K_phonon * solved.moment_pair,
        -I_t * solved.moment_pair_phi,
        -K_phonon * solved.moment_pair_phi,
        one - I_t * solved.moment_pair_phi2};
    const std::complex<double> rhs[8] = {
        bare0,
        bare_vec.x,
        bare_vec.y,
        bare_vec.z,
        bare0_phi,
        bare_vec_phi.x,
        bare_vec_phi.y,
        bare_vec_phi.z};
    // The moment matrix is complex and not symmetric, so the solve uses
    // the LU rail of DX=C. No explicit inverse and no Berezinian sdet.
    std::complex<double> D_work[4] = {D[0], D[1], D[2], D[3]};
    std::complex<double> sources[8] = {
        rhs[0], rhs[1], rhs[2], rhs[3], rhs[4], rhs[5], rhs[6], rhs[7]};
    if (!mosaiq::linalg::solve_DX_eq_C(
            std::span<std::complex<double>>{D_work, 4},
            2,
            std::span<std::complex<double>>{sources, 8},
            4,
            false)) {
        throw std::runtime_error("momentum kernel: DX=C solve failed");
    }
    solved.r_dx = dx_eq_c_residual<std::complex<double>>(
        std::span<const std::complex<double>>{D, 4},
        2,
        std::span<const std::complex<double>>{sources, 8},
        4,
        std::span<const std::complex<double>>{rhs, 8});
    solved.source0 = sources[0];
    solved.source_vec = WtiComplexMomentum{sources[1], sources[2], sources[3]};
    solved.source0_phi = sources[4];
    solved.source_vec_phi =
        WtiComplexMomentum{sources[5], sources[6], sources[7]};
    return solved;
}

inline void integral_vertex_at_momentum_kernel(
    const VertexMomentumKernelSolveResult& solved,
    const WtiGridPoint& grid,
    std::complex<double> phi_at_k,
    std::complex<double>& Gamma0,
    WtiComplexMomentum& Gamma_vec)
{
    const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
    Gamma0 = std::complex<double>{1.0, 0.0} +
             solved.I_t * phi_at_k * solved.source0_phi +
             solved.K_phonon * solved.source0;
    Gamma_vec = WtiComplexMomentum{
        std::complex<double>{bare.x, 0.0} +
            solved.I_t * phi_at_k * solved.source_vec_phi.x +
            solved.K_phonon * solved.source_vec.x,
        std::complex<double>{bare.y, 0.0} +
            solved.I_t * phi_at_k * solved.source_vec_phi.y +
            solved.K_phonon * solved.source_vec.y,
        std::complex<double>{bare.z, 0.0} +
            solved.I_t * phi_at_k * solved.source_vec_phi.z +
            solved.K_phonon * solved.source_vec.z};
}

}  // namespace mosaiq::lindhard::phase1
