/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#include "engine/Lindhard.hpp"

#include "core/SincQuadrature.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

namespace mosaiq {

namespace {

template<ScalarPhysical T>
[[nodiscard]] T branch_xi(Frequency<T> omega, WaveVector<T> q, T sign) noexcept
{
    return ((omega.raw() / q.raw()) + sign * q.raw()) / T{2};
}

/// Thermal remainder kept where |γ − s²| <= 60 τ. Beyond that it is below e^{-60} τ.
constexpr double remainder_extent = 60.0;

/// Panel edges in |γ − s²|/τ (γ > 0) or s²/τ (γ <= 0).
constexpr std::array<double, 6> remainder_breaks{1.5, 4.0, 9.0, 18.0, 36.0, remainder_extent};

/// Closest spacing of two panel edges, relative to the integration range.
constexpr double edge_separation = 1.0e-9;

/// 12-point Gauss–Legendre rule on [-1, 1].
constexpr std::array<double, 12> gauss_nodes{
    0.9815606342467192507, 0.9041172563704748567, 0.7699026741943046870,
    0.5873179542866174473, 0.3678314989981801938, 0.1252334085114689155,
    -0.1252334085114689155, -0.3678314989981801938, -0.5873179542866174473,
    -0.7699026741943046870, -0.9041172563704748567, -0.9815606342467192507,
};
constexpr std::array<double, 12> gauss_weights{
    0.0471753363865118272, 0.1069393259953184310, 0.1600783285433462263,
    0.2031674267230659217, 0.2334925365383548088, 0.2491470458134027850,
    0.2491470458134027850, 0.2334925365383548088, 0.2031674267230659217,
    0.1600783285433462263, 0.1069393259953184310, 0.0471753363865118272,
};

/// Fixed-capacity list, so that the kernel neither allocates nor throws.
/// At most 24 temperature edges, 80 graded edges, and ξ.
template<ScalarPhysical T>
struct EdgeList {
    std::array<T, 128> value{};
    std::size_t size{0};

