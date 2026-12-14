/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 2 Path A: finite polarization (ζ ≠ 0). Exit gates from
 * docs/spin_polarization/00_design_plan.md Stage 2.
 * ========================================================================== */

#include "engine/LongitudinalSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::LongitudinalSpinPair;
using mosaiq::density_of_states_spin;
using mosaiq::densities_sum_to_total;
using mosaiq::evaluate_longitudinal_spin_lindhard;
using mosaiq::fermi_wavevector_from_spin_density;
using mosaiq::make_polarized_longitudinal_pair;
using mosaiq::make_polarized_longitudinal_pair_from_zeta;
using mosaiq::make_unpolarized_longitudinal_pair;
using mosaiq::natural_longitudinal_charge_sum;
using mosaiq::number_density_from_rs;
using mosaiq::polarization_is_valid;
using mosaiq::spin_densities_from_polarization;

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
    require(polarization_is_valid(zeta), "zeta = 0.4 is valid");
    require(!polarization_is_valid(1.0), "zeta = 1 is invalid");
    require(!polarization_is_valid(-1.0), "zeta = -1 is invalid");

    // Path A cold card: γ_σ = 1, kT = 0 ⇒ τ_σ = 0.
    const LongitudinalSpinPair pair =
        make_polarized_longitudinal_pair_from_zeta(
            n, zeta, /*kT_hartree=*/0.0, /*gamma_up=*/1.0, /*gamma_down=*/1.0);

    const auto dens = spin_densities_from_polarization(n, zeta);
    require(std::abs(pair.up.n - dens.n_up) < 1.0e-15, "n_up from zeta");
    require(std::abs(pair.down.n - dens.n_down) < 1.0e-15, "n_down from zeta");
    require(densities_sum_to_total(pair, n), "n_up + n_down = n");
    require(std::abs(pair.up.n - pair.down.n) > 1.0e-12, "n_up != n_down for zeta != 0");
    require(pair.up.tau == 0.0 && pair.down.tau == 0.0, "cold Path A has tau_sigma = 0");
    require(pair.up.gamma == 1.0 && pair.down.gamma == 1.0, "Path A stores caller gamma = 1");

    // Direct (n_↑, n_↓) factory matches zeta factory at cold γ=1.
    const LongitudinalSpinPair from_dens = make_polarized_longitudinal_pair(
        dens.n_up, dens.n_down, 0.0, 0.0, 1.0, 1.0);
    require(std::abs(from_dens.up.k_F - pair.up.k_F) < 1.0e-15,
            "density factory matches zeta factory k_F_up");
    require(std::abs(from_dens.down.k_F - pair.down.k_F) < 1.0e-15,
            "density factory matches zeta factory k_F_down");

    // k_{Fσ} = (6 π² n_σ)^{1/3}
    const double k_F_up_ref = fermi_wavevector_from_spin_density(pair.up.n);
    const double k_F_down_ref = fermi_wavevector_from_spin_density(pair.down.n);
    std::cout << "k_F_up = " << pair.up.k_F << "  k_F_down = " << pair.down.k_F << '\n';
    require(std::abs(pair.up.k_F - k_F_up_ref) < 1.0e-15, "k_F_up from n_up");
    require(std::abs(pair.down.k_F - k_F_down_ref) < 1.0e-15, "k_F_down from n_down");
    require(std::abs(pair.up.k_F - pair.down.k_F) > 1.0e-12,
            "k_F_up != k_F_down when polarized");

    // Shared T > 0 ⇒ τ_↑ ≠ τ_↓ when E_F differ.
    constexpr double kT = 1.0e-3;
    const LongitudinalSpinPair warm = make_polarized_longitudinal_pair_from_zeta(
        n, zeta, kT, 1.0, 1.0);
    require(std::abs(warm.up.tau - kT / warm.up.E_F) < 1.0e-15, "tau_up = kT / E_F_up");
    require(std::abs(warm.down.tau - kT / warm.down.E_F) < 1.0e-15, "tau_down = kT / E_F_down");
    require(std::abs(warm.up.tau - warm.down.tau) > 1.0e-12,
            "tau_up != tau_down when E_F differ");

    // Reduced static −1 per spin at own q̄_σ → 0 (γ_σ = 1, τ_σ = 0).
    constexpr double q_bar = 1.0e-4;
    const auto chi_up = evaluate_longitudinal_spin_lindhard(
        pair.up, q_bar * pair.up.k_F, /*omega_absolute=*/0.0);
    const auto chi_down = evaluate_longitudinal_spin_lindhard(
        pair.down, q_bar * pair.down.k_F, /*omega_absolute=*/0.0);
    std::cout << "chi_up.Re = " << chi_up.real()
              << "  chi_down.Re = " << chi_down.real() << '\n';
    require(std::abs(chi_up.real() + 1.0) < 1.0e-6, "polarized up reduced static Re is -1");
    require(std::abs(chi_down.real() + 1.0) < 1.0e-6, "polarized down reduced static Re is -1");
    require(std::abs(chi_up.imag()) < 1.0e-15, "polarized up Im is 0 at omega=0");
    require(std::abs(chi_down.imag()) < 1.0e-15, "polarized down Im is 0 at omega=0");

    // Natural sum → −(D_↑ + D_↓); doubled DOS / ×2 must fail.
    const double D_up = density_of_states_spin(pair.up);
    const double D_down = density_of_states_spin(pair.down);
    const double D_sum = D_up + D_down;
    const auto natural_sum =
        natural_longitudinal_charge_sum(chi_up, D_up, chi_down, D_down);
    const double once = chi_up.real() * D_up + chi_down.real() * D_down;
    const double doubled_dos =
        chi_up.real() * D_up * 2.0 + chi_down.real() * D_down * 2.0;
    const double times_gs = once * 2.0;
    std::cout << "D_up = " << D_up << "  D_down = " << D_down
              << "  natural_sum.Re = " << natural_sum.real() << '\n';
    require(std::abs(natural_sum.real() - once) < 1.0e-15,
            "natural sum applies D_sigma once");
    require(std::abs(natural_sum.real() + D_sum) < 1.0e-6,
            "natural charge sum is -(D_up + D_down)");
    require(std::abs(doubled_dos - once) > 0.5 * std::abs(D_sum),
            "doubled per-spin DOS is not the once-D_sigma path");
    require(std::abs(doubled_dos + D_sum) > 0.5 * std::abs(D_sum),
            "2 D_sigma chi_reduced is not -(D_up+D_down)");
    require(std::abs(times_gs + D_sum) > 0.5 * std::abs(D_sum),
            "extra ×2 is not natural static -(D_up+D_down)");
    require(std::abs(doubled_dos + 2.0 * D_sum) < 1.0e-6,
            "doubled DOS reconstructs -2(D_up+D_down)");

    // ζ → 0 recovers unpolarized Path A densities / surfaces.
    const LongitudinalSpinPair zeta0 =
        make_polarized_longitudinal_pair_from_zeta(n, 0.0, 0.0, 1.0, 1.0);
    const LongitudinalSpinPair unpol =
        make_unpolarized_longitudinal_pair(n, /*tau=*/0.0, /*gamma=*/1.0);
    require(densities_sum_to_total(zeta0, n), "zeta=0 densities sum to n");
    require(std::abs(zeta0.up.n - unpol.up.n) < 1.0e-15, "zeta=0 n_up matches unpolarized");
    require(std::abs(zeta0.down.n - unpol.down.n) < 1.0e-15, "zeta=0 n_down matches unpolarized");
    require(std::abs(zeta0.up.k_F - unpol.up.k_F) < 1.0e-15, "zeta=0 k_F matches unpolarized");
    require(std::abs(zeta0.up.E_F - unpol.up.E_F) < 1.0e-15, "zeta=0 E_F matches unpolarized");

    std::cout << "Stage 2 polarized Path A gates passed.\n";
    return 0;
}
