/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — momentum- and frequency-dependent parquet kernel
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * T = 0, imaginary frequency axis. Frequencies are measured from E_F.
 *   I_t(k,k';w,w';q,W) = Lambda + Phi_u(|k-k'|, w-w') + Phi_s(|k+k'+q|, w+w'+W)
 * Reduced signatures read the same function on a reference cut: the outer
 * leg sits on the Fermi surface (k* = k_F x, w* = 0) and the inner leg is
 * k*' = k* - t n (averaged over n) and/or w*' = -nu.
 *
 *   Gamma(k,w) = gamma + int K G(k',w') G(k'+q,w'+W) Gamma(k',w') dk' dw'/(2pi)^4
 *   Sigma(k,w) = int K G(k',w') dk' dw'/(2pi)^4          (K = dSigma/dG)
 *
 * Each sinc momentum node owns a radial cell; G and GG are cell averages, so
 * the Fermi-surface weight of the static limit is kept on a finite grid and
 * GG (G1^-1 - G0^-1) = G0 - G1 holds node by node.
 * Direct substitution only. claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/DynamicChannelBubbles.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstdint>
#include <functional>
#include <numbers>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace mosaiq::lindhard::phase1::dyn {

enum class KernelDependence : std::uint8_t {
    Full,
    KIndepOmegaTransfer,
    KTransferOmegaIndep,
    BothTransfer,
};

inline constexpr std::array<KernelDependence, 4> all_dependences{
    KernelDependence::Full, KernelDependence::KIndepOmegaTransfer,
    KernelDependence::KTransferOmegaIndep, KernelDependence::BothTransfer};

[[nodiscard]] constexpr std::string_view dependence_name(KernelDependence d) noexcept
{
    switch (d) {
    case KernelDependence::Full:
        return "full";
    case KernelDependence::KIndepOmegaTransfer:
        return "k_indep_omega_transfer";
    case KernelDependence::KTransferOmegaIndep:
        return "k_transfer_omega_indep";
    case KernelDependence::BothTransfer:
        return "both_transfer";
    }
    return "unknown";
}

[[nodiscard]] constexpr std::string_view dependence_signature(KernelDependence d) noexcept
{
    switch (d) {
    case KernelDependence::Full:
        return "I_t(k,k';w,w';q,W)";
    case KernelDependence::KIndepOmegaTransfer:
        return "I_t(k,k';w-w';q,W)";
    case KernelDependence::KTransferOmegaIndep:
        return "I_t(|k-k'|;w,w';q,W)";
    case KernelDependence::BothTransfer:
        return "I_t(|k-k'|;w-w';q,W)";
    }
    return "unknown";
}

[[nodiscard]] inline KernelDependence parse_dependence(std::string_view s)
{
    for (const auto d : all_dependences) {
        if (s == dependence_name(d)) {
            return d;
        }
    }
    throw std::invalid_argument(
        "kernel must be full, k_indep_omega_transfer, k_transfer_omega_indep, or both_transfer");
}

[[nodiscard]] constexpr bool k_independent(KernelDependence d) noexcept
{
    return d == KernelDependence::Full || d == KernelDependence::KIndepOmegaTransfer;
}

[[nodiscard]] constexpr bool w_independent(KernelDependence d) noexcept
{
    return d == KernelDependence::Full || d == KernelDependence::KTransferOmegaIndep;
}

/// Execution hook over the outer (k, omega) indices.
class KOmegaExecutor {
public:
    using CellKernel = std::function<void(std::size_t, std::size_t, double*)>;
    virtual ~KOmegaExecutor() = default;
    virtual void map_kw(std::size_t n_k, std::size_t n_w, std::size_t width,
                        std::span<double> out, const CellKernel& kernel) const = 0;
};

inline void map_kw(const KOmegaExecutor* ex, std::size_t n_k, std::size_t n_w,
                   std::size_t width, std::vector<double>& out,
                   const KOmegaExecutor::CellKernel& fn)
{
    out.assign(n_k * n_w * width, 0.0);
    if (out.empty()) {
        return;
    }
    if (ex != nullptr) {
        ex->map_kw(n_k, n_w, width, std::span<double>{out}, fn);
        return;
    }
    for (std::size_t i = 0; i < n_k; ++i) {
        for (std::size_t w = 0; w < n_w; ++w) {
            fn(i, w, out.data() + (i * n_w + w) * width);
        }
    }
}

inline void store(double* p, Z v) noexcept
{
    p[0] = v.real();
    p[1] = v.imag();
}
[[nodiscard]] inline Z load(const double* p) noexcept { return Z{p[0], p[1]}; }

// Fast complex arithmetic for the inner loops (finite operands).
[[nodiscard]] inline Z mul(Z a, Z b) noexcept
{
    return Z{a.real() * b.real() - a.imag() * b.imag(),
             a.real() * b.imag() + a.imag() * b.real()};
}

struct DynamicGridSpec {
    int n_below{12};       ///< radial sinc cells below the Fermi-surface cell
    int n_mu{16};          ///< polar sinc cells
    int n_phi{12};         ///< azimuthal samples on (0, pi)
    int n_w_half{16};      ///< frequency nodes per sign
    double k_max_bar{3.0};
    double cluster{0.25};  ///< c in k/k_F = 1 + c sinh(u)
    double mu_extent{2.5};
    int n_q_table{160};
    double factor_tol{1.0e-8};
    bool finite_w{false};    ///< finite-W treatment (set by the loop for W > 0)
    int n_pair_sub{3};       ///< Gauss points per panel of the pair rule
};

struct KNode {
    double kx{0.0};
    double kt{0.0};
    double xi_a{0.0};
    double xi_b{0.0};
    double weight{0.0};
    double delta{0.0};  ///< xi(k+q) - xi(k)
};

struct DynamicGrid {
    DynamicGridSpec spec{};
    double k_f{0.0};
    double e_f{0.0};
    double q{0.0};
    double W{0.0};  ///< external imaginary frequency Omega
    double k_cut_bar{0.0};
    int n_r{0};
    std::vector<KNode> nodes{};
    KNode obs{};
    std::vector<double> w{};
    std::vector<double> ww{};  ///< includes 1/(2 pi)
    bool finite_w{false};      ///< both legs of Sigma live on the absolute nodes w
};

