/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 5: SCR λ Exit gates + ⟨m²⟩ coth·Im integral upgrade.
 * docs/spin_polarization/00_design_plan.md Stage 5.
 * Independent of charge sum-rule / Zeta / static-S tests.
 * ========================================================================== */

#include "engine/LongitudinalSpin.hpp"
#include "engine/ScrLambda.hpp"
#include "engine/StonerSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "engine/TransverseSpin.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using mosaiq::ScrControlWindow;
using mosaiq::ScrIntegralMesh;
using mosaiq::charge_static_s_normalization_factor;
using mosaiq::density_of_states_spin;
using mosaiq::evaluate_longitudinal_spin_lindhard;
using mosaiq::evaluate_scr_longitudinal_fluctuation_probe;
using mosaiq::evaluate_scr_longitudinal_from_stage4;
using mosaiq::evaluate_scr_transverse_dynamic;
using mosaiq::evaluate_scr_transverse_fluctuation_probe;
using mosaiq::evaluate_scr_transverse_from_stage4;
using mosaiq::evaluate_scr_transverse_probe;
using mosaiq::evaluate_stoner_longitudinal;
using mosaiq::evaluate_stoner_transverse;
using mosaiq::evaluate_transverse_bare_dynamic;
using mosaiq::evaluate_transverse_bare_static;
using mosaiq::make_polarized_longitudinal_pair_from_zeta;
using mosaiq::make_transverse_spin_state;
using mosaiq::natural_longitudinal_charge_sum;
using mosaiq::number_density_from_rs;
using mosaiq::scr_coth_stable;
using mosaiq::scr_im_weight_factor;
using mosaiq::scr_lambda_default;
using mosaiq::scr_m2_prefactor;
using mosaiq::scr_mean_square_moment_integral;
using mosaiq::scr_mean_square_moment_integral_transverse;
using mosaiq::scr_solve_lambda_for_m2_target;
using mosaiq::scr_solve_lambda_for_m2_target_transverse;
using mosaiq::spin_densities_from_polarization;
using mosaiq::transverse_momentum_scale;

void require(bool cond, const char* label)
{
    if (!cond) {
        std::cerr << "FAIL " << label << '\n';
        std::exit(1);
    }
    std::cout << "pass " << label << '\n';
}

}  // namespace

