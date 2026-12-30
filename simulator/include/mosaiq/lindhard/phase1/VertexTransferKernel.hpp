/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 transfer-momentum vertex kernel
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * K(k,k';q) = I_t(|k-k'|) + K_phonon.
 * I_t(Q) is the higher-order parquet particle-hole kernel at transfer Q.
 * The sinc quadrature rule is unchanged. Transfer |k-k'| is taken from the
 * stored sinc node momenta, and the vertex equation is closed by direct
 * substitution of the sinc sum.
 * Mixing stays off. computeBerezinian is not called. claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "core/LinalgUtils.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/VertexIntegralEquation.hpp"

#include <cmath>
#include <complex>
#include <functional>
#include <numbers>
#include <span>
#include <stdexcept>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr int transfer_kernel_table = 4097;
inline constexpr std::size_t transfer_kernel_half_nodes = 64;
inline constexpr int transfer_kernel_picard_max = 64;
inline constexpr double transfer_kernel_picard_tol = 1.0e-13;

struct TransferKernelTable {
    std::vector<std::complex<double>> I_t{};
    double q_max{0.0};
    double k_f{0.0};
};

[[nodiscard]] inline std::complex<double> lookup_transfer_I_t(
    const TransferKernelTable& table,
    double q_bar)
{
    if (table.I_t.size() < 2 || !(table.q_max > 0.0)) {
        throw std::invalid_argument("transfer kernel: empty I_t table");
    }
    if (!(q_bar > 0.0)) {
        return table.I_t.front();
    }
    if (q_bar >= table.q_max) {
        return table.I_t.back();
    }
    const double u =
        q_bar / table.q_max * static_cast<double>(table.I_t.size() - 1);
    const std::size_t i = static_cast<std::size_t>(u);
    const double f = u - static_cast<double>(i);
    return table.I_t[i] * (1.0 - f) + table.I_t[i + 1] * f;
}

[[nodiscard]] inline double transfer_distance(WtiMomentum a, WtiMomentum b) noexcept
{
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    const double dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

[[nodiscard]] inline std::complex<double> transfer_I_t_between(
    const TransferKernelTable& table,
    WtiMomentum a,
    WtiMomentum b)
{
    return lookup_transfer_I_t(table, transfer_distance(a, b) / table.k_f);
}

[[nodiscard]] inline std::complex<double> transfer_kernel_between(
    const TransferKernelTable& table,
    std::complex<double> K_phonon,
    WtiMomentum a,
    WtiMomentum b)
{
    return transfer_I_t_between(table, a, b) + K_phonon;
}

inline void dress_integral_nodes_local_coupling(
    std::vector<VertexIntegralNode>& nodes,
    const std::vector<std::complex<double>>& coupling,
    double epsilon,
    WtiMomentum q,
    double omega = 0.0)
{
    if (coupling.size() != nodes.size()) {
        throw std::invalid_argument("transfer kernel: coupling size mismatch");
    }
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        VertexIntegralNode& node = nodes[i];
        const WtiMomentum k_plus_q = wti_add(node.momentum, q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, q);
        const double g0inv_k_plus_q =
            (epsilon + omega) - wti_xi(k_plus_q, wti_electron_mass);
        const double g0inv_k_plus_2q =
            (epsilon + 2.0 * omega) - wti_xi(k_plus_2q, wti_electron_mass);
        node.Sigma_k =
            self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling[i]);
        node.Sigma_k_plus_q =
            self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling[i]);
        node.G_k = lattice_propagator(
            epsilon, wti_xi(node.momentum, wti_electron_mass), node.Sigma_k);
        node.G_k_plus_q = lattice_propagator(
            epsilon + omega,
            wti_xi(k_plus_q, wti_electron_mass),
            node.Sigma_k_plus_q);
    }
}

struct TransferVertexSolveResult {
    std::vector<VertexIntegralNode> nodes{};
    std::vector<std::complex<double>> Gamma0{};
    std::vector<WtiComplexMomentum> Gamma_vec{};
    std::complex<double> pair_integral{};
    std::complex<double> K_local{};
    std::complex<double> K_phonon{};
    double equation_residual{0.0};
    int picard_iterations{0};
};

