/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 *
 * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#pragma once

/// Longitudinal spin layer above the scalar Lindhard kernel (Stage 2).
/// Owns per-spin (n_σ, k_{Fσ}, E_{Fσ}, τ_σ, γ_σ) and dual evaluate_lindhard calls.
/// Does not call Zeta-RPA, Coulomb potentials, or static-S normalization.
/// Does not widen evaluate_lindhard. Transverse (Δ, f↑−f↓) is Stage 3.
/// Design: docs/spin_polarization/00_design_plan.md Stage 2.

#include "engine/Lindhard.hpp"
#include "engine/RPA.hpp"
#include "physics/ChemicalPotential.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <complex>
#include <optional>

namespace mosaiq {

/// One spin species for same-spin longitudinal response. Not a PlasmaSpecies.
struct LongitudinalSpinSpecies {
    double n{};      ///< n_σ
    double k_F{};    ///< k_{Fσ} = (6 π² n_σ)^{1/3}
    double E_F{};    ///< E_{Fσ} = k_{Fσ}² / (2 m)
    double tau{};    ///< τ_σ = k_B T / E_{Fσ}
    double gamma{};  ///< γ_σ = μ_σ / E_{Fσ}
};

/// ↑/↓ pair. Caller enforces n_↑ + n_↓ = n.
struct LongitudinalSpinPair {
    LongitudinalSpinSpecies up{};
    LongitudinalSpinSpecies down{};
};

/// k_{Fσ} from spin density. Not fermi_wavevector_from_rs.
[[nodiscard]] inline double fermi_wavevector_from_spin_density(double n_sigma) noexcept
{
    return std::cbrt(6.0 * constants::pi * constants::pi * n_sigma);
}

/// E_F = k_F² / (2 m). Default mass is electron units (1).
[[nodiscard]] inline double fermi_energy_from_spin_kf(
    double k_F_sigma,
    double mass = constants::electron_mass_amu) noexcept
{
    return k_F_sigma * k_F_sigma / (2.0 * mass);
}

/// Build one spin species. Does not solve for γ; caller supplies τ_σ, γ_σ.
[[nodiscard]] inline LongitudinalSpinSpecies make_longitudinal_spin_species(
    double n_sigma,
    double tau,
    double gamma,
    double mass = constants::electron_mass_amu) noexcept
{
    LongitudinalSpinSpecies out{};
    out.n = n_sigma;
    out.k_F = fermi_wavevector_from_spin_density(n_sigma);
    out.E_F = fermi_energy_from_spin_kf(out.k_F, mass);
    out.tau = tau;
    out.gamma = gamma;
    return out;
}

/// Unpolarized pair: n_↑ = n_↓ = n/2, shared (τ, γ).
[[nodiscard]] inline LongitudinalSpinPair make_unpolarized_longitudinal_pair(
    double n_total,
    double tau,
    double gamma,
    double mass = constants::electron_mass_amu) noexcept
{
    const double n_half = 0.5 * n_total;
    LongitudinalSpinPair pair{};
    pair.up = make_longitudinal_spin_species(n_half, tau, gamma, mass);
    pair.down = make_longitudinal_spin_species(n_half, tau, gamma, mass);
    return pair;
}

/// ζ = (n_↑ − n_↓)/n. Valid when |ζ| < 1.
[[nodiscard]] inline bool polarization_is_valid(double zeta) noexcept
{
    return std::isfinite(zeta) && std::abs(zeta) < 1.0;
}

struct SpinDensities {
    double n_up{};
    double n_down{};
};

/// n_↑ = (1+ζ)n/2, n_↓ = (1−ζ)n/2. Caller must pass a valid ζ.
[[nodiscard]] inline SpinDensities spin_densities_from_polarization(
    double n_total,
    double zeta) noexcept
{
    return SpinDensities{
        0.5 * (1.0 + zeta) * n_total,
        0.5 * (1.0 - zeta) * n_total,
    };
}

/// Path A: (n_↑, n_↓) with caller-supplied τ_σ, γ_σ. Does not solve for γ.
[[nodiscard]] inline LongitudinalSpinPair make_polarized_longitudinal_pair(
    double n_up,
    double n_down,
    double tau_up,
    double tau_down,
    double gamma_up,
    double gamma_down,
    double mass = constants::electron_mass_amu) noexcept
{
    LongitudinalSpinPair pair{};
    pair.up = make_longitudinal_spin_species(n_up, tau_up, gamma_up, mass);
    pair.down = make_longitudinal_spin_species(n_down, tau_down, gamma_down, mass);
    return pair;
}

/// Path A: n and ζ; shared absolute temperature as k_B T [Hartree]; caller γ_σ.
/// τ_σ = kT / E_{Fσ} (so τ_↑ ≠ τ_↓ when E_{F↑} ≠ E_{F↓}).
[[nodiscard]] inline LongitudinalSpinPair make_polarized_longitudinal_pair_from_zeta(
    double n_total,
    double zeta,
    double kT_hartree,
    double gamma_up,
    double gamma_down,
    double mass = constants::electron_mass_amu) noexcept
{
    const SpinDensities dens = spin_densities_from_polarization(n_total, zeta);
    LongitudinalSpinPair pair =
        make_polarized_longitudinal_pair(
            dens.n_up, dens.n_down, 0.0, 0.0, gamma_up, gamma_down, mass);
    pair.up.tau = (pair.up.E_F > 0.0) ? (kT_hartree / pair.up.E_F) : 0.0;
    pair.down.tau = (pair.down.E_F > 0.0) ? (kT_hartree / pair.down.E_F) : 0.0;
    return pair;
}

/// Path A: same as from_zeta, with T in kelvin → Hartree via Constants.
[[nodiscard]] inline LongitudinalSpinPair make_polarized_longitudinal_pair_from_zeta_kelvin(
    double n_total,
    double zeta,
    double T_kelvin,
    double gamma_up,
    double gamma_down,
    double mass = constants::electron_mass_amu) noexcept
{
    return make_polarized_longitudinal_pair_from_zeta(
        n_total,
        zeta,
        constants::temperature_kelvin_to_hartree(T_kelvin),
        gamma_up,
        gamma_down,
        mass);
}

/// Path B: γ_σ from (τ_σ, n_σ, k_{Fσ}) via find_chemical_potential_spin (g_s = 1).
/// Requires τ_σ > 0. Does not call unpolarized find_chemical_potential with (n_σ, k_{Fσ}).
[[nodiscard]] inline std::optional<double> resolve_gamma_spin(
    const LongitudinalSpinSpecies& species,
    RootFinderPolicy<> policy = {}) noexcept
{
    if (!(species.tau > 0.0) || !(species.n > 0.0) || !(species.k_F > 0.0)) {
        return std::nullopt;
    }
    const auto gamma = find_chemical_potential_spin(ChemicalPotentialInputs<>{
        ReducedTemperature<>{species.tau},
        Density<>{species.n},
        WaveVector<>{species.k_F},
    },
                                                    policy);
    if (!gamma) {
        return std::nullopt;
    }
    return gamma->raw();
}

/// Path B: fill γ_σ on an existing pair (τ_σ, n_σ, k_{Fσ} already set).
[[nodiscard]] inline std::optional<LongitudinalSpinPair> resolve_gamma_spin_pair(
    LongitudinalSpinPair pair,
    RootFinderPolicy<> policy = {}) noexcept
{
    const auto gamma_up = resolve_gamma_spin(pair.up, policy);
    const auto gamma_down = resolve_gamma_spin(pair.down, policy);
    if (!gamma_up || !gamma_down) {
        return std::nullopt;
    }
    pair.up.gamma = *gamma_up;
    pair.down.gamma = *gamma_down;
    return pair;
}

/// Path B: n, ζ, shared k_B T [Hartree]; γ_σ from the g_s = 1 adapter.
[[nodiscard]] inline std::optional<LongitudinalSpinPair>
make_polarized_longitudinal_pair_path_b_from_zeta(
    double n_total,
    double zeta,
    double kT_hartree,
    double mass = constants::electron_mass_amu,
    RootFinderPolicy<> policy = {}) noexcept
{
    if (!(kT_hartree > 0.0) || !polarization_is_valid(zeta) || !(n_total > 0.0)) {
        return std::nullopt;
    }
    LongitudinalSpinPair pair = make_polarized_longitudinal_pair_from_zeta(
        n_total, zeta, kT_hartree, /*gamma_up=*/0.0, /*gamma_down=*/0.0, mass);
    return resolve_gamma_spin_pair(pair, policy);
}

/// Path B: same with T in kelvin.
[[nodiscard]] inline std::optional<LongitudinalSpinPair>
make_polarized_longitudinal_pair_path_b_from_zeta_kelvin(
    double n_total,
    double zeta,
    double T_kelvin,
    double mass = constants::electron_mass_amu,
    RootFinderPolicy<> policy = {}) noexcept
{
    return make_polarized_longitudinal_pair_path_b_from_zeta(
        n_total,
        zeta,
        constants::temperature_kelvin_to_hartree(T_kelvin),
        mass,
        policy);
}

[[nodiscard]] inline bool densities_sum_to_total(
    const LongitudinalSpinPair& pair,
    double n_total,
    double abs_tol = 1.0e-15) noexcept
{
    return std::abs(pair.up.n + pair.down.n - n_total) <= abs_tol;
}

/// D_σ = 3 n_σ / (2 E_{Fσ}). Stage 1 ownership: applied once per spin.
[[nodiscard]] inline double density_of_states_spin(
    const LongitudinalSpinSpecies& species) noexcept
{
    return density_of_states_at_fermi(species.n, species.E_F);
}

/// Absolute |q|, ω → reduced by this species’ surface, then scalar evaluate_lindhard.
[[nodiscard]] inline LindhardResult<> evaluate_longitudinal_spin_lindhard(
    const LongitudinalSpinSpecies& species,
    double q_absolute,
    double omega_absolute) noexcept
{
    const double q_bar = q_absolute / species.k_F;
    const double omega_bar = omega_absolute / species.E_F;
    return evaluate_lindhard(
        WaveVector<>{q_bar},
        Frequency<>{omega_bar},
        ReducedTemperature<>{species.tau},
        ReducedChemicalPotential<>{species.gamma});
}

/// Natural charge sum D_↑ χ̃_↑ + D_↓ χ̃_↓ (DOS once per spin).
[[nodiscard]] inline std::complex<double> natural_longitudinal_charge_sum(
    LindhardResult<> chi_up,
    double D_up,
    LindhardResult<> chi_down,
    double D_down) noexcept
{
    return susceptibility_in_natural_units(chi_up, D_up)
         + susceptibility_in_natural_units(chi_down, D_down);
}

}  // namespace mosaiq