int main()
{
    std::cout << std::scientific;

    require(scr_lambda_default() == 0.0, "SCR lambda defaults to off (0)");
    require(scr_im_weight_factor() == 1.0, "SCR Im weight factor is 1");
    require(std::abs(scr_im_weight_factor() - charge_static_s_normalization_factor()) > 1.0e-6,
            "SCR Im weight is not charge static-S 3/(2pi)");
    require(std::abs(scr_m2_prefactor() - (1.0 / 3.14159265358979323846)) < 1.0e-15,
            "SCR m2 prefactor C is 1/pi");

    // coth stability: T→0 → 1; small x expansion finite
    require(std::abs(scr_coth_stable(0.1, 0.0) - 1.0) < 1.0e-15, "coth T=0 is 1 for omega>0");
    require(std::isfinite(scr_coth_stable(1.0e-8, 1.0e-3)), "coth small-x is finite");

    constexpr double rs = 2.0;
    constexpr double zeta = 0.1;  // small magnetization
    const double n = number_density_from_rs(rs);
    const auto dens = spin_densities_from_polarization(n, zeta);

    // Finite-T Path A / transverse state (shared kT).
    const double kT = 0.02;  // Hartree; small but finite for coth path
    constexpr double Delta = 0.05;
    const auto tstate =
        make_transverse_spin_state(dens.n_up, dens.n_down, Delta, kT);
    const double k_scale = transverse_momentum_scale(tstate);
    const double q = 1.0e-3 * k_scale;
    const auto chi_T0 = evaluate_transverse_bare_static(tstate, q);
    const double I_T = 0.2 * (1.0 / chi_T0.real());
    const auto chi_T4 = evaluate_stoner_transverse(chi_T0, I_T);
    require(chi_T4.real() > chi_T0.real(), "Stage 4 transverse is enhanced vs bare");

    const auto pair = make_polarized_longitudinal_pair_from_zeta(
        n, zeta, kT, 1.0, 1.0);
    const double E_F_min = std::min(pair.up.E_F, pair.down.E_F);

    constexpr double q_bar = 1.0e-4;
    const auto chi_up =
        evaluate_longitudinal_spin_lindhard(pair.up, q_bar * pair.up.k_F, 0.0);
    const auto chi_down =
        evaluate_longitudinal_spin_lindhard(pair.down, q_bar * pair.down.k_F, 0.0);
    const auto chi_L0 = natural_longitudinal_charge_sum(
        chi_up, density_of_states_spin(pair.up), chi_down, density_of_states_spin(pair.down));
    const double I_L = 0.2 / std::abs(chi_L0.real());
    const auto chi_L4 = evaluate_stoner_longitudinal(chi_L0, I_L);

    // --- (1) λ = 0 restoration ---
    const auto T_l0 = evaluate_scr_transverse_from_stage4(chi_T4, 0.0);
    const auto L_l0 = evaluate_scr_longitudinal_from_stage4(chi_L4, 0.0);
    require(std::abs(T_l0.real() - chi_T4.real()) < 1.0e-15,
            "lambda=0 transverse equals Stage 4");
    require(std::abs(L_l0.real() - chi_L4.real()) < 1.0e-15,
            "lambda=0 longitudinal equals Stage 4");

    // --- (2) Controlled window: integral m2, λ↑ ⇒ m2↓; q_c and ω_c recorded ---
    ScrControlWindow window{};
    window.q_c = 0.25 * pair.up.k_F;          // O(1) fraction of k_F
    window.q_bar_max = 1.0 * pair.up.k_F;
    window.omega_c = 0.15 * E_F_min;          // low-frequency cutoff
    window.omega_bar_max = 1.0 * E_F_min;
    window.zeta_abs_max = 0.2;

    ScrIntegralMesh mesh{};
    mesh.n_q = 8;
    mesh.n_omega = 16;

    const double m2_0 = scr_mean_square_moment_integral(
        pair, I_L, 0.0, window.q_c, window.omega_c, kT, mesh);
    require(m2_0 > 0.0, "integral <m^2> at lambda=0 is positive");

    const double m2_target = 0.85 * m2_0;
    const double lambda = scr_solve_lambda_for_m2_target(
        pair, I_L, window.q_c, window.omega_c, kT, m2_target, 2.0, mesh);
    require(lambda > 0.0, "solved integral lambda > 0 in control window");

    const double q_sample = 0.05 * window.q_c;
    const double omega_sample = 0.05 * window.omega_c;
    const auto probe = evaluate_scr_longitudinal_fluctuation_probe(
        pair, I_L, lambda, q_sample, omega_sample, zeta, kT, window, mesh);

    std::cout << "q_c = " << probe.q_c << "  omega_c = " << probe.omega_c
              << "  lambda = " << probe.lambda
              << "  m2_0 = " << m2_0 << "  m2 = " << probe.m2
              << "  label = '" << probe.label << "'\n";

    require(probe.q_c == window.q_c, "q_c is recorded on the SCR result");
    require(probe.omega_c == window.omega_c, "omega_c is recorded on the SCR result");
    require(!probe.outside_scr_control, "small-(q,omega) probe is inside SCR control");
    require(probe.label.empty(), "in-control label is empty");
    require(probe.m2 < m2_0, "mode-coupling lambda reduces integral <m^2> vs lambda=0");

    // Transverse dress still suppresses Re χ (Stage 4 enhancement path).
    const auto T_scr = evaluate_scr_transverse_from_stage4(chi_T4, lambda);
    require(std::abs(T_scr.real()) < std::abs(chi_T4.real()),
            "SCR suppresses Stage 4 transverse enhancement");

    // --- (3) charge static-S factor not used on SCR path ---
    require(std::abs(scr_im_weight_factor() - 1.0) < 1.0e-15, "SCR path weight is exactly 1");
    require(std::abs(charge_static_s_normalization_factor() -
                     3.0 / (2.0 * 3.14159265358979323846)) < 1.0e-15,
            "charge S factor is 3/(2pi)");
    require(std::abs(scr_m2_prefactor() - charge_static_s_normalization_factor()) > 1.0e-6,
            "integral C=1/pi is not charge static-S normalization");

    // --- (4) Outside SCR control ---
    const double q_outside = 2.0 * window.q_c;
    const auto outside_q = evaluate_scr_longitudinal_fluctuation_probe(
        pair, I_L, lambda, q_outside, omega_sample, zeta, kT, window, mesh);
    require(outside_q.outside_scr_control, "q > q_c marks outside_scr_control");
    require(outside_q.label == "outside SCR control",
            "outside q run carries 'outside SCR control' label");

    const double omega_outside = 2.0 * window.omega_c;
    const auto outside_w = evaluate_scr_longitudinal_fluctuation_probe(
        pair, I_L, lambda, q_sample, omega_outside, zeta, kT, window, mesh);
    require(outside_w.outside_scr_control, "omega > omega_c marks outside_scr_control");
    require(outside_w.label == "outside SCR control",
            "outside omega run carries 'outside SCR control' label");
    std::cout << "outside labels: q='" << outside_q.label << "' omega='"
              << outside_w.label << "'\n";

    ScrControlWindow bad_mesh = window;
    bad_mesh.q_c = 50.0 * pair.up.k_F;  // default-mesh scale — not O(1) SCR
    const auto oversized = evaluate_scr_transverse_probe(
        chi_T4, lambda, q, zeta, bad_mesh, omega_sample);
    require(oversized.outside_scr_control,
            "q_c beyond q_bar_max / charge-mesh scale marks outside SCR control");

    ScrControlWindow bad_omega = window;
    bad_omega.omega_c = 30.0;  // charge static-ω mesh scale
    bad_omega.omega_bar_max = 30.0;
    const auto oversized_w = evaluate_scr_transverse_probe(
        chi_T4, lambda, q, zeta, bad_omega, 0.0);
    require(oversized_w.outside_scr_control,
            "omega_c at charge-mesh scale marks outside SCR control");

    // --- (5) 2nd Im path: transverse ⟨m²⟩_⊥ integral ---
    ScrControlWindow window_T = window;
    window_T.q_c = 0.25 * k_scale;
    window_T.q_bar_max = 1.0 * k_scale;
    window_T.omega_c = 0.25 * Delta;
    window_T.omega_bar_max = 1.0 * Delta;

    ScrIntegralMesh mesh_T = mesh;
    const double m2T_0 = scr_mean_square_moment_integral_transverse(
        tstate, I_T, 0.0, window_T.q_c, window_T.omega_c, kT, mesh_T);
    require(m2T_0 > 0.0, "transverse integral <m^2>_perp at lambda=0 is positive");

    const double m2T_target = 0.85 * m2T_0;
    const double lambda_T = scr_solve_lambda_for_m2_target_transverse(
        tstate, I_T, window_T.q_c, window_T.omega_c, kT, m2T_target, 2.0, mesh_T);
    require(lambda_T > 0.0, "solved transverse integral lambda > 0");

    const double qT = 0.05 * window_T.q_c;
    const double wT = 0.05 * window_T.omega_c;
    const auto chi_T_dyn0 = evaluate_scr_transverse_dynamic(tstate, qT, wT, I_T, 0.0);
    const auto chi_T_bare = evaluate_transverse_bare_dynamic(tstate, qT, wT);
    const auto chi_T_s0 = evaluate_stoner_transverse(chi_T_bare, I_T);
    require(std::abs(chi_T_dyn0.real() - chi_T_s0.real()) < 1.0e-14
                && std::abs(chi_T_dyn0.imag() - chi_T_s0.imag()) < 1.0e-14,
            "transverse SCR lambda=0 restores Stage 4 dynamical response");

    const auto probe_T = evaluate_scr_transverse_fluctuation_probe(
        tstate, I_T, lambda_T, qT, wT, zeta, kT, window_T, mesh_T);
    std::cout << "perp q_c = " << probe_T.q_c << "  omega_c = " << probe_T.omega_c
              << "  lambda_T = " << probe_T.lambda
              << "  m2T_0 = " << m2T_0 << "  m2T = " << probe_T.m2
              << "  label = '" << probe_T.label << "'\n";
    require(probe_T.q_c == window_T.q_c, "transverse probe records q_c");
    require(probe_T.omega_c == window_T.omega_c, "transverse probe records omega_c");
    require(!probe_T.outside_scr_control, "transverse probe inside SCR control");
    require(probe_T.label.empty(), "transverse in-control label is empty");
    require(probe_T.m2 < m2T_0,
            "mode-coupling lambda reduces transverse <m^2>_perp vs lambda=0");

    const auto outside_T = evaluate_scr_transverse_fluctuation_probe(
        tstate, I_T, lambda_T, 2.0 * window_T.q_c, wT, zeta, kT, window_T, mesh_T);
    require(outside_T.outside_scr_control,
            "transverse q > q_c marks outside SCR control");
    require(outside_T.label == "outside SCR control",
            "transverse outside run carries outside SCR control label");

    // 1st Im path still positive after 2nd-path exercise (regression).
    require(scr_mean_square_moment_integral(
                pair, I_L, 0.0, window.q_c, window.omega_c, kT, mesh)
                > 0.0,
            "longitudinal 1st Im path remains positive after 2nd-path checks");

    std::cout << "Stage 5 SCR lambda + <m^2> L/T integral gates passed.\n";
    return 0;
}