[[nodiscard]] inline DynamicGrid make_dynamic_grid(const DynamicGridSpec& spec, double k_f,
                                                   double q, double W)
{
    if (spec.n_below < 1 || spec.n_mu < 1 || spec.n_phi < 1 || spec.n_w_half < 2 ||
        !(spec.k_max_bar > 2.0)) {
        throw std::invalid_argument("dynamic grid: invalid specification");
    }
    DynamicGrid g;
    g.spec = spec;
    g.k_f = k_f;
    g.e_f = 0.5 * k_f * k_f;
    g.q = q;
    g.W = W;

    // Fit c so that the cells tile [0, k_max] exactly with one cell on k_F.
    const double ext = spec.k_max_bar - 1.0;
    const double lo_n = spec.n_below + 0.5;
    const int n_above = std::max(spec.n_below + 1, static_cast<int>(std::lround(
        lo_n * std::asinh(ext / spec.cluster) / std::asinh(1.0 / spec.cluster) - 0.5)));
    const double ratio = (n_above + 0.5) / lo_n;
    double c_lo = 1.0e-6, c_hi = 1.0e3;
    for (int it = 0; it < 200; ++it) {
        const double m = std::sqrt(c_lo * c_hi);
        ((std::asinh(ext / m) / std::asinh(1.0 / m) < ratio) ? c_lo : c_hi) = m;
    }
    const double c = std::sqrt(c_lo * c_hi);
    const double h = std::asinh(1.0 / c) / lo_n;
    g.n_r = spec.n_below + n_above + 1;
    const auto xmap = [&](double u) { return std::max(0.0, 1.0 + c * std::sinh(u)); };
    g.k_cut_bar = spec.k_max_bar;

    const double hs = 2.0 * spec.mu_extent / spec.n_mu;
    const double meas = 1.0 / (4.0 * std::numbers::pi * std::numbers::pi);
    for (int i = -spec.n_below; i <= n_above; ++i) {
        const double ka = (i == -spec.n_below) ? 0.0 : k_f * xmap((i - 0.5) * h);
        const double kb = k_f * (i == n_above ? spec.k_max_bar : xmap((i + 0.5) * h));
        const double k = k_f * xmap(i * h);
        const double vol = (kb * kb * kb - ka * ka * ka) / 3.0;
        for (int m = 0; m < spec.n_mu; ++m) {
            const double s0 = -spec.mu_extent + m * hs;
            const double m0 = m == 0 ? -1.0 : std::tanh(s0);
            const double m1 = m == spec.n_mu - 1 ? 1.0 : std::tanh(s0 + hs);
            const double mu = 0.5 * (m0 + m1);
            KNode n;
            n.kx = k * mu;
            n.kt = k * std::sqrt(std::max(0.0, 1.0 - mu * mu));
            n.xi_a = 0.5 * ka * ka - g.e_f;
            n.xi_b = 0.5 * kb * kb - g.e_f;
            n.weight = meas * vol * (m1 - m0);
            n.delta = n.kx * q + 0.5 * q * q;
            g.nodes.push_back(n);
        }
    }
    g.obs.kx = k_f;
    g.obs.delta = k_f * q + 0.5 * q * q;

    const GaussRule r(spec.n_w_half);
    const double s = g.e_f;
    std::vector<double> pos, wt;
    for (std::size_t i = 0; i < r.x.size(); ++i) {
        const double t = 0.5 * (r.x[i] + 1.0);
        pos.push_back(s * t / (1.0 - t));
        wt.push_back(0.5 * r.w[i] * s / ((1.0 - t) * (1.0 - t)) / (2.0 * std::numbers::pi));
    }
    for (std::size_t i = pos.size(); i-- > 0;) {
        g.w.push_back(-pos[i]);
        g.ww.push_back(wt[i]);
    }
    g.w.insert(g.w.end(), pos.begin(), pos.end());
    g.ww.insert(g.ww.end(), wt.begin(), wt.end());
    // Sigma and Gamma are smooth in w and keep these nodes; the kinks of GG
    // at w = -W and w = 0 are resolved by the pair rule below.
    g.finite_w = spec.finite_w && W > 0.0;
    return g;
}

// ---------------------------------------------------------------- propagators

[[nodiscard]] inline Z clog1p(Z r) noexcept
{
    if (std::abs(r) < 1.0e-4) {
        return r * (1.0 - r * (0.5 - r * (1.0 / 3.0 - r * 0.25)));
    }
    return std::log(1.0 + r);
}

/// (1/(b-a)) int_a^b dxi/(z-xi).
[[nodiscard]] inline Z cell_G(Z z, double a, double b) noexcept
{
    return (std::log(z - a) - std::log(z - b)) / (b - a);
}

/// (1/(b-a)) int_a^b dxi/((z0-xi)(z1-xi)) = (<G1>-<G0>)/(z0-z1).
[[nodiscard]] inline Z cell_pair(Z z0, Z z1, double a, double b) noexcept
{
    const Z d = z0 - z1;
    const Z A = z1 - a;
    const Z B = z1 - b;
    const double L = b - a;
    if ((z0.imag() < 0.0) != (z1.imag() < 0.0)) {
        return (cell_G(z1, a, b) - cell_G(z0, a, b)) / d;
    }
    if (std::abs(d) <= 1.0e-7 * std::min(std::abs(A), std::abs(B))) {
        // Series of [log1p(d/B) - log1p(d/A)]/d.
        const Z ia = 1.0 / A;
        const Z ib = 1.0 / B;
        return ((ib - ia) - 0.5 * d * (ib * ib - ia * ia)) / L;
    }
    return (clog1p(d / B) - clog1p(d / A)) / (d * L);
}

// ------------------------------------------------------ finite-W pair measure

/// log(1 + r) accurate for small |r|.
[[nodiscard]] inline Z clog1p_acc(Z r) noexcept
{
    const double m = std::abs(r);
    if (m < 1.0e-2) {
        Z t = r, s = r;
        for (int k = 2; k <= 9; ++k) {
            t *= -r;
            s += t / static_cast<double>(k);
        }
        return s;
    }
    return Z{0.5 * std::log1p(2.0 * r.real() + std::norm(r)), std::arg(1.0 + r)};
}

/// (1/(b-a)) int_a^b dxi/(z-xi), stable far from the cell.
[[nodiscard]] inline Z cell_G_acc(Z z, double a, double b) noexcept
{
    const Z A = z - a, B = z - b;
    const double L = b - a;
    if (std::abs(A) > std::abs(B)) {
        return -clog1p_acc(-L / A) / L;
    }
    return clog1p_acc(L / B) / L;
}

/// Cell average of 1/((z0-xi)(z1-xi)) with d = z0 - z1 supplied exactly.
[[nodiscard]] inline Z cell_pair_acc(Z z0, Z z1, Z d, double a, double b) noexcept
{
    if ((z0.imag() < 0.0) != (z1.imag() < 0.0)) {
        return (cell_G_acc(z1, a, b) - cell_G_acc(z0, a, b)) / d;
    }
    const Z A = z1 - a, B = z1 - b;
    const double L = b - a;
    if (std::abs(d) <= 1.0e-6 * std::min(std::abs(A), std::abs(B))) {
        const Z ia = 1.0 / A, ib = 1.0 / B;
        return ((ib - ia) - 0.5 * d * (ib * ib - ia * ia)) / L;
    }
    return (clog1p_acc(d / B) - clog1p_acc(d / A)) / (d * L);
}

/// Interpolation stencil; the edge value is held beyond the ends.
struct Stencil {
    std::array<std::size_t, 4> i{};
    std::array<double, 4> c{};
    std::size_t n{0};
    template <class F>
    [[nodiscard]] Z eval(F&& f) const
    {
        Z s{};
        for (std::size_t m = 0; m < n; ++m) {
            s += c[m] * f(i[m]);
        }
        return s;
    }
};

/// C1 cubic Hermite interpolation in y = asinh(w / y0). The weights depend
/// only on w, so the same stencil scatters quadrature weights back.
[[nodiscard]] inline Stencil make_stencil(const std::vector<double>& y, double y0, double w)
{
    Stencil st;
    const double v = std::asinh(w / y0);
    const std::size_t N = y.size();
    if (v <= y.front() || v >= y.back()) {
        st.n = 1;
        st.i[0] = v <= y.front() ? 0 : N - 1;
        st.c[0] = 1.0;
        return st;
    }
    const auto k =
        static_cast<std::size_t>(std::upper_bound(y.begin(), y.end(), v) - y.begin()) - 1;
    const double h = y[k + 1] - y[k];
    const double t = (v - y[k]) / h;
    const double h00 = (1.0 + 2.0 * t) * (1.0 - t) * (1.0 - t);
    const double h10 = t * (1.0 - t) * (1.0 - t) * h;
    const double h01 = t * t * (3.0 - 2.0 * t);
    const double h11 = t * t * (t - 1.0) * h;
    const std::size_t b = k == 0 ? 0 : k - 1;
    st.n = std::min<std::size_t>(4, N - b);
    for (std::size_t m = 0; m < st.n; ++m) {
        st.i[m] = b + m;
    }
    const auto add = [&](std::size_t i, double c) { st.c[i - b] += c; };
    // Slope at node i: three-point derivative on the nonuniform nodes.
    const auto slope = [&](std::size_t i, double c) {
        if (i == 0 || i + 1 == N) {
            const std::size_t l = i == 0 ? 0 : N - 2;
            const double e = c / (y[l + 1] - y[l]);
            add(l, -e);
            add(l + 1, e);
            return;
        }
        const double hl = y[i] - y[i - 1], hr = y[i + 1] - y[i];
        const double cl = -hr / (hl * (hl + hr));
        const double cr = hl / (hr * (hl + hr));
        add(i - 1, c * cl);
        add(i, -c * (cl + cr));
        add(i + 1, c * cr);
    };
    add(k, h00);
    add(k + 1, h01);
    slope(k, h10);
    slope(k + 1, h11);
    return st;
}

