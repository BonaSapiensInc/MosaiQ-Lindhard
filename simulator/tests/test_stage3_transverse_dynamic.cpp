/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 3: bare dynamical transverse Im χ_⊥(q,ω) Exit gates.
 * docs/spin_polarization/00_design_plan.md Stage 3 (dynamical extension).
 * Does not absorb Stoner/λ into the bare kernel; dresses via Stage 4/5 APIs only.
 * ========================================================================== */

#include "engine/ScrLambda.hpp"
#include "engine/StonerSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "engine/TransverseSpin.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::ScrControlWindow;
using mosaiq::evaluate_scr_transverse_from_stage4;
using mosaiq::evaluate_scr_transverse_probe;
using mosaiq::evaluate_stoner_transverse;
using mosaiq::evaluate_transverse_bare_dynamic;
using mosaiq::evaluate_transverse_bare_static;
using mosaiq::make_transverse_spin_state;
using mosaiq::number_density_from_rs;
using mosaiq::scr_im_weight_factor;
using mosaiq::scr_lambda_default;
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

    require(scr_lambda_default() == 0.0, "SCR lambda remains default off");
    require(scr_im_weight_factor() == 1.0, "SCR Im weight is 1 (no 7/40 on path)");

    constexpr double rs = 2.0;
    constexpr double zeta = 0.2;  // small magnetization (SCR-compatible)
    constexpr double Delta = 0.05;
    constexpr double kT = 0.01;
    const double n = number_density_from_rs(rs);
    const auto dens = spin_densities_from_polarization(n, zeta);
    const auto state =
        make_transverse_spin_state(dens.n_up, dens.n_down, Delta, kT);

    const double k_scale = transverse_momentum_scale(state);
    const double q = 0.05 * k_scale;
    const double omega = 0.2 * Delta;

    // --- (1) ω=0 static recovery; Im=0 ---
    const auto chi_static = evaluate_transverse_bare_static(state, q);
    const auto chi_dyn0 = evaluate_transverse_bare_dynamic(state, q, 0.0);
    require(std::abs(chi_dyn0.real() - chi_static.real()) < 1.0e-15,
            "omega=0 dynamical Re equals static bare");
    require(std::abs(chi_dyn0.imag()) < 1.0e-15, "omega=0 dynamical Im is 0");

    // --- (2) ω>0: Im ≥ 0; odd Im ---
    const auto chi_pos = evaluate_transverse_bare_dynamic(state, q, omega);
    const auto chi_neg = evaluate_transverse_bare_dynamic(state, q, -omega);
    require(chi_pos.imag() >= 0.0, "Im chi_perp^0 >= 0 for omega > 0");
    require(std::abs(chi_neg.imag() + chi_pos.imag()) < 1.0e-14,
            "Im is odd in omega");
    require(std::abs(chi_neg.real() - chi_pos.real()) < 1.0e-14,
            "Re is even in omega");
    require(chi_pos.imag() > 0.0, "finite Im on spin-flip continuum sample");

    // Control-window samples: soft q,ω
    ScrControlWindow window{};
    window.q_c = 0.5 * k_scale;
    window.q_bar_max = 1.0 * k_scale;
    window.omega_c = 0.5 * Delta;
    window.omega_bar_max = 1.0 * Delta;
    window.zeta_abs_max = 0.25;
    require(q <= window.q_c && omega <= window.omega_c,
            "sample (q,omega) lies inside declared SCR window scales");
    require(evaluate_transverse_bare_dynamic(state, 0.1 * window.q_c, 0.1 * window.omega_c)
                .imag()
                >= 0.0,
            "Im >= 0 on additional control-window point");

    // --- (3) Dressing: I=0 / λ=0 restore; λ↑ suppresses Im ---
    const auto chi0 = chi_pos;
    require(std::abs(evaluate_stoner_transverse(chi0, 0.0).real() - chi0.real()) < 1.0e-15
                && std::abs(evaluate_stoner_transverse(chi0, 0.0).imag() - chi0.imag())
                    < 1.0e-15,
            "Stoner I=0 restores bare dynamical chi");

    const double I = 0.2 / chi0.real();  // enhance, below critical
    const auto chi4 = evaluate_stoner_transverse(chi0, I);
    require(chi4.real() > chi0.real(), "Stoner enhances transverse Re");
    require(chi4.imag() > chi0.imag(), "Stoner scales Im with same denom");

    const auto chi_l0 = evaluate_scr_transverse_from_stage4(chi4, 0.0);
    require(std::abs(chi_l0.real() - chi4.real()) < 1.0e-15
                && std::abs(chi_l0.imag() - chi4.imag()) < 1.0e-15,
            "SCR lambda=0 restores Stage 4 dynamical response");

    constexpr double lambda = 0.5;
    const auto chi_scr = evaluate_scr_transverse_from_stage4(chi4, lambda);
    require(chi_scr.imag() < chi4.imag(),
            "lambda>0 suppresses transverse Im spectral weight");
    require(std::abs(chi_scr.real()) < std::abs(chi4.real()),
            "lambda>0 suppresses transverse Re enhancement");

    // Probe records q_c, omega_c; in-window label empty
    const auto probe = evaluate_scr_transverse_probe(
        chi4, lambda, q, zeta, window, omega);
    require(probe.q_c == window.q_c, "q_c recorded on SCR probe");
    require(probe.omega_c == window.omega_c, "omega_c recorded on SCR probe");
    require(!probe.outside_scr_control, "in-window dynamical point is inside SCR control");
    require(probe.label.empty(), "in-control label is empty");

    // --- (4) outside SCR control ---
    const auto outside_w = evaluate_scr_transverse_probe(
        chi4, lambda, q, zeta, window, 2.0 * window.omega_c);
    require(outside_w.outside_scr_control, "omega > omega_c marks outside SCR control");
    require(outside_w.label == "outside SCR control",
            "outside omega carries outside SCR control label");

    const auto outside_q = evaluate_scr_transverse_probe(
        chi4, lambda, 2.0 * window.q_c, zeta, window, omega);
    require(outside_q.outside_scr_control, "q > q_c marks outside SCR control");

    ScrControlWindow bad = window;
    bad.omega_c = 30.0;
    bad.omega_bar_max = 30.0;
    const auto oversized = evaluate_scr_transverse_probe(
        chi4, lambda, q, zeta, bad, 0.0);
    require(oversized.outside_scr_control,
            "charge-mesh omega scale marks outside SCR control");

    std::cout << "Stage 3 dynamical transverse Im gates passed.\n";
    return 0;
}