/// Optional execution hook for the independent k rows of one sweep.
/// map_rows fills width doubles for every row in [0, rows) and returns with
/// the full row-major buffer on every participant. Unset keeps the serial loop.
class TransferRowExecutor {
public:
    using RowKernel = std::function<void(std::size_t, double*)>;
    virtual ~TransferRowExecutor() = default;
    virtual void map_rows(std::size_t rows,
                          std::size_t width,
                          std::span<double> out,
                          const RowKernel& kernel) const = 0;
};

inline const TransferRowExecutor*& transfer_row_executor_slot() noexcept
{
    static const TransferRowExecutor* slot = nullptr;
    return slot;
}

inline void set_transfer_row_executor(const TransferRowExecutor* executor) noexcept
{
    transfer_row_executor_slot() = executor;
}

[[nodiscard]] inline TransferVertexSolveResult solve_integral_vertex_transfer_kernel(
    std::vector<VertexIntegralNode> nodes,
    const TransferKernelTable& table,
    std::complex<double> K_phonon,
    const WtiGridPoint& grid)
{
    if (nodes.empty()) {
        throw std::invalid_argument("transfer kernel: empty quadrature");
    }
    const std::size_t n = nodes.size();
    const std::complex<double> K_local =
        lookup_transfer_I_t(table, 0.0) + K_phonon;
    std::vector<std::complex<double>> coupling(n, K_local);
    dress_integral_nodes_local_coupling(
        nodes, coupling, grid.epsilon, grid.q, grid.omega);

    std::vector<std::complex<double>> pair(n);
    std::complex<double> pair_integral{};
    std::vector<std::complex<double>> bare0(n, std::complex<double>{1.0, 0.0});
    std::vector<WtiComplexMomentum> bare_vec(n);
    for (std::size_t j = 0; j < n; ++j) {
        pair[j] = nodes[j].weight * nodes[j].G_k * nodes[j].G_k_plus_q;
        pair_integral += pair[j];
        WtiGridPoint node_grid = grid;
        node_grid.k = nodes[j].momentum;
        const WtiMomentum bare = make_bare_spatial_vertex(node_grid, wti_electron_mass);
        bare_vec[j] = wti_complex_momentum(bare);
    }

    std::vector<std::complex<double>> Gamma0 = bare0;
    std::vector<WtiComplexMomentum> Gamma_vec = bare_vec;
    double equation_residual = 0.0;
    int picard_iterations = 0;
    const TransferRowExecutor* executor = transfer_row_executor_slot();
    constexpr std::size_t row_width = 8;
    std::vector<double> row_buffer(executor != nullptr ? n * row_width : 0);
    for (int sweep = 0; sweep < transfer_kernel_picard_max; ++sweep) {
        std::vector<std::complex<double>> next0(n);
        std::vector<WtiComplexMomentum> next_vec(n);
        double max_delta = 0.0;
        if (executor != nullptr) {
            // Each row keeps the serial summation order over k'.
            executor->map_rows(
                n, row_width, std::span<double>{row_buffer},
                [&](std::size_t i, double* row) {
                    std::complex<double> corr0{};
                    WtiComplexMomentum corr_vec{};
                    for (std::size_t j = 0; j < n; ++j) {
                        const std::complex<double> weighted =
                            transfer_kernel_between(
                                table, K_phonon, nodes[i].momentum, nodes[j].momentum) *
                            pair[j];
                        corr0 += weighted * Gamma0[j];
                        corr_vec.x += weighted * Gamma_vec[j].x;
                        corr_vec.y += weighted * Gamma_vec[j].y;
                        corr_vec.z += weighted * Gamma_vec[j].z;
                    }
                    const std::complex<double> values[4] = {
                        bare0[i] + corr0,
                        bare_vec[i].x + corr_vec.x,
                        bare_vec[i].y + corr_vec.y,
                        bare_vec[i].z + corr_vec.z};
                    for (std::size_t c = 0; c < 4; ++c) {
                        row[2 * c] = values[c].real();
                        row[2 * c + 1] = values[c].imag();
                    }
                });
            for (std::size_t i = 0; i < n; ++i) {
                const double* row = row_buffer.data() + i * row_width;
                next0[i] = std::complex<double>{row[0], row[1]};
                next_vec[i] = WtiComplexMomentum{
                    std::complex<double>{row[2], row[3]},
                    std::complex<double>{row[4], row[5]},
                    std::complex<double>{row[6], row[7]}};
                max_delta = std::max(max_delta, std::abs(next0[i] - Gamma0[i]));
                max_delta = std::max(max_delta, std::abs(next_vec[i].x - Gamma_vec[i].x));
            }
        }
        for (std::size_t i = 0; executor == nullptr && i < n; ++i) {
            std::complex<double> corr0{};
            WtiComplexMomentum corr_vec{};
            for (std::size_t j = 0; j < n; ++j) {
                const std::complex<double> weighted =
                    transfer_kernel_between(
                        table, K_phonon, nodes[i].momentum, nodes[j].momentum) *
                    pair[j];
                corr0 += weighted * Gamma0[j];
                corr_vec.x += weighted * Gamma_vec[j].x;
                corr_vec.y += weighted * Gamma_vec[j].y;
                corr_vec.z += weighted * Gamma_vec[j].z;
            }
            next0[i] = bare0[i] + corr0;
            next_vec[i] = WtiComplexMomentum{
                bare_vec[i].x + corr_vec.x,
                bare_vec[i].y + corr_vec.y,
                bare_vec[i].z + corr_vec.z};
            max_delta = std::max(max_delta, std::abs(next0[i] - Gamma0[i]));
            max_delta = std::max(max_delta, std::abs(next_vec[i].x - Gamma_vec[i].x));
        }
        Gamma0.swap(next0);
        Gamma_vec.swap(next_vec);
        equation_residual = max_delta;
        picard_iterations = sweep + 1;
        if (max_delta <= transfer_kernel_picard_tol) {
            break;
        }
    }
    if (!(equation_residual <= transfer_kernel_picard_tol)) {
        throw std::runtime_error("transfer kernel: vertex Picard did not close");
    }

    TransferVertexSolveResult solved;
    solved.nodes = std::move(nodes);
    solved.Gamma0 = std::move(Gamma0);
    solved.Gamma_vec = std::move(Gamma_vec);
    solved.pair_integral = pair_integral;
    solved.K_local = K_local;
    solved.K_phonon = K_phonon;
    solved.equation_residual = equation_residual;
    solved.picard_iterations = picard_iterations;
    return solved;
}

