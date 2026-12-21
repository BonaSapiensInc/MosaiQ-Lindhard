/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 spin-polarized Fe jellium state
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Fe mass lives only in this Phase 1 context.
 * Production PlasmaContext / StructureFactor keep ion_mass_ratio=1836.15267343.
 * Density seed r_s is not a spin occupation. Do not use
 * fermi_wavevector_from_rs as k_{Fσ}.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/HedinKernelView.hpp"

#include <cmath>
#include <numbers>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

/// Production hydrogen / proton mass ratio. Not the Fe Phase 1 mass.
inline constexpr double production_ion_mass_ratio = 1836.15267343;

/// Standard atomic weight of Fe used by the port report.
inline constexpr double fe_atomic_mass_u = 55.845;

/// M_Fe / m_e = 55.845 * 1836.15267343 ≈ 1.025e5.
inline constexpr double fe_ion_mass_ratio =
    fe_atomic_mass_u * production_ion_mass_ratio;

/// Hodge bcc Fe unpolarized 4s density seed. Not a spin-occupation model.
inline constexpr double hodge_bcc_fe_rs_seed = 2.1169;

enum class SpinSpecies {
    ElectronMajority,
    ElectronMinority,
    IonCharge,
};

/// Spin-polarized Fe jellium skeleton. Occupations are inputs, not claims.
struct FeJelliumState {
    double n{0.0};                 ///< total electron density
    double zeta{0.0};              ///< polarization (n_up - n_dn) / n
    double temperature_kelvin{0.0};
    double r_s{hodge_bcc_fe_rs_seed};  ///< density seed only
    double ion_mass_ratio_fe{fe_ion_mass_ratio};
    double delta_exchange{0.0};    ///< optional exchange splitting input

    void require_physical() const
    {
        if (!(n > 0.0)) {
            throw std::invalid_argument("FeJelliumState: n must be positive");
        }
        if (!(zeta >= -1.0 && zeta <= 1.0)) {
            throw std::invalid_argument(
                "FeJelliumState: zeta must lie in [-1,1]");
        }
        if (!(temperature_kelvin >= 0.0)) {
            throw std::invalid_argument(
                "FeJelliumState: T must be non-negative");
        }
        if (!(r_s > 0.0)) {
            throw std::invalid_argument("FeJelliumState: r_s must be positive");
        }
        if (!(ion_mass_ratio_fe > production_ion_mass_ratio)) {
            throw std::invalid_argument(
                "FeJelliumState: Fe mass ratio must stay distinct from 1836");
        }
    }

    [[nodiscard]] double n_majority() const
    {
        require_physical();
        return 0.5 * n * (1.0 + zeta);
    }

    [[nodiscard]] double n_minority() const
    {
        require_physical();
        return 0.5 * n * (1.0 - zeta);
    }

    /// k_{Fσ} = (6 π² n_σ)^{1/3}. Not fermi_wavevector_from_rs.
    [[nodiscard]] static double fermi_wavevector_from_spin_density(double n_sigma)
    {
        if (!(n_sigma > 0.0)) {
            throw std::invalid_argument(
                "FeJelliumState: spin density must be positive");
        }
        return std::cbrt(6.0 * std::numbers::pi * std::numbers::pi * n_sigma);
    }

    [[nodiscard]] double k_f_majority() const
    {
        return fermi_wavevector_from_spin_density(n_majority());
    }

    [[nodiscard]] double k_f_minority() const
    {
        return fermi_wavevector_from_spin_density(n_minority());
    }

    [[nodiscard]] static SpinChannel channel_of(SpinSpecies species)
    {
        switch (species) {
        case SpinSpecies::ElectronMajority:
            return SpinChannel::Majority;
        case SpinSpecies::ElectronMinority:
            return SpinChannel::Minority;
        case SpinSpecies::IonCharge:
            return SpinChannel::ChargeSum;
        }
        throw std::invalid_argument("FeJelliumState: unknown species");
    }
};

[[nodiscard]] inline FeJelliumState make_fe_jellium_state(
    double n,
    double zeta,
    double temperature_kelvin,
    double r_s = hodge_bcc_fe_rs_seed)
{
    FeJelliumState state;
    state.n = n;
    state.zeta = zeta;
    state.temperature_kelvin = temperature_kelvin;
    state.r_s = r_s;
    state.ion_mass_ratio_fe = fe_ion_mass_ratio;
    state.require_physical();
    return state;
}

static_assert(fe_ion_mass_ratio > 1.0e5);
static_assert(production_ion_mass_ratio == 1836.15267343);

}  // namespace mosaiq::lindhard::phase1
