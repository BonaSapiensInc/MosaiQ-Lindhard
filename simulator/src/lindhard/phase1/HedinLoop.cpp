/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 SK Hedin baseline loop
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/HedinLoop.hpp"

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/KbeBoundary.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <iomanip>
#include <span>
#include <sstream>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {
namespace {

using Z = std::complex<double>;

[[nodiscard]] Z mix_sk(Z old_value, Z new_value, double alpha) noexcept
{
    return (1.0 - alpha) * old_value + alpha * new_value;
}

[[nodiscard]] Z evaluate_species_p(double tau)
{
    const auto chi = mosaiq::evaluate_lindhard(
        mosaiq::WaveVector<double>{smoke_q_bar},
        mosaiq::Frequency<double>{smoke_omega_bar},
        mosaiq::ReducedTemperature<double>{tau},
        mosaiq::ReducedChemicalPotential<double>{1.0});
    return Z{chi.real(), chi.imag()};
}

[[nodiscard]] double species_tau(double temperature_kelvin, double e_f)
{
    const double kT =
        mosaiq::constants::temperature_kelvin_to_hartree(temperature_kelvin);
    return (e_f > 0.0) ? (kT / e_f) : 0.0;
}

}  // namespace

void feed_hedin_g_from_downcast(const DowncastAudit& audit,
                                Z candidate,
                                Z& G_out)
{
    forbid_fallback_feed_into_g(audit);
    G_out = candidate;
}

