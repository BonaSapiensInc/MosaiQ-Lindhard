/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 3: transverse bubble Goldstone / broken-gap Exit.
 * docs/spin_polarization/00_design_plan.md Stage 3.
 * Independent of charge sum-rule / Zeta / static-S tests.
 * ========================================================================== */

#include "engine/LongitudinalSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "engine/TransverseSpin.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::evaluate_transverse_bare_dynamic;
using mosaiq::evaluate_transverse_bare_static;
using mosaiq::evaluate_transverse_test_local_static;
using mosaiq::make_transverse_spin_state;
using mosaiq::number_density_from_rs;
using mosaiq::occupation_difference_density;
using mosaiq::polarization_is_valid;
using mosaiq::spin_densities_from_polarization;
using mosaiq::transverse_momentum_scale;
using mosaiq::transverse_static_form_factor;
using mosaiq::transverse_static_gap_G;
using mosaiq::transverse_test_local_consistent_I;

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

    constexpr double rs = 2.0;
    constexpr double zeta = 0.4;
    require(polarization_is_valid(zeta), "zeta != 0 is valid");

    const double n = number_density_from_rs(rs);
    const auto dens = spin_densities_from_polarization(n, zeta);
    const double m = dens.n_up - dens.n_down;
    require(std::abs(m) > 1.0e-12, "finite magnetization m = n_up - n_down");

    // Absolute Δ tied to magnetization scale (Hartree).
    constexpr double Delta = 0.05;
    const auto state = make_transverse_spin_state(dens.n_up, dens.n_down, Delta);
    require(std::abs(occupation_difference_density(state) - m) < 1.0e-15,
            "occupation_difference_density is n_up - n_down");
    require(state.k_F_up > state.k_F_down, "k_F_up > k_F_down for zeta > 0");
    require(std::abs(state.k_F_up - mosaiq::transverse_fermi_wavevector_from_density(dens.n_up))
                < 1.0e-15,
            "k_F_up from n_up (not fermi_wavevector_from_rs)");

    // Bare: χ₀(q→0) → m/Δ; L(0)=1; L decreases with q.
    const double k_scale = transverse_momentum_scale(state);
    const double q_small = 1.0e-4 * k_scale;
    const double q_mid = 0.2 * k_scale;
    const auto chi0_small = evaluate_transverse_bare_static(state, q_small);
    const auto chi0_mid = evaluate_transverse_bare_static(state, q_mid);
    std::cout << "chi0(q_small) = " << chi0_small.real()
              << "  m/Delta = " << (m / Delta)
              << "  chi0(q_mid) = " << chi0_mid.real() << '\n';
    require(std::abs(chi0_small.real() - m / Delta) < 1.0e-6,
            "bare chi0 approaches m/Delta as q -> 0");
    require(std::abs(transverse_static_form_factor(0.0, state) - 1.0) < 1.0e-15,
            "form factor L(0) = 1");
    require(transverse_static_form_factor(q_mid, state)
                < transverse_static_form_factor(q_small, state),
            "form factor decreases with q");
    require(std::abs(chi0_mid.real()) < std::abs(chi0_small.real()),
            "bare |chi0| decreases with q");

    // Intact Goldstone: test-local I = Δ/m ⇒ G(q) → 0 in the small-q window.
    const double I_ok = transverse_test_local_consistent_I(state);
    require(std::abs(I_ok - Delta / m) < 1.0e-15, "consistent I = Delta / m");

    // G(q) ~ (Δ/m)(q/k)^2 near q=0 for L=1/(1+x^2); keep the window deep in that limit.
    constexpr double q_window[] = {1.0e-5, 1.0e-4, 3.0e-4};
    constexpr double eps_goldstone = 1.0e-5;
    for (double q_frac : q_window) {
        const double q = q_frac * k_scale;
        const auto chi = evaluate_transverse_test_local_static(state, q, I_ok);
        const double G = transverse_static_gap_G(chi);
        std::cout << "intact q/k = " << q_frac << "  G = " << G << '\n';
        require(std::abs(G) < eps_goldstone,
                "intact Goldstone |G(q)| < eps in small-q window");
    }

    // Broken: wrong I ⇒ finite gap at the same window.
    const double I_broken = 0.7 * I_ok;
    constexpr double eps_break = 1.0e-3;
    double G_broken_min = 1.0e300;
    for (double q_frac : q_window) {
        const double q = q_frac * k_scale;
        const auto chi = evaluate_transverse_test_local_static(state, q, I_broken);
        const double G = std::abs(transverse_static_gap_G(chi));
        G_broken_min = std::min(G_broken_min, G);
        std::cout << "broken q/k = " << q_frac << "  |G| = " << G << '\n';
        require(G > eps_break, "broken interaction yields finite |G(q)|");
    }
    require(G_broken_min > eps_break, "broken gap stays finite across the window");

    // I = 0 returns bare bubble (Stage 4 boundary: production Stoner not used here).
    const auto bare = evaluate_transverse_bare_static(state, q_small);
    const auto wrapped0 =
        evaluate_transverse_test_local_static(state, q_small, /*I=*/0.0);
    require(std::abs(wrapped0.real() - bare.real()) < 1.0e-15,
            "test-local wrap with I=0 returns bare chi0");

    // Isolation note: this test does not call SumRules / Zeta / coulomb / 7/40.
    // Contract check: LongitudinalSpin Path A still builds the same densities.
    const auto long_pair = mosaiq::make_polarized_longitudinal_pair_from_zeta(
        n, zeta, /*kT=*/0.0, /*gamma_up=*/1.0, /*gamma_down=*/1.0);
    require(std::abs(long_pair.up.n - dens.n_up) < 1.0e-15,
            "Stage 2 densities still match transverse state inputs");

    // Dynamical ω=0 recovery (static Goldstone Exit unchanged above).
    const auto dyn0 = evaluate_transverse_bare_dynamic(state, q_small, 0.0);
    require(std::abs(dyn0.real() - bare.real()) < 1.0e-15,
            "dynamic omega=0 Re matches static bare");
    require(std::abs(dyn0.imag()) < 1.0e-15, "dynamic omega=0 Im is 0");
    const double omega_pos = 0.1 * Delta;
    const auto dyn_pos = evaluate_transverse_bare_dynamic(state, q_mid, omega_pos);
    require(dyn_pos.imag() >= 0.0, "dynamic Im >= 0 for omega > 0");

    std::cout << "Stage 3 Goldstone / broken-gap gates passed.\n";
    return 0;
}
