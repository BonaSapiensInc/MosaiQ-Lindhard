/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#include "engine/StructureFactor.hpp"

#include "core/TrapezoidalIntegration.hpp"
#include "engine/Lindhard.hpp"
#include "physics/ChemicalPotential.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <limits>
#include <sstream>

namespace mosaiq {

namespace {

/// Maps ∫ −Im χ̃/(1−e^{−ω̄/τ}) dω̄ to thermodynamic S_st with S(q→∞)→1
/// for the reduced Lindhard convention (ideal limit ∫ = 2π/3 ⇒ factor = 3/(2π)).
[[nodiscard]] constexpr double reduced_lindhard_static_normalization() noexcept
{
    return 3.0 / (2.0 * constants::pi);
}

}  // namespace

double number_density_from_rs(double rs) noexcept
{
    return 3.0 / (4.0 * constants::pi * rs * rs * rs);
}

double fermi_energy_from_kf(double k_f, double mass) noexcept
{
    return k_f * k_f / (2.0 * mass);
}

double reduced_temperature_from_kelvin(double T_kelvin, double E_F) noexcept
{
    return constants::temperature_kelvin_to_hartree(T_kelvin) / E_F;
}

double temperature_kelvin_from_gamma(double rs, double gamma) noexcept
{
    return constants::debye_prefactor_numerator / (rs * gamma);
}

double plasma_coupling_from_kelvin(double rs, double T_kelvin) noexcept
{
    if (!(rs > 0.0) || !(T_kelvin > 0.0)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return constants::debye_prefactor_numerator / (rs * T_kelvin);
}

double temperature_kelvin_from_plasma(const PlasmaContext& plasma) noexcept
{
    const double T_ha = plasma.electron.tau.raw() * plasma.electron.E_F;
    if (!(T_ha > 0.0) || !(constants::boltzmann_hartree_per_kelvin > 0.0)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return T_ha / constants::boltzmann_hartree_per_kelvin;
}

BarePotentials<> coulomb_potentials_rational(double q_rational, double k_f) noexcept
{
    const double q_sq = q_rational * q_rational + coulomb_softening * coulomb_softening;
    const double v_coulomb = constants::four_pi / (k_f * k_f * q_sq);
    return BarePotentials<>{
        v_coulomb,
        v_coulomb,
        -v_coulomb,
    };
}

BarePotentials<> reduced_coulomb_potentials(double q_rational,
                                            const PlasmaContext& plasma) noexcept
{
    const BarePotentials<> v = coulomb_potentials_rational(q_rational, plasma.electron.k_f);
    const double dos_e = density_of_states_at_fermi(plasma.n, plasma.electron.E_F);
    const double dos_i = density_of_states_at_fermi(plasma.n, plasma.ion.E_F);
    return BarePotentials<>{
        dos_e * v.v_ee,
        dos_i * v.v_ii,
        std::sqrt(dos_e * dos_i) * v.v_ei,
    };
}

double bose_einstein_factor(double omega_bar, double tau) noexcept
{
    if (tau <= 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    if (std::abs(omega_bar) < 1.0e-14) {
        return omega_bar / tau;
    }
    const double exponent = -omega_bar / tau;
    if (exponent > 700.0) {
        return 1.0;
    }
    if (exponent < -700.0) {
        // ω̄ ≫ τ: 1 − e^{−ω̄/τ} → 1 (Bose denominator in fluctuation–dissipation).
        return 1.0;
    }
    return 1.0 - std::exp(exponent);
}

double dynamic_structure_factor(const std::complex<double>& chi_rpa,
                                double omega_bar,
                                double tau) noexcept
{
    const double denominator = bose_einstein_factor(omega_bar, tau);
    if (!std::isfinite(denominator) || std::abs(denominator) < 1.0e-300) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double imag = chi_rpa.imag();
    if (!std::isfinite(imag)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return -imag / denominator;
}

namespace {

[[nodiscard]] bool initialize_species(double rs,
                                      double T_kelvin,
                                      double mass,
                                      PlasmaSpecies& out) noexcept
{
    const double density = number_density_from_rs(rs);
    out.mass = mass;
    out.k_f = constants::fermi_wavevector_from_rs(rs);
    out.E_F = fermi_energy_from_kf(out.k_f, mass);
    out.tau = ReducedTemperature<>{reduced_temperature_from_kelvin(T_kelvin, out.E_F)};

    const auto gamma = find_chemical_potential(ChemicalPotentialInputs<>{
        out.tau,
        Density<>{density},
        WaveVector<>{out.k_f},
    });
    if (!gamma) {
        return false;
    }
    out.gamma = *gamma;
    return true;
}

}  // namespace

bool build_plasma_context(double rs, double T_kelvin, PlasmaContext& out) noexcept
{
    out.rs = rs;
    out.n = number_density_from_rs(rs);
    if (!initialize_species(rs, T_kelvin, constants::electron_mass_amu, out.electron)) {
        return false;
    }
    if (!initialize_species(rs, T_kelvin, ion_mass_ratio, out.ion)) {
        return false;
    }
    return true;
}

std::optional<std::vector<double>> parse_gamma_list(const std::string& text)
{
    std::vector<double> values;
    std::stringstream stream(text);
    std::string token;

    while (std::getline(stream, token, ',')) {
        if (token.empty()) {
            continue;
        }

        char* end = nullptr;
        const double value = std::strtod(token.c_str(), &end);
        if (end == token.c_str() || !std::isfinite(value) || value <= 0.0) {
            return std::nullopt;
        }
        values.push_back(value);
    }

    if (values.empty()) {
        return std::nullopt;
    }
    return values;
}

DynamicStructureFactorSample evaluate_dynamic_sample(double q,
                                                     double omega_e,
                                                     const PlasmaContext& plasma,
                                                     ResponsePathway pathway) noexcept
{
    const ZetaRpaMatrixResult<> rpa = evaluate_rpa_response(q, omega_e, plasma, pathway);
    const double omega_i = omega_e * plasma.electron.E_F / plasma.ion.E_F;

    // Matrix assembly uses DOS-restored (natural) χ for dimensionless vχ.
    // FDT + reduced_lindhard_static_normalization() expect the reduced convention:
    // χ̃_ee = χ_ee/D_e, χ̃_ii = χ_ii/D_i, χ̃_ei = χ_ei/√(D_e D_i).
    const double dos_e = density_of_states_at_fermi(plasma.n, plasma.electron.E_F);
    const double dos_i = density_of_states_at_fermi(plasma.n, plasma.ion.E_F);
    const double dos_cross = std::sqrt(dos_e * dos_i);

    return DynamicStructureFactorSample{
        omega_e,
        dynamic_structure_factor(rpa.chi_ee / dos_e, omega_e, plasma.electron.tau.raw()),
        dynamic_structure_factor(rpa.chi_ii / dos_i, omega_i, plasma.ion.tau.raw()),
        dynamic_structure_factor(rpa.chi_ei / dos_cross, omega_e, plasma.electron.tau.raw()),
    };
}

ZetaRpaMatrixResult<> evaluate_rpa_response(double q,
                                            double omega_e,
                                            const PlasmaContext& plasma,
                                            ResponsePathway pathway) noexcept
{
    const double omega_i = omega_e * plasma.electron.E_F / plasma.ion.E_F;
    const double q_i = q * (plasma.electron.k_f / plasma.ion.k_f);
    const BarePotentials<> potentials =
        coulomb_potentials_rational(q, plasma.electron.k_f);

    const LindhardResult<> chi_e_reduced = evaluate_lindhard(
        WaveVector<>{q},
        Frequency<>{omega_e},
        plasma.electron.tau,
        plasma.electron.gamma);

    const LindhardResult<> chi_i_reduced = evaluate_lindhard(
        WaveVector<>{q_i},
        Frequency<>{omega_i},
        plasma.ion.tau,
        plasma.ion.gamma);

    // CRITICAL: matrix / RPA assembly consumes DOS-restored (natural) susceptibilities
    // so that vχ is dimensionless. FDT consumers must convert back to the reduced
    // convention (see evaluate_dynamic_sample) before applying
    // reduced_lindhard_static_normalization().
    const double dos_e = density_of_states_at_fermi(plasma.n, plasma.electron.E_F);
    const double dos_i = density_of_states_at_fermi(plasma.n, plasma.ion.E_F);
    const LindhardResult<> chi_e{
        chi_e_reduced.real() * dos_e,
        chi_e_reduced.imag() * dos_e,
    };
    const LindhardResult<> chi_i{
        chi_i_reduced.real() * dos_i,
        chi_i_reduced.imag() * dos_i,
    };

    // PolyLog-RPA is scalar Pathway A only; the coupled matrix stays on StandardRPA /
    // Zeta-RPA. Callers that request PolyLog for multi-component S(q,ω) should be
    // rejected upstream (CLI); here we refuse silent PolyLog matrix invention.
    if (pathway == ResponsePathway::StandardRPA || pathway == ResponsePathway::PolyLogRPA) {
        const RpaResult<> rpa = evaluate_rpa_susceptibility(chi_e, chi_i, potentials);
        const auto epsilon = evaluate_dielectric(chi_e, chi_i, potentials);
        return ZetaRpaMatrixResult<>{
            .chi_ee = rpa.chi_ee,
            .chi_ii = rpa.chi_ii,
            .chi_ei = rpa.chi_ei,
            .epsilon = epsilon,
            .zeta_weight_ee = 1.0,
            .zeta_weight_ii = 1.0,
            .zeta_weight_ei = 1.0,
            .pathway = ResponsePathway::StandardRPA,
        };
    }

    const double T_kelvin = temperature_kelvin_from_plasma(plasma);
    const double gamma_plasma = plasma_coupling_from_kelvin(plasma.rs, T_kelvin);
    const CouplingRegime<> regime_e{
        .rs = plasma.rs,
        .gamma_plasma = gamma_plasma,
        .tau = plasma.electron.tau.raw(),
    };
    const CouplingRegime<> regime_i{
        .rs = plasma.rs,
        .gamma_plasma = gamma_plasma,
        .tau = plasma.ion.tau.raw(),
    };

    // Force pathway so weak-Γ production still evaluates W_ζ → 1 rather than nullopt.
    ZetaRpaMatrixInputs<> inputs{
        .q = WaveVector<>{q},
        .omega = Frequency<>{omega_e},
        .chi_lindhard_e = chi_e,
        .chi_lindhard_i = chi_i,
        .potentials = potentials,
        .regime_e = regime_e,
        .regime_i = regime_i,
        .pathway = pathway,
        .force_pathway = true,
    };

    const auto zeta = evaluate_zeta_rpa_matrix(inputs);
    if (zeta) {
        return *zeta;
    }

    // Honesty fallback: never invent silent NaN channels; recover StandardRPA algebra.
    const RpaResult<> rpa = evaluate_rpa_susceptibility(chi_e, chi_i, potentials);
    const auto epsilon = evaluate_dielectric(chi_e, chi_i, potentials);
    return ZetaRpaMatrixResult<>{
        .chi_ee = rpa.chi_ee,
        .chi_ii = rpa.chi_ii,
        .chi_ei = rpa.chi_ei,
        .epsilon = epsilon,
        .zeta_weight_ee = 1.0,
        .zeta_weight_ii = 1.0,
        .zeta_weight_ei = 1.0,
        .pathway = ResponsePathway::StandardRPA,
    };
}

double dynamic_structure_factor_omega_max(double q, const PlasmaContext& plasma) noexcept
{
    const double kinematic_limit =
        (q * q) + 2.0 * q * std::sqrt(std::max(0.0, plasma.electron.gamma.raw()) +
                                      36.0 * plasma.electron.tau.raw());
    const double actual_omega_max = std::max(default_omega_max, kinematic_limit);
    return std::min(dynamic_sq_omega_ceiling, actual_omega_max);
}

double dynamic_structure_factor_omega_step(double omega_max) noexcept
{
    return std::max(default_omega_step, omega_max / dynamic_sq_omega_mesh_target);
}

StaticStructureFactor integrate_static_structure_factor(double q,
                                                        const PlasmaContext& plasma,
                                                        double omega_min,
                                                        double omega_max,
                                                        double omega_step,
                                                        ResponsePathway pathway,
                                                        OmegaBoundMode omega_bound) noexcept
{
    std::vector<double> omega_grid;
    std::vector<double> s_ee;
    std::vector<double> s_ii;
    std::vector<double> s_ei;

    // Kinematic continuum ceiling: ω̄_max ≈ q̄² + 2 q̄ √(γ + 36 τ).
    const double dynamic_limit =
        (q * q) + 2.0 * q * std::sqrt(std::max(0.0, plasma.electron.gamma.raw()) +
                                      36.0 * plasma.electron.tau.raw());
    double actual_omega_max = omega_max;
    if (omega_bound == OmegaBoundMode::FloorThenKinematic) {
        // Legacy: omega_max is a floor; expand to kinematic bound when larger.
        actual_omega_max = std::max(omega_max, dynamic_limit);
    } else {
        // Hard ceiling (CLI --omega-cut): do not integrate past omega_max.
        actual_omega_max = omega_max;
    }
    if (!(actual_omega_max >= omega_min) || !(omega_step > 0.0)) {
        return StaticStructureFactor{
            std::numeric_limits<double>::quiet_NaN(),
            std::numeric_limits<double>::quiet_NaN(),
            std::numeric_limits<double>::quiet_NaN(),
        };
    }

    for (double omega_e = omega_min; omega_e <= actual_omega_max + 0.5 * omega_step;
         omega_e += omega_step) {
        const DynamicStructureFactorSample sample =
            evaluate_dynamic_sample(q, omega_e, plasma, pathway);

        if (!std::isfinite(sample.S_ee) || !std::isfinite(sample.S_ii) ||
            !std::isfinite(sample.S_ei)) {
            continue;
        }

        omega_grid.push_back(omega_e);
        s_ee.push_back(sample.S_ee);
        s_ii.push_back(sample.S_ii * (plasma.electron.E_F / plasma.ion.E_F));
        s_ei.push_back(sample.S_ei);
    }

    if (omega_grid.size() < 2) {
        return StaticStructureFactor{
            std::numeric_limits<double>::quiet_NaN(),
            std::numeric_limits<double>::quiet_NaN(),
            std::numeric_limits<double>::quiet_NaN(),
        };
    }

    const double raw_s_ee = trapezoidal_integrate(omega_grid, s_ee);
    const double raw_s_ii = trapezoidal_integrate(omega_grid, s_ii);
    const double raw_s_ei = trapezoidal_integrate(omega_grid, s_ei);

    const double normalization = reduced_lindhard_static_normalization();

    return StaticStructureFactor{
        raw_s_ee * normalization,
        raw_s_ii * normalization,
        raw_s_ei * normalization,
    };
}

}  // namespace mosaiq