/// Composite Gauss rule over the whole axis. Panels end at every source node
/// and at each kink; long panels are split geometrically away from the kinks.
inline void composite_rule(const std::vector<double>& src, const std::vector<double>& kinks,
                           double scale, int n_sub, std::vector<double>& x,
                           std::vector<double>& wt)
{
    std::vector<double> e(src);
    e.insert(e.end(), kinks.begin(), kinks.end());
    // Geometric refinement around each kink, out to the source range and beyond.
    const double reach = std::max(std::abs(src.front()), std::abs(src.back()));
    double span = 4.0 * reach + 8.0 * scale;
    for (const double c : kinks) {
        span = std::max(span, 2.0 * std::abs(c));
    }
    for (const double c : kinks) {
        for (double d = 0.02 * scale; d < span; d *= 3.0) {
            e.push_back(c - d);
            e.push_back(c + d);
        }
    }
    std::sort(e.begin(), e.end());
    std::vector<double> u{e.front()};
    for (const double v : e) {
        if (v - u.back() > 1.0e-9 * scale) {
            u.push_back(v);
        }
    }
    const GaussRule r(n_sub);
    const double tp = 2.0 * std::numbers::pi;
    x.clear();
    wt.clear();
    const GaussRule tail(8);
    const auto add_tail = [&](double c, double sg) {
        const double s = std::max(scale, std::abs(c));
        for (std::size_t i = 0; i < tail.x.size(); ++i) {
            const double t = 0.5 * (tail.x[i] + 1.0);
            x.push_back(c + sg * s * t / (1.0 - t));
            wt.push_back(0.5 * tail.w[i] * s / ((1.0 - t) * (1.0 - t)) / tp);
        }
    };
    add_tail(u.front(), -1.0);
    for (std::size_t p = 0; p + 1 < u.size(); ++p) {
        const double L = 0.5 * (u[p + 1] - u[p]);
        for (std::size_t i = 0; i < r.x.size(); ++i) {
            x.push_back(u[p] + L * (r.x[i] + 1.0));
            wt.push_back(L * r.w[i] / tp);
        }
    }
    add_tail(u.back(), 1.0);
}

/// Self-energies on the source nodes; row j starts at j * stride.
struct PairSource {
    const std::vector<Z>* Sa{nullptr};  ///< Sigma(k, w)
    const std::vector<Z>* Sb{nullptr};  ///< Sigma(k+q, w) at absolute w
    std::size_t stride{0};
    double dmu{0.0};
    double amp{1.0};
};

struct PairNodes {
    std::vector<double> s{}, wt{};
    std::vector<Stencil> at{}, other{};
};

struct PairRule {
    PairNodes same{};  ///< absolute w, kink at 0; other = w - W
    PairNodes pair{};  ///< pair w, kinks at -W and 0; other = w + W
    Stencil ref{};
};

/// `src` holds the source nodes already expressed in the units of g.
[[nodiscard]] inline PairRule make_pair_rule(const DynamicGrid& g, const std::vector<double>& src)
{
    if (g.spec.n_pair_sub < 1) {
        throw std::invalid_argument("dynamic grid: invalid pair rule");
    }
    const double y0 = 0.05 * g.e_f;
    std::vector<double> y(src.size());
    for (std::size_t i = 0; i < src.size(); ++i) {
        y[i] = std::asinh(src[i] / y0);
    }
    PairRule r;
    const auto fill = [&](PairNodes& p, const std::vector<double>& kinks, double sh) {
        composite_rule(src, kinks, g.e_f, g.spec.n_pair_sub, p.s, p.wt);
        for (const double s : p.s) {
            p.at.push_back(make_stencil(y, y0, s));
            p.other.push_back(make_stencil(y, y0, s + sh));
        }
    };
    fill(r.same, {0.0}, -g.W);
    fill(r.pair, {-g.W, 0.0}, g.W);
    r.ref = make_stencil(y, y0, 0.0);
    return r;
}

/// Exact rearrangement of int f(w) G_a(w) G_b(w+W) dw, with
/// G_a(w) = <1/(iw + dmu - xi - S_a(w))>,
/// G_b(w) = <1/(iw + dmu - delta - xi - S_b(w))>,
/// d(w) = G_b^-1(w+W) - G_a^-1(w) and a constant D0 per node:
///   int f GG = int f(w) (G_a(w) - G_b(w)) / D0
///            + int [f(w) - f(w-W)] G_b(w) / D0
///            + int f(w) GG(w) (D0 - d(w)) / D0.
/// The O(1) parts that cancel between (-W, 0) and the rest of the axis drop
/// out analytically. G_b is the same propagator that enters Sigma(k+q), so
/// the discrete identity GG d = G_a - G_b(w+W) holds node by node.
/// emit(at, other, local, moved) contributes
/// local f(at) + moved [f(at) - f(other)].
template <class Emit>
inline void for_each_pair_weight(const DynamicGrid& g, std::size_t j, const PairRule& r,
                                 const PairSource& src, Emit&& emit)
{
    const KNode& nd = g.nodes[j];
    const Z* A = src.Sa->data() + j * src.stride;
    const Z* B = src.Sb->data() + j * src.stride;
    const auto sa = [&](const Stencil& t) {
        return src.amp * t.eval([&](std::size_t i) { return A[i]; });
    };
    const auto sb = [&](const Stencil& t) {
        return src.amp * t.eval([&](std::size_t i) { return B[i]; });
    };
    Z ref = sb(r.ref) - sa(r.ref);
    if (std::abs(ref.imag()) > 0.5 * g.W) {
        ref = Z{ref.real(), 0.0};  // any constant D0 is exact; keep |Im D0| >= W/2
    }
    const double a = nd.xi_a, b = nd.xi_b;
    const Z inv = 1.0 / (Z{-nd.delta, g.W} - ref);
    for (std::size_t p = 0; p < r.same.s.size(); ++p) {
        const Z A0 = sa(r.same.at[p]);
        const Z dab = nd.delta + (sb(r.same.at[p]) - A0);  // za - zb
        const Z za = Z{src.dmu, r.same.s[p]} - A0;
        const Z zb = za - dab;
        const Z c = r.same.wt[p] * inv;
        emit(r.same.at[p], r.same.other[p], c * (-dab * cell_pair_acc(za, zb, dab, a, b)),
             c * cell_G_acc(zb, a, b));
    }
    for (std::size_t p = 0; p < r.pair.s.size(); ++p) {
        const Z A0 = sa(r.pair.at[p]);
        const Z dS1 = sb(r.pair.other[p]) - A0;
        const Z rem = dS1 - ref;  // D0 - d
        if (rem == Z{}) {
            continue;
        }
        const Z za = Z{src.dmu, r.pair.s[p]} - A0;
        const Z d = Z{-nd.delta, g.W} - dS1;
        emit(r.pair.at[p], r.pair.at[p],
             (r.pair.wt[p] * inv) * (rem * cell_pair_acc(za, za + d, -d, a, b)), Z{});
    }
}

// ------------------------------------------------------------ channel tables

/// Frozen bubbles on a (Q, nu) table. nu >= 0; chi(Q,-nu) = conj(chi(Q,nu)).
struct BubbleTable {
    std::vector<double> Q{};    // reduced
    std::vector<double> nu{};   // reduced, ascending from 0
    std::vector<Z> chi{};       // [iq][inu]

    struct Loc {
        std::size_t i;
        double f;
    };
    [[nodiscard]] static Loc locate(const std::vector<double>& x, double v) noexcept
    {
        if (v <= x.front()) {
            return {0, 0.0};
        }
        if (v >= x.back()) {
            return {x.size() - 2, 1.0};
        }
        const auto it = std::upper_bound(x.begin(), x.end(), v);
        const auto i = static_cast<std::size_t>(it - x.begin()) - 1;
        return {i, (v - x[i]) / (x[i + 1] - x[i])};
    }
    [[nodiscard]] Z at_q(std::size_t iq, double v) const noexcept
    {
        const Loc l = locate(nu, std::abs(v));
        const Z* row = chi.data() + iq * nu.size();
        const Z c = (1.0 - l.f) * row[l.i] + l.f * row[l.i + 1];
        return v < 0.0 ? std::conj(c) : c;
    }
    [[nodiscard]] Z at(double q, double v) const noexcept
    {
        const Loc l = locate(Q, q);
        return (1.0 - l.f) * at_q(l.i, v) + l.f * at_q(l.i + 1, v);
    }
};

[[nodiscard]] inline Z ladder(Z I, Z chi)
{
    const Z den = 1.0 - I * chi;
    if (!(std::abs(den) > 0.0)) {
        throw std::runtime_error("dynamic parquet: singular ladder");
    }
    return I * chi * I / den;
}