inline void transfer_vertex_at(
    const TransferVertexSolveResult& solved,
    const TransferKernelTable& table,
    const WtiGridPoint& grid,
    std::complex<double>& Gamma0,
    WtiComplexMomentum& Gamma_vec,
    std::complex<double>& kernel_pair)
{
    const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
    std::complex<double> corr0{};
    WtiComplexMomentum corr_vec{};
    kernel_pair = {};
    for (std::size_t j = 0; j < solved.nodes.size(); ++j) {
        const std::complex<double> K = transfer_kernel_between(
            table, solved.K_phonon, grid.k, solved.nodes[j].momentum);
        const std::complex<double> pair =
            solved.nodes[j].weight * solved.nodes[j].G_k * solved.nodes[j].G_k_plus_q;
        kernel_pair += K * pair;
        corr0 += K * pair * solved.Gamma0[j];
        corr_vec.x += K * pair * solved.Gamma_vec[j].x;
        corr_vec.y += K * pair * solved.Gamma_vec[j].y;
        corr_vec.z += K * pair * solved.Gamma_vec[j].z;
    }
    Gamma0 = std::complex<double>{1.0, 0.0} + corr0;
    Gamma_vec = WtiComplexMomentum{
        std::complex<double>{bare.x, 0.0} + corr_vec.x,
        std::complex<double>{bare.y, 0.0} + corr_vec.y,
        std::complex<double>{bare.z, 0.0} + corr_vec.z};
}

[[nodiscard]] inline std::complex<double> transfer_local_coupling_at(
    const TransferKernelTable& table,
    std::complex<double> K_phonon)
{
    return lookup_transfer_I_t(table, 0.0) + K_phonon;
}

}  // namespace mosaiq::lindhard::phase1
