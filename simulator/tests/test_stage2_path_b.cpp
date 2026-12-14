/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 2 Path B: g_s=1 chemical-potential adapter. Exit gates from
 * docs/spin_polarization/00_design_plan.md Stage 2.
 * ========================================================================== */

#include "core/FermiDirac.hpp"
#include "engine/LongitudinalSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "physics/ChemicalPotential.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::ChemicalPotentialInputs;
using mosaiq::Density;
using mosaiq::FermiDiracEta;
using mosaiq::FermiDiracOrder;
using mosaiq::ReducedTemperature;
using mosaiq::WaveVector;
using mosaiq::density_prefactor;
using mosaiq::density_prefactor_spin;
using mosaiq::densities_sum_to_total;
using mosaiq::fermi_dirac_integral;
using mosaiq::fermi_wavevector_from_spin_density;
using mosaiq::find_chemical_potential;
using mosaiq::find_chemical_potential_spin;
using mosaiq::make_polarized_longitudinal_pair_path_b_from_zeta;
using mosaiq::number_density_from_rs;
using mosaiq::resolve_gamma_spin;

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

    // Prefactor relation: spin = half of unpolarized at the same (τ, k_F).
    const ReducedTemperature<> tau_ref{0.05};
    const WaveVector<> k_ref{1.0};
    const double pref_u = density_prefactor(tau_ref, k_ref);
    const double pref_s = density_prefactor_spin(tau_ref, k_ref);
    require(std::abs(pref_s - 0.5 * pref_u) < 1.0e-15,
            "density_prefactor_spin is half of unpolarized density_prefactor");

    // Round-trip: n_σ = pref_spin * F_{1/2}(η) ⇒ γ = η τ.
    constexpr double tau = 0.08;
    constexpr double eta_target = 1.2;
    constexpr double k_F = 0.9;
    const double F_half =
        fermi_dirac_integral(FermiDiracOrder::Half, FermiDiracEta<>{eta_target});
    const double n_sigma =
        density_prefactor_spin(ReducedTemperature<>{tau}, WaveVector<>{k_F}) * F_half;
    const auto gamma_rt = find_chemical_potential_spin(ChemicalPotentialInputs<>{
        ReducedTemperature<>{tau},
        Density<>{n_sigma},
        WaveVector<>{k_F},
    });
    require(gamma_rt.has_value(), "find_chemical_potential_spin returns a value");
    const double eta_rec = gamma_rt->raw() / tau;
    std::cout << "eta_target = " << eta_target << "  eta_rec = " << eta_rec
              << "  gamma = " << gamma_rt->raw() << '\n';
    require(std::abs(eta_rec - eta_target) < 1.0e-8,
            "Path B round-trip recovers eta = gamma / tau");

    // Naive unpolarized solver on (n_σ, k_Fσ) is wrong (factor-of-two target).
    const auto gamma_wrong = find_chemical_potential(ChemicalPotentialInputs<>{
        ReducedTemperature<>{tau},
        Density<>{n_sigma},
        WaveVector<>{k_F},
    });
    require(gamma_wrong.has_value(), "unpolarized solver still returns a value");
    require(std::abs(gamma_wrong->raw() - gamma_rt->raw()) > 1.0e-3,
            "unpolarized find_chemical_potential on (n_sigma, k_F) differs from Path B");

    // Low-τ: consistent (n_σ, k_Fσ) ⇒ γ_σ → 1.
    constexpr double tau_cold = 1.0e-4;
    constexpr double n_cold = 0.02;
    const double k_F_cold = fermi_wavevector_from_spin_density(n_cold);
    const auto gamma_cold = find_chemical_potential_spin(ChemicalPotentialInputs<>{
        ReducedTemperature<>{tau_cold},
        Density<>{n_cold},
        WaveVector<>{k_F_cold},
    });
    require(gamma_cold.has_value(), "cold Path B returns a value");
    std::cout << "gamma_cold = " << gamma_cold->raw() << '\n';
    require(std::abs(gamma_cold->raw() - 1.0) < 5.0e-3,
            "low-tau Path B gamma_sigma approaches 1");

    // Polarized Path B factory: ζ ≠ 0, shared kT > 0.
    constexpr double rs = 2.0;
    constexpr double zeta = 0.4;
    const double n = number_density_from_rs(rs);
    constexpr double kT = 1.0e-4;
    const auto pair_b = make_polarized_longitudinal_pair_path_b_from_zeta(n, zeta, kT);
    require(pair_b.has_value(), "Path B polarized factory returns a pair");
    require(densities_sum_to_total(*pair_b, n), "Path B n_up + n_down = n");
    require(std::abs(pair_b->up.n - pair_b->down.n) > 1.0e-12, "Path B polarized densities differ");
    require(std::abs(pair_b->up.tau - pair_b->down.tau) > 1.0e-12,
            "Path B tau_up != tau_down when E_F differ");
    require(std::abs(pair_b->up.gamma - 1.0) < 5.0e-2, "Path B gamma_up near 1 at low T");
    require(std::abs(pair_b->down.gamma - 1.0) < 5.0e-2, "Path B gamma_down near 1 at low T");
    std::cout << "gamma_up = " << pair_b->up.gamma
              << "  gamma_down = " << pair_b->down.gamma
              << "  tau_up = " << pair_b->up.tau
              << "  tau_down = " << pair_b->down.tau << '\n';

    // resolve_gamma_spin matches find_chemical_potential_spin on the same species.
    const auto gamma_via_resolve = resolve_gamma_spin(pair_b->up);
    require(gamma_via_resolve.has_value(), "resolve_gamma_spin succeeds");
    require(std::abs(*gamma_via_resolve - pair_b->up.gamma) < 1.0e-12,
            "resolve_gamma_spin matches factory gamma_up");

    // ζ = 0 Path B: equal surfaces, equal γ.
    const auto pair_b0 = make_polarized_longitudinal_pair_path_b_from_zeta(n, 0.0, kT);
    require(pair_b0.has_value(), "Path B zeta=0 factory returns a pair");
    require(std::abs(pair_b0->up.n - pair_b0->down.n) < 1.0e-15, "Path B zeta=0 equal densities");
    require(std::abs(pair_b0->up.k_F - pair_b0->down.k_F) < 1.0e-15, "Path B zeta=0 equal k_F");
    require(std::abs(pair_b0->up.gamma - pair_b0->down.gamma) < 1.0e-10,
            "Path B zeta=0 equal gamma");
    require(std::abs(pair_b0->up.gamma - 1.0) < 5.0e-2, "Path B zeta=0 gamma near 1 at low T");

    // kT = 0 rejected (τ_σ = 0 cannot invert).
    require(!make_polarized_longitudinal_pair_path_b_from_zeta(n, zeta, 0.0).has_value(),
            "Path B rejects kT = 0");

    std::cout << "Stage 2 Path B g_s=1 chemical-potential gates passed.\n";
    return 0;
}