struct EnsembleSample {
    double Q_u, Q_s, nu_u, nu_s, weight;
    Z chi_u, chi_s;
};

struct FrozenChannels {
    BubbleTable u{}, s{};
    Z chi_t{};
    std::vector<EnsembleSample> ens{};
};

[[nodiscard]] inline FrozenChannels build_frozen_channels(const DynamicGrid& g,
                                                          const KOmegaExecutor* ex)
{
    FrozenChannels ch;
    const double qb = g.q / g.k_f;
    const double Wb = g.W / g.e_f;
    const double qmax = 2.0 * g.k_cut_bar + 3.0 * qb + 0.05;
    const int nq = g.spec.n_q_table;
    std::vector<double> Q(static_cast<std::size_t>(nq));
    for (int i = 0; i < nq; ++i) {
        const double t = static_cast<double>(i) / (nq - 1);
        Q[static_cast<std::size_t>(i)] = qmax * t * (0.35 + 0.65 * t);
    }
    const double numax = (2.0 * g.w.back() + 3.0 * std::abs(g.W)) / g.e_f * 1.01 + 1.0;
    std::vector<double> nu{0.0};
    for (double v = 1.0e-3; v < numax; v *= 1.12) {
        nu.push_back(v);
    }
    nu.push_back(numax);
    if (g.finite_w) {
        // Put the external (q, W) on the tables.
        const auto insert = [](std::vector<double>& x, double v) {
            const auto it = std::lower_bound(x.begin(), x.end(), v);
            if (it == x.end() || it == x.begin()) {
                return;
            }
            const double gap = 1.0e-3 * (*it - *(it - 1));
            if (*it - v > gap && v - *(it - 1) > gap) {
                x.insert(it, v);
            }
        };
        insert(Q, qb);
        insert(nu, Wb);
        insert(nu, 2.0 * Wb);
    }

    const GaussRule rule(10);
    std::vector<double> buf;
    const std::size_t nn = nu.size();
    map_kw(ex, Q.size(), nn, 4, buf, [&](std::size_t i, std::size_t j, double* o) {
        store(o, g.finite_w ? chi_ph_stable(Q[i], nu[j]) : chi_ph(Q[i], nu[j]));
        const Z pp = chi_pp(Q[i], nu[j], g.k_cut_bar, rule);
        store(o + 2, j == 0 ? Z{pp.real(), 0.0} : pp);
    });
    ch.u.Q = ch.s.Q = Q;
    ch.u.nu = ch.s.nu = nu;
    ch.u.chi.resize(Q.size() * nn);
    ch.s.chi.resize(Q.size() * nn);
    for (std::size_t i = 0; i < Q.size() * nn; ++i) {
        ch.u.chi[i] = load(&buf[4 * i]);
        ch.s.chi[i] = load(&buf[4 * i + 2]);
    }
    ch.chi_t = g.finite_w ? chi_ph_stable(qb, Wb) : chi_ph(qb, Wb);

    // Reference ensemble for cross-channel coupling: k, k' on the Fermi
    // surface and fermionic frequencies drawn from the Fermi-sea distribution
    // rho(w) = int_0^1 dxi (xi/pi)/(w^2+xi^2) = ln(1+1/w^2)/(2 pi).
    const int nf = 16;
    std::vector<double> fw;
    {
        // Equal-probability midpoints of the positive half, mirrored.
        const int half = nf / 2;
        double cdf = 0.0, prev = 0.0;
        int m = 0;
        const int steps = 200000;
        for (int st = 0; st < steps && m < half; ++st) {
            const double a = 1.0e-7 * std::pow(1.0e11, static_cast<double>(st) / steps);
            const double b = 1.0e-7 * std::pow(1.0e11, static_cast<double>(st + 1) / steps);
            const double mid = 0.5 * (a + b);
            prev = cdf;
            cdf += (b - a) * std::log1p(1.0 / (mid * mid)) / std::numbers::pi;
            const double target = (m + 0.5) / half;
            if (cdf >= target && prev < target) {
                fw.push_back(mid);
                fw.push_back(-mid);
                ++m;
            }
        }
    }
    const GaussRule ang(16);
    const double pf = 1.0 / static_cast<double>(fw.size());
    for (std::size_t m = 0; m < ang.x.size(); ++m) {
        const double mu = ang.x[m];
        const double kt = std::sqrt(1.0 - mu * mu);
        const double qu = std::hypot(1.0 - mu, kt);
        const double qs = std::hypot(1.0 + mu + qb, kt);
        for (const double a : fw) {
            for (const double b : fw) {
                EnsembleSample e{};
                e.Q_u = qu;
                e.Q_s = qs;
                e.nu_u = a - b;
                e.nu_s = a + b + Wb;
                e.weight = 0.5 * ang.w[m] * pf * pf;
                e.chi_u = ch.u.at(qu, e.nu_u);
                e.chi_s = ch.s.at(qs, e.nu_s);
                ch.ens.push_back(e);
            }
        }
    }
    return ch;
}

struct DynamicParquet {
    Z Lambda{}, I_s{}, I_t{}, I_u{}, Phi_s{}, Phi_t{}, Phi_u{};
    double residual{0.0};
    int iterations{0};
};

[[nodiscard]] inline DynamicParquet solve_dynamic_parquet(const FrozenChannels& ch, Z Lambda)
{
    DynamicParquet p;
    p.Lambda = Lambda;
    for (int it = 0; it < 500; ++it) {
        const Z Is = Lambda + p.Phi_t + p.Phi_u;
        const Z Iu = Lambda + p.Phi_t + p.Phi_s;
        Z ps{}, pu{};
        for (const auto& e : ch.ens) {
            ps += e.weight * ladder(Is, e.chi_s);
            pu += e.weight * ladder(Iu, e.chi_u);
        }
        const Z pt = ladder(Lambda + p.Phi_s + p.Phi_u, ch.chi_t);
        p.residual = std::max({std::abs(ps - p.Phi_s), std::abs(pu - p.Phi_u),
                               std::abs(pt - p.Phi_t)});
        p.Phi_s = ps;
        p.Phi_u = pu;
        p.Phi_t = pt;
        p.iterations = it + 1;
        if (!std::isfinite(p.residual)) {
            throw std::runtime_error("dynamic parquet: non-finite update");
        }
        if (p.residual < 1.0e-14) {
            p.I_s = Lambda + p.Phi_t + p.Phi_u;
            p.I_u = Lambda + p.Phi_t + p.Phi_s;
            p.I_t = Lambda + p.Phi_s + p.Phi_u;
            return p;
        }
    }
    throw std::runtime_error("dynamic parquet: channel coupling did not close");
}

// ------------------------------------------------------------- factorization

/// Eigen-decomposition of a Hermitian matrix by cyclic Jacobi.
inline void hermitian_eigen(std::vector<Z>& A, std::size_t n, std::vector<Z>& V)
{
    V.assign(n * n, Z{});
    for (std::size_t i = 0; i < n; ++i) {
        V[i * n + i] = 1.0;
    }
    double scale = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
        scale += std::norm(A[i * n + i]);
    }
    for (int sweep = 0; sweep < 60; ++sweep) {
        double off = 0.0;
        for (std::size_t p = 0; p < n; ++p) {
            for (std::size_t q = p + 1; q < n; ++q) {
                off += std::norm(A[p * n + q]);
            }
        }
        if (off <= 1.0e-30 * scale) {
            return;
        }
        for (std::size_t p = 0; p < n; ++p) {
            for (std::size_t q = p + 1; q < n; ++q) {
                const Z apq = A[p * n + q];
                const double m = std::abs(apq);
                if (m <= 1.0e-300 || m * m <= 1.0e-34 * scale) {
                    continue;
                }
                const Z ph = apq / m;
                const double app = A[p * n + p].real();
                const double aqq = A[q * n + q].real();
                const double th = (aqq - app) / (2.0 * m);
                const double t = (th >= 0 ? 1.0 : -1.0) / (std::abs(th) + std::sqrt(th * th + 1.0));
                const double c = 1.0 / std::sqrt(t * t + 1.0);
                const double s = t * c;
                // Columns: new_p = c p - s conj(ph) q ; new_q = s ph p + c q
                const Z sp = s * std::conj(ph);
                const Z sq = s * ph;
                for (std::size_t k = 0; k < n; ++k) {
                    const Z x = A[k * n + p], y = A[k * n + q];
                    A[k * n + p] = c * x - mul(sp, y);
                    A[k * n + q] = mul(sq, x) + c * y;
                    const Z vx = V[k * n + p], vy = V[k * n + q];
                    V[k * n + p] = c * vx - mul(sp, vy);
                    V[k * n + q] = mul(sq, vx) + c * vy;
                }
                for (std::size_t k = 0; k < n; ++k) {
                    const Z x = A[p * n + k], y = A[q * n + k];
                    A[p * n + k] = c * x - mul(sq, y);
                    A[q * n + k] = mul(sp, x) + c * y;
                }
            }
        }
    }
}