    void add(T s) noexcept
    {
        if (size < value.size()) {
            value[size++] = s;
        }
    }
};

/// P∫ (γ − s²)_+/(ξ − s) ds for |ξ| > 2√γ, as its series in √γ/ξ. The logarithmic closed
/// form is the same function, but loses about ξ²/γ in relative accuracy to cancellation.
template<ScalarPhysical T>
[[nodiscard]] T far_step_hilbert(T xi, T gamma) noexcept
{
    const T ratio = std::sqrt(gamma) / xi;
    T power = ratio;
    T sum{0};
    for (int n = 0; n < 30; ++n) {
        const T odd = static_cast<T>(2 * n + 1);
        sum += power / (odd * (odd + T{2}));
        power *= ratio * ratio;
    }
    return T{4} * gamma * sum;
}

/// (far_step_hilbert(xi_n) - far_step_hilbert(xi_p)) / (4q) for xi_p - xi_n = q and xi_n, xi_p of
/// one sign. Each power difference r_n^m - r_p^m is formed as (r_n - r_p) sum_k r_n^{m-1-k} r_p^k,
/// and r_n - r_p = sqrt(gamma) q / (xi_n xi_p), so the factor q cancels before any rounding.
template<ScalarPhysical T>
[[nodiscard]] T far_step_difference(T xi_n, T xi_p, T gamma) noexcept
{
    const T a = std::sqrt(gamma);
    const T rn = a / xi_n;
    const T rp = a / xi_p;
    T divided{1};  // (r_n^m - r_p^m) / (r_n - r_p), m = 2n + 1
    T power_p = rp;
    T sum{0};
    for (int n = 0; n < 30; ++n) {
        const T odd = static_cast<T>(2 * n + 1);
        sum += divided / (odd * (odd + T{2}));
        divided = rn * divided + power_p;
        power_p *= rp;
        divided = rn * divided + power_p;
        power_p *= rp;
    }
    return gamma * (a / (xi_n * xi_p)) * sum;
}

/// Step part of Re χ̃ at τ > 0. Uses the τ = 0 closed form unless ξ is far from the edges.
template<ScalarPhysical T>
[[nodiscard]] T step_contribution(T xi_n, T xi_p, T gamma, T q) noexcept
{
    const auto far = [&](T xi) { return gamma > T{0} && xi * xi > T{4} * gamma; };
    if (!far(xi_n) && !far(xi_p)) {
        return analytic_stratonovich_re_contribution(xi_n, xi_p, gamma, q);
    }
    if (far(xi_n) && far(xi_p) && xi_n * xi_p > T{0}) {
        return far_step_difference(xi_n, xi_p, gamma);
    }
    const auto hilbert = [&](T xi) {
        return far(xi) ? far_step_hilbert(xi, gamma) : stratonovich_step_hilbert_kernel(xi, gamma);
    };
    return (hilbert(xi_n) - hilbert(xi_p)) / (T{4} * q);
}

/// P∫ R_τ(γ − s²)/(ξ − s) ds over [lo, hi], with R_τ = τ ln(1 + e^{-|γ − s²|/τ}).
/// R_τ(ξ) is subtracted when ξ is inside, and its logarithm is added in closed form.
template<ScalarPhysical T>
[[nodiscard]] T remainder_hilbert_part(T xi, T gamma, T tau, T lo, T hi,
                                       const EdgeList<T>& kinks,
                                       const EdgeList<T>& breaks) noexcept
{
    const auto remainder = [&](T s) {
        return tau * std::log1p(std::exp(-(std::abs(gamma - s * s) / tau)));
    };

    EdgeList<T> edges;
    edges.add(lo);
    edges.add(hi);
    for (std::size_t i = 0; i < kinks.size; ++i) {
        if (kinks.value[i] > lo && kinks.value[i] < hi) {
            edges.add(kinks.value[i]);
        }
    }
    const T separation = static_cast<T>(edge_separation) * (hi - lo);
    for (std::size_t i = 0; i < breaks.size; ++i) {
        const T s = breaks.value[i];
        const auto begin = edges.value.begin();
        if (s > lo && s < hi &&
            std::all_of(begin, begin + static_cast<std::ptrdiff_t>(edges.size),
                        [&](T other) { return std::abs(other - s) > separation; })) {
            edges.add(s);
        }
    }
    std::sort(edges.value.begin(),
              edges.value.begin() + static_cast<std::ptrdiff_t>(edges.size));

    const bool inside = xi > lo && xi < hi;
    const T at_xi = inside ? remainder(xi) : T{0};
    T sum = inside ? at_xi * std::log((xi - lo) / (hi - xi)) : T{0};
    for (std::size_t i = 0; i + 1 < edges.size; ++i) {
        const T mid = T{0.5} * (edges.value[i] + edges.value[i + 1]);
        const T half = T{0.5} * (edges.value[i + 1] - edges.value[i]);
        T panel{0};
        for (std::size_t k = 0; k < gauss_nodes.size(); ++k) {
            const T s = mid + half * static_cast<T>(gauss_nodes[k]);
            if (s == xi) {
                continue;  // The subtracted integrand is finite here. Avoid 0/0.
            }
            const T value = inside ? remainder(s) - at_xi : remainder(s);
            panel += static_cast<T>(gauss_weights[k]) * value / (xi - s);
        }
        sum += panel * half;
    }
    return sum;
}

/// P∫ R_τ(γ − s²)/(ξ − s) ds on panels that end at the Fermi edges s = ±√γ, where R_τ
/// has a kink, and that shrink towards an edge as ξ approaches it.
template<ScalarPhysical T>
[[nodiscard]] T remainder_hilbert(T xi, T gamma, T tau) noexcept
{
    EdgeList<T> kinks;
    EdgeList<T> breaks;
    const T extent = static_cast<T>(remainder_extent) * tau;
    if (gamma > T{0}) {
        const T edge = std::sqrt(gamma);
        const T outer = std::sqrt(gamma + extent);
        for (const T sign : {T{1}, T{-1}}) {
            for (const double t : remainder_breaks) {
                const T width = static_cast<T>(t) * tau;
                breaks.add(sign * std::sqrt(gamma + width));
                if (gamma - width > T{0}) {
                    breaks.add(sign * std::sqrt(gamma - width));
                }
            }
        }
        for (const T kink : {edge, -edge}) {
            kinks.add(kink);
            for (T d = std::max(std::abs(xi - kink),
                                static_cast<T>(edge_separation) * T{2} * outer);
                 d < T{2} * outer; d *= T{3}) {
                breaks.add(kink - d);
                breaks.add(kink + d);
            }
        }
        breaks.add(xi);
        if (gamma - extent > T{0}) {
            const T inner = std::sqrt(gamma - extent);
            return remainder_hilbert_part(xi, gamma, tau, -outer, -inner, kinks, breaks) +
                   remainder_hilbert_part(xi, gamma, tau, inner, outer, kinks, breaks);
        }
        kinks.add(T{0});
        return remainder_hilbert_part(xi, gamma, tau, -outer, outer, kinks, breaks);
    }

    // No Fermi edge. R_τ is the whole softplus and peaks at s = 0.
    if (gamma + extent <= T{0}) {
        return T{0};
    }
    const T outer = std::sqrt(gamma + extent);
    kinks.add(T{0});
    for (const double t : remainder_breaks) {
        const T s = std::sqrt(static_cast<T>(t) * tau);
        breaks.add(s);
        breaks.add(-s);
    }
    breaks.add(xi);
    return remainder_hilbert_part(xi, gamma, tau, -outer, outer, kinks, breaks);
}

/// Integral of R_tau(s) / ((xi_n - s)(xi_p - s)) over [lo, hi] on the panels of remainder_hilbert_part.
template<ScalarPhysical T>
[[nodiscard]] T remainder_pair_part(T xi_n, T xi_p, T gamma, T tau, T lo, T hi,
                                    const EdgeList<T>& kinks,
                                    const EdgeList<T>& breaks) noexcept
{
    EdgeList<T> edges;
    edges.add(lo);
    edges.add(hi);
    for (std::size_t i = 0; i < kinks.size; ++i) {
        if (kinks.value[i] > lo && kinks.value[i] < hi) {
            edges.add(kinks.value[i]);
        }
    }
    const T separation = static_cast<T>(edge_separation) * (hi - lo);
    for (std::size_t i = 0; i < breaks.size; ++i) {
        const T s = breaks.value[i];
        const auto begin = edges.value.begin();
        if (s > lo && s < hi &&
            std::all_of(begin, begin + static_cast<std::ptrdiff_t>(edges.size),
                        [&](T other) { return std::abs(other - s) > separation; })) {
            edges.add(s);
        }
    }
    std::sort(edges.value.begin(),
              edges.value.begin() + static_cast<std::ptrdiff_t>(edges.size));
    T sum{0};
    for (std::size_t i = 0; i + 1 < edges.size; ++i) {
        const T mid = T{0.5} * (edges.value[i] + edges.value[i + 1]);
        const T half = T{0.5} * (edges.value[i + 1] - edges.value[i]);
        T panel{0};
        for (std::size_t k = 0; k < gauss_nodes.size(); ++k) {
            const T s = mid + half * static_cast<T>(gauss_nodes[k]);
            const T value = tau * std::log1p(std::exp(-(std::abs(gamma - s * s) / tau)));
            panel += static_cast<T>(gauss_weights[k]) * value / ((xi_n - s) * (xi_p - s));
        }
        sum += panel * half;
    }
    return sum;
}

/// (remainder_hilbert(xi_n) - remainder_hilbert(xi_p)) / (4q) without the subtraction, where both
/// xi lie outside the range and share its panels. Returns false elsewhere.
template<ScalarPhysical T>
[[nodiscard]] bool remainder_pair(T xi_n, T xi_p, T gamma, T tau, T& out) noexcept
{
    EdgeList<T> kinks;
    EdgeList<T> breaks;
    const T extent = static_cast<T>(remainder_extent) * tau;
    if (gamma > T{0}) {
        const T edge = std::sqrt(gamma);
        const T outer = std::sqrt(gamma + extent);
        for (const T xi : {xi_n, xi_p}) {
            if (!(std::abs(xi) > outer) || std::abs(xi - edge) < T{2} * outer ||
                std::abs(xi + edge) < T{2} * outer) {
                return false;
            }
        }
        for (const T sign : {T{1}, T{-1}}) {
            for (const double t : remainder_breaks) {
                const T width = static_cast<T>(t) * tau;
                breaks.add(sign * std::sqrt(gamma + width));
                if (gamma - width > T{0}) {
                    breaks.add(sign * std::sqrt(gamma - width));
                }
            }
        }
        kinks.add(edge);
        kinks.add(-edge);
        if (gamma - extent > T{0}) {
            const T inner = std::sqrt(gamma - extent);
            out = (remainder_pair_part(xi_n, xi_p, gamma, tau, -outer, -inner, kinks, breaks) +
                   remainder_pair_part(xi_n, xi_p, gamma, tau, inner, outer, kinks, breaks)) / T{4};
            return true;
        }
        kinks.add(T{0});
        out = remainder_pair_part(xi_n, xi_p, gamma, tau, -outer, outer, kinks, breaks) / T{4};
        return true;
    }
    if (gamma + extent <= T{0}) {
        out = T{0};
        return true;
    }
    const T outer = std::sqrt(gamma + extent);
    if (!(std::abs(xi_n) > outer) || !(std::abs(xi_p) > outer)) {
        return false;
    }
    kinks.add(T{0});
    for (const double t : remainder_breaks) {
        const T s = std::sqrt(static_cast<T>(t) * tau);
        breaks.add(s);
        breaks.add(-s);
    }
    out = remainder_pair_part(xi_n, xi_p, gamma, tau, -outer, outer, kinks, breaks) / T{4};
    return true;
}

}  // namespace

template<ScalarPhysical T>
T imaginary_lindhard(WaveVector<T> q,
                     Frequency<T> omega,
                     ReducedTemperature<T> tau,
                     ReducedChemicalPotential<T> gamma)
{
    const T q_raw = q.raw();
    const T tau_raw = tau.raw();
    const T gamma_raw = gamma.raw();

    const T nu_p = branch_xi(omega, q, T{1});
    const T nu_n = branch_xi(omega, q, T{-1});

    // τ ln(1 + e^{(γ − ν²)/τ}) via softplus: removes Inf/Inf NaN for τ ≲ 10^{-6}.
    const T soft_n = softplus_scaled(gamma_raw - nu_n * nu_n, tau_raw);
    const T soft_p = softplus_scaled(gamma_raw - nu_p * nu_p, tau_raw);

    // Causal partner of real_lindhard_kk: Re χ̃ = H[Im χ̃].
    return -(constants::pi / (T{4} * q_raw)) * (soft_n - soft_p);
}

template<ScalarPhysical T>
T real_lindhard_kk(WaveVector<T> q,
                   Frequency<T> omega,
                   ReducedTemperature<T> tau,
                   ReducedChemicalPotential<T> gamma)
{
    const T q_raw = q.raw();
    const T xi_n = branch_xi(omega, q, T{-1});
    const T xi_p = branch_xi(omega, q, T{1});
    if (tau.raw() <= T{0}) {
        return analytic_stratonovich_re_contribution(xi_n, xi_p, gamma.raw(), q_raw);
    }
    T paired{0};
    if (remainder_pair(xi_n, xi_p, gamma.raw(), tau.raw(), paired)) {
        return step_contribution(xi_n, xi_p, gamma.raw(), q_raw) + paired;
    }
    return step_contribution(xi_n, xi_p, gamma.raw(), q_raw) +
           (remainder_hilbert(xi_n, gamma.raw(), tau.raw()) -
            remainder_hilbert(xi_p, gamma.raw(), tau.raw())) /
               (T{4} * q_raw);
}

template<ScalarPhysical T>
LindhardResult<T> evaluate_lindhard(WaveVector<T> q,
                                    Frequency<T> omega,
                                    ReducedTemperature<T> tau,
                                    ReducedChemicalPotential<T> gamma)
{
    return LindhardResult<T>{
        real_lindhard_kk(q, omega, tau, gamma),
        imaginary_lindhard(q, omega, tau, gamma),
    };
}

template double imaginary_lindhard<double>(WaveVector<double>,
                                           Frequency<double>,
                                           ReducedTemperature<double>,
                                           ReducedChemicalPotential<double>);
template double real_lindhard_kk<double>(WaveVector<double>,
                                       Frequency<double>,
                                       ReducedTemperature<double>,
                                       ReducedChemicalPotential<double>);
template LindhardResult<double> evaluate_lindhard<double>(WaveVector<double>,
                                                          Frequency<double>,
                                                          ReducedTemperature<double>,
                                                          ReducedChemicalPotential<double>);

}  // namespace mosaiq
