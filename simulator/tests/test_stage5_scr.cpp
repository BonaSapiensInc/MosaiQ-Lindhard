/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 5: SCR λ Exit gates.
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
using mosaiq::charge_static_s_normalization_factor;
using mosaiq::evaluate_scr_longitudinal_from_stage4;
using mosaiq::evaluate_scr_transverse_from_stage4;
using mosaiq::evaluate_scr_transverse_probe;
using mosaiq::evaluate_stoner_longitudinal;
using mosaiq::evaluate_stoner_transverse;
using mosaiq::evaluate_transverse_bare_static;
using mosaiq::make_polarized_longitudinal_pair_from_zeta;
using mosaiq::make_transverse_spin_state;
using mosaiq::natural_longitudinal_charge_sum;
using mosaiq::number_density_from_rs;
using mosaiq::scr_im_weight_factor;
using mosaiq::scr_lambda_default;
using mosaiq::scr_mean_square_moment_proxy;
using mosaiq::scr_solve_lambda_for_m2_target;
using mosaiq::spin_densities_from_polarization;
using mosaiq::density_of_states_spin;
using mosaiq::evaluate_longitudinal_spin_lindhard;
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
    require(scr_im_weight_factor() == 1.0, "SCR Im weight factor is 1 (no 7/40)");
    require(std::abs(scr_im_weight_factor() - charge_static_s_normalization_factor()) > 1.0e-6,
            "SCR Im weight is not charge static-S (3/2pi)*(7/40)");

    constexpr double rs = 2.0;
    constexpr double zeta = 0.1;  // small magnetization
    const double n = number_density_from_rs(rs);
    const auto dens = spin_densities_from_polarization(n, zeta);

    // Stage 4 transverse production response (bare → Stoner).
    constexpr double Delta = 0.05;
    const auto tstate = make_transverse_spin_state(dens.n_up, dens.n_down, Delta);
    const double k_scale = transverse_momentum_scale(tstate);
    const double q = 1.0e-3 * k_scale;
    const auto chi_T0 = evaluate_transverse_bare_static(tstate, q);
    const double I_T = 0.2 * (1.0 / chi_T0.real());
    const auto chi_T4 = evaluate_stoner_transverse(chi_T0, I_T);
    require(chi_T4.real() > chi_T0.real(), "Stage 4 transverse is enhanced vs bare");

    // Stage 4 longitudinal (for λ=0 restoration on both channels).
    const auto pair = make_polarized_longitudinal_pair_from_zeta(
        n, zeta, 0.0, 1.0, 1.0);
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

    // --- (2) Controlled window: m2 moves as mode-coupling requires (λ↑ ⇒ m2↓) ---
    ScrControlWindow window{};
    window.q_c = 0.5 * k_scale;
    window.q_bar_max = 1.0 * k_scale;
    window.omega_bar_max = 1.0;
    window.zeta_abs_max = 0.2;

    const double m2_0 = scr_mean_square_moment_proxy(chi_T4, window.q_c);
    const double m2_target = 0.7 * m2_0;
    const double lambda = scr_solve_lambda_for_m2_target(chi_T4, window.q_c, m2_target);
    require(lambda > 0.0, "solved lambda > 0 in control window");

    const auto probe = evaluate_scr_transverse_probe(chi_T4, lambda, q, zeta, window);
    std::cout << "q_c = " << probe.q_c << "  lambda = " << probe.lambda
              << "  m2_0 = " << m2_0 << "  m2 = " << probe.m2
              << "  label = '" << probe.label << "'\n";
    require(probe.q_c == window.q_c, "q_c is recorded on the SCR result");
    require(!probe.outside_scr_control, "small-q probe is inside SCR control");
    require(probe.label.empty(), "in-control label is empty");
    require(probe.m2 < m2_0, "mode-coupling lambda reduces <m^2> vs lambda=0");
    require(std::abs(probe.chi.real()) < std::abs(chi_T4.real()),
            "SCR suppresses Stage 4 transverse enhancement");

    // --- (3) 7/40 not used on SCR path ---
    require(std::abs(scr_im_weight_factor() - 1.0) < 1.0e-15, "SCR path weight is exactly 1");
    require(charge_static_s_normalization_factor() < 0.1,
            "charge S factor is the known (3/2pi)*(7/40) scale");

    // --- (4) Outside SCR control ---
    const double q_outside = 2.0 * window.q_c;
    const auto outside =
        evaluate_scr_transverse_probe(chi_T4, lambda, q_outside, zeta, window);
    require(outside.outside_scr_control, "q > q_c marks outside_scr_control");
    require(outside.label == "outside SCR control",
            "outside run carries 'outside SCR control' label");
    std::cout << "outside label = '" << outside.label << "'\n";

    ScrControlWindow bad_mesh = window;
    bad_mesh.q_c = 50.0 * k_scale;  // default-mesh scale — not O(1) SCR
    const auto oversized =
        evaluate_scr_transverse_probe(chi_T4, lambda, q, zeta, bad_mesh);
    require(oversized.outside_scr_control,
            "q_c beyond q_bar_max marks outside SCR control");

    std::cout << "Stage 5 SCR lambda gates passed.\n";
    return 0;
}