/// M[iq][c] ~ sum_a F[iq][a] B[a][c].
struct Factors {
    std::size_t nq{0}, nc{0}, r{0};
    std::vector<Z> F{}, B{};
    double error{0.0};
};

/// Projection of M on a held basis F, so that the factors depend smoothly
/// on the coupling. Returns false once the error has grown tenfold.
[[nodiscard]] inline bool project_on_basis(const std::vector<Z>& M, std::size_t nq,
                                           std::size_t nc, const Factors& basis, Factors& f)
{
    f.nq = nq;
    f.nc = nc;
    f.r = basis.r;
    f.F = basis.F;
    f.B.assign(f.r * nc, Z{});
    for (std::size_t i = 0; i < nq; ++i) {
        for (std::size_t a = 0; a < f.r; ++a) {
            const Z cu = std::conj(f.F[i * f.r + a]);
            for (std::size_t c = 0; c < nc; ++c) {
                f.B[a * nc + c] += mul(cu, M[i * nc + c]);
            }
        }
    }
    double mx = 0.0, err = 0.0;
    for (std::size_t i = 0; i < nq; i += 7) {
        for (std::size_t c = 0; c < nc; c += 5) {
            Z s{};
            for (std::size_t a = 0; a < f.r; ++a) {
                s += mul(f.F[i * f.r + a], f.B[a * nc + c]);
            }
            const Z m = M[i * nc + c];
            mx = std::max(mx, std::abs(m));
            err = std::max(err, std::abs(s - m));
        }
    }
    f.error = mx > 0 ? err / mx : 0.0;
    return f.error <= 10.0 * basis.error;
}

[[nodiscard]] inline Factors factorize(const std::vector<Z>& M, std::size_t nq, std::size_t nc,
                                       double tol, Factors* held = nullptr)
{
    Factors f;
    f.nq = nq;
    f.nc = nc;
    if (held != nullptr && held->nq == nq && held->nc == nc && held->r > 0 &&
        project_on_basis(M, nq, nc, *held, f)) {
        return f;
    }
    f = Factors{};
    f.nq = nq;
    f.nc = nc;
    if (nq == 1 || nc == 1) {
        f.r = 1;
        if (nq == 1) {
            f.F = {Z{1.0, 0.0}};
            f.B = M;
        } else {
            f.F = M;
            f.B = {Z{1.0, 0.0}};
        }
        return f;
    }
    std::vector<Z> Gm(nq * nq);
    for (std::size_t i = 0; i < nq; ++i) {
        for (std::size_t j = i; j < nq; ++j) {
            Z s{};
            for (std::size_t c = 0; c < nc; ++c) {
                s += mul(M[i * nc + c], std::conj(M[j * nc + c]));
            }
            Gm[i * nq + j] = s;
            Gm[j * nq + i] = std::conj(s);
        }
    }
    std::vector<Z> V;
    hermitian_eigen(Gm, nq, V);
    std::vector<std::size_t> idx(nq);
    for (std::size_t i = 0; i < nq; ++i) {
        idx[i] = i;
    }
    std::sort(idx.begin(), idx.end(), [&](std::size_t a, std::size_t b) {
        return Gm[a * nq + a].real() > Gm[b * nq + b].real();
    });
    const double top = std::max(Gm[idx[0] * nq + idx[0]].real(), 1e-300);
    std::size_t r = 0;
    while (r < nq && Gm[idx[r] * nq + idx[r]].real() > tol * tol * top) {
        ++r;
    }
    r = std::max<std::size_t>(r, 1);
    f.r = r;
    f.F.resize(nq * r);
    f.B.assign(r * nc, Z{});
    for (std::size_t a = 0; a < r; ++a) {
        for (std::size_t i = 0; i < nq; ++i) {
            const Z u = V[i * nq + idx[a]];
            f.F[i * r + a] = u;
            const Z cu = std::conj(u);
            for (std::size_t c = 0; c < nc; ++c) {
                f.B[a * nc + c] += mul(cu, M[i * nc + c]);
            }
        }
    }
    double mx = 0.0, err = 0.0;
    for (std::size_t i = 0; i < nq; i += 7) {
        for (std::size_t c = 0; c < nc; c += 5) {
            Z s{};
            for (std::size_t a = 0; a < r; ++a) {
                s += f.F[i * r + a] * f.B[a * nc + c];
            }
            mx = std::max(mx, std::abs(M[i * nc + c]));
            err = std::max(err, std::abs(s - M[i * nc + c]));
        }
    }
    f.error = mx > 0 ? err / mx : 0.0;
    if (held != nullptr) {
        held->nq = nq;
        held->nc = nc;
        held->r = r;
        held->F = f.F;
        held->error = std::max(f.error, tol);
    }
    return f;
}

// ------------------------------------------------------------------ operator

enum class Chan { U, S };

/// Azimuthally averaged interpolation weights onto the Q table, per (i,j).
struct PairGeometry {
    std::size_t no{0}, ni{0};
    std::vector<std::uint32_t> offset{};
    std::vector<std::uint16_t> bin{};
    std::vector<double> c0{}, c1{};
};

[[nodiscard]] inline const KNode& outer_node(const DynamicGrid& g, std::size_t i)
{
    return i < g.nodes.size() ? g.nodes[i] : g.obs;
}

[[nodiscard]] inline PairGeometry build_geometry(const DynamicGrid& g,
                                                 const std::vector<double>& Q, Chan chan,
                                                 int leg)
{
    PairGeometry geo;
    geo.ni = g.nodes.size();
    geo.no = geo.ni + 1;
    const int M = g.spec.n_phi;
    std::vector<double> cs(static_cast<std::size_t>(M));
    for (int m = 0; m < M; ++m) {
        cs[static_cast<std::size_t>(m)] = std::cos((m + 0.5) * std::numbers::pi / M);
    }
    // s channel on leg 1: (k+q)+(k'+q)+q.
    const double shift = (1.0 + 2.0 * leg) * g.q;
    geo.offset.reserve(geo.no * geo.ni + 1);
    geo.offset.push_back(0);
    std::vector<std::pair<int, std::array<double, 2>>> acc;
    const auto add = [&](int b, double a0, double a1) {
        for (auto& e : acc) {
            if (e.first == b) {
                e.second[0] += a0;
                e.second[1] += a1;
                return;
            }
        }
        acc.push_back({b, {a0, a1}});
    };
    for (std::size_t i = 0; i < geo.no; ++i) {
        const KNode& A = outer_node(g, i);
        for (std::size_t j = 0; j < geo.ni; ++j) {
            const KNode& B = g.nodes[j];
            acc.clear();
            const double dx = chan == Chan::U ? A.kx - B.kx : A.kx + B.kx + shift;
            const double sg = chan == Chan::U ? -1.0 : 1.0;
            const double base = dx * dx + A.kt * A.kt + B.kt * B.kt;
            const double cross = 2.0 * sg * A.kt * B.kt;
            for (const double c : cs) {
                const double Qv = std::sqrt(std::max(0.0, base + cross * c)) / g.k_f;
                const auto l = BubbleTable::locate(Q, Qv);
                const int b = static_cast<int>(l.i);
                add(b, (1.0 - l.f) / M, (1.0 - l.f) * c / M);
                add(b + 1, l.f / M, l.f * c / M);
            }
            for (const auto& e : acc) {
                geo.bin.push_back(static_cast<std::uint16_t>(e.first));
                geo.c0.push_back(e.second[0]);
                geo.c1.push_back(e.second[1]);
            }
            geo.offset.push_back(static_cast<std::uint32_t>(geo.bin.size()));
        }
    }
    return geo;
}

