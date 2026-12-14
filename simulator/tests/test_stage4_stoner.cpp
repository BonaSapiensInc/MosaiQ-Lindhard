/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 4: production spin-channel Stoner wrap Exit.
 * docs/spin_polarization/00_design_plan.md Stage 4.
 * Independent of charge sum-rule / Zeta / static-S tests.
 * ========================================================================== */

#include "engine/LongitudinalSpin.hpp"
#include "engine/StonerSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "engine/TransverseSpin.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::density_of_states_spin;
using mosaiq::evaluate_longitudinal_spin_lindhard;
using mosaiq::evaluate_stoner_longitudinal;
using mosaiq::evaluate_stoner_longitudinal_wrong_sign;
using mosaiq::evaluate_stoner_transverse;
using mosaiq::evaluate_transverse_bare_static;
using mosaiq::make_polarized_longitudinal_pair_from_zeta;
using mosaiq::make_transverse_spin_state;
using mosaiq::natural_longitudinal_charge_sum;
using mosaiq::number_density_from_rs;
using mosaiq::spin_densities_from_polarization;
using mosaiq::stoner_critical_I_longitudinal;
using mosaiq::stoner_critical_I_transverse;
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

    constexpr double rs = 2.0;
    constexpr double zeta = 0.4;
    const double n = number_density_from_rs(rs);
    const auto dens = spin_densities_from_polarization(n, zeta);

    // --- Longitudinal bare χ_L^0 < 0 from Stage 2 (natural charge sum) ---
    const auto pair = make_polarized_longitudinal_pair_from_zeta(
        n, zeta, /*kT=*/0.0, /*gamma_up=*/1.0, /*gamma_down=*/1.0);
    constexpr double q_bar = 1.0e-4;
    const auto chi_up = evaluate_longitudinal_spin_lindhard(
        pair.up, q_bar * pair.up.k_F, 0.0);
    const auto chi_down = evaluate_longitudinal_spin_lindhard(
        pair.down, q_bar * pair.down.k_F, 0.0);
    const double D_up = density_of_states_spin(pair.up);
    const double D_down = density_of_states_spin(pair.down);
    const auto chi_L0 =
        natural_longitudinal_charge_sum(chi_up, D_up, chi_down, D_down);
    require(chi_L0.real() < 0.0, "longitudinal bare chi_L0 < 0 (Stage 0 sign)");

    // --- Transverse bare χ_⊥^0 > 0 from Stage 3 ---
    constexpr double Delta = 0.05;
    const auto tstate = make_transverse_spin_state(dens.n_up, dens.n_down, Delta);
    const double q_abs = 1.0e-4 * transverse_momentum_scale(tstate);
    const auto chi_T0 = evaluate_transverse_bare_static(tstate, q_abs);
    require(chi_T0.real() > 0.0, "transverse bare chi_T0 > 0");

    // --- (1) I = 0 restoration ---
    const auto L_I0 = evaluate_stoner_longitudinal(chi_L0, 0.0);
    const auto T_I0 = evaluate_stoner_transverse(chi_T0, 0.0);
    require(std::abs(L_I0.real() - chi_L0.real()) < 1.0e-15,
            "I=0 longitudinal equals Stage 2 natural sum");
    require(std::abs(T_I0.real() - chi_T0.real()) < 1.0e-15,
            "I=0 transverse equals Stage 3 bare (not test-local wrap)");

    // --- (2) Subcritical enhancement 0 < I < I_c ---
    const double I_c_L = stoner_critical_I_longitudinal(chi_L0);
    const double I_c_T = stoner_critical_I_transverse(chi_T0);
    const double I_L = 0.3 * I_c_L;
    const double I_T = 0.3 * I_c_T;
    require(I_L > 0.0 && I_L < I_c_L, "longitudinal I is subcritical");
    require(I_T > 0.0 && I_T < I_c_T, "transverse I is subcritical");

    const auto L_enh = evaluate_stoner_longitudinal(chi_L0, I_L);
    const auto T_enh = evaluate_stoner_transverse(chi_T0, I_T);
    std::cout << "chi_L0 = " << chi_L0.real() << "  L_enh = " << L_enh.real()
              << "  chi_T0 = " << chi_T0.real() << "  T_enh = " << T_enh.real()
              << '\n';
    require(L_enh.real() < chi_L0.real(),
            "subcritical I enhances |chi_L| (more negative)");
    require(std::abs(L_enh.real()) > std::abs(chi_L0.real()),
            "subcritical |chi_L| increases");
    require(T_enh.real() > chi_T0.real(),
            "subcritical I enhances chi_T (more positive)");
    require(std::abs(T_enh.real()) > std::abs(chi_T0.real()),
            "subcritical |chi_T| increases");

    // --- (3) Wrong-sign longitudinal path suppresses ---
    const auto L_wrong = evaluate_stoner_longitudinal_wrong_sign(chi_L0, I_L);
    std::cout << "L_wrong = " << L_wrong.real() << '\n';
    require(std::abs(L_wrong.real()) < std::abs(chi_L0.real()),
            "wrong 1-I*chi_L path suppresses |chi_L|");
    require(!(std::abs(L_wrong.real()) > std::abs(chi_L0.real())),
            "wrong-sign path must not pass as enhancement");
    require(std::abs(L_wrong.real() - L_enh.real()) > 1.0e-6,
            "wrong-sign result differs from production Stoner longitudinal");

    // Isolation: no Zeta / Coulomb / SumRules in this TU beyond Stage 2/3 helpers.
    // Stage 3 test-local API remains distinct (not used as production I=0 path).
    require(std::abs(T_I0.real() - chi_T0.real()) < 1.0e-15,
            "production I=0 is bare transverse, not Goldstone test-local");

    std::cout << "Stage 4 production Stoner gates passed.\n";
    return 0;
}
