/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 2: longitudinal spin layer above the kernel; unpolarized n↑=n↓=n/2
 * recovers Stage 0 reduced −1 and natural −D. Exit gates from
 * docs/spin_polarizaiton/00_design_plan.md Stage 2.
 * ========================================================================== */

#include "engine/LongitudinalSpin.hpp"
#include "engine/Lindhard.hpp"
#include "engine/RPA.hpp"
#include "engine/StructureFactor.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::Frequency;
using mosaiq::LongitudinalSpinPair;
using mosaiq::ReducedChemicalPotential;
using mosaiq::ReducedTemperature;
using mosaiq::WaveVector;
using mosaiq::constants::fermi_wavevector_from_rs;
using mosaiq::density_of_states_at_fermi;
using mosaiq::density_of_states_spin;
using mosaiq::densities_sum_to_total;
using mosaiq::evaluate_lindhard;
using mosaiq::evaluate_longitudinal_spin_lindhard;
using mosaiq::fermi_wavevector_from_spin_density;
using mosaiq::make_unpolarized_longitudinal_pair;
using mosaiq::natural_longitudinal_charge_sum;
using mosaiq::number_density_from_rs;
using mosaiq::real_lindhard_kk;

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
    const double n = number_density_from_rs(rs);
    const double k_F_unpol = fermi_wavevector_from_rs(rs);
    const double k_F_from_n = std::cbrt(3.0 * mosaiq::constants::pi * mosaiq::constants::pi * n);

    // --- Gate: n↑ + n↓ = n ---
    const LongitudinalSpinPair pair =
        make_unpolarized_longitudinal_pair(n, /*tau=*/0.0, /*gamma=*/1.0);
    require(densities_sum_to_total(pair, n), "n_up + n_down = n");
    require(std::abs(pair.up.n - 0.5 * n) < 1.0e-15, "n_up = n/2");
    require(std::abs(pair.down.n - 0.5 * n) < 1.0e-15, "n_down = n/2");

    // --- Gate 1: k_{Fσ}(n/2) = (3 π² n)^{1/3} ---
    // fermi_wavevector_from_rs is the charge-path helper only; it must not define
    // k_{Fσ}. With the locked legacy nine_pi_over_four_cbrt it is not equal to
    // (3 π² n)^{1/3}; Stage 2 does not retune that constant.
    const double k_F_sigma = fermi_wavevector_from_spin_density(0.5 * n);
    std::cout << "k_F(rs) = " << k_F_unpol
              << "  (3 pi^2 n)^{1/3} = " << k_F_from_n
              << "  k_F_sigma(n/2) = " << k_F_sigma << '\n';
    require(std::abs(k_F_sigma - k_F_from_n) < 1.0e-12,
            "k_F_sigma(n/2) equals (3 pi^2 n)^{1/3}");
    require(std::abs(pair.up.k_F - k_F_sigma) < 1.0e-15, "pair.up.k_F matches helper");
    require(std::abs(pair.down.k_F - k_F_sigma) < 1.0e-15, "pair.down.k_F matches helper");
    require(std::abs(k_F_sigma - k_F_unpol) > 1.0e-3,
            "fermi_wavevector_from_rs is not used as k_F_sigma");

    // --- Gate 2: reduced static Re → −1 per spin (Stage 0 card state) ---
    constexpr double q_bar = 1.0e-4;
    const double q_abs = q_bar * pair.up.k_F;
    const auto chi_up =
        evaluate_longitudinal_spin_lindhard(pair.up, q_abs, /*omega_absolute=*/0.0);
    const auto chi_down =
        evaluate_longitudinal_spin_lindhard(pair.down, q_abs, /*omega_absolute=*/0.0);
    const double re_direct = real_lindhard_kk(
        WaveVector<>{q_bar},
        Frequency<>{0.0},
        ReducedTemperature<>{0.0},
        ReducedChemicalPotential<>{1.0});
    const auto chi_unpol = evaluate_lindhard(
        WaveVector<>{q_bar},
        Frequency<>{0.0},
        ReducedTemperature<>{0.0},
        ReducedChemicalPotential<>{1.0});

    std::cout << "chi_up.Re = " << chi_up.real()
              << "  chi_down.Re = " << chi_down.real()
              << "  unpol.Re = " << chi_unpol.real() << '\n';
    require(std::abs(chi_up.real() + 1.0) < 1.0e-6,
            "spin-up reduced static Re is -1");
    require(std::abs(chi_down.real() + 1.0) < 1.0e-6,
            "spin-down reduced static Re is -1");
    require(std::abs(chi_up.real() - re_direct) < 1.0e-15,
            "spin-up matches scalar real_lindhard_kk at same q_bar");
    require(std::abs(chi_up.real() - chi_unpol.real()) < 1.0e-15,
            "unpolarized dual call matches single evaluate_lindhard");
    require(std::abs(chi_up.imag()) < 1.0e-15, "spin-up Im is 0 at omega=0");
    require(std::abs(chi_down.imag()) < 1.0e-15, "spin-down Im is 0 at omega=0");

    // --- Gate 3: natural charge sum → −D; doubled D / ×2 must fail ---
    const double E_F = pair.up.E_F;  // same surface in unpolarized limit
    const double D = density_of_states_at_fermi(n, E_F);
    const double D_up = density_of_states_spin(pair.up);
    const double D_down = density_of_states_spin(pair.down);
    std::cout << "D = " << D << "  D_up = " << D_up << "  D_down = " << D_down << '\n';
    require(std::abs(D_up + D_down - D) < 1.0e-12,
            "D_up + D_down equals unpolarized D");
    require(std::abs(D_up - 0.5 * D) < 1.0e-12, "D_up is D/2 in unpolarized limit");

    const auto natural_sum =
        natural_longitudinal_charge_sum(chi_up, D_up, chi_down, D_down);
    const double once = chi_up.real() * D_up + chi_down.real() * D_down;
    const double doubled_dos =
        chi_up.real() * D_up * 2.0 + chi_down.real() * D_down * 2.0;
    const double times_gs = once * 2.0;

    std::cout << "natural_sum.Re = " << natural_sum.real()
              << "  once = " << once
              << "  doubled_dos = " << doubled_dos
              << "  times_gs = " << times_gs << '\n';
    require(std::abs(natural_sum.real() - once) < 1.0e-15,
            "natural_longitudinal_charge_sum applies D_sigma once");
    require(std::abs(natural_sum.real() + D) < 1.0e-6,
            "natural charge sum is -D");
    // Wrong paths sit at −2D; require clear separation from −D on the |D| scale.
    require(std::abs(doubled_dos - once) > 0.5 * std::abs(D),
            "doubled per-spin DOS is not the once-D_sigma path");
    require(std::abs(doubled_dos + D) > 0.5 * std::abs(D),
            "2 D_sigma chi_reduced is not natural static -D");
    require(std::abs(times_gs + D) > 0.5 * std::abs(D),
            "extra spin_degeneracy factor of 2 is not natural static -D");
    require(std::abs(doubled_dos + 2.0 * D) < 1.0e-6,
            "doubled DOS reconstructs -2D (the failing path)");

    std::cout << "Stage 2 longitudinal unpolarized recovery gates passed.\n";
    return 0;
}