struct Term {
    const PairGeometry* geo{nullptr};  // null: momentum independent
    Factors f{};
    std::vector<Z> U{};  // [i][a][h][j], h < H
    std::size_t H{1};
};

struct LegOperator {
    std::size_t ni{0}, no{0}, nw{0};
    Z Kc{};
    std::vector<Term> terms{};
};

inline void project_geometry(Term& t, std::size_t H, const KOmegaExecutor* ex)
{
    t.H = H;
    if (t.geo == nullptr) {
        return;
    }
    const PairGeometry& geo = *t.geo;
    const std::size_t r = t.f.r;
    const std::size_t width = 2 * r * H * geo.ni;
    std::vector<double> buf;
    map_kw(ex, geo.no, 1, width, buf, [&](std::size_t i, std::size_t, double* o) {
        std::vector<Z> acc(2 * r);
        for (std::size_t j = 0; j < geo.ni; ++j) {
            std::fill(acc.begin(), acc.end(), Z{});
            const std::size_t p = i * geo.ni + j;
            for (std::uint32_t e = geo.offset[p]; e < geo.offset[p + 1]; ++e) {
                const Z* F = &t.f.F[geo.bin[e] * r];
                const double c0 = geo.c0[e], c1 = geo.c1[e];
                for (std::size_t a = 0; a < r; ++a) {
                    acc[a] += c0 * F[a];
                    acc[r + a] += c1 * F[a];
                }
            }
            for (std::size_t a = 0; a < r; ++a) {
                for (std::size_t h = 0; h < H; ++h) {
                    store(o + 2 * ((a * H + h) * geo.ni + j), acc[h * r + a]);
                }
            }
        }
    });
    t.U.resize(buf.size() / 2);
    for (std::size_t i = 0; i < t.U.size(); ++i) {
        t.U[i] = load(&buf[2 * i]);
    }
}

/// out[i][o][c] = sum_{j,v} K(i,o;j,v) X[j][v][c].
/// C = 3: components (0, x, transverse); C = 1: scalar.
/// static_extra[j] is added to sum_v X[j][v][0] for the constant term only.
template <std::size_t C>
[[nodiscard]] std::vector<Z> apply_operator(const LegOperator& op, const std::vector<Z>& X,
                                            const std::vector<Z>* static_extra,
                                            const KOmegaExecutor* ex)
{
    const std::size_t ni = op.ni, no = op.no, nw = op.nw, nwo = nw + 1;
    std::array<Z, C> tot{};
    for (std::size_t p = 0; p < ni * nw; ++p) {
        for (std::size_t c = 0; c < C; ++c) {
            tot[c] += X[p * C + c];
        }
    }
    if (static_extra != nullptr) {
        for (const Z e : *static_extra) {
            tot[0] += e;
        }
    }
    std::vector<Z> xsum(nw * C);
    for (std::size_t j = 0; j < ni; ++j) {
        for (std::size_t p = 0; p < nw * C; ++p) {
            xsum[p] += X[j * nw * C + p];
        }
    }
    const auto harm = [](std::size_t c) -> std::size_t { return c == 2 ? 1 : 0; };

    // Phase 1 over (k, factor): momentum projection of X.
    std::vector<std::size_t> base{0};
    for (const Term& t : op.terms) {
        base.push_back(base.back() + (t.geo != nullptr ? t.f.r : 0));
    }
    const std::size_t R = base.back();
    std::vector<double> proj;
    map_kw(ex, no, R, 2 * nw * C, proj, [&](std::size_t i, std::size_t ga, double* o) {
        std::size_t ti = 0;
        while (ga >= base[ti + 1]) {
            ++ti;
        }
        const Term& t = op.terms[ti];
        const std::size_t a = ga - base[ti];
        const Z* U0 = &t.U[((i * t.f.r + a) * t.H) * ni];
        const Z* U1 = t.H > 1 ? U0 + ni : U0;
        std::vector<Z> acc(nw * C);
        for (std::size_t j = 0; j < ni; ++j) {
            const Z* x = &X[j * nw * C];
            const Z u0 = U0[j], u1 = U1[j];
            for (std::size_t v = 0; v < nw; ++v) {
                for (std::size_t c = 0; c < C; ++c) {
                    acc[v * C + c] += mul(c == 2 ? u1 : u0, x[v * C + c]);
                }
            }
        }
        for (std::size_t p = 0; p < nw * C; ++p) {
            store(o + 2 * p, acc[p]);
        }
    });

    // Phase 2 over (k, omega): frequency contraction.
    std::vector<double> res;
    map_kw(ex, no, nwo, 2 * C, res, [&](std::size_t i, std::size_t o, double* out) {
        std::array<Z, C> acc{};
        for (std::size_t c = 0; c < C; ++c) {
            acc[c] = harm(c) == 0 ? op.Kc * tot[c] : Z{};
        }
        for (std::size_t ti = 0; ti < op.terms.size(); ++ti) {
            const Term& t = op.terms[ti];
            for (std::size_t a = 0; a < t.f.r; ++a) {
                const Z* B = &t.f.B[(a * nwo + o) * nw];
                if (t.geo == nullptr) {
                    for (std::size_t v = 0; v < nw; ++v) {
                        for (std::size_t c = 0; c < C; ++c) {
                            if (harm(c) == 0) {
                                acc[c] += mul(B[v], xsum[v * C + c]);
                            }
                        }
                    }
                } else {
                    const double* y = &proj[((i * R + base[ti] + a) * nw) * C * 2];
                    for (std::size_t v = 0; v < nw; ++v) {
                        for (std::size_t c = 0; c < C; ++c) {
                            acc[c] += mul(B[v], load(y + 2 * (v * C + c)));
                        }
                    }
                }
            }
        }
        for (std::size_t c = 0; c < C; ++c) {
            store(out + 2 * c, acc[c]);
        }
    });
    std::vector<Z> out(res.size() / 2);
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = load(&res[2 * i]);
    }
    return out;
}

// -------------------------------------------------------------- kernel build

struct KernelGeometry {
    KernelDependence dep{KernelDependence::Full};
    PairGeometry u{}, s0{}, s1{};
    /// Finite-W path: momentum bases of the u and s factors, held across
    /// iterations so that truncation changes do not enter the fixed point.
    mutable std::array<Factors, 2> basis{};
    bool frozen_s{true};  ///< false: the s channel is supplied separately
};

[[nodiscard]] inline KernelGeometry build_kernel_geometry(const DynamicGrid& g,
                                                          const FrozenChannels& ch,
                                                          KernelDependence dep,
                                                          bool frozen_s = true)
{
    KernelGeometry kg;
    kg.dep = dep;
    kg.frozen_s = frozen_s;
    kg.u = build_geometry(g, ch.u.Q, Chan::U, 0);
    if (k_independent(dep) && frozen_s) {
        kg.s0 = build_geometry(g, ch.s.Q, Chan::S, 0);
        kg.s1 = build_geometry(g, ch.s.Q, Chan::S, 1);
    }
    return kg;
}

[[nodiscard]] inline std::vector<double> column_freqs(const DynamicGrid& g, Chan chan, int leg)
{
    const std::size_t nw = g.w.size();
    std::vector<double> nu((nw + 1) * nw);
    const double sh = (1.0 + 2.0 * leg) * g.W;
    if (g.finite_w) {
        // Absolute frequencies on both legs: Phi_s(p + p' + W).
        for (std::size_t o = 0; o <= nw; ++o) {
            const double wo = o < nw ? g.w[o] : leg * g.W;
            for (std::size_t v = 0; v < nw; ++v) {
                nu[o * nw + v] =
                    (chan == Chan::U ? wo - g.w[v] : wo + g.w[v] + g.W) / g.e_f;
            }
        }
        return nu;
    }
    for (std::size_t o = 0; o <= nw; ++o) {
        const double wo = o < nw ? g.w[o] : 0.0;
        for (std::size_t v = 0; v < nw; ++v) {
            nu[o * nw + v] = (chan == Chan::U ? wo - g.w[v] : wo + g.w[v] + sh) / g.e_f;
        }
    }
    return nu;
}

