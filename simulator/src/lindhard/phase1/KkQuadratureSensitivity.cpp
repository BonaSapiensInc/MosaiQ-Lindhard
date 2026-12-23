/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK quadrature / cutoff sensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

#include "core/SincQuadrature.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace mosaiq::lindhard::phase1 {
namespace {

constexpr double pi = mosaiq::constants::pi;

[[nodiscard]] double branch(const KkSample& s, double sign) noexcept
{
    return 0.5 * (s.omega_bar / s.q_bar + sign * s.q_bar);
}

void require_sample(const KkSample& s)
{
    if (!(s.q_bar > 0.0) || !(s.gamma > 0.0) || !(s.tau >= 0.0) ||
        !std::isfinite(s.q_bar) || !std::isfinite(s.omega_bar) ||
        !std::isfinite(s.gamma) || !std::isfinite(s.tau)) {
        throw std::invalid_argument("KK sensitivity sample is outside its domain");
    }
}

/// tau ln(1+e^{x/tau}) without the 40 tau cut.
[[nodiscard]] double softplus_uncut(double x, double tau) noexcept
{
    const double step = std::max(x, 0.0);
    return tau > 0.0 ? step + tau * std::log1p(std::exp(-std::abs(x) / tau)) : step;
}

template<typename F>
[[nodiscard]] double sinc_branch_difference(const KkSample& s, const KkGrid& grid, F f)
{
    const double xi_n = branch(s, -1.0);
    const double xi_p = branch(s, 1.0);
    const double pi_over_h = pi / grid.step;
    double sum_n = 0.0;
    double sum_p = 0.0;
    for (long k = -grid.half_nodes; k <= grid.half_nodes; ++k) {
        const double kh = static_cast<double>(k) * grid.step;
        const double value = f(s.gamma - kh * kh);
        sum_n += value * mosaiq::cauchy_principal_value_kernel(xi_n - kh, pi_over_h);
        sum_p += value * mosaiq::cauchy_principal_value_kernel(xi_p - kh, pi_over_h);
    }
    return (sum_n - sum_p) * pi / (4.0 * s.q_bar);
}

// 10-point Gauss-Legendre, positive half.
constexpr double gl_x[5] = {0.1488743389816312, 0.4333953941292472, 0.6794095682990244,
                            0.8650633666889845, 0.9739065285171717};
constexpr double gl_w[5] = {0.2955242247147529, 0.2692667193099963, 0.2190863625159820,
                            0.1494513491505806, 0.0666713443086881};

/// P int g(s)/(xi-s) ds = int_0^inf [g(xi-u)-g(xi+u)]/u du.
[[nodiscard]] double hilbert_reference(const KkSample& s, double xi, int subdivisions)
{
    const double edge = std::sqrt(s.gamma);
    const double upper = std::sqrt(s.gamma + 60.0 * s.tau) + std::abs(xi) + 1.0;
    std::vector<double> nodes{0.0, upper};
    for (int i = 1; i < 40; ++i) {
        nodes.push_back(upper * i / 40.0);
    }
    for (const double center : {std::abs(edge - xi), std::abs(edge + xi)}) {
        nodes.push_back(center);
        if (s.tau > 0.0) {
            for (double d = 0.05 * s.tau; d < upper; d *= 1.5) {
                nodes.push_back(center - d);
                nodes.push_back(center + d);
            }
        }
    }
    std::erase_if(nodes, [upper](double u) { return u < 0.0 || u > upper; });
    std::sort(nodes.begin(), nodes.end());

    const auto integrand = [&](double u) {
        const double lo = xi - u;
        const double hi = xi + u;
        return (softplus_uncut(s.gamma - lo * lo, s.tau) -
                softplus_uncut(s.gamma - hi * hi, s.tau)) /
               u;
    };
    double total = 0.0;
    for (std::size_t i = 1; i < nodes.size(); ++i) {
        const double width = (nodes[i] - nodes[i - 1]) / subdivisions;
        if (!(width > 0.0)) {
            continue;
        }
        for (int j = 0; j < subdivisions; ++j) {
            const double mid = nodes[i - 1] + (j + 0.5) * width;
            for (int g = 0; g < 5; ++g) {
                const double offset = 0.5 * width * gl_x[g];
                total += 0.5 * width * gl_w[g] *
                         (integrand(mid - offset) + integrand(mid + offset));
            }
        }
    }
    return total;
}

}  // namespace

KkGrid kk_production_grid() noexcept
{
    constexpr long n = static_cast<long>(mosaiq::constants::default_kk_sinc_nodes);
    return KkGrid{std::sqrt(mosaiq::constants::sinc_strip_factor * pi /
                            static_cast<double>(n)),
                  n, 40.0};
}

KkGrid kk_refined_grid(long factor) noexcept
{
    KkGrid grid = kk_production_grid();
    grid.step /= static_cast<double>(factor);
    grid.half_nodes *= factor;
    return grid;
}

double kk_re_fd_only(const KkSample& sample, const KkGrid& grid)
{
    require_sample(sample);
    if (!(sample.tau > 0.0)) {
        throw std::invalid_argument("fd_only path needs tau > 0");
    }
    return sinc_branch_difference(
        sample, grid, [&](double x) { return softplus_uncut(x, sample.tau); });
}

double kk_re_excised(const KkSample& sample, const KkGrid& grid)
{
    require_sample(sample);
    const double singular = mosaiq::analytic_stratonovich_re_contribution(
        branch(sample, -1.0), branch(sample, 1.0), sample.gamma, sample.q_bar);
    if (!(sample.tau > 0.0)) {
        return singular;
    }
    return singular + sinc_branch_difference(sample, grid, [&](double x) {
               const double a = std::abs(x);
               return a > grid.cut_multiplier * sample.tau
                          ? 0.0
                          : sample.tau * std::log1p(std::exp(-a / sample.tau));
           });
}

int kk_surviving_nodes(const KkSample& sample, const KkGrid& grid)
{
    require_sample(sample);
    int count = 0;
    for (long k = -grid.half_nodes; k <= grid.half_nodes; ++k) {
        const double kh = static_cast<double>(k) * grid.step;
        count += std::abs(sample.gamma - kh * kh) <= grid.cut_multiplier * sample.tau ? 1 : 0;
    }
    return count;
}

double kk_re_reference(const KkSample& sample, int subdivisions)
{
    require_sample(sample);
    if (subdivisions < 1) {
        throw std::invalid_argument("reference needs subdivisions >= 1");
    }
    return (hilbert_reference(sample, branch(sample, -1.0), subdivisions) -
            hilbert_reference(sample, branch(sample, 1.0), subdivisions)) /
           (4.0 * sample.q_bar);
}

}  // namespace mosaiq::lindhard::phase1
