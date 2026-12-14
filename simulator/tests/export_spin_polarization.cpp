/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Export spin-polarization (Stages 3–5) diagnostic tables under
 * repo-root output/spin-polarization/. Does not call Zeta-RPA, Coulomb, or
 * (3/(2π))·(7/40). λ default remains off.
 * Design: docs/spin_polarization/00_design_plan.md Stages 3–5.
 * ========================================================================== */

#include "engine/LongitudinalSpin.hpp"
#include "engine/ScrLambda.hpp"
#include "engine/StonerSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "engine/TransverseSpin.hpp"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace {

using mosaiq::ScrControlWindow;
using mosaiq::ScrIntegralMesh;
using mosaiq::density_of_states_spin;
using mosaiq::evaluate_longitudinal_spin_lindhard;
using mosaiq::evaluate_scr_transverse_dynamic;
using mosaiq::evaluate_stoner_longitudinal;
using mosaiq::evaluate_stoner_transverse;
using mosaiq::evaluate_transverse_bare_dynamic;
using mosaiq::make_polarized_longitudinal_pair_from_zeta;
using mosaiq::make_transverse_spin_state;
using mosaiq::natural_longitudinal_charge_sum;
using mosaiq::number_density_from_rs;
using mosaiq::scr_in_control_window;
using mosaiq::scr_lambda_default;
using mosaiq::scr_mean_square_moment_integral;
using mosaiq::scr_mean_square_moment_integral_transverse;
using mosaiq::scr_window_oversized;
using mosaiq::spin_densities_from_polarization;
using mosaiq::transverse_momentum_scale;

// Match Lindhard display mesh (scripts/plot_Sqw.py DISPLAY_MESH_POINTS = 400).
constexpr int kDisplayMesh = 400;

[[nodiscard]] std::filesystem::path resolve_output_dir(int argc, char** argv)
{
    if (argc > 1) {
        return std::filesystem::path{argv[1]};
    }
    // Default: repo-root output/spin-polarization/ (cwd = project root).
    return std::filesystem::path{"output"} / "spin-polarization";
}

[[nodiscard]] std::complex<double> bare_longitudinal_natural(
    const mosaiq::LongitudinalSpinPair& pair,
    double q,
    double omega) noexcept
{
    // q=0 hits a singular reduced-q path in evaluate_lindhard; floor like t0 2d plots.
    const double q_floor = 1.0e-8 * std::max(pair.up.k_F, pair.down.k_F);
    const double q_eval = (q > q_floor) ? q : q_floor;
    const auto chi_up = evaluate_longitudinal_spin_lindhard(pair.up, q_eval, omega);
    const auto chi_down = evaluate_longitudinal_spin_lindhard(pair.down, q_eval, omega);
    return natural_longitudinal_charge_sum(
        chi_up,
        density_of_states_spin(pair.up),
        chi_down,
        density_of_states_spin(pair.down));
}

}  // namespace

