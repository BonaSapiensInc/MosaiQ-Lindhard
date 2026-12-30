/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — stage-2 octagon core on the dynamic grid
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * T = 0, imaginary frequency axis. The real-time prefactor of
 *   P(q,W) = -i int G(k+q,w+W) G(k,w) Gamma0(k,w;q,W) d3k dw/(2pi)^4
 * becomes +1 after the Wick rotation dw -> i dw_E.
 *
 *   (1 - v P) W = v
 *   (D0^-1 - lambda Pi Gamma_phph) D = 1
 *   A_tilde = A_ee - B_ep X,  D_pp X = C_pe
 * Default path (SplitBoson): one block Dyson system is split exactly into
 * W_tot = W_el + W_ion. W_el feeds Lambda0 and W_ion replaces K_phonon.
 * All solves go through solve_dx_eq_c. Direct substitution only.
 * claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/VertexDynamicKernel.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <span>
#include <stdexcept>
#include <vector>

namespace mosaiq::lindhard::phase1::oct {

using dyn::Z;

/// Wick rotation of the real-time prefactor -i: (-i)(i) = 1.
inline constexpr double wick_prefactor = (-Z{0.0, 1.0} * Z{0.0, 1.0}).real();

/// One fermionic species on the same reduced node layout as the loop grid.
struct SpeciesGrid {
    dyn::DynamicGrid grid{};
    double mass{1.0};
    double dos{0.0};  ///< m k_F / (2 pi^2)
};

/// All species share the absolute (q, W).
[[nodiscard]] inline SpeciesGrid make_species_grid(const dyn::DynamicGridSpec& spec,
                                                   double k_f, double mass, double q, double W)
{
    SpeciesGrid s;
    s.mass = mass;
    s.dos = mass * k_f / (2.0 * std::numbers::pi * std::numbers::pi);
    s.grid = dyn::make_dynamic_grid(spec, k_f, q, W * mass);
    if (mass != 1.0) {
        auto& g = s.grid;
        g.e_f /= mass;
        g.W = W;
        for (auto& n : g.nodes) {
            n.xi_a /= mass;
            n.xi_b /= mass;
            n.delta /= mass;
        }
        g.obs.delta /= mass;
        for (auto& w : g.w) {
            w /= mass;
        }
        for (auto& w : g.ww) {
            w /= mass;
        }
    }
    return s;
}

struct Polarization {
    Z P{};          ///< absolute P^00
    Z P_red{};      ///< P^00 / D_F
    Z P_no_vertex{};  ///< same dressed pair with Gamma0 = 1, reduced
    Z P_x{};        ///< absolute P^{x0}
    Z continuity{}; ///< iW P^00 - q P^{x0}
};

/// Integrate GG Gamma over the (k, omega) mesh. pair[j][v] is the dressed
/// cell-averaged product; gamma[j][v][c] is the vertex field (empty: bare).
[[nodiscard]] inline Polarization integrate_polarization(const SpeciesGrid& s,
                                                         const std::vector<Z>& pair,
                                                         const std::vector<Z>& gamma,
                                                         const dyn::KOmegaExecutor* ex)
{
    const auto& g = s.grid;
    const std::size_t n = g.nodes.size(), nw = g.w.size();
    if (pair.size() != n * nw || (!gamma.empty() && gamma.size() != 3 * n * nw)) {
        throw std::invalid_argument("octagon polarization: field size mismatch");
    }
    std::vector<double> buf;
    dyn::map_kw(ex, n, nw, 6, buf, [&](std::size_t j, std::size_t v, double* o) {
        const std::size_t p = j * nw + v;
        const Z x = (wick_prefactor * g.nodes[j].weight * g.ww[v]) * pair[p];
        const Z g0 = gamma.empty() ? Z{1.0, 0.0} : gamma[3 * p];
        const Z gx = gamma.empty() ? Z{(g.nodes[j].kx + 0.5 * g.q) / s.mass, 0.0}
                                   : gamma[3 * p + 1];
        dyn::store(o, x * g0);
        dyn::store(o + 2, x);
        dyn::store(o + 4, x * gx);
    });
    // Fixed summation order keeps the result independent of the executor.
    Polarization out;
    Z bare{};
    for (std::size_t p = 0; p < n * nw; ++p) {
        out.P += dyn::load(&buf[6 * p]);
        bare += dyn::load(&buf[6 * p + 2]);
        out.P_x += dyn::load(&buf[6 * p + 4]);
    }
    out.P_red = out.P / s.dos;
    out.P_no_vertex = bare / s.dos;
    out.continuity = Z{0.0, g.W} * out.P - g.q * out.P_x;
    return out;
}

/// Dressed GG of another species. No minority or ion self-energy or kernel
/// exists in the loop, so the majority dressing is carried over at equal
/// reduced coordinates (k/k_F, w/E_F): Sigma_a/E_F,a = Sigma/E_F.
[[nodiscard]] inline std::vector<Z> transferred_pair(const SpeciesGrid& from,
                                                     const SpeciesGrid& to,
                                                     const std::array<std::vector<Z>, 2>& S,
                                                     double dmu, const dyn::KOmegaExecutor* ex)
{
    if (from.grid.finite_w || to.grid.finite_w) {
        throw std::invalid_argument("octagon transfer: use finite_w_polarization at W > 0");
    }
    if (from.grid.nodes.size() != to.grid.nodes.size() ||
        from.grid.w.size() != to.grid.w.size()) {
        throw std::invalid_argument("octagon transfer: node layouts differ");
    }
    const double scale = to.grid.e_f / from.grid.e_f;
    std::array<std::vector<Z>, 2> T = S;
    for (auto& leg : T) {
        for (auto& x : leg) {
            x *= scale;
        }
    }
    return dyn::build_propagators(to.grid, T, dmu * scale, ex).P;
}

/// Finite-W polarization of species `to` from the dressed fields of `from`.
/// S[0] = Sigma(k, w), S[1] = Sigma(k+q, w) on absolute w, gamma on the pair
/// frequency w. Fields are carried at equal reduced (k/k_F, w/E_F) and held
/// at their edge values beyond the source range. Empty gamma: bare vertex.
[[nodiscard]] inline Polarization finite_w_polarization(const SpeciesGrid& from,
                                                        const SpeciesGrid& to,
                                                        const std::array<std::vector<Z>, 2>& S,
                                                        double dmu, const std::vector<Z>& gamma,
                                                        const dyn::KOmegaExecutor* ex)
{
    const auto& g = to.grid;
    const std::size_t n = g.nodes.size(), nw = from.grid.w.size();
    if (from.grid.nodes.size() != n || S[0].size() < n * (nw + 1) ||
        S[1].size() < n * (nw + 1) || (!gamma.empty() && gamma.size() != 3 * n * nw)) {
        throw std::invalid_argument("octagon transfer: field size mismatch");
    }
    const double scale = g.e_f / from.grid.e_f;
    std::vector<double> axis = from.grid.w;
    for (auto& w : axis) {
        w *= scale;
    }
    const dyn::PairRule rule = dyn::make_pair_rule(g, axis);
    dyn::PairSource src;
    src.Sa = &S[0];
    src.Sb = &S[1];
    src.stride = nw + 1;
    src.dmu = dmu * scale;
    src.amp = scale;
    std::vector<double> buf;
    dyn::map_kw(ex, n, 1, 6, buf, [&](std::size_t j, std::size_t, double* o) {
        const Z gx_bare{(g.nodes[j].kx + 0.5 * g.q) / to.mass, 0.0};
        const auto gam = [&](const dyn::Stencil& t, std::size_t c) {
            if (gamma.empty()) {
                return c == 0 ? Z{1.0, 0.0} : gx_bare;
            }
            return t.eval([&](std::size_t i) { return gamma[3 * (j * nw + i) + c]; });
        };
        Z p0{}, pb{}, px{};
        dyn::for_each_pair_weight(
            g, j, rule, src,
            [&](const dyn::Stencil& at, const dyn::Stencil& dn, Z a, Z b) {
                pb += a;
                const Z g0 = gam(at, 0), gx = gam(at, 1);
                p0 += a * g0;
                px += a * gx;
                if (b != Z{}) {
                    p0 += b * (g0 - gam(dn, 0));
                    px += b * (gx - gam(dn, 1));
                }
            });
        const double wt = wick_prefactor * g.nodes[j].weight;
        dyn::store(o, wt * p0);
        dyn::store(o + 2, wt * pb);
        dyn::store(o + 4, wt * px);
    });
    Polarization out;
    Z bare{};
    for (std::size_t j = 0; j < n; ++j) {
        out.P += dyn::load(&buf[6 * j]);
        bare += dyn::load(&buf[6 * j + 2]);
        out.P_x += dyn::load(&buf[6 * j + 4]);
    }
    out.P_red = out.P / to.dos;
    out.P_no_vertex = bare / to.dos;
    out.continuity = Z{0.0, g.W} * out.P - g.q * out.P_x;
    return out;
}

struct LinearSolve {
    Z x{};
    double r_dx{0.0};
};

[[nodiscard]] inline LinearSolve solve_scalar(Z A, Z c)
{
    LinearSolve out;
    out.r_dx = solve_dx_eq_c<Z>(std::span<const Z>{&A, 1}, 1, std::span<const Z>{&c, 1}, 1,
                                std::span<Z>{&out.x, 1}, 0.0, DxEqCRail::Plain)
                   .residual.r_dx;
    return out;
}

/// (1 - v P) W = v.
[[nodiscard]] inline LinearSolve solve_screened_W(double v, Z P)
{
    return solve_scalar(1.0 - v * P, Z{v, 0.0});
}

/// (D0^-1 - lambda Pi Gamma_phph) D = 1.
[[nodiscard]] inline LinearSolve solve_phonon_D(double D0_inv, double lambda, Z Pi,
                                                double Gamma_phph)
{
    return solve_scalar(D0_inv - lambda * Pi * Gamma_phph, Z{1.0, 0.0});
}

struct SchurSolve {
    std::array<Z, 4> A_ee{}, A_tilde{}, W_ee{};
    std::array<Z, 2> X{};
    Z D_pp{};
    double r_schur{0.0};
    double r_dx{0.0};
    bool ldlt_fallback{false};
};

/// Same block layout as the parquet smoke. V_ee = v I.
[[nodiscard]] inline SchurSolve solve_schur_W(double v, Z P_maj, Z P_min, Z Pi)
{
    SchurSolve s;
    const Z c{v, 0.0};
    s.A_ee = {1.0 - v * P_maj, Z{}, Z{}, 1.0 - v * P_min};
    s.D_pp = 1.0 - v * Pi;
    const std::array<Z, 2> B{c, c}, C{c, c};
    const auto sc = compute_schur_dx_eq_c<Z>(s.A_ee, B, C, std::span<const Z>{&s.D_pp, 1}, 2,
                                             1, 0.0, DxEqCRail::Plain);
    std::copy(sc.A_tilde.begin(), sc.A_tilde.end(), s.A_tilde.begin());
    std::copy(sc.X.begin(), sc.X.end(), s.X.begin());
    s.r_schur = sc.residual.r_schur;
    const std::array<Z, 4> V{c, Z{}, Z{}, c};
    const auto w = solve_dx_eq_c<Z>(s.A_tilde, 2, V, 2, s.W_ee, 0.0, DxEqCRail::Plain);
    s.r_dx = w.residual.r_dx;
    s.ldlt_fallback = sc.residual.ldlt_fallback || w.residual.ldlt_fallback;
    return s;
}


/// How the Schur complement enters the kernel.
enum class SchurMode {
    Legacy,      ///< smoke blocks; majority W_ee -> W, K_phonon = lambda D Gamma_ep
                 ///< (counts the ion-mediated term twice; comparison only)
    Off,         ///< electron-only W, K_phonon = lambda D Gamma_ep
    SplitKeep,   ///< smoke blocks; W_el -> W, ion part dropped, K_phonon unchanged
    SplitBoson,  ///< default: one block Dyson system, boson model of K_phonon
    SplitCoulomb ///< one block Dyson system, rank-one Coulomb matrix
};

/// Exact partition W_tot = W_el + W_ion of the electron block of
///   [ A_ee , B ] [ W_tot ] = [ V_ee ]
///   [ C    , D ] [ Y     ] = [ R    ]
/// with B = -L, C = -w L^T P_e, R = w L^T (w = 1 for a boson field).
///   A_ee W_el = V_ee
///   A_tilde W_tot = V_ee - B Y,  D_b Y = R
///   D_tilde = D_b - C A_ee^-1 B,  D_tilde D_full = 1
///   W_ion = g_left D_full g_right
struct SplitSolve {
    SchurSolve schur{};
    Z W_el{}, W_tot{}, W_ion{}, D_full{};
    Z g_left{}, g_right{}, D_tilde{};
    double r_schur_D{0.0};
    double identity_error{0.0};
};

[[nodiscard]] inline SplitSolve solve_split_W(const std::array<Z, 4>& V, Z P1, Z P2,
                                              const std::array<Z, 2>& L, Z weight, Z D_b)
{
    SplitSolve out;
    auto& s = out.schur;
    const std::array<Z, 2> P{P1, P2};
    std::array<Z, 2> B{}, C{}, R{};
    for (std::size_t i = 0; i < 2; ++i) {
        for (std::size_t j = 0; j < 2; ++j) {
            s.A_ee[2 * i + j] = (i == j ? 1.0 : 0.0) - V[2 * i + j] * P[j];
        }
        B[i] = -L[i];
        C[i] = -weight * L[i] * P[i];
        R[i] = weight * L[i];
    }
    s.D_pp = D_b;
    const auto sc = compute_schur_dx_eq_c<Z>(s.A_ee, B, C, std::span<const Z>{&s.D_pp, 1}, 2,
                                             1, 0.0, DxEqCRail::Plain);
    std::copy(sc.A_tilde.begin(), sc.A_tilde.end(), s.A_tilde.begin());
    std::copy(sc.X.begin(), sc.X.end(), s.X.begin());
    s.r_schur = sc.residual.r_schur;
    const auto solve = [&](std::span<const Z> M, std::size_t n, std::span<const Z> rhs,
                           std::size_t k, std::span<Z> x) {
        const auto r = solve_dx_eq_c<Z>(M, n, rhs, k, x, 0.0, DxEqCRail::Plain);
        s.r_dx = std::max(s.r_dx, r.residual.r_dx);
        s.ldlt_fallback = s.ldlt_fallback || r.residual.ldlt_fallback;
    };
    s.ldlt_fallback = sc.residual.ldlt_fallback;
    std::array<Z, 2> Y{};
    solve(std::span<const Z>{&s.D_pp, 1}, 1, R, 2, Y);
    std::array<Z, 4> rhs{};
    for (std::size_t i = 0; i < 2; ++i) {
        for (std::size_t j = 0; j < 2; ++j) {
            rhs[2 * i + j] = V[2 * i + j] - B[i] * Y[j];
        }
    }
    solve(s.A_tilde, 2, rhs, 2, s.W_ee);
    std::array<Z, 4> Wel{};
    solve(s.A_ee, 2, V, 2, Wel);
    // Complementary Schur complement on the boson/ion block.
    const auto sd = compute_schur_dx_eq_c<Z>(std::span<const Z>{&s.D_pp, 1}, C, B, s.A_ee, 1,
                                             2, 0.0, DxEqCRail::Plain);
    out.D_tilde = sd.A_tilde[0];
    out.r_schur_D = sd.residual.r_schur;
    s.ldlt_fallback = s.ldlt_fallback || sd.residual.ldlt_fallback;
    const Z one{1.0, 0.0};
    solve(std::span<const Z>{&out.D_tilde, 1}, 1, std::span<const Z>{&one, 1}, 1,
          std::span<Z>{&out.D_full, 1});
    out.g_left = -sd.X[0];
    out.g_right = R[0] - C[0] * Wel[0] - C[1] * Wel[2];
    out.W_el = Wel[0];
    out.W_tot = s.W_ee[0];
    out.W_ion = out.g_left * out.D_full * out.g_right;
    out.identity_error = std::abs(out.W_el + out.W_ion - out.W_tot);
    if (!(out.identity_error <= 1.0e-10 * std::max(1.0, std::abs(out.W_tot)))) {
        throw std::runtime_error("octagon split: W_el + W_ion != W_tot");
    }
    return out;
}

}  // namespace mosaiq::lindhard::phase1::oct