[[nodiscard]] inline Term make_term(const BubbleTable& tab, Z I, const std::vector<double>& nu,
                                    const PairGeometry* geo, double tol,
                                    Factors* held = nullptr)
{
    Term t;
    t.geo = geo;
    const std::size_t nq = tab.Q.size();
    // Resolve frequency locations once.
    std::vector<BubbleTable::Loc> loc(nu.size());
    for (std::size_t c = 0; c < nu.size(); ++c) {
        loc[c] = BubbleTable::locate(tab.nu, std::abs(nu[c]));
    }
    std::vector<Z> M(nq * nu.size());
    for (std::size_t i = 0; i < nq; ++i) {
        const Z* row = &tab.chi[i * tab.nu.size()];
        for (std::size_t c = 0; c < nu.size(); ++c) {
            Z x = (1.0 - loc[c].f) * row[loc[c].i] + loc[c].f * row[loc[c].i + 1];
            if (nu[c] < 0.0) {
                x = std::conj(x);
            }
            M[i * nu.size() + c] = ladder(I, x);
        }
    }
    t.f = factorize(M, nq, nu.size(), tol, held);
    return t;
}

struct DynamicKernel {
    DynamicParquet parquet{};
    std::array<LegOperator, 2> leg{};
    double factor_error{0.0};
    std::size_t rank{0};
};

[[nodiscard]] inline DynamicKernel build_dynamic_kernel(const DynamicGrid& g,
                                                        const FrozenChannels& ch,
                                                        const KernelGeometry& kg, Z Lambda,
                                                        Z K_phonon, const KOmegaExecutor* ex)
{
    DynamicKernel K;
    K.parquet = solve_dynamic_parquet(ch, Lambda);
    const Z Is = K.parquet.I_s;
    const double tol = g.spec.factor_tol;
    const std::size_t nw = g.w.size();
    const std::size_t nc = (nw + 1) * nw;

    if (g.finite_w) {
        // One factorization shared by both legs, so that truncation noise
        // cancels in Sigma(k+q) - Sigma(k).
        const auto joint = [&](const BubbleTable& tab, Z I, Chan c) {
            auto a = column_freqs(g, c, 0);
            const auto b = column_freqs(g, c, 1);
            const std::size_t extra = c == Chan::U ? nw : nc;
            a.insert(a.end(), b.end() - static_cast<std::ptrdiff_t>(extra), b.end());
            const Factors F =
                make_term(tab, I, a, nullptr, tol, &kg.basis[c == Chan::U ? 0 : 1]).f;
            std::array<Factors, 2> out{F, F};
            for (auto& o : out) {
                o.nc = nc;
                o.B.resize(F.r * nc);
            }
            for (std::size_t r = 0; r < F.r; ++r) {
                const Z* row = &F.B[r * F.nc];
                std::copy(row, row + nc, &out[0].B[r * nc]);
                std::copy(row, row + nc, &out[1].B[r * nc]);
                std::copy(row + nc, row + nc + extra, &out[1].B[r * nc + nc - extra]);
            }
            return out;
        };
        const auto fu = joint(ch.u, K.parquet.I_u, Chan::U);
        if (!kg.frozen_s) {
            K.factor_error = fu[0].error;
            K.rank = fu[0].r;
            for (std::size_t l = 0; l < 2; ++l) {
                LegOperator& op = K.leg[l];
                op.ni = g.nodes.size();
                op.no = op.ni + 1;
                op.nw = nw;
                op.Kc = Lambda + K_phonon;
                Term u;
                u.geo = &kg.u;
                u.f = fu[l];
                project_geometry(u, l == 0 ? 2 : 1, ex);
                op.terms.push_back(std::move(u));
            }
            return K;
        }
        const auto fs = joint(ch.s, Is, Chan::S);
        K.factor_error = std::max(fu[0].error, fs[0].error);
        K.rank = fu[0].r + fs[0].r;
        for (std::size_t l = 0; l < 2; ++l) {
            LegOperator& op = K.leg[l];
            op.ni = g.nodes.size();
            op.no = op.ni + 1;
            op.nw = nw;
            op.Kc = Lambda + K_phonon;
            Term u, t;
            u.geo = &kg.u;
            u.f = fu[l];
            t.geo = l == 0 ? &kg.s0 : &kg.s1;
            t.f = fs[l];
            project_geometry(u, l == 0 ? 2 : 1, ex);
            project_geometry(t, l == 0 ? 2 : 1, ex);
            op.terms.push_back(std::move(u));
            op.terms.push_back(std::move(t));
        }
        return K;
    }

    Term tu = make_term(ch.u, K.parquet.I_u, column_freqs(g, Chan::U, 0), &kg.u, tol);
    project_geometry(tu, 2, ex);
    K.factor_error = tu.f.error;
    K.rank = tu.f.r;

    const double Wb = g.W / g.e_f;
    const double qb = g.q / g.k_f;
    const auto nu_u = column_freqs(g, Chan::U, 0);
    const GaussRule cut(16);

    for (int l = 0; l < 2; ++l) {
        LegOperator& op = K.leg[static_cast<std::size_t>(l)];
        op.ni = g.nodes.size();
        op.no = op.ni + 1;
        op.nw = nw;
        op.Kc = Lambda + K_phonon;
        op.terms.push_back(tu);
        if (!kg.frozen_s) {
            continue;
        }
        Term ts;
        ts.geo = k_independent(kg.dep) ? (l == 0 ? &kg.s0 : &kg.s1)
                                       : &kg.u;
        const bool shared = !w_independent(kg.dep) || g.W == 0.0;
        if (l == 1 && shared) {
            ts.f = K.leg[0].terms[1].f;
        } else {
            std::vector<double> nu;
            if (w_independent(kg.dep)) {
                nu = column_freqs(g, Chan::S, l);
            } else {
                nu.resize(nc);
                for (std::size_t c = 0; c < nc; ++c) {
                    nu[c] = Wb - nu_u[c];
                }
            }
            if (k_independent(kg.dep)) {
                ts.f = make_term(ch.s, Is, nu, ts.geo, tol).f;
            } else {
                // Phi_s^red(t, nu) on the same t table as the u channel.
                const std::size_t nq = ch.u.Q.size(), nn = ch.s.nu.size();
                BubbleTable red;
                red.Q = ch.u.Q;
                red.nu = ch.s.nu;
                // Average the ladder, separately for each sign of nu.
                std::vector<Z> pos(nq * nn), neg(nq * nn);
                for (std::size_t i = 0; i < nq; ++i) {
                    for (std::size_t m = 0; m < cut.x.size(); ++m) {
                        const double t = red.Q[i], ct = cut.x[m];
                        const double qs = std::hypot(2.0 + qb - t * ct,
                                                     t * std::sqrt(1.0 - ct * ct));
                        const auto lq = BubbleTable::locate(ch.s.Q, qs);
                        const Z* r0 = &ch.s.chi[lq.i * nn];
                        const Z* r1 = r0 + nn;
                        const double wt = 0.5 * cut.w[m];
                        for (std::size_t c = 0; c < nn; ++c) {
                            const Z x = (1.0 - lq.f) * r0[c] + lq.f * r1[c];
                            pos[i * nn + c] += wt * ladder(Is, x);
                            neg[i * nn + c] += wt * ladder(Is, std::conj(x));
                        }
                    }
                }
                std::vector<Z> M(nq * nc);
                for (std::size_t c = 0; c < nc; ++c) {
                    const auto lv = BubbleTable::locate(red.nu, std::abs(nu[c]));
                    const auto& T = nu[c] < 0.0 ? neg : pos;
                    for (std::size_t i = 0; i < nq; ++i) {
                        M[i * nc + c] = (1.0 - lv.f) * T[i * nn + lv.i] + lv.f * T[i * nn + lv.i + 1];
                    }
                }
                ts.f = factorize(M, nq, nc, tol);
            }
        }
        if (l == 1 && shared && !k_independent(kg.dep)) {
            ts.U = K.leg[0].terms[1].U;
            ts.H = K.leg[0].terms[1].H;
        } else {
            project_geometry(ts, l == 0 ? 2 : 1, ex);
        }
        K.factor_error = std::max(K.factor_error, ts.f.error);
        if (l == 0) {
            K.rank += ts.f.r;
        }
        op.terms.push_back(std::move(ts));
    }
    return K;
}

// -------------------------------------------------------------------- solver

