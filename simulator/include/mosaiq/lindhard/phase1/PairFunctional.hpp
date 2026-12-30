/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — conserving particle-particle (s) functional
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * One Luttinger-Ward functional generates Sigma_s and K_s = dSigma_s/dG.
 * Four-momenta p = (k, iw), q = (q, iW); theta(p) = [|k| <= k_cut].
 *   b(Q)        = (1/D_F) int theta(p) G(p) theta(Q-p) G(Q-p)
 *   Phi_s[G]    = (D_F/2) int_Q [ ln(1 + I b(Q)) - I b(Q) ]
 *   T(Q)        = (2/D_F) dPhi_s/db = -I^2 b/(1 + I b)  (= I^2 chi/(1-I chi))
 *   Sigma_s(k)  = dPhi_s/dG(k) = int T(k+p) G(p)
 *   K_s(k,k';q) = dSigma_s(k+q,k)/dG(k'+q,k')
 *               = T(k+k'+q)                               direct
 *               + 2 int_Q G(Q-k) V(Q) G(Q-k') / D_F       dT/dG (AL type)
 *   V(Q) = [T(b(Q)) - T(b(Q+q))] / [b(Q) - b(Q+q)]
 *        = -I^2 / ((1 + I b(Q))(1 + I b(Q+q))).
 * The factor 2 counts the two lines of the pair bubble.
 *
 * Sigma_s(k+q) = int T(k+q+p) G(p) is evaluated on its own. With
 * D(p) = G(p) - G(p+q),
 *   int T(k+p+q) D(p) = int [T(k+p+q) - T(k+p)] G(p) = dSigma_s
 *   2 int G(Q-k) V(Q) [b(Q) - b(Q+q)] = -2 dSigma_s
 * in the continuum, so q.dGamma_s + dSigma_s = 0.
 *
 * The regulator theta breaks translation invariance of b:
 *   b(Q) - b(Q+q) = (1/D_F) int theta(p) D(p) theta(Q-p) G(Q-p)
 *                 + (1/D_F) int [theta(p) - theta(p+q)] G(p+q) theta(Q-p) G(Q-p).
 * The second line is the flux through |k| = k_cut. It is proportional to
 * the spatial q and enters the current components of the vertex as a source
 * inside the iteration (switch `boundary`).
 *
 * Discretization. G inside b is the radial profile of the dressed G_a,
 * averaged over the polar angle. The angular dependence of the response is
 * carried in spherical harmonics about the axis of q; the addition theorem
 * maps harmonic l of the source on harmonic l of db(Q). For every bosonic
 * frequency the convolution int GG(w) Gamma(w) G(nu-w) is reduced to
 * effective weights on the nodes of Gamma, with panels closing on w = 0,
 * w = nu and, at finite W, w = nu + W and w = -W. GG is evaluated on every
 * polar node with its own shift, so harmonics of Gamma mix in the response;
 * the angular dependence of GG in a radial cell is carried in a low-rank
 * basis fitted to those couplings.
 * Direct substitution only. claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/VertexDynamicKernel.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <numbers>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace mosaiq::lindhard::phase1::dyn {

enum class PairChannel : std::uint8_t {
    Frozen,      ///< frozen chi_s, Phi_s(p+p'+q) in Sigma and Gamma
    DirectOnly,  ///< functional Sigma_s, K_s without dT/dG
    Full,        ///< functional Sigma_s and the complete K_s
};

[[nodiscard]] constexpr std::string_view pair_channel_name(PairChannel c) noexcept
{
    switch (c) {
    case PairChannel::Frozen:
        return "frozen";
    case PairChannel::DirectOnly:
        return "direct";
    case PairChannel::Full:
        return "full";
    }
    return "unknown";
}

[[nodiscard]] inline PairChannel parse_pair_channel(std::string_view s)
{
    for (const auto c : {PairChannel::Frozen, PairChannel::DirectOnly, PairChannel::Full}) {
        if (s == pair_channel_name(c)) {
            return c;
        }
    }
    throw std::invalid_argument("s-channel must be frozen, direct, or full");
}

struct PairFunctionalSpec {
    int n_q{41};          ///< |Q| nodes of the dT/dG response
    int l_max{3};         ///< highest harmonic of the response
    int n_nu_extra{1};    ///< response nodes inserted between frequency nodes
    int n_table_q{121};   ///< |Q| nodes of the equilibrium table
    double nu_ratio{1.12}; ///< spacing ratio of the equilibrium table
    int n_sub{4};         ///< Gauss points per panel
    bool boundary{true};  ///< flux through the regulator surface
    int max_rank{6};      ///< cap on the angular rank of GG per radial cell
    double rank_tol{1.0e-6};  ///< relative tolerance of that compression
};

[[nodiscard]] inline Z pair_ladder(Z I, Z b)
{
    return ladder(I, -b);
}

/// [T(b0) - T(b1)] / (b0 - b1), free of cancellation.
[[nodiscard]] inline Z pair_ladder_slope(Z I, Z b0, Z b1)
{
    return -(I * I) / ((1.0 + I * b0) * (1.0 + I * b1));
}

/// (2/D_F) x density of Phi_s[G].
[[nodiscard]] inline Z pair_functional_density(Z I, Z b)
{
    const Z x = I * b;
    return clog1p_acc(x) - x;
}

inline constexpr std::size_t pair_lmax_cap = 6;

/// y0[l] = P_l(c), y1[l] = sin(theta) P_l'(c).
inline void pair_harmonics(double c, std::size_t L, double* y0, double* y1) noexcept
{
    const double s = std::sqrt(std::max(0.0, 1.0 - c * c));
    double p0 = 1.0, p1 = c, d0 = 0.0, d1 = 1.0;
    y0[0] = 1.0;
    y1[0] = 0.0;
    for (std::size_t l = 1; l < L; ++l) {
        y0[l] = p1;
        y1[l] = s * d1;
        const double n = static_cast<double>(l);
        const double p2 = ((2 * n + 1) * c * p1 - n * p0) / (n + 1);
        const double d2 = d0 + (2 * n + 1) * p1;
        p0 = p1;
        p1 = p2;
        d0 = d1;
        d1 = d2;
    }
}

/// (1/2) int_a^b P_l(c) dc, added to out[l] with factor f.
inline void add_legendre_moments(double a, double b, double f, std::size_t L, double* out)
{
    if (!(b > a)) {
        return;
    }
    std::array<double, pair_lmax_cap + 2> A{}, B{}, t{};
    pair_harmonics(a, L + 1, A.data(), t.data());
    pair_harmonics(b, L + 1, B.data(), t.data());
    out[0] += 0.5 * f * (b - a);
    for (std::size_t l = 1; l < L; ++l) {
        out[l] += 0.5 * f * ((B[l + 1] - B[l - 1]) - (A[l + 1] - A[l - 1])) /
                  static_cast<double>(2 * l + 1);
    }
}

/// Gauss-Jordan inverse of a small symmetric positive matrix.
[[nodiscard]] inline std::vector<double> small_inverse(std::vector<double> A, std::size_t n)
{
    std::vector<double> inv(n * n, 0.0);
    for (std::size_t i = 0; i < n; ++i) {
        inv[i * n + i] = 1.0;
    }
    for (std::size_t k = 0; k < n; ++k) {
        const double p = A[k * n + k];
        if (!(std::abs(p) > 1e-14)) {
            throw std::runtime_error("pair functional: unresolved harmonics");
        }
        for (std::size_t j = 0; j < n; ++j) {
            A[k * n + j] /= p;
            inv[k * n + j] /= p;
        }
        for (std::size_t i = 0; i < n; ++i) {
            if (i == k) {
                continue;
            }
            const double f = A[i * n + k];
            for (std::size_t j = 0; j < n; ++j) {
                A[i * n + j] -= f * A[k * n + j];
                inv[i * n + j] -= f * inv[k * n + j];
            }
        }
    }
    return inv;
}

/// Composite rule on the whole axis with panels closing on every kink.
inline void kink_rule(std::vector<double> kinks, double ef, int n_sub, std::vector<double>& x,
                      std::vector<double>& wt)
{
    std::vector<double> ed(kinks);
    for (double d = 0.01 * ef; d < 600.0 * ef; d *= 3.0) {
        for (const double c : kinks) {
            ed.push_back(c - d);
            ed.push_back(c + d);
        }
    }
    std::sort(ed.begin(), ed.end());
    const GaussRule sub(n_sub);
    static const GaussRule tail(10);
    const double tp = 2.0 * std::numbers::pi;
    x.clear();
    wt.clear();
    double a = ed.front();
    for (std::size_t k = 1; k < ed.size(); ++k) {
        const double h = 0.5 * (ed[k] - a);
        if (h < 1e-7 * ef) {
            continue;
        }
        for (std::size_t m = 0; m < sub.x.size(); ++m) {
            x.push_back(a + h * (sub.x[m] + 1.0));
            wt.push_back(h * sub.w[m] / tp);
        }
        a = ed[k];
    }
    for (const double sg : {-1.0, 1.0}) {
        const double c = sg < 0 ? ed.front() : a;
        const double sc = std::abs(c);
        for (std::size_t m = 0; m < tail.x.size(); ++m) {
            const double t = 0.5 * (tail.x[m] + 1.0);
            x.push_back(c + sg * sc * t / (1.0 - t));
            wt.push_back(0.5 * tail.w[m] * sc / ((1.0 - t) * (1.0 - t)) / tp);
        }
    }
}

/// Azimuthally averaged weights of |k+k'+shift| on the table Q.
[[nodiscard]] inline PairGeometry build_pair_sum_geometry(const DynamicGrid& g,
                                                          const std::vector<double>& Q,
                                                          double shift)
{
    PairGeometry geo;
    geo.ni = g.nodes.size();
    geo.no = geo.ni + 1;
    const int M = g.spec.n_phi;
    std::vector<double> cs(static_cast<std::size_t>(M));
    for (int m = 0; m < M; ++m) {
        cs[static_cast<std::size_t>(m)] = std::cos((m + 0.5) * std::numbers::pi / M);
    }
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
            const double dx = A.kx + B.kx + shift;
            const double base = dx * dx + A.kt * A.kt + B.kt * B.kt;
            const double cross = 2.0 * A.kt * B.kt;
            for (const double c : cs) {
                const auto l =
                    BubbleTable::locate(Q, std::sqrt(std::max(0.0, base + cross * c)) / g.k_f);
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

struct PairGeometryS {
    PairFunctionalSpec spec{};
    std::size_t ni{0}, nw{0}, nr{0}, nmu{0}, nq{0}, L{0}, nn{0}, nc{0};
    double dos{0.0}, R{0.0};
    std::vector<double> edge{}, vol{};  ///< radial cells
    std::vector<double> tq{}, tnu{};    ///< equilibrium table axes (reduced)
    std::vector<double> H{};            ///< [tq][k][r]
    PairGeometry g0{}, g1{};
    mutable Factors basis{};

    std::vector<double> Q{};   ///< response nodes (absolute)
    std::vector<double> nu{};  ///< response frequencies (absolute)
    std::vector<double> ynu{};
    std::vector<double> Hl{};  ///< [q][k][r][l]
    std::vector<double> Hs{};  ///< [q][r][l] surface measure at |p| = R
    std::vector<double> proj0{}, proj1{};  ///< [l][m]
    std::vector<double> B{};   ///< [outer radius][q][l][j]
    std::vector<double> Y0{}, Y1{};  ///< [i][l]
    std::vector<Stencil> at{};       ///< [o][v]
};

/// Moments of the overlap of a sphere of radius p with the cells `edge`
/// around a centre displaced by Q.
inline void overlap_moments(const std::vector<double>& edge, double p, double Q, double f,
                            std::size_t L, double* out)
{
    const std::size_t nr = edge.size() - 1;
    if (2.0 * p * Q < 1e-12) {
        for (std::size_t r = 0; r < nr; ++r) {
            if (p >= edge[r] && p < edge[r + 1]) {
                add_legendre_moments(-1.0, 1.0, f, L, out + r * L);
            }
        }
        return;
    }
    const auto cosat = [&](double s) {
        return std::clamp((p * p + Q * Q - s * s) / (2.0 * p * Q), -1.0, 1.0);
    };
    for (std::size_t r = 0; r < nr; ++r) {
        add_legendre_moments(cosat(edge[r + 1]), cosat(edge[r]), f, L, out + r * L);
    }
}

[[nodiscard]] inline PairGeometryS build_pair_geometry(const DynamicGrid& g,
                                                       const PairFunctionalSpec& spec,
                                                       const KOmegaExecutor* ex)
{
    if (spec.n_q < 4 || spec.l_max < 1 || spec.l_max > static_cast<int>(pair_lmax_cap) ||
        spec.n_table_q < 8 || !(spec.nu_ratio > 1.01) || spec.n_sub < 1 ||
        spec.n_nu_extra < 0 || spec.max_rank < 1 || !(spec.rank_tol > 0.0)) {
        throw std::invalid_argument("pair functional: invalid specification");
    }
    PairGeometryS P;
    P.spec = spec;
    P.ni = g.nodes.size();
    P.nw = g.w.size();
    P.nr = static_cast<std::size_t>(g.n_r);
    P.nmu = static_cast<std::size_t>(g.spec.n_mu);
    P.nq = static_cast<std::size_t>(spec.n_q);
    P.L = std::min(static_cast<std::size_t>(spec.l_max) + 1, std::max<std::size_t>(2, P.nmu / 2));
    const double pi = std::numbers::pi;
    P.dos = g.k_f / (2.0 * pi * pi);
    const std::size_t nr = P.nr, L = P.L, nw = P.nw;

    P.edge.push_back(0.0);
    P.vol.assign(nr, 0.0);
    for (std::size_t k = 0; k < nr; ++k) {
        P.edge.push_back(std::sqrt(2.0 * (g.nodes[k * P.nmu].xi_b + g.e_f)));
        for (std::size_t m = 0; m < P.nmu; ++m) {
            P.vol[k] += g.nodes[k * P.nmu + m].weight;
        }
    }
    P.R = P.edge.back();
    const double meas = 1.0 / (2.0 * pi * pi);  // p^2 dp x angular average

    // Sub-radii inside every cell.
    const GaussRule sub(4);
    const auto cell_overlap = [&](double Q, std::size_t nl, double* out) {
        for (std::size_t k = 0; k < nr; ++k) {
            const double a = P.edge[k], h = 0.5 * (P.edge[k + 1] - a);
            for (std::size_t s = 0; s < sub.x.size(); ++s) {
                const double p = a + h * (sub.x[s] + 1.0);
                overlap_moments(P.edge, p, Q, meas * p * p * h * sub.w[s] / P.dos, nl,
                                out + k * nr * nl);
            }
        }
    };

    // Equilibrium table.
    const double qb = g.q / g.k_f, Wb = g.W / g.e_f;
    const double tmax = 2.0 * g.k_cut_bar + qb + 0.05;
    for (int i = 0; i < spec.n_table_q; ++i) {
        const double t = static_cast<double>(i) / (spec.n_table_q - 1);
        P.tq.push_back(tmax * t * (0.6 + 0.4 * t));
    }
    const double numax = (2.0 * g.w.back() + 2.0 * std::abs(g.W)) / g.e_f * 1.01 + 1.0;
    P.tnu.push_back(0.0);
    for (double v = 2.0e-3; v < numax; v *= spec.nu_ratio) {
        P.tnu.push_back(v);
    }
    P.tnu.push_back(numax);
    if (Wb > 0.0) {
        const auto it = std::lower_bound(P.tnu.begin(), P.tnu.end(), Wb);
        if (it != P.tnu.end() && it != P.tnu.begin() && std::abs(*it - Wb) > 1e-3 * Wb &&
            std::abs(*(it - 1) - Wb) > 1e-3 * Wb) {
            P.tnu.insert(it, Wb);
        }
    }
    map_kw(ex, P.tq.size(), 1, nr * nr, P.H, [&](std::size_t i, std::size_t, double* o) {
        std::fill(o, o + nr * nr, 0.0);
        cell_overlap(P.tq[i] * g.k_f, 1, o);
    });
    P.g0 = build_pair_sum_geometry(g, P.tq, 0.0);
    P.g1 = build_pair_sum_geometry(g, P.tq, g.q);

    // Response nodes in |Q|: denser below 2.5 k_F.
    const double qmax = 2.0 * g.k_cut_bar;
    for (std::size_t i = 0; i < P.nq; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(P.nq - 1);
        P.Q.push_back(g.k_f * qmax * t * (0.45 + 0.55 * t));
    }
    map_kw(ex, P.nq, 1, nr * nr * L, P.Hl, [&](std::size_t i, std::size_t, double* o) {
        std::fill(o, o + nr * nr * L, 0.0);
        cell_overlap(P.Q[i], L, o);
    });
    P.Hs.assign(P.nq * nr * L, 0.0);
    for (std::size_t i = 0; i < P.nq; ++i) {
        overlap_moments(P.edge, P.R, P.Q[i], meas * P.R * P.R / P.dos, L, &P.Hs[i * nr * L]);
    }

    // Response frequencies: the nodes of Gamma and points between them.
    {
        std::vector<double> base;
        for (std::size_t i = 0; i < nw; ++i) {
            if (i == nw / 2) {
                base.push_back(0.0);
            }
            base.push_back(g.w[i]);
        }
        const double y0 = 0.05 * g.e_f;
        for (std::size_t i = 0; i < base.size(); ++i) {
            P.nu.push_back(base[i]);
            if (i + 1 < base.size()) {
                const double a = std::asinh(base[i] / y0), b = std::asinh(base[i + 1] / y0);
                for (int e = 1; e <= spec.n_nu_extra; ++e) {
                    P.nu.push_back(y0 * std::sinh(a + (b - a) * e / (spec.n_nu_extra + 1)));
                }
            }
        }
        for (const double v : P.nu) {
            P.ynu.push_back(std::asinh(v / y0));
        }
        P.nn = P.nu.size();
        for (std::size_t o = 0; o <= nw; ++o) {
            for (std::size_t v = 0; v < nw; ++v) {
                P.at.push_back(make_stencil(P.ynu, y0, (o < nw ? g.w[o] : 0.0) + g.w[v]));
            }
        }
    }
    P.nc = P.nq * L;

    // Least-squares projection of the polar nodes on the harmonics.
    const auto projector = [&](bool transverse) {
        const std::size_t l0 = transverse ? 1 : 0, n = L - l0;
        std::vector<double> Y(P.nmu * n), Gm(n * n, 0.0), w(P.nmu);
        for (std::size_t m = 0; m < P.nmu; ++m) {
            const KNode& nd = g.nodes[m];
            std::array<double, pair_lmax_cap + 2> a{}, b{};
            pair_harmonics(nd.kx / std::hypot(nd.kx, nd.kt), L, a.data(), b.data());
            w[m] = nd.weight / P.vol[0];
            for (std::size_t l = 0; l < n; ++l) {
                Y[m * n + l] = transverse ? b[l + l0] : a[l];
            }
        }
        for (std::size_t m = 0; m < P.nmu; ++m) {
            for (std::size_t i = 0; i < n; ++i) {
                for (std::size_t j = 0; j < n; ++j) {
                    Gm[i * n + j] += w[m] * Y[m * n + i] * Y[m * n + j];
                }
            }
        }
        const auto inv = small_inverse(Gm, n);
        std::vector<double> out(L * P.nmu, 0.0);
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t m = 0; m < P.nmu; ++m) {
                for (std::size_t j = 0; j < n; ++j) {
                    out[(i + l0) * P.nmu + m] += inv[i * n + j] * w[m] * Y[m * n + j];
                }
            }
        }
        return out;
    };
    P.proj0 = projector(false);
    P.proj1 = projector(true);

    // Attachment: measure of (outer radius, inner cell) on the hat functions
    // of |Q| and the harmonics of the angle between k and Q.
    std::vector<double> kout(nr + 1);
    for (std::size_t k = 0; k <= nr; ++k) {
        const KNode& nd = outer_node(g, k < nr ? k * P.nmu : P.ni);
        kout[k] = std::hypot(nd.kx, nd.kt);
    }
    const std::size_t bw = P.nc * nr;
    map_kw(ex, nr + 1, 1, bw, P.B, [&](std::size_t k, std::size_t, double* o) {
        std::fill(o, o + bw, 0.0);
        const double K = kout[k];
        const GaussRule gs(3);
        for (std::size_t j = 0; j < nr; ++j) {
            const double a = P.edge[j], h = 0.5 * (P.edge[j + 1] - a);
            const double scale = P.vol[j] / (meas * (std::pow(P.edge[j + 1], 3) - a * a * a) / 3);
            for (std::size_t s = 0; s < sub.x.size(); ++s) {
                const double p = a + h * (sub.x[s] + 1.0);
                const double lo = std::abs(K - p), hi = K + p;
                const double f = scale * p * h * sub.w[s] / (4.0 * pi * pi * K);
                for (std::size_t c = 0; c + 1 < P.nq; ++c) {
                    const double u0 = std::max(lo, P.Q[c]), u1 = std::min(hi, P.Q[c + 1]);
                    if (!(u1 > u0)) {
                        continue;
                    }
                    const double hm = 0.5 * (u1 - u0);
                    for (std::size_t t = 0; t < gs.x.size(); ++t) {
                        const double Qv = u0 + hm * (gs.x[t] + 1.0);
                        const double fr = (Qv - P.Q[c]) / (P.Q[c + 1] - P.Q[c]);
                        const double cs =
                            std::clamp((K * K + Qv * Qv - p * p) / (2 * K * Qv), -1.0, 1.0);
                        std::array<double, pair_lmax_cap + 2> y{}, d{};
                        pair_harmonics(cs, L, y.data(), d.data());
                        const double w = f * Qv * hm * gs.w[t];
                        for (std::size_t l = 0; l < L; ++l) {
                            o[(c * L + l) * nr + j] += (1 - fr) * w * y[l];
                            o[((c + 1) * L + l) * nr + j] += fr * w * y[l];
                        }
                    }
                }
            }
        }
    });
    P.Y0.assign((P.ni + 1) * L, 0.0);
    P.Y1.assign((P.ni + 1) * L, 0.0);
    for (std::size_t i = 0; i <= P.ni; ++i) {
        const KNode& nd = outer_node(g, i);
        pair_harmonics(nd.kx / std::hypot(nd.kx, nd.kt), L, &P.Y0[i * L], &P.Y1[i * L]);
    }
    return P;
}

// ------------------------------------------------------------ radial profile

/// Self-energies averaged over the polar angle in every radial cell.
struct RadialProfile {
    const DynamicGrid* g{nullptr};
    std::size_t nr{0}, nw{0};
    double dmu{0.0}, y0{0.0};
    std::vector<double> xa{}, xb{}, y{};
    std::array<std::vector<Z>, 2> S{};

    [[nodiscard]] Z sig(std::size_t leg, std::size_t k, const Stencil& t) const
    {
        const Z* s = &S[leg][k * nw];
        return t.eval([&](std::size_t i) { return s[i]; });
    }
    [[nodiscard]] Stencil st(double w) const { return make_stencil(y, y0, w); }
};

[[nodiscard]] inline RadialProfile make_profile(const DynamicGrid& g, const PairGeometryS& P,
                                                const std::array<std::vector<Z>, 2>& S,
                                                double dmu)
{
    RadialProfile R;
    R.g = &g;
    R.nr = P.nr;
    R.nw = P.nw;
    R.dmu = dmu;
    R.y0 = 0.05 * g.e_f;
    for (const double w : g.w) {
        R.y.push_back(std::asinh(w / R.y0));
    }
    for (std::size_t l = 0; l < 2; ++l) {
        R.S[l].assign(P.nr * P.nw, Z{});
        for (std::size_t j = 0; j < P.ni; ++j) {
            const std::size_t k = j / P.nmu;
            const double f = g.nodes[j].weight / P.vol[k];
            for (std::size_t v = 0; v < P.nw; ++v) {
                R.S[l][k * P.nw + v] += f * S[l][j * (P.nw + 1) + v];
            }
        }
    }
    for (std::size_t k = 0; k < P.nr; ++k) {
        R.xa.push_back(g.nodes[k * P.nmu].xi_a);
        R.xb.push_back(g.nodes[k * P.nmu].xi_b);
    }
    return R;
}

[[nodiscard]] inline std::vector<Z> to_complex(const std::vector<double>& b)
{
    std::vector<Z> z(b.size() / 2);
    for (std::size_t i = 0; i < z.size(); ++i) {
        z[i] = load(&b[2 * i]);
    }
    return z;
}

inline void caxpy(Z* acc, const Z* x, double s, std::size_t n) noexcept
{
    auto* a = reinterpret_cast<double*>(acc);
    const auto* b = reinterpret_cast<const double*>(x);
    for (std::size_t p = 0; p < 2 * n; ++p) {
        a[p] += s * b[p];
    }
}

// ------------------------------------------------------- equilibrium bubble

/// Smooth interpolant of the equilibrium bubble in asinh(nu).
struct PairTable {
    std::vector<double> Q{}, y{};
    std::vector<Z> b{};  ///< [iq][in], nu symmetric about 0
    static constexpr double y0 = 0.02;

    [[nodiscard]] Stencil at_nu(double nu) const { return make_stencil(y, y0, nu); }
    [[nodiscard]] Z row(std::size_t i, const Stencil& t) const
    {
        const Z* r = &b[i * y.size()];
        return t.eval([&](std::size_t m) { return r[m]; });
    }
    [[nodiscard]] Z at(double q, double nu) const
    {
        const auto l = BubbleTable::locate(Q, q);
        const Stencil t = at_nu(nu);
        return (1.0 - l.f) * row(l.i, t) + l.f * row(l.i + 1, t);
    }
};

[[nodiscard]] inline PairTable make_pair_table(const BubbleTable& t)
{
    PairTable o;
    o.Q = t.Q;
    const std::size_t nn = t.nu.size();
    for (std::size_t n = nn; n-- > 1;) {
        o.y.push_back(std::asinh(-t.nu[n] / PairTable::y0));
    }
    for (std::size_t n = 0; n < nn; ++n) {
        o.y.push_back(std::asinh(t.nu[n] / PairTable::y0));
    }
    for (std::size_t i = 0; i < t.Q.size(); ++i) {
        const Z* r = &t.chi[i * nn];
        for (std::size_t n = nn; n-- > 1;) {
            o.b.push_back(-std::conj(r[n]));
        }
        for (std::size_t n = 0; n < nn; ++n) {
            o.b.push_back(-r[n]);
        }
    }
    return o;
}

struct PairEquilibrium {
    Z I{};
    PairTable table{};
    std::array<LegOperator, 3> op{};  ///< Sigma(k), Sigma(k+q), direct kernel
    std::vector<Z> A{};   ///< [k][v] frequency weight x mean G_a
    double factor_error{0.0};
    std::size_t rank{0};
};

[[nodiscard]] inline BubbleTable build_pair_table(const DynamicGrid& g, const PairGeometryS& P,
                                                  const RadialProfile& R,
                                                  const KOmegaExecutor* ex)
{
    const std::size_t nr = P.nr, nn = P.tnu.size(), nq = P.tq.size();
    std::vector<double> buf;
    map_kw(ex, nn, 1, 2 * nr * nr, buf, [&](std::size_t n, std::size_t, double* o) {
        const double nu = P.tnu[n] * g.e_f;
        std::vector<double> x, wt;
        kink_rule({0.0, nu}, g.e_f, P.spec.n_sub, x, wt);
        std::vector<Z> C(nr * nr), a(nr), b(nr);
        for (std::size_t t = 0; t < x.size(); ++t) {
            const Stencil s1 = R.st(x[t]), s2 = R.st(nu - x[t]);
            for (std::size_t k = 0; k < nr; ++k) {
                a[k] = wt[t] * cell_G_acc(Z{R.dmu, x[t]} - R.sig(0, k, s1), R.xa[k], R.xb[k]);
                b[k] = cell_G_acc(Z{R.dmu, nu - x[t]} - R.sig(0, k, s2), R.xa[k], R.xb[k]);
            }
            for (std::size_t k = 0; k < nr; ++k) {
                for (std::size_t r = 0; r < nr; ++r) {
                    C[k * nr + r] += mul(a[k], b[r]);
                }
            }
        }
        for (std::size_t i = 0; i < C.size(); ++i) {
            store(o + 2 * i, C[i]);
        }
    });
    const auto C = to_complex(buf);
    map_kw(ex, nq, 1, 2 * nn, buf, [&](std::size_t i, std::size_t, double* o) {
        const double* H = &P.H[i * nr * nr];
        for (std::size_t n = 0; n < nn; ++n) {
            Z s{};
            for (std::size_t m = 0; m < nr * nr; ++m) {
                if (H[m] != 0.0) {
                    s += H[m] * C[n * nr * nr + m];
                }
            }
            store(o + 2 * n, n == 0 ? Z{-s.real(), 0.0} : -s);
        }
    });
    BubbleTable t;
    t.Q = P.tq;
    t.nu = P.tnu;
    t.chi = to_complex(buf);
    return t;
}

[[nodiscard]] inline PairEquilibrium build_pair_equilibrium(
    const DynamicGrid& g, const PairGeometryS& P, const std::array<std::vector<Z>, 2>& S,
    const Propagators& prop, double dmu, Z I, const KOmegaExecutor* ex)
{
    PairEquilibrium E;
    E.I = I;
    const std::size_t nw = P.nw, nc = (nw + 1) * nw;
    E.table = make_pair_table(build_pair_table(g, P, make_profile(g, P, S, dmu), ex));

    const auto cols = [&](double inner, double obs) {
        std::vector<double> nu(nc);
        for (std::size_t o = 0; o <= nw; ++o) {
            for (std::size_t v = 0; v < nw; ++v) {
                nu[o * nw + v] = ((o < nw ? g.w[o] + inner : obs) + g.w[v]) / g.e_f;
            }
        }
        return nu;
    };
    std::vector<double> all = cols(0.0, 0.0);
    if (g.finite_w) {
        const auto c = cols(g.W, g.W);
        all.insert(all.end(), c.begin(), c.end());
    }
    const std::size_t ntq = E.table.Q.size();
    std::vector<Stencil> loc;
    for (const double v : all) {
        loc.push_back(E.table.at_nu(v));
    }
    std::vector<Z> Mt(ntq * all.size());
    for (std::size_t i = 0; i < ntq; ++i) {
        for (std::size_t c = 0; c < all.size(); ++c) {
            Mt[i * all.size() + c] = pair_ladder(I, E.table.row(i, loc[c]));
        }
    }
    const Factors F = factorize(Mt, ntq, all.size(), g.spec.factor_tol, &P.basis);
    E.factor_error = F.error;
    E.rank = F.r;
    const auto slice = [&](std::size_t inner, std::size_t obs) {
        Factors f;
        f.nq = F.nq;
        f.nc = nc;
        f.r = F.r;
        f.F = F.F;
        f.error = F.error;
        f.B.resize(F.r * nc);
        for (std::size_t r = 0; r < F.r; ++r) {
            const Z* row = &F.B[r * F.nc];
            std::copy(row + inner * nc, row + inner * nc + nw * nw, &f.B[r * nc]);
            std::copy(row + obs * nc + nw * nw, row + (obs + 1) * nc, &f.B[r * nc + nw * nw]);
        }
        return f;
    };
    const std::size_t sh = g.finite_w ? 1 : 0;
    const auto make = [&](const PairGeometry* geo, Factors f, std::size_t H) {
        LegOperator op;
        op.ni = P.ni;
        op.no = P.ni + 1;
        op.nw = nw;
        Term t;
        t.geo = geo;
        t.f = std::move(f);
        project_geometry(t, H, ex);
        op.terms.push_back(std::move(t));
        return op;
    };
    E.op[0] = make(&P.g0, slice(0, 0), 1);
    E.op[2] = make(&P.g1, slice(sh, sh), 2);
    E.op[1].ni = P.ni;
    E.op[1].no = P.ni + 1;
    E.op[1].nw = nw;
    E.op[1].terms.push_back(E.op[2].terms[0]);
    if (sh != 0) {
        E.op[1].terms[0].f = slice(0, sh);
    }

    E.A.assign(P.nr * nw, Z{});
    for (std::size_t j = 0; j < P.ni; ++j) {
        for (std::size_t v = 0; v < nw; ++v) {
            const std::size_t k = j / P.nmu;
            E.A[k * nw + v] += (g.nodes[j].weight / P.vol[k] * g.ww[v]) * prop.G[0][j * nw + v];
        }
    }
    return E;
}

/// Sigma_s(k) = int T(k+p) G(p) and Sigma_s(k+q) = int T(k+q+p) G(p).
[[nodiscard]] inline std::array<std::vector<Z>, 2> pair_sigma(const DynamicGrid& g,
                                                              const PairEquilibrium& E,
                                                              const std::vector<Z>& G,
                                                              const KOmegaExecutor* ex)
{
    return {compute_sigma(g, E.op[0], G, ex), compute_sigma(g, E.op[1], G, ex)};
}

// ------------------------------------------------------------------ response

// ------------------------------------------------- angle-resolved pair weights

/// Pair weights of one momentum node. The contribution to the response is
/// loc f(w) G(nu-w) - mov f(w-W) G(nu-w+W); at finite W this is the
/// rearrangement of for_each_pair_weight.
struct NodePair {
    const Z* A{nullptr};
    const Z* B{nullptr};
    double a{0.0}, b{0.0}, delta{0.0}, dmu{0.0}, W{0.0};
    Z ref{}, inv{};

    void init(const DynamicGrid& g, std::size_t j, const std::array<std::vector<Z>, 2>& S,
              double mu, const Stencil& zero)
    {
        const std::size_t st = g.w.size() + 1;
        A = S[0].data() + j * st;
        B = S[1].data() + j * st;
        const KNode& nd = g.nodes[j];
        a = nd.xi_a;
        b = nd.xi_b;
        delta = nd.delta;
        dmu = mu;
        W = g.finite_w ? g.W : 0.0;
        if (W == 0.0) {
            return;
        }
        ref = sb(zero) - sa(zero);
        if (std::abs(ref.imag()) > 0.5 * W) {
            ref = Z{ref.real(), 0.0};
        }
        inv = 1.0 / (Z{-delta, W} - ref);
    }
    [[nodiscard]] Z sa(const Stencil& t) const
    {
        return t.eval([&](std::size_t i) { return A[i]; });
    }
    [[nodiscard]] Z sb(const Stencil& t) const
    {
        return t.eval([&](std::size_t i) { return B[i]; });
    }
    void eval(double w, double wt, const Stencil& at, const Stencil& up, Z& loc, Z& mov) const
    {
        const Z s0 = sa(at);
        const Z dab = delta + (sb(at) - s0);
        const Z za = Z{dmu, w} - s0;
        const Z zb = za - dab;
        if (W == 0.0) {
            loc = wt * cell_pair_acc(za, zb, dab, a, b);
            mov = Z{};
            return;
        }
        const Z c = wt * inv;
        mov = mul(c, cell_G_acc(zb, a, b));
        loc = mov + mul(c, -dab * cell_pair_acc(za, zb, dab, a, b));
        const Z dS1 = sb(up) - s0;
        const Z rem = dS1 - ref;
        if (rem != Z{}) {
            const Z d = Z{-delta, W} - dS1;
            loc += mul(c, rem * cell_pair_acc(za, za + d, -d, a, b));
        }
    }
};

/// Low-rank form of the angular dependence of GG in one radial cell,
/// weight_m(w) ~ sum_s U[m][s] B_s(w) with B_s(w) = sum_n gen[s][n] weight_n(w).
/// The basis is chosen by pivoted Gram-Schmidt on the couplings between
/// harmonics of Gamma and harmonics of GG Gamma.
struct AngleBasis {
    std::size_t S{0};
    std::vector<Z> gen{};         ///< [s][m]
    std::vector<Z> in0{}, in1{};  ///< [s][l][m] = proj[l][m] U[m][s]
};

[[nodiscard]] inline AngleBasis build_angle_basis(const DynamicGrid& g, const PairGeometryS& P,
                                                  const RadialProfile& R,
                                                  const std::vector<NodePair>& np, std::size_t k)
{
    const std::size_t nm = P.nmu, L = P.L;
    std::vector<double> x, wt;
    const double W = g.finite_w ? g.W : 0.0;
    kink_rule({0.0, -W}, g.e_f, 2, x, wt);
    const std::size_t T = 2 * x.size();
    std::vector<Z> A(nm * T);
    for (std::size_t t = 0; t < x.size(); ++t) {
        const Stencil at = R.st(x[t]), up = R.st(x[t] + W);
        for (std::size_t m = 0; m < nm; ++m) {
            Z loc, mov;
            np[k * nm + m].eval(x[t], wt[t], at, up, loc, mov);
            A[m * T + 2 * t] = loc;
            A[m * T + 2 * t + 1] = -mov;
        }
    }
    // Targets: couplings from input harmonic i to output harmonic l, scaled
    // to orthonormal harmonics.
    std::vector<double> coef;
    for (std::size_t l = 0; l < L; ++l) {
        for (std::size_t i = 0; i < L; ++i) {
            const double sc = std::sqrt((2.0 * static_cast<double>(i) + 1.0) /
                                        (2.0 * static_cast<double>(l) + 1.0));
            for (std::size_t m = 0; m < nm; ++m) {
                coef.push_back(sc * P.proj0[l * nm + m] * P.Y0[(k * nm + m) * L + i]);
            }
        }
    }
    const std::size_t nt = coef.size() / nm;
    std::vector<Z> G(nt * nm), F(nt * T);
    for (std::size_t i = 0; i < nt; ++i) {
        for (std::size_t m = 0; m < nm; ++m) {
            const double c = coef[i * nm + m];
            G[i * nm + m] = c;
            for (std::size_t t = 0; t < T; ++t) {
                F[i * T + t] += c * A[m * T + t];
            }
        }
    }
    const auto norm2 = [&](std::size_t i) {
        double s = 0.0;
        for (std::size_t t = 0; t < T; ++t) {
            s += std::norm(F[i * T + t]);
        }
        return s;
    };
    const auto dot = [&](const Z* u, const Z* v) {
        Z s{};
        for (std::size_t t = 0; t < T; ++t) {
            s += mul(std::conj(u[t]), v[t]);
        }
        return s;
    };
    AngleBasis out;
    std::vector<Z> Q;
    double n0 = 0.0;
    const std::size_t cap = std::min<std::size_t>(nm, static_cast<std::size_t>(P.spec.max_rank));
    while (out.S < cap) {
        std::size_t p = 0;
        double best = -1.0;
        for (std::size_t i = 0; i < nt; ++i) {
            const double s = norm2(i);
            if (s > best) {
                best = s;
                p = i;
            }
        }
        if (out.S == 0) {
            n0 = best;
        }
        if (!(best > 0.0) || best < P.spec.rank_tol * P.spec.rank_tol * n0) {
            break;
        }
        const double sc = 1.0 / std::sqrt(best);
        std::vector<Z> u(F.begin() + static_cast<std::ptrdiff_t>(p * T),
                         F.begin() + static_cast<std::ptrdiff_t>((p + 1) * T));
        for (Z& v : u) {
            v *= sc;
        }
        for (std::size_t m = 0; m < nm; ++m) {
            out.gen.push_back(G[p * nm + m] * sc);
        }
        Q.insert(Q.end(), u.begin(), u.end());
        const std::size_t s = out.S++;
        for (std::size_t i = 0; i < nt; ++i) {
            const Z c = dot(u.data(), &F[i * T]);
            for (std::size_t t = 0; t < T; ++t) {
                F[i * T + t] -= mul(c, u[t]);
            }
            for (std::size_t m = 0; m < nm; ++m) {
                G[i * nm + m] -= c * out.gen[s * nm + m];
            }
        }
    }
    out.in0.assign(out.S * L * nm, Z{});
    out.in1.assign(out.S * L * nm, Z{});
    const double unit = std::sqrt(n0);  // generators of order one
    for (Z& c : out.gen) {
        c *= unit;
    }
    for (std::size_t s = 0; s < out.S; ++s) {
        for (std::size_t m = 0; m < nm; ++m) {
            const Z U = dot(&Q[s * T], &A[m * T]) / unit;
            for (std::size_t l = 0; l < L; ++l) {
                out.in0[(s * L + l) * nm + m] = P.proj0[l * nm + m] * U;
                out.in1[(s * L + l) * nm + m] = P.proj1[l * nm + m] * U;
            }
        }
    }
    return out;
}

/// Effective weights E[off[k] + (s*nw + v)*nr + r] of
/// int B_s(w) f(w) G_r(nu-w) for one bosonic frequency, and
/// Cs[r] = int G_R(w+W) G_r(nu-w) on the regulator surface.
inline void angle_response_weights(const DynamicGrid& g, const PairGeometryS& P,
                                   const RadialProfile& R, const std::vector<NodePair>& np,
                                   const std::vector<AngleBasis>& ab,
                                   const std::vector<std::size_t>& off, double nu,
                                   std::vector<Z>& E, std::vector<Z>& Cs)
{
    const std::size_t nr = P.nr, nw = P.nw, nm = P.nmu;
    const double W = g.finite_w ? g.W : 0.0;
    E.assign(off[nr], Z{});
    Cs.assign(nr, Z{});
    std::vector<double> x, wt;
    if (g.finite_w) {
        kink_rule({0.0, nu, nu + W, -W}, g.e_f, P.spec.n_sub, x, wt);
    } else {
        kink_rule({0.0, nu}, g.e_f, P.spec.n_sub, x, wt);
    }
    const std::size_t T = x.size();
    std::vector<Stencil> at(T), up(T), dn(T);
    std::vector<Z> gr(T * nr), gu(T * nr);
    const double xiR = 0.5 * P.R * P.R - g.e_f;
    for (std::size_t t = 0; t < T; ++t) {
        const double w = x[t];
        at[t] = R.st(w);
        up[t] = R.st(w + W);
        dn[t] = R.st(w - W);
        const Stencil pt = R.st(nu - w), pu = R.st(nu - w + W);
        const Z gs = wt[t] / (Z{R.dmu - xiR, w + W} - R.sig(0, nr - 1, up[t]));
        for (std::size_t r = 0; r < nr; ++r) {
            gr[t * nr + r] = cell_G_acc(Z{R.dmu, nu - w} - R.sig(0, r, pt), R.xa[r], R.xb[r]);
            if (g.finite_w) {
                gu[t * nr + r] =
                    cell_G_acc(Z{R.dmu, nu - w + W} - R.sig(0, r, pu), R.xa[r], R.xb[r]);
            }
            Cs[r] += mul(gs, gr[t * nr + r]);
        }
    }
    const auto scatter = [&](Z* e, const Stencil& st, Z c, const Z* G) {
        for (std::size_t i = 0; i < st.n; ++i) {
            const Z cm = st.c[i] * c;
            Z* row = e + st.i[i] * nr;
            for (std::size_t r = 0; r < nr; ++r) {
                row[r] += mul(cm, G[r]);
            }
        }
    };
    std::vector<Z> bl, bm;
    for (std::size_t k = 0; k < nr; ++k) {
        const AngleBasis& B = ab[k];
        bl.resize(B.S);
        bm.resize(B.S);
        for (std::size_t t = 0; t < T; ++t) {
            std::fill(bl.begin(), bl.end(), Z{});
            std::fill(bm.begin(), bm.end(), Z{});
            for (std::size_t m = 0; m < nm; ++m) {
                Z loc, mov;
                np[k * nm + m].eval(x[t], wt[t], at[t], up[t], loc, mov);
                for (std::size_t s = 0; s < B.S; ++s) {
                    const Z c = B.gen[s * nm + m];
                    bl[s] += mul(c, loc);
                    bm[s] += mul(c, mov);
                }
            }
            for (std::size_t s = 0; s < B.S; ++s) {
                Z* e = &E[off[k] + s * nw * nr];
                scatter(e, at[t], bl[s], &gr[t * nr]);
                if (g.finite_w) {
                    scatter(e, dn[t], -bm[s], &gu[t * nr]);
                }
            }
        }
    }
}

struct PairResponse {
    const PairGeometryS* geo{nullptr};
    std::vector<Z> F{};    ///< [outer radius][c][v]
    std::vector<Z> src{};  ///< [c][n] regulator flux x V, per unit q
    std::vector<Z> Ysrc{}; ///< [i][o][3]
    std::vector<Z> b0{}, V{};  ///< [q][n]
    std::vector<AngleBasis> ab{};    ///< [k]
    std::vector<std::size_t> off{};  ///< [k] offsets into one block of E
    std::vector<Z> E{};              ///< [n][off[k] + (s*nw+v)*nr + r]
};

/// G_b^-1(w+W) - G_a^-1(w) on the nodes.
[[nodiscard]] inline std::vector<Z> pair_shift(const DynamicGrid& g,
                                               const std::array<std::vector<Z>, 2>& S)
{
    const std::size_t n = g.nodes.size(), nw = g.w.size();
    std::vector<Stencil> up(nw);
    if (g.finite_w) {
        const double y0 = 0.05 * g.e_f;
        std::vector<double> y(nw);
        for (std::size_t i = 0; i < nw; ++i) {
            y[i] = std::asinh(g.w[i] / y0);
        }
        for (std::size_t v = 0; v < nw; ++v) {
            up[v] = make_stencil(y, y0, g.w[v] + g.W);
        }
    }
    std::vector<Z> d(n * nw);
    for (std::size_t j = 0; j < n; ++j) {
        const Z* a = &S[0][j * (nw + 1)];
        const Z* b = &S[1][j * (nw + 1)];
        for (std::size_t v = 0; v < nw; ++v) {
            const Z sb = g.finite_w ? up[v].eval([&](std::size_t i) { return b[i]; }) : b[v];
            d[j * nw + v] = Z{-g.nodes[j].delta, g.W} - (sb - a[v]);
        }
    }
    return d;
}

/// Y[i][o][C] = 2 int G(Q-k) f_c(Q), f[c][n][C].
template <std::size_t C>
[[nodiscard]] std::vector<Z> pair_attach(const PairResponse& s, const std::vector<Z>& f,
                                         const KOmegaExecutor* ex, bool obs_only = false)
{
    const PairGeometryS& P = *s.geo;
    const std::size_t nw = P.nw, no = nw + 1, L = P.L, nr = P.nr;
    std::vector<double> buf;
    const std::size_t o0 = obs_only ? nw : 0, ncol = (no - o0) * nw;
    map_kw(ex, P.nc, 1, 2 * ncol * C, buf, [&](std::size_t c, std::size_t, double* o) {
        const Z* F = &f[c * P.nn * C];
        for (std::size_t p = 0; p < ncol; ++p) {
            const Stencil& t = P.at[o0 * nw + p];
            for (std::size_t m = 0; m < C; ++m) {
                store(o + 2 * (p * C + m), t.eval([&](std::size_t i) { return F[i * C + m]; }));
            }
        }
    });
    const auto K = to_complex(buf);
    const std::size_t k0 = obs_only ? nr : 0, nk = nr + 1 - k0, nout = no - o0;
    map_kw(ex, nk, L, 2 * nout * C, buf, [&](std::size_t kk, std::size_t l, double* o) {
        std::vector<Z> y(nout * C);
        for (std::size_t a = 0; a < P.nq; ++a) {
            const std::size_t c = a * L + l;
            const Z* F = &s.F[((k0 + kk) * P.nc + c) * nw];
            for (std::size_t t = 0; t < nout; ++t) {
                const Z* k = &K[(c * ncol + t * nw) * C];
                std::array<Z, C> acc{};
                for (std::size_t v = 0; v < nw; ++v) {
                    for (std::size_t m = 0; m < C; ++m) {
                        acc[m] += mul(F[v], k[v * C + m]);
                    }
                }
                for (std::size_t m = 0; m < C; ++m) {
                    y[t * C + m] += acc[m];
                }
            }
        }
        for (std::size_t p = 0; p < y.size(); ++p) {
            store(o + 2 * p, 2.0 * y[p]);
        }
    });
    const auto Zl = to_complex(buf);
    const std::size_t i0 = obs_only ? P.ni : 0;
    std::vector<Z> Y((P.ni + 1 - i0) * no * C);
    for (std::size_t i = i0; i <= P.ni; ++i) {
        const std::size_t kk = (i < P.ni ? i / P.nmu : nr) - k0;
        Z* y = &Y[(i - i0) * no * C];
        for (std::size_t l = 0; l < L; ++l) {
            const Z* z = &Zl[(kk * L + l) * nout * C];
            for (std::size_t t = 0; t < nout; ++t) {
                for (std::size_t m = 0; m < C; ++m) {
                    y[(o0 + t) * C + m] += (m == 2 ? P.Y1 : P.Y0)[i * L + l] * z[t * C + m];
                }
            }
        }
    }
    return Y;
}

/// f[c][n][C] = V db[Gamma], Gamma[j][v][C].
template <std::size_t C>
[[nodiscard]] std::vector<Z> pair_response(const PairResponse& s, const std::vector<Z>& gam,
                                           const KOmegaExecutor* ex)
{
    const PairGeometryS& P = *s.geo;
    const std::size_t nw = P.nw, L = P.L, nr = P.nr, nm = P.nmu, ne = s.off[nr];
    // u[(off[k]/nr + s*nw + v)][l][c]
    std::vector<Z> u(ne / nr * L * C);
    for (std::size_t k = 0; k < nr; ++k) {
        const AngleBasis& B = s.ab[k];
        for (std::size_t b = 0; b < B.S; ++b) {
            Z* o = &u[(s.off[k] / nr + b * nw) * L * C];
            for (std::size_t l = 0; l < L; ++l) {
                for (std::size_t m = 0; m < nm; ++m) {
                    const Z a0 = B.in0[(b * L + l) * nm + m], a1 = B.in1[(b * L + l) * nm + m];
                    const Z* x = &gam[(k * nm + m) * nw * C];
                    for (std::size_t v = 0; v < nw; ++v) {
                        for (std::size_t c = 0; c < C; ++c) {
                            o[(v * L + l) * C + c] += mul(c == 2 ? a1 : a0, x[v * C + c]);
                        }
                    }
                }
            }
        }
    }
    std::vector<double> buf;
    const std::size_t LC = L * C;
    map_kw(ex, P.nn, 1, 2 * P.nc * C, buf, [&](std::size_t n, std::size_t, double* o) {
        std::vector<Z> O(nr * nr * LC), f(P.nc * C);  // O[k][r][l][c]
        const Z* E = &s.E[n * ne];
        for (std::size_t k = 0; k < nr; ++k) {
            for (std::size_t p = s.off[k] / nr; p < s.off[k + 1] / nr; ++p) {
                const Z* e = E + p * nr;
                const Z* uu = &u[p * LC];
                for (std::size_t r = 0; r < nr; ++r) {
                    Z* out = &O[(k * nr + r) * LC];
                    for (std::size_t i = 0; i < LC; ++i) {
                        out[i] += mul(e[r], uu[i]);
                    }
                }
            }
        }
        for (std::size_t a = 0; a < P.nq; ++a) {
            const double* H = &P.Hl[a * nr * nr * L];
            for (std::size_t kr = 0; kr < nr * nr; ++kr) {
                for (std::size_t l = 0; l < L; ++l) {
                    const double h = H[kr * L + l];
                    if (h != 0.0) {
                        for (std::size_t c = 0; c < C; ++c) {
                            f[(a * L + l) * C + c] += h * O[kr * LC + l * C + c];
                        }
                    }
                }
            }
            for (std::size_t i = 0; i < LC; ++i) {
                store(o + 2 * (a * LC + i), mul(s.V[a * P.nn + n], f[a * LC + i]));
            }
        }
    });
    const auto tmp = to_complex(buf);
    std::vector<Z> out(tmp.size());
    for (std::size_t n = 0; n < P.nn; ++n) {
        for (std::size_t c = 0; c < P.nc; ++c) {
            for (std::size_t i = 0; i < C; ++i) {
                out[(c * P.nn + n) * C + i] = tmp[(n * P.nc + c) * C + i];
            }
        }
    }
    return out;
}

[[nodiscard]] inline PairResponse build_pair_response(const DynamicGrid& g,
                                                      const PairGeometryS& P,
                                                      const PairEquilibrium& Eq,
                                                      const std::array<std::vector<Z>, 2>& S,
                                                      double dmu, const KOmegaExecutor* ex)
{
    PairResponse s;
    s.geo = &P;
    const std::size_t nr = P.nr, nw = P.nw, L = P.L, nn = P.nn, nq = P.nq;
    const RadialProfile R = make_profile(g, P, S, dmu);

    s.b0.resize(nq * nn);
    s.V.resize(nq * nn);
    for (std::size_t a = 0; a < nq; ++a) {
        for (std::size_t n = 0; n < nn; ++n) {
            const double Q = P.Q[a] / g.k_f, nu = P.nu[n] / g.e_f;
            const Z b0 = Eq.table.at(Q, nu);
            const Z b1 = Eq.table.at(Q, nu + g.W / g.e_f);
            s.b0[a * nn + n] = b0;
            s.V[a * nn + n] = pair_ladder_slope(Eq.I, b0, b1);
        }
    }

    std::vector<double> buf;
    std::vector<NodePair> np(P.ni);
    const Stencil zero = R.st(0.0);
    for (std::size_t j = 0; j < P.ni; ++j) {
        np[j].init(g, j, S, dmu, zero);
    }
    s.ab.resize(nr);
    s.off.assign(nr + 1, 0);
    for (std::size_t k = 0; k < nr; ++k) {
        s.ab[k] = build_angle_basis(g, P, R, np, k);
        s.off[k + 1] = s.off[k] + s.ab[k].S * nw * nr;
    }
    const std::size_t ne = s.off[nr];
    map_kw(ex, nn, 1, 2 * (ne + nr), buf, [&](std::size_t n, std::size_t, double* o) {
        std::vector<Z> E, Cs;
        angle_response_weights(g, P, R, np, s.ab, s.off, P.nu[n], E, Cs);
        for (std::size_t p = 0; p < ne; ++p) {
            store(o + 2 * p, E[p]);
        }
        for (std::size_t r = 0; r < nr; ++r) {
            store(o + 2 * (ne + r), Cs[r]);
        }
    });
    s.E.resize(nn * ne);
    s.src.assign(P.nc * nn, Z{});
    for (std::size_t n = 0; n < nn; ++n) {
        const double* o = &buf[n * 2 * (ne + nr)];
        for (std::size_t p = 0; p < ne; ++p) {
            s.E[n * ne + p] = load(o + 2 * p);
        }
        for (std::size_t a = 0; a < nq; ++a) {
            Z f{};
            for (std::size_t r = 0; r < nr; ++r) {
                f += P.Hs[(a * nr + r) * L + 1] * load(o + 2 * (ne + r));
            }
            s.src[(a * L + 1) * nn + n] = s.V[a * nn + n] * f;
        }
    }

    const std::size_t bw = P.nc * nw;
    map_kw(ex, nr + 1, 1, 2 * bw, buf, [&](std::size_t k, std::size_t, double* o) {
        std::vector<Z> F(bw);
        for (std::size_t c = 0; c < P.nc; ++c) {
            for (std::size_t j = 0; j < nr; ++j) {
                const double b = P.B[(k * P.nc + c) * nr + j];
                if (b != 0.0) {
                    caxpy(&F[c * nw], &Eq.A[j * nw], b, nw);
                }
            }
        }
        for (std::size_t p = 0; p < bw; ++p) {
            store(o + 2 * p, F[p]);
        }
    });
    s.F = to_complex(buf);

    // q.dGamma = iW dGamma0 - q dGammax, so the flux q f enters as -f.
    if (P.spec.boundary) {
        std::vector<Z> f(P.nc * nn * 3);
        for (std::size_t p = 0; p < P.nc * nn; ++p) {
            f[3 * p + 1] = -s.src[p];
            f[3 * p + 2] = -s.src[p];
        }
        s.Ysrc = pair_attach<3>(s, f, ex);
    }
    return s;
}

/// dT/dG part of K_s GG Gamma, including the regulator flux.
[[nodiscard]] inline std::vector<Z> pair_induced(const PairResponse& s,
                                                 const std::vector<Z>& gam,
                                                 const KOmegaExecutor* ex)
{
    auto Y = pair_attach<3>(s, pair_response<3>(s, gam, ex), ex);
    for (std::size_t p = 0; p < s.Ysrc.size(); ++p) {
        Y[p] += s.Ysrc[p];
    }
    return Y;
}

/// K_s = direct term + (optionally) dT/dG term.
struct PairKernel {
    PairEquilibrium eq{};
    PairResponse resp{};
    bool induced{false};
};

[[nodiscard]] inline VertexKernelExtra pair_kernel_extra(const PairKernel& K,
                                                         const KOmegaExecutor* ex)
{
    VertexKernelExtra e;
    e.pair = [&K, ex](const std::vector<Z>& WP) {
        auto Y = apply_operator<1>(K.eq.op[2], WP, nullptr, ex);
        if (K.induced) {
            const std::vector<Z> one(WP.size(), Z{1.0, 0.0});
            const auto N = pair_attach<1>(K.resp, pair_response<1>(K.resp, one, ex), ex, true);
            const std::size_t m = N.size();
            Y.back() += N[m - 1];
        }
        return Y;
    };
    e.apply = [&K, ex](const std::vector<Z>& X, const std::vector<Z>& gam) {
        auto Y = apply_operator<3>(K.eq.op[2], X, nullptr, ex);
        if (K.induced) {
            const auto N = pair_induced(K.resp, gam, ex);
            for (std::size_t p = 0; p < Y.size(); ++p) {
                Y[p] += N[p];
            }
        }
        return Y;
    };
    return e;
}

// ------------------------------------------------------------- decomposition

/// Contribution of one kernel term at the observation point.
struct WtiTerm {
    std::string name{};
    Z Sigma{}, dSigma{}, dGamma0{}, dGammax{}, q_dGamma{}, R{};
};

struct WtiDecomposition {
    std::vector<WtiTerm> terms{};
    Z I{};
    Z total{};
    // s channel at the observation point.
    Z s_Sigma{}, s_dSigma{};
    Z s_direct{}, s_induced{}, s_boundary{};  ///< q.dGamma with the solved Gamma
    Z c_direct{}, c_induced{}, c_boundary{};  ///< K contracted with D = G(p)-G(p+q)
    Z b_ref{}, b_ref_bare{};                  ///< b0 at |Q| = k_F, nu = 0.1 E_F
    double fd_T{0.0}, fd_V{0.0};              ///< finite-difference checks of dPhi/db, dT/db
};

[[nodiscard]] inline Z contract(const DynamicGrid& g, Z g0, Z gx)
{
    return Z{0.0, g.W} * g0 - g.q * gx;
}

/// Operator restricted to the observation row.
[[nodiscard]] inline LegOperator obs_row(const LegOperator& op, Z Kc, const Term* t)
{
    LegOperator o;
    o.ni = op.ni;
    o.no = 1;
    o.nw = op.nw;
    o.Kc = Kc;
    if (t != nullptr) {
        Term u;
        u.geo = t->geo;
        u.f = t->f;
        u.H = t->H;
        const std::size_t w = t->f.r * t->H * op.ni;
        u.U.assign(t->U.end() - static_cast<std::ptrdiff_t>(w), t->U.end());
        o.terms.push_back(std::move(u));
    }
    return o;
}

/// `G` generated Sigma; `S` and `P` generated the vertex.
[[nodiscard]] inline WtiDecomposition decompose_wti(
    const DynamicGrid& g, const DynamicKernel& K, double Lambda, double K_ph,
    const std::array<std::vector<Z>, 2>& G, const std::vector<Z>& P,
    const VertexSolution& sol, const PairKernel* pk, const std::array<std::vector<Z>, 2>& S,
    const KOmegaExecutor* ex)
{
    const std::size_t n = g.nodes.size(), nw = g.w.size(), ob = n * (nw + 1) + nw;
    std::vector<Z> X(n * nw * 3);
    for (std::size_t j = 0; j < n; ++j) {
        for (std::size_t v = 0; v < nw; ++v) {
            const std::size_t p = j * nw + v;
            const Z wp = (g.nodes[j].weight * g.ww[v]) * P[p];
            for (std::size_t c = 0; c < 3; ++c) {
                X[3 * p + c] = wp * sol.field[3 * p + c];
            }
        }
    }
    WtiDecomposition out;
    const auto add = [&](const char* name, Z s0, Z s1, Z g0, Z gx) {
        WtiTerm t;
        t.name = name;
        t.Sigma = s0;
        t.dSigma = s1 - s0;
        t.dGamma0 = g0;
        t.dGammax = gx;
        t.q_dGamma = contract(g, g0, gx);
        t.R = t.q_dGamma + t.dSigma;
        out.total += t.R;
        out.terms.push_back(t);
    };
    const auto term = [&](const char* name, const LegOperator& a, const LegOperator& b,
                          const LegOperator& vtx, const std::vector<Z>& G1) {
        const auto Y = apply_operator<3>(vtx, X, nullptr, nullptr);
        add(name, compute_sigma(g, a, G[0], nullptr)[nw], compute_sigma(g, b, G1, nullptr)[nw],
            Y[3 * nw], Y[3 * nw + 1]);
    };
    for (const auto& [name, c] : {std::pair<const char*, double>{"Lambda", Lambda},
                                  std::pair<const char*, double>{"K_phonon", K_ph}}) {
        const auto o = obs_row(K.leg[0], c, nullptr);
        term(name, o, o, o, G[1]);
    }
    const char* names[2] = {"Phi_u", "Phi_s"};
    for (std::size_t i = 0; i < K.leg[0].terms.size(); ++i) {
        const auto a = obs_row(K.leg[0], Z{}, &K.leg[0].terms[i]);
        const auto b = obs_row(K.leg[1], Z{}, &K.leg[1].terms[i]);
        term(names[i], a, b, a, G[1]);
    }
    out.I = K.parquet.I_s;
    if (pk == nullptr) {
        out.s_Sigma = out.terms.back().Sigma;
        out.s_dSigma = out.terms.back().dSigma;
        out.s_direct = out.terms.back().q_dGamma;
        return out;
    }
    out.I = pk->eq.I;
    const auto& E = pk->eq;
    const auto a = obs_row(E.op[0], Z{}, &E.op[0].terms[0]);
    const auto b1 = obs_row(E.op[1], Z{}, &E.op[1].terms[0]);
    const auto d = obs_row(E.op[2], Z{}, &E.op[2].terms[0]);
    const Z s0 = compute_sigma(g, a, G[0], nullptr)[nw];
    const Z s1 = compute_sigma(g, b1, G[0], nullptr)[nw];
    out.s_Sigma = s0;
    out.s_dSigma = s1 - s0;
    const auto Yd = apply_operator<3>(d, X, nullptr, nullptr);
    Z g0 = Yd[3 * nw], gx = Yd[3 * nw + 1];
    out.s_direct = contract(g, g0, gx);

    const auto sh = pair_shift(g, S);
    std::vector<Z> D(n * nw);
    for (std::size_t j = 0; j < n; ++j) {
        for (std::size_t v = 0; v < nw; ++v) {
            D[j * nw + v] = (g.nodes[j].weight * g.ww[v]) * P[j * nw + v] * sh[j * nw + v];
        }
    }
    out.c_direct = apply_operator<1>(d, D, nullptr, nullptr)[nw];

    // The dT/dG term is evaluated on this state even when it is left out of K.
    const auto& R = pk->resp;
    const auto Yn = pair_attach<3>(R, pair_response<3>(R, sol.field, ex), ex, true);
    out.s_induced = contract(g, Yn[3 * nw], Yn[3 * nw + 1]);
    out.c_induced = pair_attach<1>(R, pair_response<1>(R, sh, ex), ex, true)[nw];
    const Z yb = pair_attach<1>(R, R.src, ex, true)[nw];  // per unit q
    out.c_boundary = g.q * yb;
    out.s_boundary = out.c_boundary;
    if (pk->induced) {
        g0 += Yn[3 * nw];
        gx += Yn[3 * nw + 1];
        if (!R.Ysrc.empty()) {
            gx += R.Ysrc[3 * ob + 1];
        }
    }
    add("Phi_s", s0, s1, g0, gx);
    out.b_ref = E.table.at(1.0, 0.1);
    out.b_ref_bare = pi_pp(1.0, 0.1, g.k_cut_bar, GaussRule(10));
    const Z h{1e-4, 0.0}, b = out.b_ref;
    const Z T = pair_ladder(E.I, b), V = pair_ladder_slope(E.I, b, b);
    out.fd_T = std::abs((pair_functional_density(E.I, b + h) -
                         pair_functional_density(E.I, b - h)) / (2.0 * h) - T) / std::abs(T);
    out.fd_V = std::abs((pair_ladder(E.I, b + h) - pair_ladder(E.I, b - h)) / (2.0 * h) - V) /
               std::abs(V);
    return out;
}

}  // namespace mosaiq::lindhard::phase1::dyn