HedinLoopResult run_hedin_sk_baseline(const HedinLoopOptions& options)
{
    if (!(options.lambda >= 0.0 && options.lambda <= 1.0)) {
        throw std::invalid_argument("Hedin loop: lambda must lie in [0,1]");
    }
    if (options.max_iter <= 0) {
        throw std::invalid_argument("Hedin loop: max_iter must be positive");
    }
    if (std::abs(options.alpha - hedin_sk_baseline_alpha) > 0.0) {
        throw std::invalid_argument("Hedin SK baseline requires alpha=0.35");
    }
    if (!options.cs_tree_level_stub) {
        throw std::invalid_argument("M3 Hedin default keeps CS tree_level_stub");
    }
    if (options.wt_projection) {
        throw std::invalid_argument("M3 Hedin default keeps WT projection off");
    }
    if (options.K_ep != 0.0) {
        throw std::invalid_argument("M3 Hedin default keeps Migdal K_ep=0");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }
    if (mosaiq::ion_mass_ratio != production_ion_mass_ratio) {
        throw std::logic_error("production ion_mass_ratio drifted");
    }

    const KbeBoundary boundary = make_steady_qomega_boundary();
    require_steady_qomega(boundary);
    require_phase1_norb(phase1_default_norb);

    const double n = mosaiq::number_density_from_rs(hodge_bcc_fe_rs_seed);
    HedinLoopResult out;
    out.options = options;
    out.fe = make_fe_jellium_state(n, options.zeta_seed, options.temperature_kelvin);
    if (!(out.fe.ion_mass_ratio_fe > production_ion_mass_ratio)) {
        throw std::logic_error("Phase 1 Fe mass collapsed to the hydrogen ratio");
    }

    const double k_f_maj = out.fe.k_f_majority();
    const double k_f_min = out.fe.k_f_minority();
    const double k_f_ion =
        FeJelliumState::fermi_wavevector_from_spin_density(out.fe.n);
    const double e_f_maj = 0.5 * k_f_maj * k_f_maj;
    const double e_f_min = 0.5 * k_f_min * k_f_min;
    const double e_f_ion = (k_f_ion * k_f_ion) / (2.0 * out.fe.ion_mass_ratio_fe);

    out.stage_ledger = {"P", "W", "Gamma", "Sigma", "CS", "WT", "G", "D", "Mix"};
    out.G0 = Z{1.0, 0.0};
    out.G = out.G0;
    out.D0 = Z{1.0, 0.0};
    out.D = out.D0;
    out.Gamma = Z{1.0, 0.0};
    out.cs_stub_held = true;
    out.wt_projection_off = true;
    out.migdal_held = true;

    const double charge_scale =
        continuation_scale(options.lambda, smoke_charge_coupling);

    for (int iter = 0; iter < options.max_iter; ++iter) {
        out.P_majority =
            evaluate_species_p(species_tau(options.temperature_kelvin, e_f_maj));
        out.P_minority =
            evaluate_species_p(species_tau(options.temperature_kelvin, e_f_min));
        out.P_ion =
            evaluate_species_p(species_tau(options.temperature_kelvin, e_f_ion));

        Z W_new{};
        Z Sigma_new{};
        Z G_new = out.G0;
        Z D_new = out.D0;

        if (options.lambda == 0.0) {
            W_new = Z{};
            Sigma_new = Z{};
            G_new = out.G0;
            D_new = out.D0;
        } else {
            const Z D_w = Z{1.0, 0.0} - charge_scale * out.P_majority;
            const Z C_w{charge_scale, 0.0};
            const auto solved_W = solve_dx_eq_c<Z>(
                std::span<const Z>{&D_w, 1},
                1,
                std::span<const Z>{&C_w, 1},
                1,
                std::span<Z>{&W_new, 1},
                options.eta_e,
                DxEqCRail::Retarded);
            (void)solved_W;

            out.Gamma = Z{1.0, 0.0};
            Sigma_new = options.lambda * out.P_majority * W_new * out.Gamma;

            const Z D_g = (Z{1.0, 0.0} / out.G0) - Sigma_new;
            const Z rhs_g{1.0, 0.0};
            const auto solved_G = solve_dx_eq_c<Z>(
                std::span<const Z>{&D_g, 1},
                1,
                std::span<const Z>{&rhs_g, 1},
                1,
                std::span<Z>{&G_new, 1},
                options.eta_e,
                DxEqCRail::Retarded);
            (void)solved_G;

            const Z D_d = (Z{1.0, 0.0} / out.D0) - options.lambda * out.P_ion;
            const Z rhs_d{1.0, 0.0};
            const auto solved_D = solve_dx_eq_c<Z>(
                std::span<const Z>{&D_d, 1},
                1,
                std::span<const Z>{&rhs_d, 1},
                1,
                std::span<Z>{&D_new, 1},
                options.eta_i,
                DxEqCRail::Retarded);
            (void)solved_D;
        }

        // CS tree_level_stub leaves Sigma / G unchanged.
        out.wt_residual_before = std::abs(Sigma_new);
        out.wt_residual_after = out.wt_residual_before;

        const Z G_old = out.G;
        const Z D_old = out.D;
        out.G = mix_sk(G_old, G_new, options.alpha);
        out.D = mix_sk(D_old, D_new, options.alpha);
        out.W = W_new;
        out.Sigma = Sigma_new;
        out.r_mix_G = std::abs(G_new - G_old);
        out.r_mix_D = std::abs(D_new - D_old);
        out.iterations = iter + 1;
    }

    out.W_norm = std::abs(out.W);
    out.Sigma_norm = std::abs(out.Sigma);
    out.G_minus_G0_norm = std::abs(out.G - out.G0);
    out.lambda0_restored = (options.lambda == 0.0) && out.W_norm == 0.0 &&
                           out.Sigma_norm == 0.0 && out.G_minus_G0_norm == 0.0 &&
                           std::abs(out.D - out.D0) == 0.0;

    if (!std::isfinite(out.r_mix_G) || !std::isfinite(out.r_mix_D) ||
        !std::isfinite(out.G.real()) || !std::isfinite(out.G.imag())) {
        throw std::runtime_error("Hedin SK baseline produced a non-finite Mix residual");
    }

    out.stamp = ConvergenceStamp::make_hedin_sk_baseline(out.r_mix_G, out.r_mix_D);
    out.stamp.require_firewall();

    std::ostringstream log;
    log << std::scientific << std::setprecision(16);
    log << format_convergence_log(out.stamp)
        << " lambda=" << options.lambda
        << " zeta=" << options.zeta_seed
        << " M_Fe_over_me=" << out.fe.ion_mass_ratio_fe
        << " dual_used=" << lindhard_jellium_dual_used
        << " max_iter=" << options.max_iter
        << " W_norm=" << out.W_norm
        << " Sigma_norm=" << out.Sigma_norm
        << " cs=tree_level_stub"
        << " wt_projection=0"
        << " K_ep=0"
        << " eta_e=" << options.eta_e
        << " eta_i=" << options.eta_i;
    out.log_line = log.str();
    require_smoke_log_firewall(out.log_line);
    if (out.log_line.find("SMOKE_OUTER_PARQUET") != std::string::npos) {
        throw std::logic_error("Hedin log must not carry the Parquet label");
    }
    return out;
}

}  // namespace mosaiq::lindhard::phase1
