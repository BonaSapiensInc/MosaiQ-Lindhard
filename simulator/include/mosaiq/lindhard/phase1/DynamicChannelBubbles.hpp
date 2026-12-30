/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — T=0 channel bubbles on the imaginary axis
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Reduced units: Q in k_F, nu in E_F, result divided by the Fermi-level DOS.
 * chi_ph(Q, i nu): Lindhard function, chi_ph(0,0) = -1.
 * chi_pp(Q, i nu): -Pi_pp, particle-particle bubble with both single-particle
 * momenta inside |p| <= k_cut. The sign follows Phi = I chi F for all channels.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/VertexIntegralEquation.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <vector>

namespace mosaiq::lindhard::phase1::dyn {

using Z = std::complex<double>;

/// (1-x^2)/2 * log((x+1)/(x-1)).
[[nodiscard]] inline Z lindhard_g(Z x)
{
    if (std::abs(x) > 30.0) {
        const Z y = 1.0 / (x * x);
        // (1-x^2) sum_n x^-(2n+1)/(2n+1) = -x + sum_{n>=0} x^-(2n+1) [1/(2n+1) - 1/(2n+3)]
        Z term = 1.0 / x;
        Z sum = -x;
        for (int n = 0; n < 8; ++n) {
            sum += term * (2.0 / ((2.0 * n + 1.0) * (2.0 * n + 3.0)));
            term *= y;
        }
        return sum;
    }
    if (std::abs(x - 1.0) == 0.0 || std::abs(x + 1.0) == 0.0) {
        return Z{};
    }
    return 0.5 * (1.0 - x * x) * std::log((x + 1.0) / (x - 1.0));
}

[[nodiscard]] inline Z chi_ph(double Q, double nu)
{
    const double q = std::max(std::abs(Q), 1.0e-7);
    const Z u{0.0, nu / (2.0 * q)};
    const Z F = 0.5 + (lindhard_g(0.5 * q + u) + lindhard_g(0.5 * q - u)) / (2.0 * q);
    return Z{-F.real(), 0.0};
}

inline constexpr double pp_nu_floor = 1.0e-4;

/// chi_ph without the cancellation of the closed form at large nu/Q.
/// F = (1/(2Q)) int_0^1 k dk log1p(8 k Q^3 / ((Q^2 - 2kQ)^2 + nu^2)).
/// Used on the finite-W path; the closed form is kept where it is accurate.
[[nodiscard]] inline Z chi_ph_stable(double Q, double nu)
{
    const double q = std::max(std::abs(Q), 1.0e-7);
    const double v = std::abs(nu);
    if (v < 4.0 * (2.0 * q + q * q)) {
        return chi_ph(Q, nu);
    }
    static const std::array<std::vector<double>, 2> rule = [] {
        std::array<std::vector<double>, 2> r;
        gauss_legendre_nodes(24, r[0], r[1]);
        return r;
    }();
    double F = 0.0;
    for (std::size_t i = 0; i < rule[0].size(); ++i) {
        const double k = 0.5 * (rule[0][i] + 1.0);
        const double lo = q * q - 2.0 * k * q;
        F += 0.5 * rule[1][i] * k * std::log1p(8.0 * k * q * q * q / (lo * lo + v * v));
    }
    return Z{-F / (2.0 * q), 0.0};
}

/// Gauss-Legendre rule cached for the radial pp integral.
struct GaussRule {
    std::vector<double> x, w;
    explicit GaussRule(int n) { gauss_legendre_nodes(n, x, w); }
};

/// int_{m0}^{m1} dmu / (A - B mu).
[[nodiscard]] inline Z mu_integral(Z A, double B, double m0, double m1)
{
    if (!(m1 > m0)) {
        return Z{};
    }
    const Z z1 = A - B * m1;
    const double d = B * (m1 - m0);
    const Z r = d / z1;
    if (std::abs(r) < 1.0e-5) {
        return (m1 - m0) / z1 * (1.0 - r / 2.0 + r * r / 3.0);
    }
    return std::log(1.0 + r) / B;
}

/// Pi_pp(Q, i nu)/D = int p^2 dp dmu (1-f1-f2)/(e1+e2-i nu), |p1|,|p2| <= k_cut.
[[nodiscard]] inline Z pi_pp(double Q, double nu, double k_cut, const GaussRule& rule)
{
    const double q = std::abs(Q);
    if (q >= 2.0 * k_cut) {
        return Z{};
    }
    double v = nu;
    if (std::abs(v) < pp_nu_floor) {
        v = v < 0.0 ? -pp_nu_floor : pp_nu_floor;
    }
    const double kc2 = k_cut * k_cut;
    // For fixed p, e2+1 = p^2+q^2-2pq mu. mu >= (p^2+q^2-R^2)/(2pq) <=> |p2| <= R.
    const auto integrand = [&](double p) -> Z {
        const Z A{2.0 * p * p + q * q - 2.0, -v};
        const double B = 2.0 * p * q;
        const double f1 = p < 1.0 ? 1.0 : 0.0;
        double m_cut = -1.0;
        double m_f = 1.0;
        if (B < 1.0e-12) {
            const double e2 = p * p + q * q;
            if (e2 > kc2) {
                return Z{};
            }
            const double num = 1.0 - f1 - (e2 < 1.0 ? 1.0 : 0.0);
            return num == 0.0 ? Z{} : 2.0 * num * p * p / A;
        }
        m_cut = std::clamp((p * p + q * q - kc2) / B, -1.0, 1.0);
        m_f = std::clamp((p * p + q * q - 1.0) / B, -1.0, 1.0);
        Z s{};
        if (f1 == 0.0) {
            s = mu_integral(A, B, m_cut, std::max(m_cut, m_f));  // f2=0 -> +1
        } else {
            s = -mu_integral(A, B, std::max(m_cut, m_f), 1.0);  // f2=1 -> -1
        }
        return p * p * s;
    };

    // Radial breakpoints where occupation or the resonance line changes.
    std::vector<double> edges{0.0, 1.0, k_cut};
    const auto add = [&](double e) {
        if (e > 1.0e-9 && e < k_cut - 1.0e-9) {
            edges.push_back(e);
        }
    };
    add(std::abs(1.0 - q));
    add(1.0 + q);
    add(std::abs(k_cut - q));
    if (q < 2.0) {
        // The resonance e1 = -e2 touches |p| = 1; refine geometrically there.
        for (double s = std::max(0.25 * std::abs(v), 2.0e-5); s < 0.5; s *= 6.0) {
            add(1.0 - s);
            add(1.0 + s);
        }
    }
    std::sort(edges.begin(), edges.end());
    Z total{};
    for (std::size_t e = 0; e + 1 < edges.size(); ++e) {
        const double a = edges[e];
        const double b = edges[e + 1];
        if (b - a < 1.0e-12) {
            continue;
        }
        for (std::size_t i = 0; i < rule.x.size(); ++i) {
            const double p = a + 0.5 * (b - a) * (rule.x[i] + 1.0);
            total += 0.5 * (b - a) * rule.w[i] * integrand(p);
        }
    }
    return total;
}

[[nodiscard]] inline Z chi_pp(double Q, double nu, double k_cut, const GaussRule& rule)
{
    return -pi_pp(Q, nu, k_cut, rule);
}

}  // namespace mosaiq::lindhard::phase1::dyn
