/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 parquet-structured vertex kernel
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Direct particle-hole notation for the four-point vertex with legs
 * (k, k+q) and (k', k'+q):
 *   Q_t = q              direct particle-hole transfer
 *   Q_u = k - k'         crossed particle-hole transfer
 *   Q_s = k + k' + q     pair momentum
 *   I_t(k,k';q) = Lambda + Phi_s(|Q_s|) + Phi_u(|Q_u|)
 *
 * Each reducible Phi_r depends on its own channel momentum. The channels are
 * coupled through the Fermi-surface averages of the other channels:
 *   I_r = Lambda + sum_{r' != r} <Phi_r'>
 *   Phi_r(Q) = I_r chi_r(Q) F_r(Q),  F_r(Q) = I_r + Phi_r(Q)
 * solved by direct substitution. This is a channel-projected parquet. It is
 * not a full three-momentum parquet. claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/VertexTransferKernel.hpp"

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace mosaiq::lindhard::phase1 {

enum class Stage1KernelKind : std::uint8_t {
    ParquetFormal,  ///< I_t(k,k';q) = Lambda + Phi_s(k+k'+q) + Phi_u(k-k')
    Transfer,       ///< I_t(|k-k'|)
    Separable,      ///< I_t phi(k) phi(k')
};

[[nodiscard]] constexpr std::string_view stage1_kernel_name(Stage1KernelKind kind) noexcept
{
    switch (kind) {
    case Stage1KernelKind::ParquetFormal:
        return "parquet";
    case Stage1KernelKind::Transfer:
        return "transfer";
    case Stage1KernelKind::Separable:
        return "separable";
    }
    return "unknown";
}

[[nodiscard]] inline Stage1KernelKind parse_stage1_kernel(std::string_view name)
{
    if (name == "parquet") {
        return Stage1KernelKind::ParquetFormal;
    }
    if (name == "transfer") {
        return Stage1KernelKind::Transfer;
    }
    if (name == "separable") {
        return Stage1KernelKind::Separable;
    }
    throw std::invalid_argument("stage-1 kernel must be parquet, transfer, or separable");
}

inline constexpr double parquet_kernel_table_step = 1.0 / 512.0;
inline constexpr int parquet_kernel_average_nodes = 256;
inline constexpr int parquet_kernel_max_iter = 200;
inline constexpr double parquet_kernel_tol = 1.0e-15;

struct ParquetChannelMomenta {
    double q_t{0.0};
    double q_u{0.0};
    double q_s{0.0};
};

[[nodiscard]] inline double parquet_norm(double x, double y, double z) noexcept
{
    return std::sqrt(x * x + y * y + z * z);
}

[[nodiscard]] inline ParquetChannelMomenta parquet_channel_momenta(
    WtiMomentum k, WtiMomentum kp, WtiMomentum q) noexcept
{
    return ParquetChannelMomenta{
        parquet_norm(q.x, q.y, q.z),
        parquet_norm(k.x - kp.x, k.y - kp.y, k.z - kp.z),
        parquet_norm(k.x + kp.x + q.x, k.y + kp.y + q.y, k.z + kp.z + q.z)};
}

/// Uniform table over reduced momentum [0, q_max].
struct ParquetChannelTable {
    std::vector<std::complex<double>> values{};
    double inv_step{0.0};

    [[nodiscard]] std::complex<double> at(double q_bar) const noexcept
    {
        const double u = q_bar * inv_step;
        const std::size_t last = values.size() - 1;
        if (!(u > 0.0)) {
            return values[0];
        }
        if (u >= static_cast<double>(last)) {
            return values[last];
        }
        const auto i = static_cast<std::size_t>(u);
        const double f = u - static_cast<double>(i);
        return values[i] * (1.0 - f) + values[i + 1] * f;
    }
};

/// Frozen channel bubbles and the Fermi-surface averaging samples.
struct ParquetChannelBubbles {
    double k_f{0.0};
    WtiMomentum q{};
    std::complex<double> chi_t{};
    ParquetChannelTable chi_s{};
    ParquetChannelTable chi_u{};
    std::vector<double> avg_q_s{};
    std::vector<double> avg_q_u{};
    std::vector<double> avg_weight{};
    std::vector<std::complex<double>> avg_chi_s{};
    std::vector<std::complex<double>> avg_chi_u{};
};

/// Fills the angular average over k' on the Fermi sphere for fixed k on it.
inline void fill_parquet_fermi_average(ParquetChannelBubbles& b, WtiMomentum k)
{
    std::vector<double> mu;
    std::vector<double> w;
    gauss_legendre_nodes(parquet_kernel_average_nodes, mu, w);
    b.avg_q_s.clear();
    b.avg_q_u.clear();
    b.avg_weight.clear();
    b.avg_chi_s.clear();
    b.avg_chi_u.clear();
    for (std::size_t i = 0; i < mu.size(); ++i) {
        const WtiMomentum kp{b.k_f * mu[i],
                             b.k_f * std::sqrt(std::max(0.0, 1.0 - mu[i] * mu[i])),
                             0.0};
        const ParquetChannelMomenta m = parquet_channel_momenta(k, kp, b.q);
        b.avg_q_s.push_back(m.q_s / b.k_f);
        b.avg_q_u.push_back(m.q_u / b.k_f);
        b.avg_weight.push_back(0.5 * w[i]);
        b.avg_chi_s.push_back(b.chi_s.at(m.q_s / b.k_f));
        b.avg_chi_u.push_back(b.chi_u.at(m.q_u / b.k_f));
    }
}

/// Phi = I chi F with F = I + Phi.
[[nodiscard]] inline std::complex<double> parquet_channel_phi(std::complex<double> I,
                                                             std::complex<double> chi)
{
    const std::complex<double> denom = std::complex<double>{1.0, 0.0} - I * chi;
    if (!(std::abs(denom) > 0.0)) {
        throw std::runtime_error("parquet kernel: channel ladder is singular");
    }
    return I * chi * (I / denom);
}

struct ParquetFormalKernel {
    double k_f{0.0};
    WtiMomentum q{};
    std::complex<double> Lambda{};
    std::complex<double> K_phonon{};
    std::complex<double> I_s{};
    std::complex<double> I_t_avg{};
    std::complex<double> I_u{};
    std::complex<double> Phi_s_avg{};
    std::complex<double> Phi_t{};
    std::complex<double> Phi_u_avg{};
    std::complex<double> F_avg{};
    ParquetChannelTable Phi_s{};
    ParquetChannelTable Phi_u{};
    double residual{0.0};
    double identity_error{0.0};
    int iterations{0};

    [[nodiscard]] std::complex<double> phi_s(WtiMomentum k, WtiMomentum kp) const noexcept
    {
        return Phi_s.at(parquet_norm(k.x + kp.x + q.x, k.y + kp.y + q.y,
                                     k.z + kp.z + q.z) / k_f);
    }

    [[nodiscard]] std::complex<double> phi_u(WtiMomentum k, WtiMomentum kp) const noexcept
    {
        return Phi_u.at(parquet_norm(k.x - kp.x, k.y - kp.y, k.z - kp.z) / k_f);
    }

    [[nodiscard]] std::complex<double> I_t(WtiMomentum k, WtiMomentum kp) const noexcept
    {
        return Lambda + phi_s(k, kp) + phi_u(k, kp);
    }

    [[nodiscard]] std::complex<double> K(WtiMomentum k, WtiMomentum kp) const noexcept
    {
        return I_t(k, kp) + K_phonon;
    }
};

[[nodiscard]] inline ParquetFormalKernel solve_parquet_formal_kernel(
    const ParquetChannelBubbles& b,
    std::complex<double> Lambda,
    std::complex<double> K_phonon)
{
    if (b.chi_s.values.size() < 2 || b.chi_u.values.size() < 2 || b.avg_weight.empty()) {
        throw std::invalid_argument("parquet kernel: empty channel bubbles");
    }
    const auto average = [&](std::complex<double> I,
                             const std::vector<std::complex<double>>& chi) {
        std::complex<double> sum{};
        for (std::size_t i = 0; i < chi.size(); ++i) {
            sum += b.avg_weight[i] * parquet_channel_phi(I, chi[i]);
        }
        return sum;
    };

    ParquetFormalKernel out;
    out.k_f = b.k_f;
    out.q = b.q;
    out.Lambda = Lambda;
    out.K_phonon = K_phonon;
    bool closed = false;
    for (int iter = 0; iter < parquet_kernel_max_iter; ++iter) {
        const std::complex<double> phi_t =
            parquet_channel_phi(Lambda + out.Phi_s_avg + out.Phi_u_avg, b.chi_t);
        const std::complex<double> phi_s =
            average(Lambda + out.Phi_t + out.Phi_u_avg, b.avg_chi_s);
        const std::complex<double> phi_u =
            average(Lambda + out.Phi_t + out.Phi_s_avg, b.avg_chi_u);
        out.residual = std::max(std::abs(phi_t - out.Phi_t),
                                std::max(std::abs(phi_s - out.Phi_s_avg),
                                         std::abs(phi_u - out.Phi_u_avg)));
        out.Phi_t = phi_t;
        out.Phi_s_avg = phi_s;
        out.Phi_u_avg = phi_u;
        out.iterations = iter + 1;
        if (!std::isfinite(out.residual)) {
            throw std::runtime_error("parquet kernel: non-finite channel update");
        }
        if (out.residual <= parquet_kernel_tol) {
            closed = true;
            break;
        }
    }
    if (!closed) {
        throw std::runtime_error("parquet kernel: channel coupling did not close");
    }

    out.I_t_avg = Lambda + out.Phi_s_avg + out.Phi_u_avg;
    out.I_s = Lambda + out.Phi_t + out.Phi_u_avg;
    out.I_u = Lambda + out.Phi_t + out.Phi_s_avg;
    out.F_avg = Lambda + out.Phi_s_avg + out.Phi_t + out.Phi_u_avg;
    out.identity_error = std::abs((out.F_avg - out.Phi_t) - out.I_t_avg);

    const auto fill = [](const ParquetChannelTable& chi, std::complex<double> I) {
        ParquetChannelTable phi;
        phi.inv_step = chi.inv_step;
        phi.values.resize(chi.values.size());
        for (std::size_t i = 0; i < chi.values.size(); ++i) {
            phi.values[i] = parquet_channel_phi(I, chi.values[i]);
        }
        return phi;
    };
    out.Phi_s = fill(b.chi_s, out.I_s);
    out.Phi_u = fill(b.chi_u, out.I_u);
    return out;
}

struct KernelVertexSolveResult {
    std::vector<VertexIntegralNode> nodes{};
    std::vector<std::complex<double>> pair{};
    std::vector<std::complex<double>> Gamma0{};
    std::vector<WtiComplexMomentum> Gamma_vec{};
    std::complex<double> pair_integral{};
    double equation_residual{0.0};
    int picard_iterations{0};
};

/// Gamma(k) = gamma(k) + sum_k' K(i,j) G(k') G(k'+q) Gamma(k') on dressed
/// nodes. Rows go through the same executor as the transfer kernel.
/// Nodes with exactly zero weight add nothing to any sum and are skipped.
template <class Kernel>
[[nodiscard]] KernelVertexSolveResult solve_integral_vertex_with_kernel(
    std::vector<VertexIntegralNode> nodes,
    const WtiGridPoint& grid,
    const Kernel& kernel)
{
    const std::size_t n = nodes.size();
    if (n == 0) {
        throw std::invalid_argument("vertex kernel: empty quadrature");
    }
    KernelVertexSolveResult out;
    out.pair.resize(n);
    std::vector<WtiComplexMomentum> bare(n);
    std::vector<std::size_t> active;
    for (std::size_t j = 0; j < n; ++j) {
        out.pair[j] = nodes[j].weight * nodes[j].G_k * nodes[j].G_k_plus_q;
        out.pair_integral += out.pair[j];
        WtiGridPoint g = grid;
        g.k = nodes[j].momentum;
        bare[j] = wti_complex_momentum(make_bare_spatial_vertex(g, wti_electron_mass));
        if (nodes[j].weight != 0.0) {
            active.push_back(j);
        }
    }
    const std::complex<double> one{1.0, 0.0};
    out.Gamma0.assign(n, one);
    out.Gamma_vec = bare;
    out.nodes = std::move(nodes);

    const std::size_t m = active.size();
    std::vector<std::complex<double>> weighted(4 * m);
    std::vector<double> rows(8 * m);
    const TransferRowExecutor* executor = transfer_row_executor_slot();

    for (int sweep = 0; sweep < transfer_kernel_picard_max; ++sweep) {
        for (std::size_t b = 0; b < m; ++b) {
            const std::size_t j = active[b];
            weighted[4 * b] = out.pair[j] * out.Gamma0[j];
            weighted[4 * b + 1] = out.pair[j] * out.Gamma_vec[j].x;
            weighted[4 * b + 2] = out.pair[j] * out.Gamma_vec[j].y;
            weighted[4 * b + 3] = out.pair[j] * out.Gamma_vec[j].z;
        }
        const TransferRowExecutor::RowKernel row_kernel = [&](std::size_t a, double* row) {
            const std::size_t i = active[a];
            std::complex<double> c0{}, cx{}, cy{}, cz{};
            for (std::size_t b = 0; b < m; ++b) {
                const std::complex<double> K = kernel(i, active[b]);
                c0 += K * weighted[4 * b];
                cx += K * weighted[4 * b + 1];
                cy += K * weighted[4 * b + 2];
                cz += K * weighted[4 * b + 3];
            }
            const std::complex<double> v[4] = {one + c0, bare[i].x + cx, bare[i].y + cy,
                                               bare[i].z + cz};
            for (std::size_t c = 0; c < 4; ++c) {
                row[2 * c] = v[c].real();
                row[2 * c + 1] = v[c].imag();
            }
        };
        if (executor != nullptr) {
            executor->map_rows(m, 8, std::span<double>{rows}, row_kernel);
        } else {
            for (std::size_t a = 0; a < m; ++a) {
                row_kernel(a, rows.data() + 8 * a);
            }
        }
        double max_delta = 0.0;
        for (std::size_t a = 0; a < m; ++a) {
            const std::size_t i = active[a];
            const double* r = rows.data() + 8 * a;
            const std::complex<double> g0{r[0], r[1]};
            const WtiComplexMomentum gv{{r[2], r[3]}, {r[4], r[5]}, {r[6], r[7]}};
            max_delta = std::max(max_delta, std::abs(g0 - out.Gamma0[i]));
            max_delta = std::max(max_delta, std::abs(gv.x - out.Gamma_vec[i].x));
            out.Gamma0[i] = g0;
            out.Gamma_vec[i] = gv;
        }
        out.equation_residual = max_delta;
        out.picard_iterations = sweep + 1;
        if (max_delta <= transfer_kernel_picard_tol) {
            break;
        }
    }
    if (!(out.equation_residual <= transfer_kernel_picard_tol)) {
        throw std::runtime_error("vertex kernel: vertex Picard did not close");
    }
    return out;
}

struct KernelVertexPoint {
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> kernel_pair{};
};

template <class KernelAt>
[[nodiscard]] KernelVertexPoint kernel_vertex_at(const KernelVertexSolveResult& s,
                                                 const WtiGridPoint& grid,
                                                 const KernelAt& kernel_at)
{
    KernelVertexPoint p;
    std::complex<double> c0{}, cx{}, cy{}, cz{};
    for (std::size_t j = 0; j < s.nodes.size(); ++j) {
        if (s.nodes[j].weight == 0.0) {
            continue;
        }
        const std::complex<double> kp = kernel_at(j) * s.pair[j];
        p.kernel_pair += kp;
        c0 += kp * s.Gamma0[j];
        cx += kp * s.Gamma_vec[j].x;
        cy += kp * s.Gamma_vec[j].y;
        cz += kp * s.Gamma_vec[j].z;
    }
    const WtiComplexMomentum bare =
        wti_complex_momentum(make_bare_spatial_vertex(grid, wti_electron_mass));
    p.Gamma0 = std::complex<double>{1.0, 0.0} + c0;
    p.Gamma_vec = WtiComplexMomentum{bare.x + cx, bare.y + cy, bare.z + cz};
    return p;
}

}  // namespace mosaiq::lindhard::phase1
