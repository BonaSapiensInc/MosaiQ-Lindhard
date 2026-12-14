/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 1: g_s counted once. Fails if the unpolarized path double-applies D
 * or treats evaluate_lindhard as already DOS-scaled.
 * Ownership table: docs/spin_polarization/00_design_plan.md Stage 1.
 * ========================================================================== */

#include "engine/Lindhard.hpp"
#include "engine/RPA.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::Frequency;
using mosaiq::ReducedChemicalPotential;
using mosaiq::ReducedTemperature;
using mosaiq::WaveVector;
using mosaiq::density_of_states_at_fermi;
using mosaiq::evaluate_lindhard;
using mosaiq::real_lindhard_kk;
using mosaiq::susceptibility_in_natural_units;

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

    // Unpolarized DOS: D = 3n/(2 E_F). No separate g_s multiplier.
    constexpr double n = 1.0;
    constexpr double E_F = 1.0;
    const double D = density_of_states_at_fermi(n, E_F);
    std::cout << "D(n=1,E_F=1) = " << D << '\n';
    require(std::abs(D - 1.5) < 1.0e-15, "density_of_states_at_fermi is 3n/(2 E_F)");

    // Stage 0 reduced static sample: γ=1, ω=0, q→0.
    constexpr double q_small = 1.0e-4;
    const double re_reduced = real_lindhard_kk(
        WaveVector<>{q_small},
        Frequency<>{0.0},
        ReducedTemperature<>{0.0},
        ReducedChemicalPotential<>{1.0});
    const auto chi = evaluate_lindhard(
        WaveVector<>{q_small},
        Frequency<>{0.0},
        ReducedTemperature<>{0.0},
        ReducedChemicalPotential<>{1.0});
    std::cout << "reduced Re(q=1e-4) = " << re_reduced
              << "  evaluate_lindhard.real = " << chi.real() << '\n';
    require(std::abs(re_reduced + 1.0) < 1.0e-6,
            "reduced static Re is -1 (Stage 0 card)");
    require(std::abs(chi.real() - re_reduced) < 1.0e-15,
            "evaluate_lindhard returns the reduced real part");
    require(std::abs(chi.imag()) < 1.0e-15,
            "evaluate_lindhard Im is 0 at omega=0");

    // Natural units: one factor of D. A second factor of 2 (or another D) fails.
    const auto natural = susceptibility_in_natural_units(chi, D);
    const double once = re_reduced * D;
    const double times_gs = re_reduced * D * 2.0;  // inherited spin_degeneracy
    std::cout << "natural Re = " << natural.real()
              << "  once = " << once
              << "  times_gs = " << times_gs << '\n';
    require(std::abs(natural.real() - once) < 1.0e-15,
            "susceptibility_in_natural_units applies D once");
    require(std::abs(natural.real() + D) < 1.0e-6,
            "natural static Re is -D");
    require(std::abs(times_gs - once) > 0.5,
            "an extra spin_degeneracy factor of 2 is not the once-D path");
    require(std::abs(times_gs + D) > 0.5,
            "2 D chi_reduced is not the Stage 0 natural static -D");

    // Production restore sites use the same D formula (electron/ion share n).
    const double D_e = density_of_states_at_fermi(n, E_F);
    const double restored = chi.real() * D_e;
    require(std::abs(restored - natural.real()) < 1.0e-15,
            "StructureFactor-style chi.real()*D matches natural units once");

    std::cout << "Stage 1 g_s ownership gates passed.\n";
    return 0;
}
