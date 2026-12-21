/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 interaction-on / λ=0 smoke
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/InteractionSmoke.hpp"

#include "engine/Lindhard.hpp"
#include "engine/StonerSpin.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/KbeBoundary.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <complex>
#include <span>
#include <sstream>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {
namespace {

using Z = std::complex<double>;

[[nodiscard]] double abs_norm(Z z) noexcept
{
    return std::abs(z);
}

}  // namespace

InteractionSmokeResult run_interaction_on_smoke(double zeta_seed,
                                                double lambda,
                                                double temperature_kelvin)
{
    if (!(lambda >= 0.0 && lambda <= 1.0)) {
        throw std::invalid_argument("Interaction smoke: lambda must lie in [0,1]");
    }

    const KbeBoundary boundary = make_steady_qomega_boundary();
    require_steady_qomega(boundary);
    require_phase1_norb(phase1_default_norb);

    const double n = mosaiq::number_density_from_rs(hodge_bcc_fe_rs_seed);
    FeJelliumState fe =
        make_fe_jellium_state(n, zeta_seed, temperature_kelvin, hodge_bcc_fe_rs_seed);

    // Production mass remains the hydrogen value; Fe mass is Phase 1 only.
    if (mosaiq::ion_mass_ratio != production_ion_mass_ratio) {
        throw std::logic_error("production ion_mass_ratio drifted from 1836.15267343");
    }
    if (!(fe.ion_mass_ratio_fe > production_ion_mass_ratio)) {
        throw std::logic_error("Phase 1 Fe mass collapsed to the hydrogen ratio");
    }

    const double kT = mosaiq::constants::temperature_kelvin_to_hartree(temperature_kelvin);
    const double k_F_maj = fe.k_f_majority();
    const double E_F_maj = 0.5 * k_F_maj * k_F_maj;
    const double tau = (E_F_maj > 0.0) ? (kT / E_F_maj) : 0.0;

    const auto chi = mosaiq::evaluate_lindhard(
        mosaiq::WaveVector<double>{smoke_q_bar},
        mosaiq::Frequency<double>{smoke_omega_bar},
        mosaiq::ReducedTemperature<double>{tau},
        mosaiq::ReducedChemicalPotential<double>{1.0});
    const Z P{chi.real(), chi.imag()};

    InteractionSmokeResult out;
    out.fe = fe;
    out.lambda = lambda;
    out.P = P;
    out.charge_scale = continuation_scale(lambda, smoke_charge_coupling);
    out.spin_scale = continuation_scale(lambda, smoke_spin_coupling);
    out.stage_ledger = {"P", "W", "Gamma", "Sigma", "CS", "WT", "G", "D", "Mix"};

    const Z G0{1.0, 0.0};
    out.G0 = G0;

    if (lambda == 0.0) {
        out.W_charge = Z{};
        out.W_spin = Z{};
        out.Sigma = Z{};
        out.G = G0;
    } else {
        // Charge ladder: (1 - λ v P) W = λ v, solved as DX=C.
        const Z D_w = Z{1.0, 0.0} - out.charge_scale * P;
        const Z C_w = Z{out.charge_scale, 0.0};
        Z W_charge{};
        const auto solved_W = solve_dx_eq_c<Z>(
            std::span<const Z>{&D_w, 1},
            1,
            std::span<const Z>{&C_w, 1},
            1,
            std::span<Z>{&W_charge, 1});
        (void)solved_W;
        out.W_charge = W_charge;

        // Spin continuation is a separate I -> λ I axis. I=0 restores Stage 4.
        const Z chi_spin = mosaiq::evaluate_stoner_longitudinal(P, out.spin_scale);
        out.W_spin = chi_spin - P;

        out.Sigma = lambda * P * out.W_charge;

        const Z D_g = (Z{1.0, 0.0} / G0) - out.Sigma;
        const Z rhs_g{1.0, 0.0};
        Z G{};
        const auto solved_G = solve_dx_eq_c<Z>(
            std::span<const Z>{&D_g, 1},
            1,
            std::span<const Z>{&rhs_g, 1},
            1,
            std::span<Z>{&G, 1});
        (void)solved_G;
        out.G = G;
    }

    out.W_norm = abs_norm(out.W_charge) + abs_norm(out.W_spin);
    out.Sigma_norm = abs_norm(out.Sigma);
    out.G_minus_G0_norm = abs_norm(out.G - out.G0);

    const double r_mix = out.G_minus_G0_norm;
    out.stamp = ConvergenceStamp::make_hedin_sk_baseline(r_mix, 0.0);
    out.stamp.require_firewall();

    std::ostringstream log;
    log << format_convergence_log(out.stamp)
        << " lambda=" << lambda
        << " zeta=" << zeta_seed
        << " M_Fe_over_me=" << fe.ion_mass_ratio_fe
        << " dual_used=" << lindhard_jellium_dual_used
        << " W_norm=" << out.W_norm
        << " Sigma_norm=" << out.Sigma_norm;
    out.log_line = log.str();
    require_smoke_log_firewall(out.log_line);
    return out;
}

}  // namespace mosaiq::lindhard::phase1
