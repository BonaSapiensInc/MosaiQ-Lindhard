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

#include "engine/Lindhard.hpp"
#include "physics/ChemicalPotential.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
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

double zeta_neutrality_share(double q,
                             const PlasmaContext& plasma,
                             ResponsePathway pathway) noexcept
{
    if (pathway == ResponsePathway::StandardRPA || pathway == ResponsePathway::PolyLogRPA) {
        return 0.0;
    }
    const ZetaRpaMatrixResult<> weights = evaluate_rpa_response(q, 0.0, plasma, pathway);
    const BarePotentials<> v = reduced_coulomb_potentials(q, plasma);
    const double x_e = v.v_ee * evaluate_lindhard(WaveVector<>{q},
                                                  Frequency<>{0.0},
                                                  plasma.electron.tau,
                                                  plasma.electron.gamma)
                                    .real();
    const double x_i = v.v_ii * evaluate_lindhard(
                                    WaveVector<>{q * (plasma.electron.k_f / plasma.ion.k_f)},
                                    Frequency<>{0.0},
                                    plasma.ion.tau,
                                    plasma.ion.gamma)
                                    .real();
    const double leftover = (weights.zeta_weight_ee * weights.zeta_weight_ii -
                             weights.zeta_weight_ei * weights.zeta_weight_ei) *
                            x_e * x_i;
    const double neutral =
        1.0 - weights.zeta_weight_ee * x_e - weights.zeta_weight_ii * x_i;
    return std::abs(leftover / neutral);
}