int main(int argc, char** argv)
{
    if (!(scr_lambda_default() == 0.0)) {
        std::cerr << "Error: scr_lambda_default must be 0\n";
        return 1;
    }

    const auto out_dir = resolve_output_dir(argc, argv);
    std::filesystem::create_directories(out_dir);

    constexpr double rs = 2.0;
    constexpr double zeta = 0.1;
    constexpr double Delta = 0.05;
    constexpr double kT = 0.02;
    const double n = number_density_from_rs(rs);
    const auto dens = spin_densities_from_polarization(n, zeta);
    const auto tstate =
        make_transverse_spin_state(dens.n_up, dens.n_down, Delta, kT);
    const auto pair =
        make_polarized_longitudinal_pair_from_zeta(n, zeta, kT, 1.0, 1.0);
    const double k_scale = transverse_momentum_scale(tstate);
    const double E_F_min = std::min(pair.up.E_F, pair.down.E_F);
    const double D_up = density_of_states_spin(pair.up);
    const double D_down = density_of_states_spin(pair.down);

    // Stoner I from small-q static / longitudinal response (same as Stage5ScrTest).
    const double q0 = 1.0e-3 * k_scale;
    const auto chi_T0 = mosaiq::evaluate_transverse_bare_static(tstate, q0);
    const double I_T = 0.2 / chi_T0.real();
    const auto chi_up = evaluate_longitudinal_spin_lindhard(
        pair.up, 1.0e-4 * pair.up.k_F, 0.0);
    const auto chi_down = evaluate_longitudinal_spin_lindhard(
        pair.down, 1.0e-4 * pair.down.k_F, 0.0);
    const auto chi_L0 = natural_longitudinal_charge_sum(
        chi_up, D_up, chi_down, D_down);
    const double I_L = 0.2 / std::abs(chi_L0.real());

    ScrControlWindow window{};
    window.q_c = 0.25 * k_scale;
    window.q_bar_max = 1.0 * k_scale;
    window.omega_c = 0.25 * Delta;
    window.omega_bar_max = 1.0 * Delta;
    window.zeta_abs_max = 0.2;

    ScrControlWindow window_L = window;
    window_L.q_c = 0.25 * pair.up.k_F;
    window_L.q_bar_max = 1.0 * pair.up.k_F;
    window_L.omega_c = 0.15 * E_F_min;
    window_L.omega_bar_max = 1.0 * E_F_min;

    ScrIntegralMesh mesh{};
    mesh.n_q = 8;
    mesh.n_omega = 16;

    // --- 1) Im χ_⊥⁰(ω) and SCR-dressed Im at fixed small q ---
    {
        const auto path = out_dir / "spin_polarization_im_chi_perp.dat";
        std::ofstream out{path};
        if (!out) {
            std::cerr << "Error: cannot write " << path << '\n';
            return 1;
        }
        const double q = 0.05 * window.q_c;
        out << "# MosaiQ-Lindhard spin polarization — transverse dynamical Im\n"
            << "# rs=" << rs << " zeta=" << zeta << " Delta=" << Delta
            << " kT=" << kT << " q=" << q << " q_c=" << window.q_c
            << " omega_c=" << window.omega_c << " I_T=" << I_T << '\n'
            << "# columns: omega  Im_chi0  Im_chi_stoner  Im_chi_scr_lam0  "
               "Im_chi_scr_lam  in_window\n";
        constexpr double lambda = 0.5;
        for (int i = 0; i <= kDisplayMesh; ++i) {
            const double omega =
                (1.5 * window.omega_c) * static_cast<double>(i)
                / static_cast<double>(kDisplayMesh);
            const auto chi0 = evaluate_transverse_bare_dynamic(tstate, q, omega);
            const auto chi4 = evaluate_stoner_transverse(chi0, I_T);
            const auto chi_l0 =
                evaluate_scr_transverse_dynamic(tstate, q, omega, I_T, 0.0);
            const auto chi_l =
                evaluate_scr_transverse_dynamic(tstate, q, omega, I_T, lambda);
            const int in_win =
                scr_in_control_window(q, omega, zeta, window)
                        && !scr_window_oversized(window)
                    ? 1
                    : 0;
            out << omega << ' ' << chi0.imag() << ' ' << chi4.imag() << ' '
                << chi_l0.imag() << ' ' << chi_l.imag() << ' ' << in_win << '\n';
        }
        std::cout << "Wrote " << path << '\n';
    }

    // --- 2) ⟨m²⟩ and ⟨m²⟩_⊥ vs λ ---
    {
        const auto path = out_dir / "spin_polarization_m2_vs_lambda.dat";
        std::ofstream out{path};
        if (!out) {
            std::cerr << "Error: cannot write " << path << '\n';
            return 1;
        }
        out << "# MosaiQ-Lindhard spin polarization — SCR m2 vs lambda\n"
            << "# rs=" << rs << " zeta=" << zeta << " kT=" << kT
            << " q_c_L=" << window_L.q_c << " omega_c_L=" << window_L.omega_c
            << " q_c_T=" << window.q_c << " omega_c_T=" << window.omega_c << '\n'
            << "# columns: lambda  m2_longitudinal  m2_transverse\n";
        constexpr int n_lam = 80;
        for (int i = 0; i <= n_lam; ++i) {
            const double lambda = 2.0 * static_cast<double>(i) / static_cast<double>(n_lam);
            const double m2_L = scr_mean_square_moment_integral(
                pair, I_L, lambda, window_L.q_c, window_L.omega_c, kT, mesh);
            const double m2_T = scr_mean_square_moment_integral_transverse(
                tstate, I_T, lambda, window.q_c, window.omega_c, kT, mesh);
            out << lambda << ' ' << m2_L << ' ' << m2_T << '\n';
        }
        std::cout << "Wrote " << path << '\n';
    }

    // --- 3) Transverse bare χ_⊥⁰(q,ω): Re + Im + SCR window mask (400×400) ---
    {
        const auto path = out_dir / "spin_polarization_chi_perp_map.dat";
        const auto alias = out_dir / "spin_polarization_scr_window.dat";
        std::ofstream out{path};
        std::ofstream alias_out{alias};
        if (!out || !alias_out) {
            std::cerr << "Error: cannot write chi_perp map outputs\n";
            return 1;
        }
        out << "# MosaiQ-Lindhard spin polarization — bare chi_perp^0(q,omega)\n"
            << "# channel=transverse control q_c=" << window.q_c
            << " omega_c=" << window.omega_c
            << " q_bar_max=" << window.q_bar_max
            << " omega_bar_max=" << window.omega_bar_max << " zeta=" << zeta
            << " rs=" << rs << " Delta=" << Delta << " kT=" << kT << '\n'
            << "# columns: q  omega  in_window  Re_chi0  Im_chi0\n"
            << "# grid: n_q=n_omega=" << kDisplayMesh
            << " (Lindhard DISPLAY_MESH_POINTS / t0 2d linspace)\n";
        alias_out
            << "# MosaiQ-Lindhard spin polarization — Im chi_perp^0(q,omega) + SCR window\n"
            << "# control q_c=" << window.q_c << " omega_c=" << window.omega_c
            << " q_bar_max=" << window.q_bar_max
            << " omega_bar_max=" << window.omega_bar_max << " zeta=" << zeta << '\n'
            << "# columns: q  omega  in_window  Im_chi0\n"
            << "# grid: n_q=n_omega=" << kDisplayMesh
            << " (alias of chi_perp_map Im; Lindhard DISPLAY_MESH_POINTS)\n";
        const double q_max = 1.5 * window.q_bar_max;
        const double w_max = 1.5 * window.omega_bar_max;
        for (int iq = 0; iq <= kDisplayMesh; ++iq) {
            const double q =
                q_max * static_cast<double>(iq) / static_cast<double>(kDisplayMesh);
            for (int iw = 0; iw <= kDisplayMesh; ++iw) {
                const double omega =
                    w_max * static_cast<double>(iw)
                    / static_cast<double>(kDisplayMesh);
                const int in_win =
                    scr_in_control_window(q, omega, zeta, window)
                            && !scr_window_oversized(window)
                        ? 1
                        : 0;
                const auto chi = evaluate_transverse_bare_dynamic(tstate, q, omega);
                out << q << ' ' << omega << ' ' << in_win << ' ' << chi.real()
                    << ' ' << chi.imag() << '\n';
                alias_out << q << ' ' << omega << ' ' << in_win << ' ' << chi.imag()
                          << '\n';
            }
        }
        std::cout << "Wrote " << path << '\n';
        std::cout << "Wrote " << alias << '\n';
    }

    // --- 4) Longitudinal bare χ_∥⁰(q,ω): Re + Im + SCR window mask (400×400) ---
    {
        const auto path = out_dir / "spin_polarization_chi_parallel_map.dat";
        std::ofstream out{path};
        if (!out) {
            std::cerr << "Error: cannot write " << path << '\n';
            return 1;
        }
        out << "# MosaiQ-Lindhard spin polarization — bare chi_parallel^0(q,omega)\n"
            << "# channel=longitudinal control q_c=" << window_L.q_c
            << " omega_c=" << window_L.omega_c
            << " q_bar_max=" << window_L.q_bar_max
            << " omega_bar_max=" << window_L.omega_bar_max << " zeta=" << zeta
            << " rs=" << rs << " kT=" << kT << '\n'
            << "# columns: q  omega  in_window  Re_chi0  Im_chi0\n"
            << "# grid: n_q=n_omega=" << kDisplayMesh
            << " (Lindhard DISPLAY_MESH_POINTS / t0 2d linspace)\n"
            << "# note: chi0 = D_up*chi_tilde_up + D_down*chi_tilde_down "
               "(natural longitudinal sum)\n";
        const double q_max = 1.5 * window_L.q_bar_max;
        const double w_max = 1.5 * window_L.omega_bar_max;
        for (int iq = 0; iq <= kDisplayMesh; ++iq) {
            if (iq % 40 == 0) {
                std::cerr << "chi_parallel_map: iq=" << iq << "/" << kDisplayMesh
                          << '\n';
            }
            const double q =
                q_max * static_cast<double>(iq) / static_cast<double>(kDisplayMesh);
            for (int iw = 0; iw <= kDisplayMesh; ++iw) {
                const double omega =
                    w_max * static_cast<double>(iw)
                    / static_cast<double>(kDisplayMesh);
                const int in_win =
                    scr_in_control_window(q, omega, zeta, window_L)
                            && !scr_window_oversized(window_L)
                        ? 1
                        : 0;
                const auto chi = bare_longitudinal_natural(pair, q, omega);
                out << q << ' ' << omega << ' ' << in_win << ' ' << chi.real()
                    << ' ' << chi.imag() << '\n';
            }
        }
        std::cout << "Wrote " << path << '\n';
    }

    std::cout << "Spin-polarization export complete (lambda default off).\n";
    return 0;
}
