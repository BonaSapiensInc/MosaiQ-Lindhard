/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 continuum Parquet smoke
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/ParquetContinuum.hpp"

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/KbeBoundary.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "mosaiq/lindhard/phase1/SpinChannelMap.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <span>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace mosaiq::lindhard::phase1 {
namespace {

using Z = std::complex<double>;

[[nodiscard]] Z evaluate_bubble(double q_bar, double omega_bar, double tau)
{
    const auto chi = mosaiq::evaluate_lindhard(
        mosaiq::WaveVector<double>{q_bar},
        mosaiq::Frequency<double>{omega_bar},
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

[[nodiscard]] Z solve_channel_tmatrix(Z chi, double coupling, double eta, double& r_dx)
{
    const Z D = Z{1.0, 0.0} - coupling * chi;
    const Z C{coupling, 0.0};
    Z T{};
    const auto solved = solve_dx_eq_c<Z>(
        std::span<const Z>{&D, 1},
        1,
        std::span<const Z>{&C, 1},
        1,
        std::span<Z>{&T, 1},
        eta,
        DxEqCRail::Retarded);
    r_dx = solved.residual.r_dx;
    return T;
}

}  // namespace

ParquetContinuumResult run_parquet_continuum_smoke(
    const ParquetContinuumOptions& options)
{
    if (!(options.lambda >= 0.0 && options.lambda <= 1.0)) {
        throw std::invalid_argument("Parquet smoke: lambda must lie in [0,1]");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Parquet lock breached");
    }
    if (mosaiq::ion_mass_ratio != production_ion_mass_ratio) {
        throw std::logic_error("production ion_mass_ratio drifted");
    }

    const KbeBoundary boundary = make_steady_qomega_boundary();
    require_steady_qomega(boundary);
    require_phase1_norb(phase1_default_norb);

    const double n = mosaiq::number_density_from_rs(hodge_bcc_fe_rs_seed);
    ParquetContinuumResult out;
    out.options = options;
    out.fe = make_fe_jellium_state(n, options.zeta_seed, options.temperature_kelvin);
    if (!(out.fe.ion_mass_ratio_fe > production_ion_mass_ratio)) {
        throw std::logic_error("Phase 1 Fe mass collapsed to the hydrogen ratio");
    }

    const double k_f_maj = out.fe.k_f_majority();
    const double k_f_min = out.fe.k_f_minority();
    const double e_f_maj = 0.5 * k_f_maj * k_f_maj;
    const double e_f_min = 0.5 * k_f_min * k_f_min;
    const double tau_maj = species_tau(options.temperature_kelvin, e_f_maj);
    const double tau_min = species_tau(options.temperature_kelvin, e_f_min);
    const double k_f_ion =
        FeJelliumState::fermi_wavevector_from_spin_density(out.fe.n);
    const double e_f_ion = (k_f_ion * k_f_ion) / (2.0 * out.fe.ion_mass_ratio_fe);
    const double tau_ion = species_tau(options.temperature_kelvin, e_f_ion);

    // Continuum channel names only. t = transfer, s = pair, u = exchange.
    out.chi_majority = evaluate_bubble(smoke_q_bar, smoke_omega_bar, tau_maj);
    out.chi_minority = evaluate_bubble(smoke_q_bar, smoke_omega_bar, tau_min);
    out.chi_ion = evaluate_bubble(smoke_q_bar, smoke_omega_bar, tau_ion);
    out.chi_t = out.chi_majority;
    out.chi_s = evaluate_bubble(smoke_q_bar, 0.0, tau_maj);
    out.chi_u = evaluate_phase1_transverse_channel(
        out.fe, smoke_q_bar * k_f_maj, out.fe.delta_exchange);

    const double coupling =
        continuation_scale(options.lambda, smoke_charge_coupling);
    if (options.lambda == 0.0) {
        out.T_s = Z{};
        out.T_t = Z{};
        out.T_u = Z{};
        out.r_dx_s = 0.0;
        out.r_dx_t = 0.0;
        out.r_dx_u = 0.0;
    } else {
        out.T_s = solve_channel_tmatrix(out.chi_s, coupling, options.eta_e, out.r_dx_s);
        out.T_t = solve_channel_tmatrix(out.chi_t, coupling, options.eta_e, out.r_dx_t);
        out.T_u = solve_channel_tmatrix(out.chi_u, coupling, options.eta_e, out.r_dx_u);
    }
    out.r_parquet_axb = std::max(out.r_dx_s, std::max(out.r_dx_t, out.r_dx_u));

    // Electron-ion Schur on continuum majority/minority + ion blocks.
    // Fe mass enters the ion tau. eta_i shields the ion block only.
    const std::vector<Z> A_ee{
        Z{1.0, 0.0} - coupling * out.chi_majority, Z{0.0, 0.0},
        Z{0.0, 0.0}, Z{1.0, 0.0} - coupling * out.chi_minority};
    const std::vector<Z> B_ep{Z{coupling, 0.0}, Z{coupling, 0.0}};
    const std::vector<Z> C_pe{Z{coupling, 0.0}, Z{coupling, 0.0}};
    const std::vector<Z> D_pp{Z{1.0, 0.0} - coupling * out.chi_ion};
    const auto schur = compute_schur_dx_eq_c<Z>(
        A_ee, B_ep, C_pe, D_pp, 2, 1, options.eta_i, DxEqCRail::Retarded);

    out.r_schur = schur.residual.r_schur;
    out.r_schur_recorded = schur.residual.r_schur_recorded;
    out.ldlt_fallback = schur.residual.ldlt_fallback;
    out.solver = schur.residual.solver;
    out.eta_e = options.eta_e;
    out.eta_i = options.eta_i;

    if (!out.r_schur_recorded) {
        throw std::logic_error("Parquet smoke must record algebraic r_schur");
    }
    if (!std::isfinite(out.r_schur) || !std::isfinite(out.r_parquet_axb)) {
        throw std::runtime_error("Parquet smoke produced a non-finite algebraic residual");
    }

    out.stamp = ConvergenceStamp::make_smoke_outer_parquet(out.r_schur);
    out.stamp.require_firewall();

    std::ostringstream log;
    log << std::scientific << std::setprecision(16);
    log << format_convergence_log(out.stamp)
        << " r_parquet_axb=" << out.r_parquet_axb
        << " lambda=" << options.lambda
        << " zeta=" << options.zeta_seed
        << " M_Fe_over_me=" << out.fe.ion_mass_ratio_fe
        << " dual_used=" << lindhard_jellium_dual_used
        << " eta_e=" << out.eta_e
        << " eta_i=" << out.eta_i
        << " solver=" << (out.solver == DxEqCSolver::Ldlt ? "LDLT" : "LU");
    out.log_line = log.str();
    require_smoke_log_firewall(out.log_line);
    if (out.log_line.find("HEDIN_SK_BASELINE") != std::string::npos) {
        throw std::logic_error("Parquet log must not carry the Hedin label");
    }
    if (out.log_line.find("r_mix_G=n/a") == std::string::npos) {
        throw std::logic_error("Parquet log must keep Mix residual separate");
    }
    return out;
}

}  // namespace mosaiq::lindhard::phase1