bool zeta_breaks_neutrality(double q,
                            const PlasmaContext& plasma,
                            ResponsePathway pathway) noexcept
{
    return !(zeta_neutrality_share(q, plasma, pathway) <= zeta_neutrality_share_max);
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

namespace {

/// ee, ii, ei.
using Channels = std::array<double, 3>;

/// 15-point Kronrod rule on [-1, 1], node 0 last. Odd entries are the 7-point Gauss nodes.
constexpr std::array<double, 8> kronrod_nodes{
    0.991455371120812639206854697526329, 0.949107912342758524526189684047851,
    0.864864423359769072789712788640926, 0.741531185599394439863864773280788,
    0.586087235467691130294144691693013, 0.405845151377397166906606412076961,
    0.207784955007898467600689403773245, 0.0,
};
constexpr std::array<double, 8> kronrod_weights{
    0.022935322010529224963732008058970, 0.063092092629978553290700663189204,
    0.104790010322250183839876322541518, 0.140653259715525918745189590510238,
    0.169004726639267902826583426598550, 0.190350578064785409913256402421014,
    0.204432940075298892414161999234649, 0.209482141084727828012999174891714,
};
constexpr std::array<double, 4> gauss7_weights{
    0.129484966168869693270611432679082, 0.279705391489276667901467771423780,
    0.381830050505118944950369775488975, 0.417959183673469387755102040816327,
};

/// Error allowed per panel, in units of S(q). The estimate far exceeds the actual error.
constexpr double panel_tolerance = 1.0e-9;
constexpr int panel_max_depth = 30;
constexpr int mode_scan_nodes = 6000;
/// A minimum of Re ε above this is no resonance. Where Re ε is flat, most are rounding noise.
constexpr double damped_mode_epsilon = 0.9;
/// Lowest frequency that the seed panels and the mode scan resolve, relative to the cut.
constexpr double lowest_relative_omega = 1.0e-9;

struct CollectiveMode {
    double omega{};
    double width{};        ///< |Im ε / (dRe ε/dω)|. 0 when only the position is known.
    double half_window{};  ///< Nonzero for an undamped mode, integrated in closed form
    Channels weight{};     ///< Integral over that window
};

class StaticIntegrator {
public:
    StaticIntegrator(double q, const PlasmaContext& plasma, ResponsePathway pathway) noexcept
        : q_{q}, plasma_{plasma}, pathway_{pathway}
    {
        // S_ab = (E_F,e / πn) ∫ −Im χ_ab/(1 − e^{−ω̄/τ}) dω̄ with the density of states kept in χ,
        // so one factor serves all three channels. Written with χ̃_ab = χ_ab/√(D_a D_b), it is
        // 3/(2π) times 1 for ee, m_i/m_e for ii, and √(m_i/m_e) for ei.
        scale_ = reduced_lindhard_static_normalization() /
                 density_of_states_at_fermi(plasma.n, plasma.electron.E_F);
    }

    [[nodiscard]] double epsilon_real(double omega) const noexcept
    {
        return evaluate_rpa_response(q_, omega, plasma_, pathway_).epsilon.real();
    }

    /// S(ω) + S(−ω) = −Im χ coth(ω/2τ), because Im χ is odd in ω.
    [[nodiscard]] Channels both_signs(double omega) const noexcept
    {
        const auto rpa = evaluate_rpa_response(q_, omega, plasma_, pathway_);
        const double thermal = thermal_factor(omega);
        return Channels{-rpa.chi_ee.imag() * thermal * scale_,
                        -rpa.chi_ii.imag() * thermal * scale_,
                        -rpa.chi_ei.imag() * thermal * scale_};
    }

    /// Adaptive Gauss–Kronrod on [low, high].
    void add_panel(double low, double high, int depth, Channels& sum) const noexcept
    {
        const double mid = 0.5 * (low + high);
        const double half = 0.5 * (high - low);
        Channels kronrod{};
        Channels gauss{};
        const auto add = [&](double omega, std::size_t k) {
            const Channels value = both_signs(omega);
            for (std::size_t c = 0; c < value.size(); ++c) {
                kronrod[c] += half * kronrod_weights[k] * value[c];
                if (k % 2 == 1) {
                    gauss[c] += half * gauss7_weights[k / 2] * value[c];
                }
            }
        };
        for (std::size_t k = 0; k + 1 < kronrod_nodes.size(); ++k) {
            add(mid - half * kronrod_nodes[k], k);
            add(mid + half * kronrod_nodes[k], k);
        }
        add(mid, kronrod_nodes.size() - 1);

        double error = 0.0;
        for (std::size_t c = 0; c < sum.size(); ++c) {
            error = std::max(error, std::abs(kronrod[c] - gauss[c]));
        }
        if (error > panel_tolerance && depth > 0) {
            add_panel(low, mid, depth - 1, sum);
            add_panel(mid, high, depth - 1, sum);
            return;
        }
        for (std::size_t c = 0; c < sum.size(); ++c) {
            sum[c] += kronrod[c];
        }
    }

    /// Zeros of Re ε on (0, cut), and its small positive minima, where a mode is just damped out.
    [[nodiscard]] std::vector<CollectiveMode> find_modes(double cut) const
    {
        std::vector<double> omega(mode_scan_nodes + 1);
        std::vector<double> value(mode_scan_nodes + 1);
        for (int i = 0; i <= mode_scan_nodes; ++i) {
            const auto k = static_cast<std::size_t>(i);
            omega[k] = cut * std::pow(lowest_relative_omega,
                                      1.0 - static_cast<double>(i) / mode_scan_nodes);
            value[k] = epsilon_real(omega[k]);
        }

        std::vector<CollectiveMode> modes;
        const auto add_zero = [&](double low, double high, double value_low) {
            for (int k = 0; k < 80; ++k) {
                const double mid = 0.5 * (low + high);
                (epsilon_real(mid) * value_low > 0.0 ? low : high) = mid;
            }
            modes.push_back(CollectiveMode{.omega = 0.5 * (low + high)});
        };
        for (std::size_t i = 1; i < omega.size(); ++i) {
            if (value[i - 1] * value[i] < 0.0) {
                add_zero(omega[i - 1], omega[i], value[i - 1]);
            } else if (i + 1 < omega.size() && value[i] > 0.0 && value[i] < damped_mode_epsilon &&
                       value[i] <= value[i - 1] && value[i] < value[i + 1]) {
                // Two zeros can sit between scan nodes.
                double low = omega[i - 1];
                double high = omega[i + 1];
                for (int k = 0; k < 80; ++k) {
                    const double a = low + (high - low) / 3.0;
                    const double b = high - (high - low) / 3.0;
                    if (epsilon_real(a) < epsilon_real(b)) {
                        high = b;
                    } else {
                        low = a;
                    }
                }
                const double lowest = 0.5 * (low + high);
                if (epsilon_real(lowest) < 0.0) {
                    add_zero(omega[i - 1], lowest, value[i - 1]);
                    add_zero(lowest, omega[i + 1], epsilon_real(lowest));
                } else {
                    modes.push_back(CollectiveMode{.omega = lowest});
                }
            }
        }
        std::sort(modes.begin(), modes.end(),
                  [](const auto& a, const auto& b) { return a.omega < b.omega; });
        for (std::size_t i = 0; i < modes.size(); ++i) {
            double gap = 1.0e-3 * modes[i].omega;
            if (i > 0) {
                gap = std::min(gap, modes[i].omega - modes[i - 1].omega);
            }
            if (i + 1 < modes.size()) {
                gap = std::min(gap, modes[i + 1].omega - modes[i].omega);
            }
            resolve_mode(0.1 * gap, cut, modes[i]);
        }
        return modes;
    }

private:
    [[nodiscard]] double thermal_factor(double omega) const noexcept
    {
        return 1.0 / std::tanh(0.5 * omega / plasma_.electron.tau.raw());
    }

    /// Near a zero, −Im χ = N δ/(ε'²x² + δ²) with N = χε and δ = Im ε. When its width is far
    /// below the window, no frequency grid can sample it, so its integral is used.
    void resolve_mode(double window, double cut, CollectiveMode& mode) const noexcept
    {
        const double w = mode.omega;
        const double h = 1.0e-5 * w;
        const double slope = std::abs(epsilon_real(w + h) - epsilon_real(w - h)) / (2.0 * h);
        const auto at_mode = evaluate_rpa_response(q_, w, plasma_, pathway_);
        if (!(slope > 0.0) || std::abs(at_mode.epsilon.real()) > 1.0e-6) {
            return;  // A minimum. Adaptive panels handle it.
        }
        mode.width = std::abs(at_mode.epsilon.imag()) / slope;
        if (!(mode.width < 1.0e-3 * window)) {
            return;
        }
        mode.half_window = window;
        const double upper = std::min(window, cut - w);
        const double coverage = mode.width > 0.0 ? std::atan(upper / mode.width) +
                                                       std::atan(window / mode.width)
                                                 : constants::pi;
        const double shift = 1.0e-6 * w;
        for (const double omega : {w - shift, w + shift}) {
            const auto rpa = evaluate_rpa_response(q_, omega, plasma_, pathway_);
            const double factor = 0.5 * coverage / slope * thermal_factor(w);
            mode.weight[0] += factor * scale_ * (rpa.chi_ee * rpa.epsilon).real();
            mode.weight[1] += factor * scale_ * (rpa.chi_ii * rpa.epsilon).real();
            mode.weight[2] += factor * scale_ * (rpa.chi_ei * rpa.epsilon).real();
        }
    }

    double q_;
    const PlasmaContext& plasma_;
    ResponsePathway pathway_;
    double scale_{};
};

/// Panel edges on [0, cut]: geometric from below, then at most \p max_width apart, plus the
/// single-particle edges of both species and graded edges around each collective mode.
[[nodiscard]] std::vector<double> static_panel_edges(double q,
                                                     const PlasmaContext& plasma,
                                                     double cut,
                                                     double max_width,
                                                     const std::vector<CollectiveMode>& modes)
{
    std::vector<double> edges{0.0, cut};
    for (double omega = lowest_relative_omega * cut; omega < cut;
         omega += std::min(0.3 * omega, max_width)) {
        edges.push_back(omega);
    }
    const auto add = [&](double omega) {
        if (omega > 0.0 && omega < cut) {
            edges.push_back(omega);
        }
    };
    for (const PlasmaSpecies* species : {&plasma.electron, &plasma.ion}) {
        const double to_electron_units = species->E_F / plasma.electron.E_F;
        const double gamma = species->gamma.raw();
        const double tau = species->tau.raw();
        for (const double t : {-16.0, -4.0, -1.0, 0.0, 1.0, 4.0, 16.0, 36.0}) {
            const double k = std::sqrt(std::max(0.0, std::max(gamma, 0.0) + t * tau));
            add(to_electron_units * std::abs(q * q - 2.0 * q * k));
            add(to_electron_units * (q * q + 2.0 * q * k));
        }
    }
    for (const CollectiveMode& mode : modes) {
        add(mode.omega);
        const double first = mode.half_window > 0.0
                                 ? mode.half_window
                                 : std::max(0.5 * mode.width, 1.0e-6 * mode.omega);
        for (double d = first; d < 0.5 * mode.omega; d *= 2.0) {
            add(mode.omega - d);
            add(mode.omega + d);
        }
    }
    std::sort(edges.begin(), edges.end());
    edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
    return edges;
}

}  // namespace

StaticStructureFactor integrate_static_structure_factor(double q,
                                                        const PlasmaContext& plasma,
                                                        double omega_max,
                                                        double omega_step,
                                                        ResponsePathway pathway,
                                                        OmegaBoundMode omega_bound) noexcept
{
    // Kinematic continuum ceiling: ω̄_max ≈ q̄² + 2 q̄ √(γ + 36 τ).
    const double dynamic_limit =
        (q * q) + 2.0 * q * std::sqrt(std::max(0.0, plasma.electron.gamma.raw()) +
                                      36.0 * plasma.electron.tau.raw());
    const double cut = omega_bound == OmegaBoundMode::FloorThenKinematic
                           ? std::max(omega_max, dynamic_limit)
                           : omega_max;
    if (!(cut > 0.0) || !(omega_step > 0.0)) {
        const double nan = std::numeric_limits<double>::quiet_NaN();
        return StaticStructureFactor{nan, nan, nan};
    }

    const StaticIntegrator integrator{q, plasma, pathway};
    const std::vector<CollectiveMode> modes = integrator.find_modes(cut);
    const double max_width = 2.0 * static_cast<double>(kronrod_nodes.size()) * omega_step;
    const std::vector<double> edges = static_panel_edges(q, plasma, cut, max_width, modes);

    Channels sum{};
    for (const CollectiveMode& mode : modes) {
        for (std::size_t c = 0; c < sum.size(); ++c) {
            sum[c] += mode.weight[c];
        }
    }
    for (std::size_t i = 1; i < edges.size(); ++i) {
        const double mid = 0.5 * (edges[i - 1] + edges[i]);
        const bool in_closed_form =
            std::any_of(modes.begin(), modes.end(), [mid](const CollectiveMode& mode) {
                return std::abs(mid - mode.omega) < mode.half_window;
            });
        if (!in_closed_form) {
            integrator.add_panel(edges[i - 1], edges[i], panel_max_depth, sum);
        }
    }
    return StaticStructureFactor{sum[0], sum[1], sum[2]};
}

}  // namespace mosaiq