struct Propagators {
    std::array<std::vector<Z>, 2> G{};  // [j][v]
    std::vector<Z> P{};
};

[[nodiscard]] inline Propagators build_propagators(const DynamicGrid& g,
                                                   const std::array<std::vector<Z>, 2>& S,
                                                   double dmu, const KOmegaExecutor* ex)
{
    const std::size_t n = g.nodes.size(), nw = g.w.size();
    std::vector<double> buf;
    if (g.finite_w) {
        const PairRule rule = make_pair_rule(g, g.w);
        PairSource src;
        src.Sa = &S[0];
        src.Sb = &S[1];
        src.stride = nw + 1;
        src.dmu = dmu;
        map_kw(ex, n, 1, 6 * nw, buf, [&](std::size_t j, std::size_t, double* o) {
            const KNode& nd = g.nodes[j];
            std::vector<Z> E(nw);
            const auto add = [&](const Stencil& t, Z x) {
                for (std::size_t m = 0; m < t.n; ++m) {
                    E[t.i[m]] += t.c[m] * x;
                }
            };
            for_each_pair_weight(g, j, rule, src,
                                 [&](const Stencil& at, const Stencil& dn, Z a, Z b) {
                                     add(at, a + b);
                                     add(dn, -b);
                                 });
            for (std::size_t v = 0; v < nw; ++v) {
                const std::size_t p = j * (nw + 1) + v;
                store(o + 6 * v, cell_G(Z{dmu, g.w[v]} - S[0][p], nd.xi_a, nd.xi_b));
                store(o + 6 * v + 2,
                      cell_G(Z{dmu - nd.delta, g.w[v]} - S[1][p], nd.xi_a, nd.xi_b));
                // Consumers multiply by ww, which restores E.
                store(o + 6 * v + 4, E[v] / g.ww[v]);
            }
        });
        Propagators pr;
        pr.G[0].resize(n * nw);
        pr.G[1].resize(n * nw);
        pr.P.resize(n * nw);
        for (std::size_t p = 0; p < n * nw; ++p) {
            pr.G[0][p] = load(&buf[6 * p]);
            pr.G[1][p] = load(&buf[6 * p + 2]);
            pr.P[p] = load(&buf[6 * p + 4]);
        }
        return pr;
    }
    map_kw(ex, n, nw, 6, buf, [&](std::size_t j, std::size_t v, double* o) {
        const KNode& nd = g.nodes[j];
        const std::size_t p = j * (nw + 1) + v;
        const Z z0 = Z{dmu, g.w[v]} - S[0][p];
        const Z z1 = Z{dmu - nd.delta, g.w[v] + g.W} - S[1][p];
        store(o, cell_G(z0, nd.xi_a, nd.xi_b));
        store(o + 2, cell_G(z1, nd.xi_a, nd.xi_b));
        store(o + 4, cell_pair(z0, z1, nd.xi_a, nd.xi_b));
    });
    Propagators pr;
    pr.G[0].resize(n * nw);
    pr.G[1].resize(n * nw);
    pr.P.resize(n * nw);
    for (std::size_t p = 0; p < n * nw; ++p) {
        pr.G[0][p] = load(&buf[6 * p]);
        pr.G[1][p] = load(&buf[6 * p + 2]);
        pr.P[p] = load(&buf[6 * p + 4]);
    }
    return pr;
}

[[nodiscard]] inline std::vector<Z> compute_sigma(const DynamicGrid& g, const LegOperator& op,
                                                  const std::vector<Z>& G,
                                                  const KOmegaExecutor* ex)
{
    const std::size_t n = g.nodes.size(), nw = g.w.size();
    std::vector<Z> X(n * nw), half(n);
    for (std::size_t j = 0; j < n; ++j) {
        half[j] = 0.5 * g.nodes[j].weight;
        for (std::size_t v = 0; v < nw; ++v) {
            X[j * nw + v] = (g.nodes[j].weight * g.ww[v]) * G[j * nw + v];
        }
    }
    return apply_operator<1>(op, X, &half, ex);
}

struct VertexSolution {
    std::array<Z, 3> obs{};
    Z kernel_pair{};
    Z pair{};
    double residual{0.0};
    int iterations{0};
    std::vector<Z> field{};  ///< Gamma[j][v][c]
};

[[nodiscard]] inline std::array<Z, 3> bare_vertex(const DynamicGrid& g, const KNode& n)
{
    return {Z{1.0, 0.0}, Z{n.kx + 0.5 * g.q, 0.0}, Z{n.kt, 0.0}};
}

/// Kernel part supplied outside `op`. Both return [i][o][c].
struct VertexKernelExtra {
    std::function<std::vector<Z>(const std::vector<Z>&)> pair;  ///< input WP
    std::function<std::vector<Z>(const std::vector<Z>&, const std::vector<Z>&)> apply;
};

[[nodiscard]] inline VertexSolution solve_dynamic_vertex(const DynamicGrid& g,
                                                         const LegOperator& op,
                                                         const std::vector<Z>& P,
                                                         const KOmegaExecutor* ex,
                                                         double tol = 1.0e-13, int max_it = 200,
                                                         const VertexKernelExtra* extra = nullptr)
{
    const std::size_t n = g.nodes.size(), nw = g.w.size();
    VertexSolution sol;
    std::vector<Z> WP(n * nw), bare(n * nw * 3), X(n * nw * 3);
    for (std::size_t j = 0; j < n; ++j) {
        const auto b = bare_vertex(g, g.nodes[j]);
        for (std::size_t v = 0; v < nw; ++v) {
            const std::size_t p = j * nw + v;
            WP[p] = (g.nodes[j].weight * g.ww[v]) * P[p];
            sol.pair += WP[p];
            for (std::size_t c = 0; c < 3; ++c) {
                bare[3 * p + c] = b[c];
            }
        }
    }
    const std::size_t ob = (n * (nw + 1) + nw);
    sol.kernel_pair = apply_operator<1>(op, WP, nullptr, ex)[ob];
    if (extra != nullptr) {
        sol.kernel_pair += extra->pair(WP)[ob];
    }
    std::vector<Z> gam = bare;
    std::array<Z, 3> prev = bare_vertex(g, g.obs);
    const auto bo = prev;
    for (int it = 0; it < max_it; ++it) {
        for (std::size_t p = 0; p < n * nw; ++p) {
            for (std::size_t c = 0; c < 3; ++c) {
                X[3 * p + c] = mul(WP[p], gam[3 * p + c]);
            }
        }
        auto Y = apply_operator<3>(op, X, nullptr, ex);
        if (extra != nullptr) {
            const auto Z3 = extra->apply(X, gam);
            for (std::size_t p = 0; p < Y.size(); ++p) {
                Y[p] += Z3[p];
            }
        }
        double d = 0.0;
        for (std::size_t j = 0; j < n; ++j) {
            for (std::size_t v = 0; v < nw; ++v) {
                for (std::size_t c = 0; c < 3; ++c) {
                    const std::size_t p = 3 * (j * nw + v) + c;
                    const Z nv = bare[p] + Y[3 * (j * (nw + 1) + v) + c];
                    d = std::max(d, std::abs(nv - gam[p]));
                    gam[p] = nv;
                }
            }
        }
        for (std::size_t c = 0; c < 3; ++c) {
            sol.obs[c] = bo[c] + Y[3 * ob + c];
            d = std::max(d, std::abs(sol.obs[c] - prev[c]));
        }
        prev = sol.obs;
        sol.residual = d;
        sol.iterations = it + 1;
        if (!std::isfinite(d)) {
            throw std::runtime_error("dynamic vertex: non-finite iterate");
        }
        if (d <= tol) {
            sol.field = std::move(gam);
            return sol;
        }
    }
    throw std::runtime_error("dynamic vertex: Picard did not close");
}

/// R = iW Gamma0 - q Gamma_x - [G^-1(k+q, iW) - G^-1(k, 0)].
[[nodiscard]] inline Z dynamic_wti_residual(const DynamicGrid& g, Z S0, Z S1, Z G0, Z Gx)
{
    const Z iW{0.0, g.W};
    const Z dginv = iW - g.obs.delta - (S1 - S0);
    return iW * G0 - g.q * Gx - dginv;
}

}  // namespace mosaiq::lindhard::phase1::dyn
