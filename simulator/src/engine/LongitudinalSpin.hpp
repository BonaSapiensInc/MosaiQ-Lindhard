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
/// Design: docs/spin_polarizaiton/00_design_plan.md Stage 2.

#include "engine/Lindhard.hpp"
#include "engine/RPA.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <complex>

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
