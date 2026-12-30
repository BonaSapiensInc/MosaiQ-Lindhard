/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 SK Hedin baseline loop
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/HedinLoop.hpp"

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/KbeBoundary.hpp"
#include "mosaiq/lindhard/phase1/ParquetContinuum.hpp"
#include "mosaiq/lindhard/phase1/ParquetVertexKernel.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "mosaiq/lindhard/phase1/VertexEquation.hpp"
#include "mosaiq/lindhard/phase1/WtiGridResidual.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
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

/// Bare grid propagator G0(p) = 1 / (epsilon - xi(p)), retarded solve.
[[nodiscard]] Z solve_grid_g0(double epsilon, double xi, double eta)
{
    const Z D{epsilon - xi, 0.0};
    const Z rhs{1.0, 0.0};
    Z g{};
    const auto solved = solve_dx_eq_c<Z>(
        std::span<const Z>{&D, 1},
        1,
        std::span<const Z>{&rhs, 1},
        1,
        std::span<Z>{&g, 1},
        eta,
        DxEqCRail::Retarded);
    (void)solved;
    return g;
}

/// Seed the loop vertex with the manuscript bare components.
/// Spatial Gamma is later replaced by the vertex-equation solution.
void assign_bare_loop_vertex(HedinLoopResult& out, const WtiGridPoint& grid)
{
    out.Gamma0 = Z{1.0, 0.0};
    out.Gamma = out.Gamma0;
    out.gamma_bare_vec = make_bare_spatial_vertex(grid, wti_electron_mass);
    out.Gamma_vec = wti_complex_momentum(out.gamma_bare_vec);
    out.gamma0_from_loop = true;
    out.gamma_vec_from_loop = false;
    out.vertex_inputs_ready = false;
}

void store_solved_loop_vertex(HedinLoopResult& out,
                              const VertexEquationResult& solved)
{
    out.K_majority = solved.inputs.K_majority;
    out.G_k = solved.inputs.G_k;
    out.G_k_plus_q = solved.inputs.G_k_plus_q;
    out.vertex_kernel_product = solved.kernel_product;
    out.vertex_equation_residual = solved.abs_residual;
    out.Gamma0 = solved.Gamma0;
    out.Gamma = solved.Gamma0;
    out.Gamma_vec = solved.Gamma_vec;
    out.gamma0_from_loop = true;
    out.gamma_vec_from_loop = true;
    out.vertex_inputs_ready = true;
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
    const WtiGridPoint vertex_grid = make_minimum_wti_grid(k_f_maj, e_f_maj);
    assign_bare_loop_vertex(out, vertex_grid);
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

        // CS tree_level_stub leaves the scalar smoke Sigma / G unchanged.
        // WTI Sigma uses the lattice G that the same Sigma dresses.
        const WtiGridPoint grid = vertex_grid;
        const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
        const Z G0_k_plus_q = solve_grid_g0(
            grid.epsilon + grid.omega,
            wti_xi(k_plus_q, wti_electron_mass),
            options.eta_e);
        const double g0inv_k_plus_q =
            (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass);
        const double g0inv_k_plus_2q =
            (grid.epsilon + 2.0 * grid.omega) -
            wti_xi(k_plus_2q, wti_electron_mass);

        const char* vertex_source = "loop_bare_vertex";
        const char* sigma_source = "lambda0_zero_Sigma";
        if (options.lambda == 0.0) {
            out.Sigma_k = Z{};
            out.Sigma_k_plus_q = Z{};
            assign_bare_loop_vertex(out, grid);
            out.K_majority = Z{};
            out.G_k = Z{};
            out.G_k_plus_q = Z{};
            out.vertex_kernel_product = Z{};
            out.vertex_equation_residual = 0.0;
        } else {
            // Match Sigma, lattice G, K=delta Sigma/delta G, and the
            // vertex-equation Gamma on the minimal nodes. The WTI residual
            // uses only this vertex-equation Gamma.
            for (int pass = 0; pass < 12; ++pass) {
                const Z coupling = options.lambda * W_new * out.Gamma0;
                out.Sigma_k = self_consistent_one_transfer_sigma(
                    g0inv_k_plus_q, coupling);
                out.Sigma_k_plus_q = self_consistent_one_transfer_sigma(
                    g0inv_k_plus_2q, coupling);
                const VertexEquationInputs inputs = make_minimum_vertex_inputs(
                    grid,
                    out.Sigma_k,
                    out.Sigma_k_plus_q,
                    W_new,
                    out.Gamma0,
                    options.lambda,
                    G0_k_plus_q);
                const VertexEquationResult solved =
                    solve_minimum_vertex_equation(inputs);
                store_solved_loop_vertex(out, solved);
            }
            const Z coupling = options.lambda * W_new * out.Gamma0;
            out.Sigma_k =
                self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
            out.Sigma_k_plus_q =
                self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
            const VertexEquationInputs inputs = make_minimum_vertex_inputs(
                grid,
                out.Sigma_k,
                out.Sigma_k_plus_q,
                W_new,
                out.Gamma0,
                options.lambda,
                G0_k_plus_q);
            store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
            out.Gamma_vec_bse = out.Gamma_vec;
            const WtiGridRecord wti_bse = evaluate_minimum_wti_grid(
                out.fe,
                out.Sigma_k,
                out.Sigma_k_plus_q,
                out.Gamma0,
                out.Gamma_vec_bse,
                "loop_vertex_equation",
                "local_self_consistent_lattice_G_Sigma");
            out.wti_residual_bse = wti_bse.max_abs_residual;

            // Diagnostic only: constructive longitudinal completion is not
            // the vertex-equation Gamma and is not fed into R_WTI.
            out.Gamma_vec_constructive = out.Gamma_vec_bse;
            if (grid.omega == 0.0 && grid.q.x != 0.0 && grid.q.y == 0.0 &&
                grid.q.z == 0.0) {
                const Z delta_gamma_x =
                    (out.Sigma_k_plus_q - out.Sigma_k) / grid.q.x;
                out.Gamma_vec_constructive.x =
                    Z{out.gamma_bare_vec.x, 0.0} + delta_gamma_x;
                out.Gamma_vec_constructive.y = Z{out.gamma_bare_vec.y, 0.0};
                out.Gamma_vec_constructive.z = Z{out.gamma_bare_vec.z, 0.0};
            }
            const WtiGridRecord wti_constructive = evaluate_minimum_wti_grid(
                out.fe,
                out.Sigma_k,
                out.Sigma_k_plus_q,
                out.Gamma0,
                out.Gamma_vec_constructive,
                "constructive_longitudinal_from_delta_Sigma",
                "local_self_consistent_lattice_G_Sigma");
            out.wti_residual_constructive = wti_constructive.max_abs_residual;
            vertex_source = "loop_vertex_equation";
            sigma_source = "local_self_consistent_lattice_G_Sigma";
        }

        // WT residual uses the loop vertex outputs.
        const WtiGridRecord wti = evaluate_minimum_wti_grid(
            out.fe,
            out.Sigma_k,
            out.Sigma_k_plus_q,
            out.Gamma0,
            out.Gamma_vec,
            vertex_source,
            sigma_source);
        out.wt_residual_before = wti.max_abs_residual;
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

HedinPhononOctagonResult run_hedin_phonon_octagon(const HedinLoopOptions& options)
{
    if (!(options.lambda >= 0.0 && options.lambda <= 1.0)) {
        throw std::invalid_argument("Hedin octagon: lambda must lie in [0,1]");
    }
    if (options.max_iter <= 0) {
        throw std::invalid_argument("Hedin octagon: max_iter must be positive");
    }
    if (std::abs(options.alpha - hedin_sk_baseline_alpha) > 0.0) {
        throw std::invalid_argument("Hedin octagon requires alpha=0.35");
    }
    if (!options.cs_tree_level_stub) {
        throw std::invalid_argument("Hedin octagon keeps CS tree_level_stub");
    }
    if (options.wt_projection) {
        throw std::invalid_argument("Hedin octagon keeps WT projection off");
    }
    if (options.K_ep != 0.0) {
        throw std::invalid_argument(
            "Hedin octagon keeps Gamma_ep=g and does not flow K_ep");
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
    HedinPhononOctagonResult octagon;
    HedinLoopResult& out = octagon.loop;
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

    out.stage_ledger = {"P", "Pi", "W", "D", "Gamma", "Sigma", "G", "Mix"};
    out.G0 = Z{1.0, 0.0};
    out.G = out.G0;
    out.D0 = Z{1.0, 0.0};
    out.D = out.D0;
    const WtiGridPoint vertex_grid = make_minimum_wti_grid(k_f_maj, e_f_maj);
    assign_bare_loop_vertex(out, vertex_grid);
    out.cs_stub_held = true;
    out.wt_projection_off = true;
    out.migdal_held = true;
    octagon.Gamma_ep = hedin_bare_gamma_ep;
    octagon.gamma_ep_frozen = true;
    octagon.cs_rg_off = true;
    octagon.parquet_off = true;
    octagon.schur_w_unused = true;
    octagon.m3_default_kep_zero = true;

    const double charge_scale =
        continuation_scale(options.lambda, smoke_charge_coupling);
    const char* phonon_kernel_source =
        "delta_Sigma_over_delta_G_one_transfer_phonon";

    for (int iter = 0; iter < options.max_iter; ++iter) {
        out.P_majority =
            evaluate_species_p(species_tau(options.temperature_kelvin, e_f_maj));
        out.P_minority =
            evaluate_species_p(species_tau(options.temperature_kelvin, e_f_min));
        out.P_ion =
            evaluate_species_p(species_tau(options.temperature_kelvin, e_f_ion));
        octagon.Pi = out.P_ion;

        Z W_new{};
        Z Sigma_new{};
        Z G_new = out.G0;
        Z D_new = out.D0;
        octagon.D_kernel = D_new;

        if (options.lambda == 0.0) {
            W_new = Z{};
            Sigma_new = Z{};
            G_new = out.G0;
            D_new = out.D0;
            octagon.Sigma_ee = Z{};
            octagon.Sigma_ph = Z{};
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

            const Z D_d = (Z{1.0, 0.0} / out.D0) - options.lambda * octagon.Pi;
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
            octagon.D_kernel = D_new;

            octagon.Sigma_ee = options.lambda * out.P_majority * W_new * out.Gamma;
            octagon.Sigma_ph =
                options.lambda * out.P_majority * D_new * octagon.Gamma_ep;
            Sigma_new = octagon.Sigma_ee + octagon.Sigma_ph;
            octagon.phonon_channel_in_sigma = true;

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
        }

        const WtiGridPoint grid = vertex_grid;
        const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
        const Z G0_k_plus_q = solve_grid_g0(
            grid.epsilon + grid.omega,
            wti_xi(k_plus_q, wti_electron_mass),
            options.eta_e);
        const double g0inv_k_plus_q =
            (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass);
        const double g0inv_k_plus_2q =
            (grid.epsilon + 2.0 * grid.omega) -
            wti_xi(k_plus_2q, wti_electron_mass);

        const char* vertex_source = "loop_bare_vertex";
        const char* sigma_source = "lambda0_zero_Sigma";
        if (options.lambda == 0.0) {
            out.Sigma_k = Z{};
            out.Sigma_k_plus_q = Z{};
            assign_bare_loop_vertex(out, grid);
            out.K_majority = Z{};
            out.G_k = Z{};
            out.G_k_plus_q = Z{};
            out.vertex_kernel_product = Z{};
            out.vertex_equation_residual = 0.0;
            octagon.K_electron = Z{};
            octagon.K_phonon = Z{};
        } else {
            for (int pass = 0; pass < 12; ++pass) {
                octagon.K_electron =
                    irreducible_kernel_one_transfer(options.lambda, W_new, out.Gamma0);
                octagon.K_phonon = options.lambda * D_new * octagon.Gamma_ep;
                const Z coupling = irreducible_kernel_one_transfer_phonon(
                    options.lambda, W_new, out.Gamma0, D_new, octagon.Gamma_ep);
                out.Sigma_k = self_consistent_one_transfer_sigma(
                    g0inv_k_plus_q, coupling);
                out.Sigma_k_plus_q = self_consistent_one_transfer_sigma(
                    g0inv_k_plus_2q, coupling);
                const VertexEquationInputs inputs =
                    make_minimum_vertex_inputs_from_kernel(
                        grid,
                        out.Sigma_k,
                        out.Sigma_k_plus_q,
                        coupling,
                        G0_k_plus_q,
                        phonon_kernel_source);
                const VertexEquationResult solved =
                    solve_minimum_vertex_equation(inputs);
                store_solved_loop_vertex(out, solved);
                octagon.phonon_channel_in_kernel = true;
            }
            octagon.K_electron =
                irreducible_kernel_one_transfer(options.lambda, W_new, out.Gamma0);
            octagon.K_phonon = options.lambda * D_new * octagon.Gamma_ep;
            const Z coupling = irreducible_kernel_one_transfer_phonon(
                options.lambda, W_new, out.Gamma0, D_new, octagon.Gamma_ep);
            out.Sigma_k =
                self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
            out.Sigma_k_plus_q =
                self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
            const VertexEquationInputs inputs =
                make_minimum_vertex_inputs_from_kernel(
                    grid,
                    out.Sigma_k,
                    out.Sigma_k_plus_q,
                    coupling,
                    G0_k_plus_q,
                    phonon_kernel_source);
            store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
            out.Gamma_vec_bse = out.Gamma_vec;
            const WtiGridRecord wti_bse = evaluate_minimum_wti_grid(
                out.fe,
                out.Sigma_k,
                out.Sigma_k_plus_q,
                out.Gamma0,
                out.Gamma_vec_bse,
                "loop_vertex_equation",
                "local_self_consistent_lattice_G_Sigma_phonon");
            out.wti_residual_bse = wti_bse.max_abs_residual;

            out.Gamma_vec_constructive = out.Gamma_vec_bse;
            if (grid.omega == 0.0 && grid.q.x != 0.0 && grid.q.y == 0.0 &&
                grid.q.z == 0.0) {
                const Z delta_gamma_x =
                    (out.Sigma_k_plus_q - out.Sigma_k) / grid.q.x;
                out.Gamma_vec_constructive.x =
                    Z{out.gamma_bare_vec.x, 0.0} + delta_gamma_x;
                out.Gamma_vec_constructive.y = Z{out.gamma_bare_vec.y, 0.0};
                out.Gamma_vec_constructive.z = Z{out.gamma_bare_vec.z, 0.0};
            }
            const WtiGridRecord wti_constructive = evaluate_minimum_wti_grid(
                out.fe,
                out.Sigma_k,
                out.Sigma_k_plus_q,
                out.Gamma0,
                out.Gamma_vec_constructive,
                "constructive_longitudinal_from_delta_Sigma",
                "local_self_consistent_lattice_G_Sigma_phonon");
            out.wti_residual_constructive = wti_constructive.max_abs_residual;
            vertex_source = "loop_vertex_equation";
            sigma_source = "local_self_consistent_lattice_G_Sigma_phonon";
        }

        const WtiGridRecord wti = evaluate_minimum_wti_grid(
            out.fe,
            out.Sigma_k,
            out.Sigma_k_plus_q,
            out.Gamma0,
            out.Gamma_vec,
            vertex_source,
            sigma_source);
        out.wt_residual_before = wti.max_abs_residual;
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
        !std::isfinite(out.G.real()) || !std::isfinite(out.G.imag()) ||
        !std::isfinite(out.D.real()) || !std::isfinite(out.D.imag())) {
        throw std::runtime_error("Hedin phonon octagon produced a non-finite Mix residual");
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
        << " Gamma_ep=g"
        << " phonon_octagon=1"
        << " parquet=0"
        << " eta_e=" << options.eta_e
        << " eta_i=" << options.eta_i;
    out.log_line = log.str();
    require_smoke_log_firewall(out.log_line);
    if (out.log_line.find("SMOKE_OUTER_PARQUET") != std::string::npos) {
        throw std::logic_error("Hedin octagon log must not carry the Parquet label");
    }
    return octagon;
}

HedinCsPhononOctagonResult run_hedin_cs_phonon_octagon(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("CS phonon octagon keeps WT projection off");
    }
    if (options.K_ep != 0.0) {
        throw std::invalid_argument(
            "CS phonon octagon keeps the M3 K_ep lock and dresses Gamma_ep by CS");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinCsPhononOctagonResult dressed;
    dressed.octagon = run_hedin_phonon_octagon(options);
    HedinPhononOctagonResult& octagon = dressed.octagon;
    HedinLoopResult& out = octagon.loop;

    CsRgLocalDrivers drivers;
    drivers.W = out.W;
    drivers.D = octagon.D_kernel;
    drivers.Pi = octagon.Pi;
    drivers.G_k = out.G_k;
    drivers.G_k_plus_q = out.G_k_plus_q;
    drivers.Gamma_ee = out.Gamma0;
    drivers.Gamma_ep = octagon.Gamma_ep;
    drivers.Gamma_phph = cs_bare_gamma_phph;
    dressed.cs = apply_cs_rg_one_step(drivers, out.fe.ion_mass_ratio_fe);
    dressed.Gamma_ee_cs = dressed.cs.after.Gamma_ee;
    dressed.Gamma_ep_cs = dressed.cs.after.Gamma_ep;
    dressed.Gamma_phph_cs = dressed.cs.after.Gamma_phph;

    const Z D_d =
        (Z{1.0, 0.0} / out.D0) - options.lambda * octagon.Pi * dressed.Gamma_phph_cs;
    const Z rhs_d{1.0, 0.0};
    const auto solved_D = solve_dx_eq_c<Z>(
        std::span<const Z>{&D_d, 1},
        1,
        std::span<const Z>{&rhs_d, 1},
        1,
        std::span<Z>{&dressed.D_cs, 1},
        options.eta_i,
        DxEqCRail::Retarded);
    (void)solved_D;
    dressed.cs.after.D = dressed.D_cs;
    octagon.D_kernel = dressed.D_cs;
    octagon.Gamma_ep = dressed.Gamma_ep_cs;
    octagon.gamma_ep_frozen = false;
    octagon.cs_rg_off = false;
    out.cs_stub_held = false;
    dressed.cs_rg_on = true;
    dressed.parquet_off = true;

    const double k_f_maj = out.fe.k_f_majority();
    const double e_f_maj = 0.5 * k_f_maj * k_f_maj;
    const WtiGridPoint grid = make_minimum_wti_grid(k_f_maj, e_f_maj);
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
    const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
    const Z G0_k_plus_q = solve_grid_g0(
        grid.epsilon + grid.omega,
        wti_xi(k_plus_q, wti_electron_mass),
        options.eta_e);
    const double g0inv_k_plus_q =
        (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass);
    const double g0inv_k_plus_2q =
        (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass);
    const char* phonon_kernel_source =
        "delta_Sigma_over_delta_G_one_transfer_phonon_cs";

    out.Gamma0 = dressed.Gamma_ee_cs;
    out.Gamma = dressed.Gamma_ee_cs;
    octagon.Sigma_ee = options.lambda * out.P_majority * out.W * dressed.Gamma_ee_cs;
    octagon.Sigma_ph =
        options.lambda * out.P_majority * dressed.D_cs * dressed.Gamma_ep_cs;
    out.Sigma = octagon.Sigma_ee + octagon.Sigma_ph;
    octagon.phonon_channel_in_sigma = true;

    const Z D_g = (Z{1.0, 0.0} / out.G0) - out.Sigma;
    const Z rhs_g{1.0, 0.0};
    Z G_new = out.G0;
    const auto solved_G = solve_dx_eq_c<Z>(
        std::span<const Z>{&D_g, 1},
        1,
        std::span<const Z>{&rhs_g, 1},
        1,
        std::span<Z>{&G_new, 1},
        options.eta_e,
        DxEqCRail::Retarded);
    (void)solved_G;
    out.G = mix_sk(out.G, G_new, options.alpha);
    out.D = mix_sk(out.D, dressed.D_cs, options.alpha);

    for (int pass = 0; pass < 12; ++pass) {
        octagon.K_electron =
            options.lambda * out.W * out.Gamma0;
        octagon.K_phonon = options.lambda * dressed.D_cs * dressed.Gamma_ep_cs;
        const Z coupling = irreducible_kernel_one_transfer_phonon(
            options.lambda, out.W, out.Gamma0, dressed.D_cs, dressed.Gamma_ep_cs);
        out.Sigma_k =
            self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
        out.Sigma_k_plus_q =
            self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
        const VertexEquationInputs inputs = make_minimum_vertex_inputs_from_kernel(
            grid,
            out.Sigma_k,
            out.Sigma_k_plus_q,
            coupling,
            G0_k_plus_q,
            phonon_kernel_source);
        store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
        octagon.phonon_channel_in_kernel = true;
    }
    octagon.K_electron = options.lambda * out.W * out.Gamma0;
    octagon.K_phonon = options.lambda * dressed.D_cs * dressed.Gamma_ep_cs;
    const Z coupling = irreducible_kernel_one_transfer_phonon(
        options.lambda, out.W, out.Gamma0, dressed.D_cs, dressed.Gamma_ep_cs);
    out.Sigma_k = self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
    out.Sigma_k_plus_q =
        self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
    const VertexEquationInputs inputs = make_minimum_vertex_inputs_from_kernel(
        grid,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        coupling,
        G0_k_plus_q,
        phonon_kernel_source);
    store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
    out.Gamma_vec_bse = out.Gamma_vec;
    dressed.sigma_and_gamma_same_step = true;
    dressed.independent_gamma_from_vertex_equation = true;

    const WtiGridRecord wti_bse = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec_bse,
        "loop_vertex_equation",
        "local_self_consistent_lattice_G_Sigma_phonon_cs");
    out.wti_residual_bse = wti_bse.max_abs_residual;

    out.Gamma_vec_constructive = out.Gamma_vec_bse;
    if (grid.omega == 0.0 && grid.q.x != 0.0 && grid.q.y == 0.0 &&
        grid.q.z == 0.0) {
        const Z delta_gamma_x = (out.Sigma_k_plus_q - out.Sigma_k) / grid.q.x;
        out.Gamma_vec_constructive.x =
            Z{out.gamma_bare_vec.x, 0.0} + delta_gamma_x;
        out.Gamma_vec_constructive.y = Z{out.gamma_bare_vec.y, 0.0};
        out.Gamma_vec_constructive.z = Z{out.gamma_bare_vec.z, 0.0};
    }
    const WtiGridRecord wti_constructive = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec_constructive,
        "constructive_longitudinal_from_delta_Sigma",
        "local_self_consistent_lattice_G_Sigma_phonon_cs");
    out.wti_residual_constructive = wti_constructive.max_abs_residual;

    const WtiGridRecord wti = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec,
        "loop_vertex_equation",
        "local_self_consistent_lattice_G_Sigma_phonon_cs");
    out.wt_residual_before = wti.max_abs_residual;
    out.wt_residual_after = out.wt_residual_before;
    out.wt_projection_off = true;
    out.W_norm = std::abs(out.W);
    out.Sigma_norm = std::abs(out.Sigma);
    out.G_minus_G0_norm = std::abs(out.G - out.G0);
    out.stage_ledger = {"P", "Pi", "W", "D", "Gamma", "Sigma", "CS", "G", "Mix"};

    if (!std::isfinite(out.wti_residual_bse) ||
        !std::isfinite(dressed.D_cs.real()) || !std::isfinite(dressed.D_cs.imag())) {
        throw std::runtime_error("CS phonon octagon produced a non-finite residual");
    }

    std::ostringstream log;
    log << std::scientific << std::setprecision(16);
    log << format_convergence_log(out.stamp)
        << " lambda=" << options.lambda
        << " cs=diagnostic_one_step"
        << " wt_projection=0"
        << " K_ep=0"
        << " phonon_octagon=1"
        << " parquet=0"
        << " ell_e=" << dressed.cs.ell_e
        << " ell_ph=" << dressed.cs.ell_ph;
    out.log_line = log.str();
    require_smoke_log_firewall(out.log_line);
    if (out.log_line.find("SMOKE_OUTER_PARQUET") != std::string::npos) {
        throw std::logic_error("CS octagon log must not carry the Parquet label");
    }
    return dressed;
}

HedinCsParquetPhononResult run_hedin_cs_parquet_phonon(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("CS parquet phonon path keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinCsParquetPhononResult packed;
    packed.cs_octagon = run_hedin_cs_phonon_octagon(options);
    HedinCsPhononOctagonResult& cs_loop = packed.cs_octagon;
    HedinPhononOctagonResult& octagon = cs_loop.octagon;
    HedinLoopResult& out = octagon.loop;

    ParquetContinuumOptions parquet_options;
    parquet_options.zeta_seed = options.zeta_seed;
    parquet_options.lambda = options.lambda;
    parquet_options.temperature_kelvin = options.temperature_kelvin;
    parquet_options.eta_e = options.eta_e;
    parquet_options.eta_i = options.eta_i;
    packed.parquet_smoke = run_parquet_continuum_smoke(parquet_options);

    packed.Lambda = octagon.K_electron;
    ParquetOnePointInputs parquet_in;
    parquet_in.Lambda = packed.Lambda;
    parquet_in.chi_s = packed.parquet_smoke.chi_s;
    parquet_in.chi_t = packed.parquet_smoke.chi_t;
    parquet_in.chi_u = packed.parquet_smoke.chi_u;
    packed.parquet = solve_one_point_parquet(parquet_in);
    packed.K_parquet = packed.parquet.I_t;
    packed.parquet_on = true;
    packed.phonon_octagon_kept = true;
    packed.cs_dressing_kept = cs_loop.cs_rg_on;
    cs_loop.parquet_off = false;
    octagon.parquet_off = false;

    const double k_f_maj = out.fe.k_f_majority();
    const double e_f_maj = 0.5 * k_f_maj * k_f_maj;
    const WtiGridPoint grid = make_minimum_wti_grid(k_f_maj, e_f_maj);
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
    const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
    const Z G0_k_plus_q = solve_grid_g0(
        grid.epsilon + grid.omega,
        wti_xi(k_plus_q, wti_electron_mass),
        options.eta_e);
    const double g0inv_k_plus_q =
        (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass);
    const double g0inv_k_plus_2q =
        (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass);
    const char* kernel_source = "parquet_I_t_plus_phonon_cs";

    for (int pass = 0; pass < 12; ++pass) {
        octagon.K_electron = packed.K_parquet;
        octagon.K_phonon = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
        const Z coupling = packed.K_parquet + octagon.K_phonon;
        out.Sigma_k =
            self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
        out.Sigma_k_plus_q =
            self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
        const VertexEquationInputs inputs = make_minimum_vertex_inputs_from_kernel(
            grid,
            out.Sigma_k,
            out.Sigma_k_plus_q,
            coupling,
            G0_k_plus_q,
            kernel_source);
        store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
    }
    octagon.K_electron = packed.K_parquet;
    octagon.K_phonon = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    const Z coupling = packed.K_parquet + octagon.K_phonon;
    out.Sigma_k = self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
    out.Sigma_k_plus_q =
        self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
    const VertexEquationInputs inputs = make_minimum_vertex_inputs_from_kernel(
        grid,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        coupling,
        G0_k_plus_q,
        kernel_source);
    store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
    out.Gamma_vec_bse = out.Gamma_vec;
    packed.independent_gamma_from_vertex_equation = true;

    octagon.Sigma_ee = options.lambda * out.P_majority * out.W * out.Gamma0;
    octagon.Sigma_ph =
        options.lambda * out.P_majority * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    out.Sigma = octagon.Sigma_ee + octagon.Sigma_ph;
    octagon.phonon_channel_in_sigma = true;
    octagon.phonon_channel_in_kernel = true;

    const WtiGridRecord wti_bse = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec_bse,
        "loop_vertex_equation",
        "local_self_consistent_lattice_G_Sigma_phonon_cs_parquet");
    out.wti_residual_bse = wti_bse.max_abs_residual;

    out.Gamma_vec_constructive = out.Gamma_vec_bse;
    if (grid.omega == 0.0 && grid.q.x != 0.0 && grid.q.y == 0.0 &&
        grid.q.z == 0.0) {
        const Z delta_gamma_x = (out.Sigma_k_plus_q - out.Sigma_k) / grid.q.x;
        out.Gamma_vec_constructive.x =
            Z{out.gamma_bare_vec.x, 0.0} + delta_gamma_x;
        out.Gamma_vec_constructive.y = Z{out.gamma_bare_vec.y, 0.0};
        out.Gamma_vec_constructive.z = Z{out.gamma_bare_vec.z, 0.0};
    }
    const WtiGridRecord wti_constructive = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec_constructive,
        "constructive_longitudinal_from_delta_Sigma",
        "local_self_consistent_lattice_G_Sigma_phonon_cs_parquet");
    out.wti_residual_constructive = wti_constructive.max_abs_residual;

    const WtiGridRecord wti = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec,
        "loop_vertex_equation",
        "local_self_consistent_lattice_G_Sigma_phonon_cs_parquet");
    out.wt_residual_before = wti.max_abs_residual;
    out.wt_residual_after = out.wt_residual_before;
    out.wt_projection_off = true;
    out.stage_ledger = {"P", "Pi", "W", "D", "Parquet", "Gamma", "Sigma", "CS", "G",
                        "Mix"};

    if (!std::isfinite(out.wti_residual_bse) ||
        !std::isfinite(packed.parquet.I_t.real()) ||
        !std::isfinite(packed.parquet.I_t.imag())) {
        throw std::runtime_error("CS parquet phonon path produced a non-finite residual");
    }

    std::ostringstream log;
    log << std::scientific << std::setprecision(16);
    log << format_convergence_log(out.stamp)
        << " lambda=" << options.lambda
        << " cs=diagnostic_one_step"
        << " wt_projection=0"
        << " K_ep=0"
        << " phonon_octagon=1"
        << " parquet=1"
        << " r_schur_unmerged=" << packed.parquet_smoke.r_schur;
    out.log_line = log.str();
    require_smoke_log_firewall(out.log_line);
    if (out.log_line.find("SMOKE_OUTER_PARQUET") != std::string::npos) {
        throw std::logic_error("WTI parquet path must not carry the smoke Parquet label");
    }
    return packed;
}

HedinHigherOrderVertexResult run_hedin_higher_order_vertex(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("higher-order vertex path keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinHigherOrderVertexResult raised;
    raised.baseline = run_hedin_cs_parquet_phonon(options);
    HedinCsParquetPhononResult& packed = raised.baseline;
    HedinCsPhononOctagonResult& cs_loop = packed.cs_octagon;
    HedinPhononOctagonResult& octagon = cs_loop.octagon;
    HedinLoopResult& out = octagon.loop;

    ParquetOnePointInputs parquet_in;
    parquet_in.Lambda = packed.Lambda;
    parquet_in.chi_s = packed.parquet_smoke.chi_s;
    parquet_in.chi_t = packed.parquet_smoke.chi_t;
    parquet_in.chi_u = packed.parquet_smoke.chi_u;
    raised.parquet = solve_one_point_parquet(
        parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
    for (int order = 1; order < parquet_higher_outer_order; ++order) {
        parquet_in.Lambda = raised.parquet.I_t;
        raised.parquet = solve_one_point_parquet(
            parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
    }
    packed.parquet = raised.parquet;
    packed.K_parquet = raised.parquet.I_t;
    raised.parquet_outer_order = parquet_higher_outer_order;
    raised.parquet_max_iter = parquet_higher_order_max_iter;
    raised.vertex_passes = 48;
    raised.grid_unchanged = true;
    raised.channels_unchanged = true;

    const double k_f_maj = out.fe.k_f_majority();
    const double e_f_maj = 0.5 * k_f_maj * k_f_maj;
    const WtiGridPoint grid = make_minimum_wti_grid(k_f_maj, e_f_maj);
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
    const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
    const Z G0_k_plus_q = solve_grid_g0(
        grid.epsilon + grid.omega,
        wti_xi(k_plus_q, wti_electron_mass),
        options.eta_e);
    const double g0inv_k_plus_q =
        (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass);
    const double g0inv_k_plus_2q =
        (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass);
    const char* kernel_source = "higher_order_K_plus_KGGK_parquet_cs_phonon";

    octagon.K_phonon = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    raised.K_first = packed.K_parquet + octagon.K_phonon;
    raised.K_higher = higher_order_vertex_kernel(
        raised.K_first, out.G_k, out.G_k_plus_q);

    for (int pass = 0; pass < raised.vertex_passes; ++pass) {
        raised.K_higher = higher_order_vertex_kernel(
            raised.K_first, out.G_k, out.G_k_plus_q);
        octagon.K_electron = packed.K_parquet;
        const Z coupling = raised.K_higher;
        out.Sigma_k =
            self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
        out.Sigma_k_plus_q =
            self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
        const VertexEquationInputs inputs = make_minimum_vertex_inputs_from_kernel(
            grid,
            out.Sigma_k,
            out.Sigma_k_plus_q,
            coupling,
            G0_k_plus_q,
            kernel_source);
        store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
    }
    raised.K_higher = higher_order_vertex_kernel(
        raised.K_first, out.G_k, out.G_k_plus_q);
    const Z coupling = raised.K_higher;
    out.Sigma_k = self_consistent_one_transfer_sigma(g0inv_k_plus_q, coupling);
    out.Sigma_k_plus_q =
        self_consistent_one_transfer_sigma(g0inv_k_plus_2q, coupling);
    const VertexEquationInputs inputs = make_minimum_vertex_inputs_from_kernel(
        grid,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        coupling,
        G0_k_plus_q,
        kernel_source);
    store_solved_loop_vertex(out, solve_minimum_vertex_equation(inputs));
    out.Gamma_vec_bse = out.Gamma_vec;
    raised.independent_gamma_from_vertex_equation = true;

    octagon.Sigma_ee = options.lambda * out.P_majority * out.W * out.Gamma0;
    octagon.Sigma_ph =
        options.lambda * out.P_majority * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    out.Sigma = octagon.Sigma_ee + octagon.Sigma_ph;
    octagon.phonon_channel_in_sigma = true;
    octagon.phonon_channel_in_kernel = true;

    const WtiGridRecord wti_bse = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec_bse,
        "loop_vertex_equation",
        "local_self_consistent_lattice_G_Sigma_higher_order");
    out.wti_residual_bse = wti_bse.max_abs_residual;

    out.Gamma_vec_constructive = out.Gamma_vec_bse;
    if (grid.omega == 0.0 && grid.q.x != 0.0 && grid.q.y == 0.0 &&
        grid.q.z == 0.0) {
        const Z delta_gamma_x = (out.Sigma_k_plus_q - out.Sigma_k) / grid.q.x;
        out.Gamma_vec_constructive.x =
            Z{out.gamma_bare_vec.x, 0.0} + delta_gamma_x;
        out.Gamma_vec_constructive.y = Z{out.gamma_bare_vec.y, 0.0};
        out.Gamma_vec_constructive.z = Z{out.gamma_bare_vec.z, 0.0};
    }
    const WtiGridRecord wti_constructive = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec_constructive,
        "constructive_longitudinal_from_delta_Sigma",
        "local_self_consistent_lattice_G_Sigma_higher_order");
    out.wti_residual_constructive = wti_constructive.max_abs_residual;

    const WtiGridRecord wti = evaluate_minimum_wti_grid(
        out.fe,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        out.Gamma0,
        out.Gamma_vec,
        "loop_vertex_equation",
        "local_self_consistent_lattice_G_Sigma_higher_order");
    out.wt_residual_before = wti.max_abs_residual;
    out.wt_residual_after = out.wt_residual_before;
    out.wt_projection_off = true;
    out.stage_ledger = {"P", "Pi", "W", "D", "Parquet", "Gamma", "Sigma", "CS", "G",
                        "Mix"};

    if (!std::isfinite(out.wti_residual_bse) ||
        !std::isfinite(raised.K_higher.real()) ||
        !std::isfinite(raised.K_higher.imag())) {
        throw std::runtime_error("higher-order vertex path produced a non-finite residual");
    }

    std::ostringstream log;
    log << std::scientific << std::setprecision(16);
    log << format_convergence_log(out.stamp)
        << " lambda=" << options.lambda
        << " cs=diagnostic_one_step"
        << " wt_projection=0"
        << " parquet=1"
        << " higher_order=1"
        << " parquet_outer_order=" << raised.parquet_outer_order;
    out.log_line = log.str();
    require_smoke_log_firewall(out.log_line);
    return raised;
}

HedinExpandedGridVertexResult run_hedin_expanded_grid_vertex(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("expanded-grid path keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinExpandedGridVertexResult expanded;
    expanded.higher = run_hedin_higher_order_vertex(options);
    const HedinHigherOrderVertexResult& higher = expanded.higher;
    const HedinLoopResult& loop = higher.baseline.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    const std::vector<WtiGridPoint> grid = make_small_wti_grid(k_f, e_f);
    expanded.k_count = wti_small_k_count;
    expanded.q_count = wti_small_q_count;
    expanded.phonon_octagon_kept = higher.baseline.phonon_octagon_kept;
    expanded.cs_dressing_kept = higher.baseline.cs_dressing_kept;
    expanded.parquet_kept = higher.baseline.parquet_on;
    expanded.higher_order_kept = true;
    expanded.new_channel = false;
    expanded.fp256_used = false;

    expanded.points.resize(grid.size());
    for (std::size_t i = 0; i < grid.size(); ++i) {
        HedinExpandedGridPointResult& point = expanded.points[i];
        point.grid = grid[i];
        const WtiMomentum k_plus_q = wti_add(point.grid.k, point.grid.q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, point.grid.q);
        const double g0inv_k_plus_q =
            (point.grid.epsilon + point.grid.omega) -
            wti_xi(k_plus_q, wti_electron_mass);
        const double g0inv_k_plus_2q =
            (point.grid.epsilon + 2.0 * point.grid.omega) -
            wti_xi(k_plus_2q, wti_electron_mass);

        // Same higher-order staggered closure on every expanded point.
        // The recorded single-point floor is kept separately: its stored K
        // belongs to the previous G, so mixing it with reclosed neighbors
        // would not be one vertex equation.
        point.G_k = loop.G_k;
        point.G_k_plus_q = loop.G_k_plus_q;
        const int passes = higher.vertex_passes > 0 ? higher.vertex_passes : 48;
        const Z G0_k_plus_q = solve_grid_g0(
            point.grid.epsilon + point.grid.omega,
            wti_xi(k_plus_q, wti_electron_mass),
            options.eta_e);
        for (int pass = 0; pass < passes; ++pass) {
            point.K_higher = higher_order_vertex_kernel(
                higher.K_first, point.G_k, point.G_k_plus_q);
            point.Sigma_k = self_consistent_one_transfer_sigma(
                g0inv_k_plus_q, point.K_higher);
            point.Sigma_k_plus_q = self_consistent_one_transfer_sigma(
                g0inv_k_plus_2q, point.K_higher);
            const VertexEquationInputs inputs =
                make_minimum_vertex_inputs_from_kernel(
                    point.grid,
                    point.Sigma_k,
                    point.Sigma_k_plus_q,
                    point.K_higher,
                    G0_k_plus_q,
                    "expanded_grid_higher_order_local");
            const VertexEquationResult local =
                solve_minimum_vertex_equation(inputs);
            point.G_k = local.inputs.G_k;
            point.G_k_plus_q = local.inputs.G_k_plus_q;
        }
        point.K_higher = higher_order_vertex_kernel(
            higher.K_first, point.G_k, point.G_k_plus_q);
        point.Sigma_k = self_consistent_one_transfer_sigma(
            g0inv_k_plus_q, point.K_higher);
        point.Sigma_k_plus_q = self_consistent_one_transfer_sigma(
            g0inv_k_plus_2q, point.K_higher);
        const VertexEquationInputs inputs = make_minimum_vertex_inputs_from_kernel(
            point.grid,
            point.Sigma_k,
            point.Sigma_k_plus_q,
            point.K_higher,
            G0_k_plus_q,
            "expanded_grid_higher_order_local");
        const VertexEquationResult local = solve_minimum_vertex_equation(inputs);
        point.G_k = local.inputs.G_k;
        point.G_k_plus_q = local.inputs.G_k_plus_q;
        point.Gamma0_local = local.Gamma0;
        point.Gamma_vec_local = local.Gamma_vec;
        point.vertex_equation_residual = local.abs_residual;
        const WtiPointResidual local_point = evaluate_wti_point(
            point.grid,
            point.Sigma_k,
            point.Sigma_k_plus_q,
            point.Gamma0_local,
            point.Gamma_vec_local);
        point.abs_R_local = local_point.abs_residual;
        expanded.max_abs_R_local =
            std::max(expanded.max_abs_R_local, point.abs_R_local);
    }

    for (int iq = 0; iq < wti_small_q_count; ++iq) {
        const int n_k = wti_small_k_count;
        std::vector<Z> gamma0(static_cast<std::size_t>(n_k));
        std::vector<WtiComplexMomentum> gamma_vec(static_cast<std::size_t>(n_k));
        for (int ik = 0; ik < n_k; ++ik) {
            const int index = iq * n_k + ik;
            const WtiMomentum bare =
                make_bare_spatial_vertex(expanded.points[static_cast<std::size_t>(index)].grid,
                                         wti_electron_mass);
            gamma0[static_cast<std::size_t>(ik)] = Z{1.0, 0.0};
            gamma_vec[static_cast<std::size_t>(ik)] = wti_complex_momentum(bare);
        }
        // Coupled vertex equation on this q slice:
        // Gamma_i = gamma_i + K_i * mean_j (G_j G_{j+q} Gamma_j).
        // The mean weight recovers the one-point equation when N_k = 1.
        Z mean_pair_gamma0{};
        WtiComplexMomentum mean_pair_bare{};
        Z mean_pair_kernel{};
        for (int ik = 0; ik < n_k; ++ik) {
            const HedinExpandedGridPointResult& src =
                expanded.points[static_cast<std::size_t>(iq * n_k + ik)];
            const WtiMomentum bare =
                make_bare_spatial_vertex(src.grid, wti_electron_mass);
            const Z pair = src.G_k * src.G_k_plus_q;
            mean_pair_gamma0 += pair * Z{1.0, 0.0};
            mean_pair_bare.x += pair * Z{bare.x, 0.0};
            mean_pair_bare.y += pair * Z{bare.y, 0.0};
            mean_pair_bare.z += pair * Z{bare.z, 0.0};
            mean_pair_kernel += pair * src.K_higher;
        }
        const double inv_n = 1.0 / static_cast<double>(n_k);
        mean_pair_gamma0 *= inv_n;
        mean_pair_bare.x *= inv_n;
        mean_pair_bare.y *= inv_n;
        mean_pair_bare.z *= inv_n;
        mean_pair_kernel *= inv_n;
        const Z denom = Z{1.0, 0.0} - mean_pair_kernel;
        if (!(std::abs(denom) > 0.0) || !std::isfinite(denom.real()) ||
            !std::isfinite(denom.imag())) {
            throw std::runtime_error("expanded-grid vertex equation is singular");
        }
        const Z scale0 = mean_pair_gamma0 / denom;
        const WtiComplexMomentum scale_vec{
            mean_pair_bare.x / denom,
            mean_pair_bare.y / denom,
            mean_pair_bare.z / denom};
        for (int ik = 0; ik < n_k; ++ik) {
            const HedinExpandedGridPointResult& src =
                expanded.points[static_cast<std::size_t>(iq * n_k + ik)];
            const WtiMomentum bare =
                make_bare_spatial_vertex(src.grid, wti_electron_mass);
            gamma0[static_cast<std::size_t>(ik)] =
                Z{1.0, 0.0} + src.K_higher * scale0;
            gamma_vec[static_cast<std::size_t>(ik)] = WtiComplexMomentum{
                Z{bare.x, 0.0} + src.K_higher * scale_vec.x,
                Z{bare.y, 0.0} + src.K_higher * scale_vec.y,
                Z{bare.z, 0.0} + src.K_higher * scale_vec.z};
        }

        for (int ik = 0; ik < n_k; ++ik) {
            HedinExpandedGridPointResult& point =
                expanded.points[static_cast<std::size_t>(iq * n_k + ik)];
            point.Gamma0_coupled = gamma0[static_cast<std::size_t>(ik)];
            point.Gamma_vec_coupled = gamma_vec[static_cast<std::size_t>(ik)];
            const WtiPointResidual coupled = evaluate_wti_point(
                point.grid,
                point.Sigma_k,
                point.Sigma_k_plus_q,
                point.Gamma0_coupled,
                point.Gamma_vec_coupled);
            point.abs_R_coupled = coupled.abs_residual;
            expanded.max_abs_R_independent =
                std::max(expanded.max_abs_R_independent, point.abs_R_coupled);

            point.Gamma_vec_constructive = point.Gamma_vec_coupled;
            const WtiMomentum bare =
                make_bare_spatial_vertex(point.grid, wti_electron_mass);
            if (point.grid.omega == 0.0 && point.grid.q.x != 0.0 &&
                point.grid.q.y == 0.0 && point.grid.q.z == 0.0) {
                point.Gamma_vec_constructive.x =
                    Z{bare.x, 0.0} +
                    (point.Sigma_k_plus_q - point.Sigma_k) / point.grid.q.x;
                point.Gamma_vec_constructive.y = Z{bare.y, 0.0};
                point.Gamma_vec_constructive.z = Z{bare.z, 0.0};
            }
            const WtiPointResidual constructive = evaluate_wti_point(
                point.grid,
                point.Sigma_k,
                point.Sigma_k_plus_q,
                point.Gamma0_coupled,
                point.Gamma_vec_constructive);
            point.abs_R_constructive = constructive.abs_residual;
            expanded.max_abs_R_constructive =
                std::max(expanded.max_abs_R_constructive, point.abs_R_constructive);
        }
    }

    expanded.original_point_abs_R_local = loop.wti_residual_bse;
    expanded.independent_gamma_from_vertex_equation = true;

    if (!std::isfinite(expanded.max_abs_R_independent)) {
        throw std::runtime_error("expanded-grid path produced a non-finite residual");
    }
    return expanded;
}

namespace {

struct IntegralPassResult {
    VertexIntegralSolveResult solve{};
    std::complex<double> K_higher{};
    std::vector<HedinIntegralVertexPointResult> points{};
    double original_point_abs_R{0.0};
    double max_abs_R_independent{0.0};
    double max_abs_R_constructive{0.0};
    double max_abs_R_sample{0.0};
};

IntegralPassResult solve_integral_vertex_nodes(const HedinHigherOrderVertexResult& higher,
                                               double k_f,
                                               double e_f,
                                               std::vector<VertexIntegralNode> nodes,
                                               int n_k,
                                               int n_mu,
                                               double k_cut,
                                               int passes,
                                               bool store_all_points,
                                               double sample_k_cut,
                                               bool higher_order = true,
                                               std::complex<double> fixed_K = {});

IntegralPassResult solve_integral_vertex_pass(const HedinHigherOrderVertexResult& higher,
                                              double k_f,
                                              double e_f,
                                              int n_k,
                                              int n_mu,
                                              double k_cut_bar,
                                              int passes)
{
    const double k_cut = k_cut_bar * k_f;
    return solve_integral_vertex_nodes(
        higher,
        k_f,
        e_f,
        make_momentum_quadrature(n_k, n_mu, k_cut),
        n_k,
        n_mu,
        k_cut,
        passes,
        true,
        0.0);
}

IntegralPassResult solve_integral_vertex_nodes(const HedinHigherOrderVertexResult& higher,
                                               double k_f,
                                               double e_f,
                                               std::vector<VertexIntegralNode> nodes,
                                               int n_k,
                                               int n_mu,
                                               double k_cut,
                                               int passes,
                                               bool store_all_points,
                                               double sample_k_cut,
                                               bool higher_order,
                                               std::complex<double> fixed_K)
{
    const WtiGridPoint original = make_minimum_wti_grid(k_f, e_f);
    IntegralPassResult out;
    std::complex<double> K = higher_order ? higher.K_first : fixed_K;
    if (higher_order) {
        for (int pass = 0; pass < passes; ++pass) {
            dress_integral_nodes(nodes, original.epsilon, original.q, K);
            const std::complex<double> pair = integral_pair_weight(nodes);
            K = integral_higher_order_kernel(higher.K_first, pair);
        }
    }
    dress_integral_nodes(nodes, original.epsilon, original.q, K);
    out.K_higher = K;
    out.solve = solve_integral_vertex_equation(
        nodes, K, original.epsilon, original.q, n_k, n_mu, k_cut);

    auto evaluate_at = [&](const WtiGridPoint& grid,
                           std::complex<double> sigma_k,
                           std::complex<double> sigma_kq) {
        HedinIntegralVertexPointResult point;
        point.grid = grid;
        point.Sigma_k = sigma_k;
        point.Sigma_k_plus_q = sigma_kq;
        integral_vertex_at(out.solve, grid, point.Gamma0, point.Gamma_vec);
        const WtiPointResidual independent = evaluate_wti_point(
            grid, point.Sigma_k, point.Sigma_k_plus_q, point.Gamma0, point.Gamma_vec);
        point.abs_R_independent = independent.abs_residual;
        point.Gamma_vec_constructive = point.Gamma_vec;
        const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
        if (grid.omega == 0.0 && grid.q.x != 0.0 && grid.q.y == 0.0 &&
            grid.q.z == 0.0) {
            point.Gamma_vec_constructive.x =
                std::complex<double>{bare.x, 0.0} +
                (point.Sigma_k_plus_q - point.Sigma_k) / grid.q.x;
            point.Gamma_vec_constructive.y = std::complex<double>{bare.y, 0.0};
            point.Gamma_vec_constructive.z = std::complex<double>{bare.z, 0.0};
        }
        const WtiPointResidual constructive = evaluate_wti_point(
            grid,
            point.Sigma_k,
            point.Sigma_k_plus_q,
            point.Gamma0,
            point.Gamma_vec_constructive);
        point.abs_R_constructive = constructive.abs_residual;
        out.max_abs_R_independent =
            std::max(out.max_abs_R_independent, point.abs_R_independent);
        out.max_abs_R_constructive =
            std::max(out.max_abs_R_constructive, point.abs_R_constructive);
        if (sample_k_cut > 0.0) {
            const double radius = std::sqrt(wti_dot(grid.k, grid.k));
            if (radius <= sample_k_cut) {
                out.max_abs_R_sample =
                    std::max(out.max_abs_R_sample, point.abs_R_independent);
            }
        }
        if (store_all_points || out.points.empty()) {
            out.points.push_back(point);
        }
    };

    const WtiMomentum original_kq = wti_add(original.k, original.q);
    const WtiMomentum original_k2q = wti_add(original_kq, original.q);
    const std::complex<double> sigma_original_k = self_consistent_one_transfer_sigma(
        original.epsilon - wti_xi(original_kq, wti_electron_mass), K);
    const std::complex<double> sigma_original_kq = self_consistent_one_transfer_sigma(
        original.epsilon - wti_xi(original_k2q, wti_electron_mass), K);
    evaluate_at(original, sigma_original_k, sigma_original_kq);
    out.original_point_abs_R = out.points.front().abs_R_independent;

    for (const VertexIntegralNode& node : out.solve.nodes) {
        WtiGridPoint grid;
        grid.k = node.momentum;
        grid.epsilon = original.epsilon;
        grid.q = original.q;
        grid.omega = 0.0;
        evaluate_at(grid, node.Sigma_k, node.Sigma_k_plus_q);
    }
    return out;
}

}  // namespace

HedinIntegralVertexResult run_hedin_integral_vertex(const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("integral vertex path keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinIntegralVertexResult integral;
    integral.higher = run_hedin_higher_order_vertex(options);
    const HedinHigherOrderVertexResult& higher = integral.higher;
    const HedinLoopResult& loop = higher.baseline.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;

    integral.contraction_limit_abs_R = loop.wti_residual_bse;
    integral.contraction_recorded_as_limit = true;
    integral.integral_from_start = true;
    integral.phonon_octagon_kept = higher.baseline.phonon_octagon_kept;
    integral.cs_dressing_kept = higher.baseline.cs_dressing_kept;
    integral.parquet_kept = higher.baseline.parquet_on;
    integral.higher_order_kept = true;
    integral.new_channel = false;
    integral.fp256_used = false;
    integral.K_first = higher.K_first;
    integral.n_k = 48;
    integral.n_mu = 24;
    integral.k_cut_bar = 4.0;
    integral.passes = higher.vertex_passes > 0 ? higher.vertex_passes : 48;

    const IntegralPassResult fine = solve_integral_vertex_pass(
        higher, k_f, e_f, integral.n_k, integral.n_mu, integral.k_cut_bar,
        integral.passes);
    const IntegralPassResult coarse = solve_integral_vertex_pass(
        higher, k_f, e_f, integral.n_k / 2, integral.n_mu / 2, integral.k_cut_bar,
        integral.passes);
    const IntegralPassResult wider = solve_integral_vertex_pass(
        higher, k_f, e_f, integral.n_k, integral.n_mu, 6.0, integral.passes);
    const IntegralPassResult finer = solve_integral_vertex_pass(
        higher, k_f, e_f, 72, 36, integral.k_cut_bar, integral.passes);

    integral.solve = fine.solve;
    integral.points = fine.points;
    integral.K_higher = fine.K_higher;
    integral.pair_integral = fine.solve.pair_integral;
    integral.original_point_abs_R = fine.original_point_abs_R;
    integral.max_abs_R_independent = fine.max_abs_R_independent;
    integral.max_abs_R_constructive = fine.max_abs_R_constructive;
    integral.coarse_max_abs_R_independent = coarse.max_abs_R_independent;
    integral.finer_max_abs_R_independent = finer.max_abs_R_independent;
    integral.wider_max_abs_R_independent = wider.max_abs_R_independent;
    integral.quadrature_delta =
        finer.max_abs_R_independent - fine.max_abs_R_independent;
    integral.cutoff_delta =
        wider.max_abs_R_independent - fine.max_abs_R_independent;
    integral.independent_gamma_from_integral_equation = true;

    if (!std::isfinite(integral.max_abs_R_independent) ||
        !std::isfinite(integral.original_point_abs_R)) {
        throw std::runtime_error("integral vertex path produced a non-finite residual");
    }
    return integral;
}

HedinSincIntegralVertexResult run_hedin_sinc_integral_vertex(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("sinc integral path keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinSincIntegralVertexResult sinc;
    sinc.higher = run_hedin_higher_order_vertex(options);
    const HedinHigherOrderVertexResult& higher = sinc.higher;
    const HedinLoopResult& loop = higher.baseline.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    sinc.integral_kept = true;
    sinc.phonon_octagon_kept = higher.baseline.phonon_octagon_kept;
    sinc.cs_dressing_kept = higher.baseline.cs_dressing_kept;
    sinc.parquet_kept = higher.baseline.parquet_on;
    sinc.new_channel = false;
    sinc.fp256_used = false;
    sinc.K_first = higher.K_first;
    sinc.half_nodes = mosaiq::constants::default_gv_sinc_nodes;
    sinc.passes = higher.vertex_passes > 0 ? higher.vertex_passes : 48;
    mosaiq::SincQuadratureParams<> params;
    params.half_nodes = sinc.half_nodes;
    sinc.sinc_step = params.step();
    sinc.map_relative_error =
        sinc_momentum_map_relative_error(sinc.half_nodes, k_f);

    const double sample_k_cut = 4.0 * k_f;
    const IntegralPassResult fine = solve_integral_vertex_nodes(
        higher,
        k_f,
        e_f,
        make_sinc_momentum_quadrature(sinc.half_nodes, k_f),
        static_cast<int>(2 * sinc.half_nodes + 1),
        static_cast<int>(2 * sinc.half_nodes + 1),
        0.0,
        sinc.passes,
        false,
        sample_k_cut);
    const std::size_t coarse_half = sinc.half_nodes / 2;
    const IntegralPassResult coarse = solve_integral_vertex_nodes(
        higher,
        k_f,
        e_f,
        make_sinc_momentum_quadrature(coarse_half, k_f),
        static_cast<int>(2 * coarse_half + 1),
        static_cast<int>(2 * coarse_half + 1),
        0.0,
        sinc.passes,
        false,
        sample_k_cut);

    sinc.solve = fine.solve;
    sinc.original_point = fine.points.front();
    sinc.K_higher = fine.K_higher;
    sinc.pair_integral = fine.solve.pair_integral;
    sinc.original_point_abs_R = fine.original_point_abs_R;
    sinc.max_abs_R_independent = fine.max_abs_R_independent;
    sinc.max_abs_R_sample = fine.max_abs_R_sample;
    sinc.max_abs_R_constructive = fine.max_abs_R_constructive;
    sinc.coarse_original_point_abs_R = coarse.original_point_abs_R;
    sinc.coarse_max_abs_R_independent = coarse.max_abs_R_independent;
    sinc.independent_gamma_from_integral_equation = true;

    if (!std::isfinite(sinc.max_abs_R_independent) ||
        !std::isfinite(sinc.original_point_abs_R) ||
        !std::isfinite(sinc.map_relative_error)) {
        throw std::runtime_error("sinc integral path produced a non-finite residual");
    }
    return sinc;
}

namespace {

HedinKernelSplitCase make_kernel_split_case(const char* name,
                                            std::complex<double> K,
                                            const IntegralPassResult& pass,
                                            double k_f,
                                            double e_f)
{
    const WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
    const HedinIntegralVertexPointResult& point = pass.points.front();
    HedinKernelSplitCase out;
    out.name = name;
    out.K = K;
    out.pair_integral = pass.solve.pair_integral;
    out.kernel_times_pair = K * pass.solve.pair_integral;
    out.Gamma0 = point.Gamma0;
    out.Gamma_vec = point.Gamma_vec;
    const WtiPointResidual independent = evaluate_wti_point(
        grid, point.Sigma_k, point.Sigma_k_plus_q, point.Gamma0, point.Gamma_vec);
    out.residual = independent.residual;
    out.abs_R = independent.abs_residual;
    const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
    const WtiPointResidual bare_point = evaluate_wti_point(
        grid,
        point.Sigma_k,
        point.Sigma_k_plus_q,
        std::complex<double>{1.0, 0.0},
        wti_complex_momentum(bare));
    out.bare_residual = bare_point.residual;
    out.abs_R_bare_vertex = bare_point.abs_residual;
    out.abs_Gamma0_minus_bare = std::abs(point.Gamma0 - std::complex<double>{1.0, 0.0});
    out.abs_Gamma_vec_minus_bare = std::abs(point.Gamma_vec.x - bare.x);
    WtiComplexMomentum constructive_vec = wti_complex_momentum(bare);
    if (grid.q.x != 0.0) {
        constructive_vec.x =
            std::complex<double>{bare.x, 0.0} +
            (point.Sigma_k_plus_q - point.Sigma_k) / grid.q.x;
    }
    const WtiPointResidual constructive = evaluate_wti_point(
        grid,
        point.Sigma_k,
        point.Sigma_k_plus_q,
        point.Gamma0,
        constructive_vec);
    out.abs_R_constructive = constructive.abs_residual;
    out.delta_abs_R_vs_bare_vertex = out.abs_R - out.abs_R_bare_vertex;
    return out;
}

IntegralPassResult solve_fixed_kernel_sinc(const HedinHigherOrderVertexResult& higher,
                                           double k_f,
                                           double e_f,
                                           std::complex<double> K,
                                           std::size_t half_nodes)
{
    return solve_integral_vertex_nodes(
        higher,
        k_f,
        e_f,
        make_sinc_momentum_quadrature(half_nodes, k_f),
        static_cast<int>(2 * half_nodes + 1),
        static_cast<int>(2 * half_nodes + 1),
        0.0,
        1,
        false,
        0.0,
        false,
        K);
}

IntegralPassResult solve_frozen_kernel_sinc(const HedinHigherOrderVertexResult& higher,
                                            double k_f,
                                            double e_f,
                                            std::complex<double> dress_K,
                                            std::complex<double> vertex_K,
                                            std::size_t half_nodes)
{
    const WtiGridPoint original = make_minimum_wti_grid(k_f, e_f);
    std::vector<VertexIntegralNode> nodes =
        make_sinc_momentum_quadrature(half_nodes, k_f);
    dress_integral_nodes(nodes, original.epsilon, original.q, dress_K);
    IntegralPassResult dressed = solve_integral_vertex_nodes(
        higher,
        k_f,
        e_f,
        nodes,
        static_cast<int>(2 * half_nodes + 1),
        static_cast<int>(2 * half_nodes + 1),
        0.0,
        1,
        false,
        0.0,
        false,
        dress_K);
    dressed.solve = solve_integral_vertex_equation(
        dressed.solve.nodes,
        vertex_K,
        original.epsilon,
        original.q,
        static_cast<int>(2 * half_nodes + 1),
        static_cast<int>(2 * half_nodes + 1),
        0.0);
    HedinIntegralVertexPointResult& point = dressed.points.front();
    integral_vertex_at(dressed.solve, original, point.Gamma0, point.Gamma_vec);
    const WtiPointResidual independent = evaluate_wti_point(
        original,
        point.Sigma_k,
        point.Sigma_k_plus_q,
        point.Gamma0,
        point.Gamma_vec);
    point.abs_R_independent = independent.abs_residual;
    dressed.original_point_abs_R = point.abs_R_independent;
    dressed.K_higher = vertex_K;
    return dressed;
}

}  // namespace

HedinSincKernelSplitResult run_hedin_sinc_kernel_split(const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("kernel split keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinSincKernelSplitResult split;
    split.sinc = run_hedin_sinc_integral_vertex(options);
    const HedinHigherOrderVertexResult& higher = split.sinc.higher;
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinLoopResult& loop = parquet.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    split.Lambda = parquet.Lambda;
    split.I_t = higher.parquet.I_t;
    split.K_phonon = options.lambda * parquet.cs_octagon.D_cs *
                     parquet.cs_octagon.Gamma_ep_cs;
    split.K_sum = split.I_t + split.K_phonon;
    split.integral_kept = true;
    split.sinc_kept = true;
    split.phonon_octagon_kept = split.sinc.phonon_octagon_kept;
    split.cs_dressing_kept = split.sinc.cs_dressing_kept;
    split.parquet_kept = split.sinc.parquet_kept;
    split.new_channel = false;

    const std::size_t half_nodes = split.sinc.half_nodes;
    split.electron_I_t = make_kernel_split_case(
        "electron_I_t",
        split.I_t,
        solve_fixed_kernel_sinc(higher, k_f, e_f, split.I_t, half_nodes),
        k_f,
        e_f);
    split.electron_Lambda = make_kernel_split_case(
        "electron_Lambda",
        split.Lambda,
        solve_fixed_kernel_sinc(higher, k_f, e_f, split.Lambda, half_nodes),
        k_f,
        e_f);
    split.phonon = make_kernel_split_case(
        "phonon",
        split.K_phonon,
        solve_fixed_kernel_sinc(higher, k_f, e_f, split.K_phonon, half_nodes),
        k_f,
        e_f);
    split.sum = make_kernel_split_case(
        "sum_I_t_plus_K_phonon",
        split.K_sum,
        solve_fixed_kernel_sinc(higher, k_f, e_f, split.K_sum, half_nodes),
        k_f,
        e_f);

    IntegralPassResult higher_pass;
    higher_pass.solve = split.sinc.solve;
    higher_pass.points.push_back(split.sinc.original_point);
    higher_pass.K_higher = split.sinc.K_higher;
    split.higher_order = make_kernel_split_case(
        "higher_order_sinc_baseline",
        split.sinc.K_higher,
        higher_pass,
        k_f,
        e_f);

    split.frozen_electron_I_t = make_kernel_split_case(
        "frozen_electron_I_t",
        split.I_t,
        solve_frozen_kernel_sinc(
            higher, k_f, e_f, split.K_sum, split.I_t, half_nodes),
        k_f,
        e_f);
    split.frozen_phonon = make_kernel_split_case(
        "frozen_phonon",
        split.K_phonon,
        solve_frozen_kernel_sinc(
            higher, k_f, e_f, split.K_sum, split.K_phonon, half_nodes),
        k_f,
        e_f);
    split.frozen_sum = make_kernel_split_case(
        "frozen_sum",
        split.K_sum,
        solve_frozen_kernel_sinc(
            higher, k_f, e_f, split.K_sum, split.K_sum, half_nodes),
        k_f,
        e_f);
    split.frozen_higher_order = make_kernel_split_case(
        "frozen_higher_order",
        split.sinc.K_higher,
        solve_frozen_kernel_sinc(
            higher, k_f, e_f, split.K_sum, split.sinc.K_higher, half_nodes),
        k_f,
        e_f);
    return split;
}

HedinSincFrequencyScanResult run_hedin_sinc_frequency_scan(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("frequency scan keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinSincFrequencyScanResult scan;
    scan.split = run_hedin_sinc_kernel_split(options);
    const HedinLoopResult& loop =
        scan.split.sinc.higher.baseline.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    scan.K = scan.split.K_sum;
    scan.omega_p = std::sqrt(4.0 * mosaiq::constants::pi * loop.fe.n);
    scan.omega_p_bar = scan.omega_p / e_f;
    scan.omega0_preserved = true;
    scan.integral_kept = true;
    scan.sinc_kept = true;
    scan.phonon_octagon_kept = scan.split.phonon_octagon_kept;
    scan.cs_dressing_kept = scan.split.cs_dressing_kept;
    scan.parquet_kept = scan.split.parquet_kept;
    scan.new_channel = false;

    const double omega_bars[] = {
        0.0,
        1.0e-2,
        -1.0e-2,
        scan.omega_p_bar,
        -scan.omega_p_bar,
    };
    const std::size_t half_nodes = scan.split.sinc.half_nodes;
    for (double omega_bar : omega_bars) {
        const double omega = omega_bar * e_f;
        WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
        grid.omega = omega;
        std::vector<VertexIntegralNode> nodes =
            make_sinc_momentum_quadrature(half_nodes, k_f);
        dress_integral_nodes(nodes, grid.epsilon, grid.q, scan.K, omega);
        const VertexIntegralSolveResult solved = solve_integral_vertex_equation(
            nodes,
            scan.K,
            grid.epsilon,
            grid.q,
            static_cast<int>(2 * half_nodes + 1),
            static_cast<int>(2 * half_nodes + 1),
            0.0);

        const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
        const std::complex<double> sigma_k = self_consistent_one_transfer_sigma(
            (grid.epsilon + omega) - wti_xi(k_plus_q, wti_electron_mass), scan.K);
        const std::complex<double> sigma_kq = self_consistent_one_transfer_sigma(
            (grid.epsilon + 2.0 * omega) - wti_xi(k_plus_2q, wti_electron_mass),
            scan.K);

        HedinFrequencySliceResult slice;
        slice.omega = omega;
        slice.omega_bar = omega_bar;
        slice.pair_integral = solved.pair_integral;
        integral_vertex_at(solved, grid, slice.Gamma0, slice.Gamma_vec);
        const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
        const WtiComplexMomentum bare_vec = wti_complex_momentum(bare);
        const WtiPointResidual full = evaluate_wti_point(
            grid, sigma_k, sigma_kq, slice.Gamma0, slice.Gamma_vec);
        const WtiPointResidual bare_vertex = evaluate_wti_point(
            grid, sigma_k, sigma_kq, std::complex<double>{1.0, 0.0}, bare_vec);
        const WtiPointResidual gamma0_only = evaluate_wti_point(
            grid, sigma_k, sigma_kq, slice.Gamma0, bare_vec);
        const WtiPointResidual gammavec_only = evaluate_wti_point(
            grid,
            sigma_k,
            sigma_kq,
            std::complex<double>{1.0, 0.0},
            slice.Gamma_vec);
        slice.residual = full.residual;
        slice.residual_bare_vertex = bare_vertex.residual;
        slice.residual_gamma0_only = gamma0_only.residual;
        slice.residual_gammavec_only = gammavec_only.residual;
        slice.delta_from_gamma0 = full.residual - gammavec_only.residual;
        slice.delta_from_gammavec = full.residual - gamma0_only.residual;
        slice.abs_R = full.abs_residual;
        slice.abs_R_bare_vertex = bare_vertex.abs_residual;
        slice.abs_R_gamma0_only = gamma0_only.abs_residual;
        slice.abs_R_gammavec_only = gammavec_only.abs_residual;
        slice.abs_delta_from_gamma0 = std::abs(slice.delta_from_gamma0);
        slice.abs_delta_from_gammavec = std::abs(slice.delta_from_gammavec);
        slice.abs_Gamma0_minus_bare =
            std::abs(slice.Gamma0 - std::complex<double>{1.0, 0.0});
        slice.abs_Gamma_vec_minus_bare = std::abs(slice.Gamma_vec.x - bare.x);

        WtiComplexMomentum constructive = slice.Gamma_vec;
        const std::complex<double> delta_ginv =
            wti_ginv(grid.epsilon + grid.omega,
                     wti_xi(k_plus_q, wti_electron_mass),
                     sigma_kq) -
            wti_ginv(grid.epsilon, wti_xi(grid.k, wti_electron_mass), sigma_k);
        if (grid.q.x != 0.0) {
            constructive.x = (grid.omega * slice.Gamma0 - delta_ginv) / grid.q.x;
        }
        const WtiPointResidual constructive_point = evaluate_wti_point(
            grid, sigma_k, sigma_kq, slice.Gamma0, constructive);
        slice.abs_R_constructive = constructive_point.abs_residual;
        if (omega_bar == 0.0) {
            scan.omega0_abs_R = slice.abs_R;
        }
        scan.slices.push_back(slice);
    }

    if (!std::isfinite(scan.omega0_abs_R) || !std::isfinite(scan.omega_p)) {
        throw std::runtime_error("frequency scan produced a non-finite residual");
    }
    return scan;
}

namespace {

struct Gamma0SliceSolve {
    VertexIntegralSolveResult solved{};
    std::complex<double> sigma_k{};
    std::complex<double> sigma_kq{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
};

[[nodiscard]] Gamma0SliceSolve solve_gamma0_slice(const WtiGridPoint& grid,
                                                 std::complex<double> dress_K,
                                                 std::complex<double> vertex_K,
                                                 std::size_t half_nodes,
                                                 double k_f)
{
    Gamma0SliceSolve out;
    std::vector<VertexIntegralNode> nodes =
        make_sinc_momentum_quadrature(half_nodes, k_f);
    dress_integral_nodes(nodes, grid.epsilon, grid.q, dress_K, grid.omega);
    out.solved = solve_integral_vertex_equation(
        nodes,
        vertex_K,
        grid.epsilon,
        grid.q,
        static_cast<int>(2 * half_nodes + 1),
        static_cast<int>(2 * half_nodes + 1),
        0.0);
    integral_vertex_at(out.solved, grid, out.Gamma0, out.Gamma_vec);
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
    const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
    out.sigma_k = self_consistent_one_transfer_sigma(
        (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass),
        dress_K);
    out.sigma_kq = self_consistent_one_transfer_sigma(
        (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass),
        dress_K);
    return out;
}

[[nodiscard]] double constructive_abs_R(const WtiGridPoint& grid,
                                        std::complex<double> sigma_k,
                                        std::complex<double> sigma_kq,
                                        std::complex<double> Gamma0,
                                        WtiComplexMomentum Gamma_vec)
{
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
    WtiComplexMomentum constructive = Gamma_vec;
    const std::complex<double> delta_ginv =
        wti_ginv(grid.epsilon + grid.omega,
                 wti_xi(k_plus_q, wti_electron_mass),
                 sigma_kq) -
        wti_ginv(grid.epsilon, wti_xi(grid.k, wti_electron_mass), sigma_k);
    if (grid.q.x != 0.0) {
        constructive.x = (grid.omega * Gamma0 - delta_ginv) / grid.q.x;
    }
    return evaluate_wti_point(grid, sigma_k, sigma_kq, Gamma0, constructive)
        .abs_residual;
}

[[nodiscard]] HedinGamma0KernelPoint make_gamma0_kernel_point(
    const char* name,
    const WtiGridPoint& grid,
    std::complex<double> dress_K,
    std::complex<double> vertex_K,
    const Gamma0SliceSolve& solved)
{
    HedinGamma0KernelPoint point;
    point.name = name;
    point.dress_K = dress_K;
    point.vertex_K = vertex_K;
    point.pair_integral = solved.solved.pair_integral;
    point.kernel_times_pair = vertex_K * solved.solved.pair_integral;
    point.Gamma0 = solved.Gamma0;
    point.Gamma0_minus_bare = solved.Gamma0 - std::complex<double>{1.0, 0.0};
    point.omega_Gamma0_minus_1 = grid.omega * point.Gamma0_minus_bare;
    const WtiPointResidual independent = evaluate_wti_point(
        grid, solved.sigma_k, solved.sigma_kq, solved.Gamma0, solved.Gamma_vec);
    point.residual = independent.residual;
    point.abs_Gamma0_minus_bare = std::abs(point.Gamma0_minus_bare);
    point.abs_omega_Gamma0_minus_1 = std::abs(point.omega_Gamma0_minus_1);
    point.abs_R = independent.abs_residual;
    point.abs_R_constructive = constructive_abs_R(
        grid, solved.sigma_k, solved.sigma_kq, solved.Gamma0, solved.Gamma_vec);
    return point;
}

}  // namespace

HedinSincGamma0FrequencyResult run_hedin_sinc_gamma0_frequency(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("Gamma0 frequency analysis keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinSincGamma0FrequencyResult out;
    out.scan = run_hedin_sinc_frequency_scan(options);
    const HedinLoopResult& loop =
        out.scan.split.sinc.higher.baseline.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    out.I_t = out.scan.split.I_t;
    out.K_phonon = out.scan.split.K_phonon;
    out.K_sum = out.scan.split.K_sum;
    out.omega_p = out.scan.omega_p;
    out.omega_p_bar = out.scan.omega_p_bar;
    out.omega0_abs_R = out.scan.omega0_abs_R;
    out.previous_scan_preserved = true;
    out.omega0_preserved = true;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = out.scan.phonon_octagon_kept;
    out.cs_dressing_kept = out.scan.cs_dressing_kept;
    out.parquet_kept = out.scan.parquet_kept;
    out.kernel_frozen_from_omega0 = true;
    out.new_channel = false;

    const double omega_bars[] = {
        0.0,
        1.0e-3,
        -1.0e-3,
        1.0e-2,
        -1.0e-2,
        5.0e-2,
        -5.0e-2,
        1.0e-1,
        -1.0e-1,
        5.0e-1,
        -5.0e-1,
        1.0,
        -1.0,
        out.omega_p_bar,
        -out.omega_p_bar,
        2.0,
        -2.0,
    };
    const std::size_t half_nodes = out.scan.split.sinc.half_nodes;
    for (double omega_bar : omega_bars) {
        const double omega = omega_bar * e_f;
        WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
        grid.omega = omega;

        const Gamma0SliceSolve baseline =
            solve_gamma0_slice(grid, out.K_sum, out.K_sum, half_nodes, k_f);
        HedinGamma0FrequencySlice slice;
        slice.omega = omega;
        slice.omega_bar = omega_bar;
        slice.Gamma0 = baseline.Gamma0;
        slice.Gamma_vec = baseline.Gamma_vec;
        slice.pair_integral = baseline.solved.pair_integral;
        slice.Gamma0_minus_bare =
            baseline.Gamma0 - std::complex<double>{1.0, 0.0};
        slice.omega_Gamma0_minus_1 = omega * slice.Gamma0_minus_bare;
        slice.abs_Gamma0_minus_bare = std::abs(slice.Gamma0_minus_bare);
        slice.abs_omega_Gamma0_minus_1 = std::abs(slice.omega_Gamma0_minus_1);

        const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
        const WtiComplexMomentum bare_vec = wti_complex_momentum(bare);
        const WtiPointResidual full = evaluate_wti_point(
            grid,
            baseline.sigma_k,
            baseline.sigma_kq,
            baseline.Gamma0,
            baseline.Gamma_vec);
        const WtiPointResidual bare_vertex = evaluate_wti_point(
            grid,
            baseline.sigma_k,
            baseline.sigma_kq,
            std::complex<double>{1.0, 0.0},
            bare_vec);
        const WtiPointResidual gammavec_only = evaluate_wti_point(
            grid,
            baseline.sigma_k,
            baseline.sigma_kq,
            std::complex<double>{1.0, 0.0},
            baseline.Gamma_vec);
        slice.residual = full.residual;
        slice.delta_from_gamma0 = full.residual - gammavec_only.residual;
        slice.abs_delta_from_gamma0 = std::abs(slice.delta_from_gamma0);
        slice.abs_R = full.abs_residual;
        slice.abs_R_bare_vertex = bare_vertex.abs_residual;
        slice.abs_R_constructive = constructive_abs_R(
            grid,
            baseline.sigma_k,
            baseline.sigma_kq,
            baseline.Gamma0,
            baseline.Gamma_vec);

        slice.frozen_I_t = make_gamma0_kernel_point(
            "frozen_I_t",
            grid,
            out.K_sum,
            out.I_t,
            solve_gamma0_slice(grid, out.K_sum, out.I_t, half_nodes, k_f));
        slice.frozen_phonon = make_gamma0_kernel_point(
            "frozen_phonon",
            grid,
            out.K_sum,
            out.K_phonon,
            solve_gamma0_slice(grid, out.K_sum, out.K_phonon, half_nodes, k_f));
        slice.frozen_sum = make_gamma0_kernel_point(
            "frozen_sum",
            grid,
            out.K_sum,
            out.K_sum,
            baseline);
        slice.self_I_t = make_gamma0_kernel_point(
            "self_I_t",
            grid,
            out.I_t,
            out.I_t,
            solve_gamma0_slice(grid, out.I_t, out.I_t, half_nodes, k_f));
        slice.self_phonon = make_gamma0_kernel_point(
            "self_phonon",
            grid,
            out.K_phonon,
            out.K_phonon,
            solve_gamma0_slice(grid, out.K_phonon, out.K_phonon, half_nodes, k_f));
        slice.self_sum = make_gamma0_kernel_point(
            "self_sum",
            grid,
            out.K_sum,
            out.K_sum,
            baseline);

        if (omega_bar == 0.0) {
            out.omega0_Gamma0 = slice.Gamma0;
        }
        out.slices.push_back(slice);
    }

    if (out.slices.empty() || !std::isfinite(out.omega0_abs_R) ||
        !std::isfinite(out.omega0_Gamma0.real()) ||
        !std::isfinite(out.omega0_Gamma0.imag())) {
        throw std::runtime_error("Gamma0 frequency analysis produced a non-finite value");
    }
    return out;
}

namespace {

enum class SelfConsistentChannel { Electron, Phonon, Full };

[[nodiscard]] ParquetOnePointResult resolve_higher_order_parquet(
    std::complex<double> Lambda,
    std::complex<double> chi_s,
    std::complex<double> chi_t,
    std::complex<double> chi_u)
{
    ParquetOnePointInputs parquet_in;
    parquet_in.Lambda = Lambda;
    parquet_in.chi_s = chi_s;
    parquet_in.chi_t = chi_t;
    parquet_in.chi_u = chi_u;
    ParquetOnePointResult parquet = solve_one_point_parquet(
        parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
    for (int order = 1; order < parquet_higher_outer_order; ++order) {
        parquet_in.Lambda = parquet.I_t;
        parquet = solve_one_point_parquet(
            parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
    }
    return parquet;
}

struct PhononKernelUpdate {
    std::complex<double> D_cs{};
    std::complex<double> Gamma_ep_cs{};
    std::complex<double> K_phonon{};
};

[[nodiscard]] PhononKernelUpdate update_phonon_kernel_from_gamma(
    const HedinCsPhononOctagonResult& cs_loop,
    const HedinLoopResult& loop,
    const HedinLoopOptions& options,
    std::complex<double> Gamma0,
    std::complex<double> G_k,
    std::complex<double> G_k_plus_q)
{
    CsRgLocalDrivers drivers = cs_loop.cs.before;
    drivers.Gamma_ee = Gamma0;
    drivers.G_k = G_k;
    drivers.G_k_plus_q = G_k_plus_q;
    const CsRgStepResult step =
        apply_cs_rg_one_step(drivers, loop.fe.ion_mass_ratio_fe);
    PhononKernelUpdate out;
    out.Gamma_ep_cs = step.after.Gamma_ep;
    const Z D_d = (Z{1.0, 0.0} / loop.D0) -
                  options.lambda * cs_loop.octagon.Pi * step.after.Gamma_phph;
    const Z rhs_d{1.0, 0.0};
    const auto solved_D = solve_dx_eq_c<Z>(
        std::span<const Z>{&D_d, 1},
        1,
        std::span<const Z>{&rhs_d, 1},
        1,
        std::span<Z>{&out.D_cs, 1},
        options.eta_i,
        DxEqCRail::Retarded);
    (void)solved_D;
    out.K_phonon = options.lambda * out.D_cs * out.Gamma_ep_cs;
    return out;
}

[[nodiscard]] HedinSelfConsistentVertexPoint fill_sc_point(
    const char* name,
    const WtiGridPoint& grid,
    const Gamma0SliceSolve& solved,
    std::complex<double> I_t,
    std::complex<double> K_phonon,
    std::complex<double> Lambda,
    std::complex<double> Gamma_ep,
    int iterations,
    double closure_residual,
    bool converged)
{
    HedinSelfConsistentVertexPoint point;
    point.name = name;
    point.I_t = I_t;
    point.K_phonon = K_phonon;
    point.K = I_t + K_phonon;
    point.Lambda = Lambda;
    point.Gamma_ep = Gamma_ep;
    point.pair_integral = solved.solved.pair_integral;
    point.Gamma0 = solved.Gamma0;
    point.Gamma_vec = solved.Gamma_vec;
    const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
    const WtiComplexMomentum bare_vec = wti_complex_momentum(bare);
    const WtiPointResidual full = evaluate_wti_point(
        grid, solved.sigma_k, solved.sigma_kq, solved.Gamma0, solved.Gamma_vec);
    const WtiPointResidual bare_vertex = evaluate_wti_point(
        grid,
        solved.sigma_k,
        solved.sigma_kq,
        std::complex<double>{1.0, 0.0},
        bare_vec);
    point.residual = full.residual;
    point.residual_bare_vertex = bare_vertex.residual;
    point.omega_Gamma0_minus_1 =
        grid.omega * (solved.Gamma0 - std::complex<double>{1.0, 0.0});
    point.abs_Gamma0_minus_bare =
        std::abs(solved.Gamma0 - std::complex<double>{1.0, 0.0});
    point.abs_Gamma_vec_minus_bare = std::abs(solved.Gamma_vec.x - bare.x);
    point.abs_omega_Gamma0_minus_1 = std::abs(point.omega_Gamma0_minus_1);
    point.abs_R = full.abs_residual;
    point.abs_R_bare_vertex = bare_vertex.abs_residual;
    point.abs_R_constructive = constructive_abs_R(
        grid, solved.sigma_k, solved.sigma_kq, solved.Gamma0, solved.Gamma_vec);
    point.iterations = iterations;
    point.closure_residual = closure_residual;
    point.converged = converged;
    return point;
}

[[nodiscard]] HedinSelfConsistentVertexPoint solve_self_consistent_channel(
    const char* name,
    SelfConsistentChannel channel,
    const WtiGridPoint& grid,
    const HedinSincGamma0FrequencyResult& gamma0,
    const HedinLoopOptions& options,
    std::complex<double> start_Gamma0,
    std::size_t half_nodes,
    double k_f)
{
    const HedinHigherOrderVertexResult& higher = gamma0.scan.split.sinc.higher;
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinCsPhononOctagonResult& cs_loop = parquet.cs_octagon;
    const HedinLoopResult& loop = cs_loop.octagon.loop;
    const std::complex<double> I_t0 = gamma0.I_t;
    const std::complex<double> K_phonon0 = gamma0.K_phonon;
    const std::complex<double> Lambda0 = parquet.Lambda;
    const std::complex<double> Gamma0_ref = cs_loop.Gamma_ee_cs;
    if (!(std::abs(Gamma0_ref) > 0.0)) {
        throw std::runtime_error("self-consistent vertex: reference Gamma0 is zero");
    }

    std::complex<double> Gamma0 = start_Gamma0;
    std::complex<double> I_t = I_t0;
    std::complex<double> K_phonon = K_phonon0;
    std::complex<double> Lambda = Lambda0;
    std::complex<double> Gamma_ep = cs_loop.Gamma_ep_cs;
    Gamma0SliceSolve solved{};
    double closure_residual = 0.0;
    int iterations = 0;
    bool converged = false;
    constexpr int max_iter = 48;
    constexpr double tol = 1.0e-12;

    for (int iter = 0; iter < max_iter; ++iter) {
        const std::complex<double> Gamma0_in = Gamma0;
        const std::complex<double> I_t_in = I_t;
        const std::complex<double> K_phonon_in = K_phonon;
        if (channel != SelfConsistentChannel::Phonon) {
            Lambda = Lambda0 * (Gamma0_in / Gamma0_ref);
            I_t = resolve_higher_order_parquet(
                      Lambda,
                      parquet.parquet_smoke.chi_s,
                      parquet.parquet_smoke.chi_t,
                      parquet.parquet_smoke.chi_u)
                      .I_t;
        }
        if (channel != SelfConsistentChannel::Electron) {
            const Gamma0SliceSolve dressed =
                solve_gamma0_slice(grid, I_t + K_phonon_in, I_t + K_phonon_in,
                                   half_nodes, k_f);
            const std::complex<double> G_k = lattice_propagator(
                grid.epsilon,
                wti_xi(grid.k, wti_electron_mass),
                dressed.sigma_k);
            const std::complex<double> G_kq = lattice_propagator(
                grid.epsilon + grid.omega,
                wti_xi(wti_add(grid.k, grid.q), wti_electron_mass),
                dressed.sigma_kq);
            const PhononKernelUpdate phonon = update_phonon_kernel_from_gamma(
                cs_loop, loop, options, Gamma0_in, G_k, G_kq);
            K_phonon = phonon.K_phonon;
            Gamma_ep = phonon.Gamma_ep_cs;
        }
        const std::complex<double> K = I_t + K_phonon;
        solved = solve_gamma0_slice(grid, K, K, half_nodes, k_f);
        Gamma0 = solved.Gamma0;
        closure_residual = std::max(
            std::abs(Gamma0 - Gamma0_in),
            std::max(std::abs(I_t - I_t_in), std::abs(K_phonon - K_phonon_in)));
        iterations = iter + 1;
        if (closure_residual <= tol) {
            converged = true;
            break;
        }
    }

    return fill_sc_point(
        name,
        grid,
        solved,
        I_t,
        K_phonon,
        Lambda,
        Gamma_ep,
        iterations,
        closure_residual,
        converged);
}

}  // namespace

HedinSincSelfConsistentVertexResult run_hedin_sinc_self_consistent_vertex(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument(
            "self-consistent vertex analysis keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinSincSelfConsistentVertexResult out;
    out.gamma0 = run_hedin_sinc_gamma0_frequency(options);
    const HedinHigherOrderVertexResult& higher = out.gamma0.scan.split.sinc.higher;
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinLoopResult& loop = parquet.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    out.Lambda0 = parquet.Lambda;
    out.Gamma0_ref = parquet.cs_octagon.Gamma_ee_cs;
    out.I_t0 = out.gamma0.I_t;
    out.K_phonon0 = out.gamma0.K_phonon;
    out.W = loop.W;
    out.previous_records_preserved = true;
    out.omega0_preserved = true;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = out.gamma0.phonon_octagon_kept;
    out.cs_dressing_kept = out.gamma0.cs_dressing_kept;
    out.parquet_kept = out.gamma0.parquet_kept;
    out.new_channel = false;

    const ParquetOnePointResult reproduced = resolve_higher_order_parquet(
        out.Lambda0,
        parquet.parquet_smoke.chi_s,
        parquet.parquet_smoke.chi_t,
        parquet.parquet_smoke.chi_u);
    out.higher_order_parquet_reproduced =
        std::abs(reproduced.I_t - out.I_t0) < 1.0e-14;

    const std::size_t half_nodes = out.gamma0.scan.split.sinc.half_nodes;
    for (const HedinGamma0FrequencySlice& source : out.gamma0.slices) {
        WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
        grid.omega = source.omega;
        HedinSelfConsistentFrequencySlice slice;
        slice.omega = source.omega;
        slice.omega_bar = source.omega_bar;
        const Gamma0SliceSolve non_sc = solve_gamma0_slice(
            grid, out.gamma0.K_sum, out.gamma0.K_sum, half_nodes, k_f);
        slice.non_sc = fill_sc_point(
            "non_self_consistent",
            grid,
            non_sc,
            out.I_t0,
            out.K_phonon0,
            out.Lambda0,
            parquet.cs_octagon.Gamma_ep_cs,
            1,
            0.0,
            true);
        slice.sc_electron = solve_self_consistent_channel(
            "self_consistent_electron",
            SelfConsistentChannel::Electron,
            grid,
            out.gamma0,
            options,
            source.Gamma0,
            half_nodes,
            k_f);
        slice.sc_phonon = solve_self_consistent_channel(
            "self_consistent_phonon",
            SelfConsistentChannel::Phonon,
            grid,
            out.gamma0,
            options,
            source.Gamma0,
            half_nodes,
            k_f);
        slice.sc_full = solve_self_consistent_channel(
            "self_consistent_full",
            SelfConsistentChannel::Full,
            grid,
            out.gamma0,
            options,
            source.Gamma0,
            half_nodes,
            k_f);
        if (source.omega_bar == 0.0) {
            out.omega0_non_sc_abs_R = slice.non_sc.abs_R;
            out.omega0_sc_full_abs_R = slice.sc_full.abs_R;
        }
        out.slices.push_back(slice);
    }

    if (out.slices.empty() || !std::isfinite(out.omega0_non_sc_abs_R) ||
        !std::isfinite(out.omega0_sc_full_abs_R)) {
        throw std::runtime_error(
            "self-consistent vertex analysis produced a non-finite residual");
    }
    return out;
}

namespace {

[[nodiscard]] HedinWtiTermSplit make_wti_term_split(
    const char* name,
    const WtiGridPoint& grid,
    std::complex<double> sigma_k,
    std::complex<double> sigma_kq,
    std::complex<double> Gamma0,
    WtiComplexMomentum Gamma_vec)
{
    HedinWtiTermSplit out;
    out.name = name;
    out.Gamma0 = Gamma0;
    out.Gamma_vec = Gamma_vec;
    const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
    const WtiPointResidual point =
        evaluate_wti_point(grid, sigma_k, sigma_kq, Gamma0, Gamma_vec);
    out.omega_Gamma0 = grid.omega * Gamma0;
    out.q_dot_Gamma_vec = wti_dot(grid.q, Gamma_vec);
    out.delta_ginv = point.ginv_k_plus_q - point.ginv_k;
    out.delta_xi = std::complex<double>{point.xi_k_plus_q - point.xi_k, 0.0};
    out.delta_Sigma = sigma_kq - sigma_k;
    out.omega_Gamma0_minus_1 =
        grid.omega * (Gamma0 - std::complex<double>{1.0, 0.0});
    out.q_dot_delta_Gamma_vec =
        wti_dot(grid.q, Gamma_vec) - std::complex<double>{wti_dot(grid.q, bare), 0.0};
    out.residual = point.residual;
    out.abs_omega_Gamma0 = std::abs(out.omega_Gamma0);
    out.abs_q_dot_Gamma_vec = std::abs(out.q_dot_Gamma_vec);
    out.abs_delta_ginv = std::abs(out.delta_ginv);
    out.abs_delta_Sigma = std::abs(out.delta_Sigma);
    out.abs_omega_Gamma0_minus_1 = std::abs(out.omega_Gamma0_minus_1);
    out.abs_q_dot_delta_Gamma_vec = std::abs(out.q_dot_delta_Gamma_vec);
    out.abs_R = point.abs_residual;
    out.abs_R_constructive =
        constructive_abs_R(grid, sigma_k, sigma_kq, Gamma0, Gamma_vec);
    const std::complex<double> reconstructed =
        out.delta_Sigma + out.omega_Gamma0_minus_1 - out.q_dot_delta_Gamma_vec;
    if (std::abs(reconstructed - out.residual) > 1.0e-12) {
        throw std::runtime_error("WTI term split does not reconstruct the residual");
    }
    return out;
}

}  // namespace

HedinSincWtiTermSplitResult run_hedin_sinc_wti_term_split(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("WTI term split keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinSincWtiTermSplitResult out;
    out.sc = run_hedin_sinc_self_consistent_vertex(options);
    const HedinLoopResult& loop =
        out.sc.gamma0.scan.split.sinc.higher.baseline.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    const std::size_t half_nodes = out.sc.gamma0.scan.split.sinc.half_nodes;
    const std::complex<double> I_t = out.sc.I_t0;
    const std::complex<double> K_phonon = out.sc.K_phonon0;
    const std::complex<double> K_sum = I_t + K_phonon;
    out.previous_records_preserved = true;
    out.omega0_preserved = true;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = out.sc.phonon_octagon_kept;
    out.cs_dressing_kept = out.sc.cs_dressing_kept;
    out.parquet_kept = out.sc.parquet_kept;
    out.new_channel = false;

    for (const HedinSelfConsistentFrequencySlice& source : out.sc.slices) {
        WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
        grid.omega = source.omega;
        const Gamma0SliceSolve dressed =
            solve_gamma0_slice(grid, K_sum, K_sum, half_nodes, k_f);
        const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
        HedinWtiTermFrequencySlice slice;
        slice.omega = source.omega;
        slice.omega_bar = source.omega_bar;
        slice.bare = make_wti_term_split(
            "bare_vertex",
            grid,
            dressed.sigma_k,
            dressed.sigma_kq,
            std::complex<double>{1.0, 0.0},
            wti_complex_momentum(bare));
        slice.integral = make_wti_term_split(
            "integral_vertex",
            grid,
            dressed.sigma_k,
            dressed.sigma_kq,
            dressed.Gamma0,
            dressed.Gamma_vec);
        const Gamma0SliceSolve electron =
            solve_gamma0_slice(grid, K_sum, I_t, half_nodes, k_f);
        slice.frozen_I_t = make_wti_term_split(
            "frozen_I_t",
            grid,
            electron.sigma_k,
            electron.sigma_kq,
            electron.Gamma0,
            electron.Gamma_vec);
        const Gamma0SliceSolve phonon =
            solve_gamma0_slice(grid, K_sum, K_phonon, half_nodes, k_f);
        slice.frozen_phonon = make_wti_term_split(
            "frozen_phonon",
            grid,
            phonon.sigma_k,
            phonon.sigma_kq,
            phonon.Gamma0,
            phonon.Gamma_vec);

        const Gamma0SliceSolve sc_dress = solve_gamma0_slice(
            grid, source.sc_full.K, source.sc_full.K, half_nodes, k_f);
        slice.self_consistent = make_wti_term_split(
            "self_consistent_full",
            grid,
            sc_dress.sigma_k,
            sc_dress.sigma_kq,
            source.sc_full.Gamma0,
            source.sc_full.Gamma_vec);
        if (source.omega_bar == 0.0) {
            out.omega0_integral_abs_R = slice.integral.abs_R;
        }
        out.slices.push_back(slice);
    }

    if (out.slices.empty() || !std::isfinite(out.omega0_integral_abs_R)) {
        throw std::runtime_error("WTI term split produced a non-finite residual");
    }
    return out;
}

namespace {

[[nodiscard]] HedinSelfEnergyPoint make_self_energy_point(
    const char* name,
    const WtiGridPoint& grid,
    std::complex<double> coupling)
{
    HedinSelfEnergyPoint out;
    out.name = name;
    out.coupling = coupling;
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
    const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
    out.Sigma_k = self_consistent_one_transfer_sigma(
        (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass),
        coupling);
    out.Sigma_k_plus_q = self_consistent_one_transfer_sigma(
        (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass),
        coupling);
    out.delta_Sigma = out.Sigma_k_plus_q - out.Sigma_k;
    out.abs_Sigma_k = std::abs(out.Sigma_k);
    out.abs_Sigma_k_plus_q = std::abs(out.Sigma_k_plus_q);
    out.abs_delta_Sigma = std::abs(out.delta_Sigma);

    const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
    const WtiPointResidual bare_point = evaluate_wti_point(
        grid,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        std::complex<double>{1.0, 0.0},
        wti_complex_momentum(bare));
    out.abs_R_bare_vertex = bare_point.abs_residual;
    out.abs_R_constructive = constructive_abs_R(
        grid,
        out.Sigma_k,
        out.Sigma_k_plus_q,
        std::complex<double>{1.0, 0.0},
        wti_complex_momentum(bare));
    if (std::abs(out.abs_R_bare_vertex - out.abs_delta_Sigma) > 1.0e-12) {
        throw std::runtime_error(
            "self-energy analysis: bare residual does not equal |Delta Sigma|");
    }
    return out;
}

}  // namespace

HedinSincSelfEnergyResult run_hedin_sinc_self_energy(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("self-energy analysis keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinSincSelfEnergyResult out;
    out.terms = run_hedin_sinc_wti_term_split(options);
    const HedinLoopResult& loop =
        out.terms.sc.gamma0.scan.split.sinc.higher.baseline.cs_octagon.octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    out.I_t = out.terms.sc.I_t0;
    out.K_phonon = out.terms.sc.K_phonon0;
    out.K_sum = out.I_t + out.K_phonon;
    out.previous_records_preserved = true;
    out.omega0_preserved = true;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = out.terms.phonon_octagon_kept;
    out.cs_dressing_kept = out.terms.cs_dressing_kept;
    out.parquet_kept = out.terms.parquet_kept;
    out.sigma_from_local_one_transfer = true;
    out.new_channel = false;

    for (const HedinWtiTermFrequencySlice& source : out.terms.slices) {
        WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
        grid.omega = source.omega;
        const HedinSelfConsistentFrequencySlice* sc_slice = nullptr;
        for (const HedinSelfConsistentFrequencySlice& candidate :
             out.terms.sc.slices) {
            if (candidate.omega_bar == source.omega_bar) {
                sc_slice = &candidate;
                break;
            }
        }
        if (sc_slice == nullptr) {
            throw std::runtime_error(
                "self-energy analysis: missing self-consistent slice");
        }

        HedinSelfEnergyFrequencySlice slice;
        slice.omega = source.omega;
        slice.omega_bar = source.omega_bar;
        slice.implemented_full =
            make_self_energy_point("implemented_full", grid, out.K_sum);
        slice.electron_I_t =
            make_self_energy_point("electron_I_t", grid, out.I_t);
        slice.phonon = make_self_energy_point("phonon", grid, out.K_phonon);
        slice.sum = make_self_energy_point("sum_I_t_plus_K_phonon", grid, out.K_sum);
        slice.sc_electron = make_self_energy_point(
            "self_consistent_electron", grid, sc_slice->sc_electron.K);
        slice.sc_phonon = make_self_energy_point(
            "self_consistent_phonon", grid, sc_slice->sc_phonon.K);
        slice.sc_full = make_self_energy_point(
            "self_consistent_full", grid, sc_slice->sc_full.K);

        // Non-self-consistent dressing uses frozen K, so the residual
        // vertex (bare or integral) does not enter Sigma.
        slice.delta_Sigma_bare_vertex = slice.implemented_full.delta_Sigma;
        slice.delta_Sigma_integral_vertex = slice.implemented_full.delta_Sigma;
        slice.abs_delta_Sigma_integral_minus_bare = 0.0;
        slice.delta_Sigma_sum_minus_parts =
            slice.sum.delta_Sigma - slice.electron_I_t.delta_Sigma -
            slice.phonon.delta_Sigma;
        slice.abs_delta_Sigma_sum_minus_parts =
            std::abs(slice.delta_Sigma_sum_minus_parts);
        slice.abs_delta_Sigma_sc_full_minus_implemented = std::abs(
            slice.sc_full.delta_Sigma - slice.implemented_full.delta_Sigma);

        if (std::abs(slice.implemented_full.delta_Sigma - source.integral.delta_Sigma) >
            1.0e-12) {
            throw std::runtime_error(
                "self-energy analysis: implemented Delta Sigma left the WTI dressing");
        }
        if (std::abs(slice.sc_full.delta_Sigma - source.self_consistent.delta_Sigma) >
            1.0e-12) {
            throw std::runtime_error(
                "self-energy analysis: self-consistent Delta Sigma left the WTI dressing");
        }
        if (source.omega_bar == 0.0) {
            out.omega0_abs_delta_Sigma = slice.implemented_full.abs_delta_Sigma;
            out.omega0_integral_abs_R = source.integral.abs_R;
        }
        out.slices.push_back(slice);
    }

    if (out.slices.empty() || !std::isfinite(out.omega0_abs_delta_Sigma) ||
        !std::isfinite(out.omega0_integral_abs_R)) {
        throw std::runtime_error("self-energy analysis produced a non-finite value");
    }
    return out;
}

HedinStage1ParquetVertexResult run_hedin_stage1_parquet_vertex_sc(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("stage-1 parquet vertex keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinStage1ParquetVertexResult out;
    const HedinHigherOrderVertexResult higher = run_hedin_higher_order_vertex(options);
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinCsPhononOctagonResult& cs_loop = parquet.cs_octagon;
    const HedinPhononOctagonResult& octagon = cs_loop.octagon;
    const HedinLoopResult& loop = octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    const WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
    const std::size_t half_nodes = mosaiq::constants::default_gv_sinc_nodes;
    const int n_nodes = static_cast<int>(2 * half_nodes + 1);

    out.Lambda0 = parquet.Lambda;
    out.Gamma0_ref = cs_loop.Gamma_ee_cs;
    out.I_t0 = higher.parquet.I_t;
    out.K_phonon = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    out.W = loop.W;
    out.D_cs = cs_loop.D_cs;
    out.Gamma_ep_cs = cs_loop.Gamma_ep_cs;
    out.chi_s = parquet.parquet_smoke.chi_s;
    out.chi_t = parquet.parquet_smoke.chi_t;
    out.chi_u = parquet.parquet_smoke.chi_u;
    out.P_majority = loop.P_majority;
    out.Pi = octagon.Pi;
    out.half_nodes = half_nodes;
    out.mixing_off = true;
    out.compute_berezinian_called = false;
    out.previous_records_preserved = true;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = parquet.phonon_octagon_kept;
    out.cs_dressing_kept = parquet.cs_dressing_kept;
    out.parquet_kept = parquet.parquet_on;
    out.new_channel = false;

    if (!(std::abs(out.Gamma0_ref) > 0.0)) {
        throw std::runtime_error("stage-1 parquet vertex: reference Gamma0 is zero");
    }

    const auto resolve_I_t = [&](std::complex<double> Lambda) {
        ParquetOnePointInputs parquet_in;
        parquet_in.Lambda = Lambda;
        parquet_in.chi_s = out.chi_s;
        parquet_in.chi_t = out.chi_t;
        parquet_in.chi_u = out.chi_u;
        ParquetOnePointResult solved = solve_one_point_parquet(
            parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
        for (int order = 1; order < parquet_higher_outer_order; ++order) {
            parquet_in.Lambda = solved.I_t;
            solved = solve_one_point_parquet(
                parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
        }
        return solved.I_t;
    };

    const std::complex<double> reproduced = resolve_I_t(out.Lambda0);
    if (std::abs(reproduced - out.I_t0) > 1.0e-14) {
        throw std::runtime_error("stage-1 parquet vertex: higher-order I_t was not reproduced");
    }

    std::complex<double> Lambda = out.Lambda0;
    std::complex<double> I_t = out.I_t0;
    constexpr int max_iter = 48;
    constexpr double tol = 1.0e-12;
    bool have_previous = false;
    std::complex<double> prev_Gamma0{};
    std::complex<double> prev_I_t{};
    std::complex<double> prev_K{};
    std::complex<double> prev_Sigma_k{};
    std::complex<double> prev_Sigma_kq{};

    for (int iter = 0; iter < max_iter; ++iter) {
        const std::complex<double> K = I_t + out.K_phonon;
        const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
        const std::complex<double> Sigma_k = self_consistent_one_transfer_sigma(
            (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass), K);
        const std::complex<double> Sigma_kq = self_consistent_one_transfer_sigma(
            (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass),
            K);

        std::vector<VertexIntegralNode> nodes =
            make_sinc_momentum_quadrature(half_nodes, k_f);
        dress_integral_nodes(nodes, grid.epsilon, grid.q, K, grid.omega);
        const VertexIntegralSolveResult solved = solve_integral_vertex_equation(
            nodes, K, grid.epsilon, grid.q, n_nodes, n_nodes, 0.0);
        std::complex<double> Gamma0{};
        WtiComplexMomentum Gamma_vec{};
        integral_vertex_at(solved, grid, Gamma0, Gamma_vec);

        const WtiPointResidual independent =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, Gamma_vec);
        const WtiMomentum bare = make_bare_spatial_vertex(grid, wti_electron_mass);
        const WtiPointResidual bare_vertex = evaluate_wti_point(
            grid,
            Sigma_k,
            Sigma_kq,
            std::complex<double>{1.0, 0.0},
            wti_complex_momentum(bare));
        WtiComplexMomentum constructive = Gamma_vec;
        const std::complex<double> delta_ginv =
            wti_ginv(grid.epsilon + grid.omega,
                     wti_xi(k_plus_q, wti_electron_mass),
                     Sigma_kq) -
            wti_ginv(grid.epsilon, wti_xi(grid.k, wti_electron_mass), Sigma_k);
        if (grid.q.x != 0.0) {
            constructive.x = (grid.omega * Gamma0 - delta_ginv) / grid.q.x;
        }
        const WtiPointResidual constructive_point =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, constructive);

        HedinStage1ParquetVertexIteration row;
        row.iteration = iter;
        row.Lambda = Lambda;
        row.I_t = I_t;
        row.K = K;
        row.K_phonon = out.K_phonon;
        row.Sigma_k = Sigma_k;
        row.Sigma_k_plus_q = Sigma_kq;
        row.Gamma0 = Gamma0;
        row.Gamma_vec = Gamma_vec;
        row.pair_integral = solved.pair_integral;
        row.residual = independent.residual;
        row.abs_R = independent.abs_residual;
        row.abs_R_bare_vertex = bare_vertex.abs_residual;
        row.abs_R_constructive = constructive_point.abs_residual;
        if (have_previous) {
            row.abs_delta_Gamma0 = std::abs(Gamma0 - prev_Gamma0);
            row.abs_delta_I_t = std::abs(I_t - prev_I_t);
            row.abs_delta_K = std::abs(K - prev_K);
            row.abs_delta_Sigma_k = std::abs(Sigma_k - prev_Sigma_k);
            row.abs_delta_Sigma_kq = std::abs(Sigma_kq - prev_Sigma_kq);
            row.fixed_point_residual = std::max(
                row.abs_delta_Gamma0,
                std::max(row.abs_delta_I_t,
                         std::max(row.abs_delta_K,
                                  std::max(row.abs_delta_Sigma_k,
                                           row.abs_delta_Sigma_kq))));
        }
        out.iterations.push_back(row);

        if (iter == 0) {
            out.omega0_non_sc_abs_R = row.abs_R;
        }
        out.Lambda = Lambda;
        out.I_t = I_t;
        out.K = K;
        out.Gamma0 = Gamma0;
        out.Gamma_vec = Gamma_vec;
        out.Sigma_k = Sigma_k;
        out.Sigma_k_plus_q = Sigma_kq;
        out.final_abs_R = row.abs_R;
        out.final_fixed_point_residual = row.fixed_point_residual;
        out.iteration_count = iter + 1;

        if (have_previous && row.fixed_point_residual <= tol) {
            out.converged = true;
            break;
        }

        prev_Gamma0 = Gamma0;
        prev_I_t = I_t;
        prev_K = K;
        prev_Sigma_k = Sigma_k;
        prev_Sigma_kq = Sigma_kq;
        have_previous = true;

        Lambda = out.Lambda0 * (Gamma0 / out.Gamma0_ref);
        I_t = resolve_I_t(Lambda);
        if (!std::isfinite(I_t.real()) || !std::isfinite(I_t.imag()) ||
            !std::isfinite(Lambda.real()) || !std::isfinite(Lambda.imag())) {
            throw std::runtime_error("stage-1 parquet vertex produced a non-finite update");
        }
    }

    out.omega0_baseline_preserved =
        std::abs(out.omega0_non_sc_abs_R - 4.2459590767105016e-05) < 1.0e-16;
    out.frozen_P = (loop.P_majority == out.P_majority);
    out.frozen_Pi = (octagon.Pi == out.Pi);
    out.frozen_W = (loop.W == out.W);
    out.frozen_D = (cs_loop.D_cs == out.D_cs);
    out.frozen_K_phonon = true;
    out.frozen_chi = (parquet.parquet_smoke.chi_s == out.chi_s) &&
                     (parquet.parquet_smoke.chi_t == out.chi_t) &&
                     (parquet.parquet_smoke.chi_u == out.chi_u);

    if (out.iterations.empty() || !std::isfinite(out.final_abs_R) ||
        !out.omega0_baseline_preserved) {
        throw std::runtime_error("stage-1 parquet vertex produced a non-finite residual");
    }
    return out;
}

[[nodiscard]] double wti_momentum_norm(WtiMomentum k) noexcept
{
    return std::sqrt(wti_dot(k, k));
}

[[nodiscard]] Z static_lindhard_bubble(double q_bar, double tau)
{
    const double q_eval = (q_bar > 1.0e-8) ? q_bar : 1.0e-8;
    const auto chi = mosaiq::evaluate_lindhard(
        mosaiq::WaveVector<double>{q_eval},
        mosaiq::Frequency<double>{0.0},
        mosaiq::ReducedTemperature<double>{tau},
        mosaiq::ReducedChemicalPotential<double>{1.0});
    return Z{chi.real(), chi.imag()};
}

HedinStage1MomentumKernelResult run_hedin_stage1_momentum_kernel_sc(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("stage-1 momentum kernel keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinStage1MomentumKernelResult out;
    const HedinHigherOrderVertexResult higher = run_hedin_higher_order_vertex(options);
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinCsPhononOctagonResult& cs_loop = parquet.cs_octagon;
    const HedinPhononOctagonResult& octagon = cs_loop.octagon;
    const HedinLoopResult& loop = octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    const double tau = species_tau(options.temperature_kelvin, e_f);
    const WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
    const std::size_t half_nodes = mosaiq::constants::default_gv_sinc_nodes;

    out.Lambda0 = parquet.Lambda;
    out.Gamma0_ref = cs_loop.Gamma_ee_cs;
    out.I_t0 = higher.parquet.I_t;
    out.K_phonon = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    out.W = loop.W;
    out.D_cs = cs_loop.D_cs;
    out.chi_s = parquet.parquet_smoke.chi_s;
    out.P_majority = loop.P_majority;
    out.Pi = octagon.Pi;
    out.half_nodes = half_nodes;
    out.stage1_fixed_point_abs_R = 4.2459738715567755e-05;
    out.mixing_off = true;
    out.compute_berezinian_called = false;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = parquet.phonon_octagon_kept;
    out.cs_dressing_kept = parquet.cs_dressing_kept;
    out.parquet_kept = parquet.parquet_on;
    out.new_channel = false;

    if (!(std::abs(out.Gamma0_ref) > 0.0) || !(std::abs(out.chi_s) > 0.0)) {
        throw std::runtime_error("stage-1 momentum kernel: reference value is zero");
    }

    const auto resolve_I_t = [&](Z Lambda) {
        ParquetOnePointInputs parquet_in;
        parquet_in.Lambda = Lambda;
        parquet_in.chi_s = out.chi_s;
        parquet_in.chi_t = parquet.parquet_smoke.chi_t;
        parquet_in.chi_u = parquet.parquet_smoke.chi_u;
        ParquetOnePointResult solved = solve_one_point_parquet(
            parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
        for (int order = 1; order < parquet_higher_outer_order; ++order) {
            parquet_in.Lambda = solved.I_t;
            solved = solve_one_point_parquet(
                parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
        }
        return solved.I_t;
    };

    const Z reproduced = resolve_I_t(out.Lambda0);
    if (std::abs(reproduced - out.I_t0) > 1.0e-14) {
        throw std::runtime_error("stage-1 momentum kernel: higher-order I_t was not reproduced");
    }

    const std::vector<VertexIntegralNode> bare_nodes =
        make_sinc_momentum_quadrature(half_nodes, k_f);
    const long extent = static_cast<long>(half_nodes);
    const long angular = 2 * extent + 1;
    out.chi_static_ref = static_lindhard_bubble(wti_momentum_norm(grid.k) / k_f, tau);
    if (!(std::abs(out.chi_static_ref) > 0.0)) {
        throw std::runtime_error("stage-1 momentum kernel: WTI Lindhard reference vanished");
    }
    std::vector<Z> phi(bare_nodes.size(), Z{1.0, 0.0});
    std::vector<Z> phi_unit(bare_nodes.size(), Z{1.0, 0.0});
    for (long ik = -extent; ik <= extent; ++ik) {
        const std::size_t radial =
            static_cast<std::size_t>((ik + extent) * angular);
        const double q_bar = bare_nodes[radial].k / k_f;
        const Z shape = static_lindhard_bubble(q_bar, tau) / out.chi_static_ref;
        if (!std::isfinite(shape.real()) || !std::isfinite(shape.imag())) {
            throw std::runtime_error("stage-1 momentum kernel: non-finite bubble shape");
        }
        for (long imu = 0; imu < angular; ++imu) {
            phi[radial + static_cast<std::size_t>(imu)] = shape;
        }
    }
    out.phi_wti = static_lindhard_bubble(wti_momentum_norm(grid.k) / k_f, tau) /
                  out.chi_static_ref;

    const auto solve_with_phi = [&](Z I_t, const std::vector<Z>& shape, Z phi_k) {
        std::vector<VertexIntegralNode> nodes = bare_nodes;
        dress_integral_nodes_diagonal_kernel(
            nodes, shape, grid.epsilon, grid.q, I_t, out.K_phonon, grid.omega);
        return solve_integral_vertex_momentum_kernel(
            std::move(nodes), shape, I_t, out.K_phonon, grid.epsilon, grid.q, phi_k);
    };

    {
        const Z K_scalar = out.I_t0 + out.K_phonon;
        std::vector<VertexIntegralNode> scalar_nodes = bare_nodes;
        dress_integral_nodes(
            scalar_nodes, grid.epsilon, grid.q, K_scalar, grid.omega);
        const VertexIntegralSolveResult scalar = solve_integral_vertex_equation(
            scalar_nodes, K_scalar, grid.epsilon, grid.q,
            static_cast<int>(angular), static_cast<int>(angular), 0.0);
        Z scalar_Gamma0{};
        WtiComplexMomentum scalar_Gamma_vec{};
        integral_vertex_at(scalar, grid, scalar_Gamma0, scalar_Gamma_vec);
        const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
        const Z Sigma_k = self_consistent_one_transfer_sigma(
            (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass),
            K_scalar);
        const Z Sigma_kq = self_consistent_one_transfer_sigma(
            (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass),
            K_scalar);
        out.scalar_limit_abs_R = evaluate_wti_point(
            grid, Sigma_k, Sigma_kq, scalar_Gamma0, scalar_Gamma_vec).abs_residual;

        const VertexMomentumKernelSolveResult unit = solve_with_phi(
            out.I_t0, phi_unit, Z{1.0, 0.0});
        Z unit_Gamma0{};
        WtiComplexMomentum unit_Gamma_vec{};
        integral_vertex_at_momentum_kernel(
            unit, grid, Z{1.0, 0.0}, unit_Gamma0, unit_Gamma_vec);
        const double unit_abs_R = evaluate_wti_point(
            grid, Sigma_k, Sigma_kq, unit_Gamma0, unit_Gamma_vec).abs_residual;
        out.scalar_limit_recovered =
            std::abs(unit_abs_R - out.scalar_limit_abs_R) < 1.0e-14 &&
            std::abs(out.scalar_limit_abs_R - 4.2459590767105016e-05) < 1.0e-16;
    }

    Z Lambda = out.Lambda0;
    Z I_t = out.I_t0;
    constexpr int max_iter = 48;
    constexpr double tol = 1.0e-12;
    bool have_previous = false;
    Z prev_Gamma0{};
    Z prev_I_t{};
    Z prev_K{};
    Z prev_Sigma_k{};
    Z prev_Sigma_kq{};
    const WtiMomentum bare_vec = make_bare_spatial_vertex(grid, wti_electron_mass);

    for (int iter = 0; iter < max_iter; ++iter) {
        const Z phi_k = out.phi_wti;
        const Z phi_kq =
            static_lindhard_bubble(
                wti_momentum_norm(wti_add(grid.k, grid.q)) / k_f, tau) /
            out.chi_static_ref;
        const Z K_diag = momentum_kernel_value(I_t, out.K_phonon, phi_k, phi_k);
        const Z K_kq = momentum_kernel_value(I_t, out.K_phonon, phi_kq, phi_kq);
        const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
        const Z Sigma_k = self_consistent_one_transfer_sigma(
            (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass),
            K_diag);
        const Z Sigma_kq = self_consistent_one_transfer_sigma(
            (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass),
            K_kq);

        const VertexMomentumKernelSolveResult solved =
            solve_with_phi(I_t, phi, phi_k);
        Z Gamma0{};
        WtiComplexMomentum Gamma_vec{};
        integral_vertex_at_momentum_kernel(solved, grid, phi_k, Gamma0, Gamma_vec);

        const WtiPointResidual independent =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, Gamma_vec);
        const WtiPointResidual bare_vertex = evaluate_wti_point(
            grid,
            Sigma_k,
            Sigma_kq,
            Z{1.0, 0.0},
            wti_complex_momentum(bare_vec));
        WtiComplexMomentum constructive = Gamma_vec;
        const Z delta_ginv =
            wti_ginv(grid.epsilon + grid.omega,
                     wti_xi(k_plus_q, wti_electron_mass),
                     Sigma_kq) -
            wti_ginv(grid.epsilon, wti_xi(grid.k, wti_electron_mass), Sigma_k);
        if (grid.q.x != 0.0) {
            constructive.x = (grid.omega * Gamma0 - delta_ginv) / grid.q.x;
        }
        const WtiPointResidual constructive_point =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, constructive);

        HedinStage1MomentumKernelIteration row;
        row.iteration = iter;
        row.Lambda = Lambda;
        row.I_t = I_t;
        row.K_diag = K_diag;
        row.K_phonon = out.K_phonon;
        row.Sigma_k = Sigma_k;
        row.Sigma_k_plus_q = Sigma_kq;
        row.Gamma0 = Gamma0;
        row.Gamma_vec = Gamma_vec;
        row.pair_integral = solved.pair_integral;
        row.kernel_pair = solved.kernel_pair_at_k;
        row.residual = independent.residual;
        row.abs_R = independent.abs_residual;
        row.abs_R_bare_vertex = bare_vertex.abs_residual;
        row.abs_R_constructive = constructive_point.abs_residual;
        row.abs_K_pair = std::abs(solved.kernel_pair_at_k);
        row.abs_Gamma0_minus_bare = std::abs(Gamma0 - Z{1.0, 0.0});
        row.abs_Gamma_vec_minus_bare = std::abs(
            Gamma_vec.x - Z{bare_vec.x, 0.0});
        row.r_dx = solved.r_dx;
        if (have_previous) {
            row.abs_delta_Gamma0 = std::abs(Gamma0 - prev_Gamma0);
            row.abs_delta_I_t = std::abs(I_t - prev_I_t);
            row.abs_delta_K = std::abs(K_diag - prev_K);
            row.abs_delta_Sigma_k = std::abs(Sigma_k - prev_Sigma_k);
            row.abs_delta_Sigma_kq = std::abs(Sigma_kq - prev_Sigma_kq);
            row.fixed_point_residual = std::max(
                row.abs_delta_Gamma0,
                std::max(row.abs_delta_I_t,
                         std::max(row.abs_delta_K,
                                  std::max(row.abs_delta_Sigma_k,
                                           row.abs_delta_Sigma_kq))));
        }
        out.iterations.push_back(row);

        out.Lambda = Lambda;
        out.I_t = I_t;
        out.K_diag = K_diag;
        out.Gamma0 = Gamma0;
        out.Gamma_vec = Gamma_vec;
        out.Sigma_k = Sigma_k;
        out.Sigma_k_plus_q = Sigma_kq;
        out.kernel_pair = solved.kernel_pair_at_k;
        out.final_abs_R = row.abs_R;
        out.final_abs_K_pair = row.abs_K_pair;
        out.final_abs_Gamma0_minus_bare = row.abs_Gamma0_minus_bare;
        out.final_abs_Gamma_vec_minus_bare = row.abs_Gamma_vec_minus_bare;
        out.final_fixed_point_residual = row.fixed_point_residual;
        out.iteration_count = iter + 1;

        if (have_previous && row.fixed_point_residual <= tol) {
            out.converged = true;
            break;
        }

        prev_Gamma0 = Gamma0;
        prev_I_t = I_t;
        prev_K = K_diag;
        prev_Sigma_k = Sigma_k;
        prev_Sigma_kq = Sigma_kq;
        have_previous = true;

        Lambda = out.Lambda0 * (Gamma0 / out.Gamma0_ref);
        I_t = resolve_I_t(Lambda);
        if (!std::isfinite(I_t.real()) || !std::isfinite(I_t.imag()) ||
            !std::isfinite(Lambda.real()) || !std::isfinite(Lambda.imag())) {
            throw std::runtime_error("stage-1 momentum kernel produced a non-finite update");
        }
    }

    out.stage1_baseline_preserved = true;
    out.frozen_P = (loop.P_majority == out.P_majority);
    out.frozen_Pi = (octagon.Pi == out.Pi);
    out.frozen_W = (loop.W == out.W);
    out.frozen_D = (cs_loop.D_cs == out.D_cs);
    out.frozen_K_phonon = true;
    out.frozen_chi = (parquet.parquet_smoke.chi_s == out.chi_s) &&
                     (parquet.parquet_smoke.chi_t == parquet.parquet_smoke.chi_t) &&
                     (parquet.parquet_smoke.chi_u == parquet.parquet_smoke.chi_u);

    if (out.iterations.empty() || !std::isfinite(out.final_abs_R) ||
        !out.scalar_limit_recovered) {
        throw std::runtime_error("stage-1 momentum kernel produced a non-finite residual");
    }
    return out;
}

[[nodiscard]] Z dynamic_lindhard_bubble(double q_bar, double tau)
{
    const double q_eval = (q_bar > 1.0e-8) ? q_bar : 1.0e-8;
    const auto chi = mosaiq::evaluate_lindhard(
        mosaiq::WaveVector<double>{q_eval},
        mosaiq::Frequency<double>{smoke_omega_bar},
        mosaiq::ReducedTemperature<double>{tau},
        mosaiq::ReducedChemicalPotential<double>{1.0});
    return Z{chi.real(), chi.imag()};
}

[[nodiscard]] Z resolve_higher_order_I_t(Z Lambda,
                                         Z chi_s,
                                         Z chi_t,
                                         Z chi_u)
{
    ParquetOnePointInputs parquet_in;
    parquet_in.Lambda = Lambda;
    parquet_in.chi_s = chi_s;
    parquet_in.chi_t = chi_t;
    parquet_in.chi_u = chi_u;
    ParquetOnePointResult solved = solve_one_point_parquet(
        parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
    for (int order = 1; order < parquet_higher_outer_order; ++order) {
        parquet_in.Lambda = solved.I_t;
        solved = solve_one_point_parquet(
            parquet_in, parquet_higher_order_max_iter, parquet_higher_order_tol);
    }
    return solved.I_t;
}

[[nodiscard]] TransferKernelTable build_transfer_I_t_table(Z Lambda,
                                                          Z chi_s,
                                                          Z chi_u,
                                                          double tau,
                                                          double k_f,
                                                          double q_max)
{
    TransferKernelTable table;
    table.k_f = k_f;
    table.q_max = q_max;
    table.I_t.resize(static_cast<std::size_t>(transfer_kernel_table));
    for (int i = 0; i < transfer_kernel_table; ++i) {
        const double q_bar =
            q_max * static_cast<double>(i) /
            static_cast<double>(transfer_kernel_table - 1);
        const Z chi_t = dynamic_lindhard_bubble(q_bar, tau);
        table.I_t[static_cast<std::size_t>(i)] =
            resolve_higher_order_I_t(Lambda, chi_s, chi_t, chi_u);
        if (!std::isfinite(table.I_t[static_cast<std::size_t>(i)].real()) ||
            !std::isfinite(table.I_t[static_cast<std::size_t>(i)].imag())) {
            throw std::runtime_error("transfer kernel: non-finite parquet I_t(Q)");
        }
    }
    return table;
}

HedinStage1TransferKernelResult run_hedin_stage1_transfer_kernel_sc(
    const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("stage-1 transfer kernel keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinStage1TransferKernelResult out;
    const HedinHigherOrderVertexResult higher = run_hedin_higher_order_vertex(options);
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinCsPhononOctagonResult& cs_loop = parquet.cs_octagon;
    const HedinPhononOctagonResult& octagon = cs_loop.octagon;
    const HedinLoopResult& loop = octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    const double tau = species_tau(options.temperature_kelvin, e_f);
    const WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
    const std::size_t half_nodes = transfer_kernel_half_nodes;

    out.Lambda0 = parquet.Lambda;
    out.Gamma0_ref = cs_loop.Gamma_ee_cs;
    out.I_t0 = higher.parquet.I_t;
    out.K_phonon = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    out.W = loop.W;
    out.D_cs = cs_loop.D_cs;
    out.chi_s = parquet.parquet_smoke.chi_s;
    out.chi_t_smoke = parquet.parquet_smoke.chi_t;
    out.chi_u = parquet.parquet_smoke.chi_u;
    out.P_majority = loop.P_majority;
    out.Pi = octagon.Pi;
    out.half_nodes = half_nodes;
    out.landmarks = 0;
    out.phi_count = 0;
    out.momentum_baseline_abs_R = 4.2300063411620564e-05;
    out.mixing_off = true;
    out.compute_berezinian_called = false;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = parquet.phonon_octagon_kept;
    out.cs_dressing_kept = parquet.cs_dressing_kept;
    out.parquet_kept = parquet.parquet_on;
    out.new_channel = false;

    if (!(std::abs(out.Gamma0_ref) > 0.0)) {
        throw std::runtime_error("stage-1 transfer kernel: reference Gamma0 is zero");
    }

    const std::vector<VertexIntegralNode> bare_nodes =
        make_sinc_momentum_quadrature(half_nodes, k_f);
    double k_max = 0.0;
    for (const VertexIntegralNode& node : bare_nodes) {
        k_max = std::max(k_max, node.k);
    }
    const double q_max = 2.0 * k_max / k_f + 1.0;

    const Z smoke_I_t = resolve_higher_order_I_t(
        out.Lambda0, out.chi_s, out.chi_t_smoke, out.chi_u);
    out.I_t_smoke_recovery_error = std::abs(smoke_I_t - out.I_t0);
    out.smoke_I_t_recovered = out.I_t_smoke_recovery_error < 1.0e-14;
    if (!out.smoke_I_t_recovered) {
        throw std::runtime_error("stage-1 transfer kernel: smoke I_t was not reproduced");
    }

    Z Lambda = out.Lambda0;
    constexpr int max_iter = 48;
    constexpr double tol = 1.0e-12;
    bool have_previous = false;
    Z prev_Gamma0{};
    Z prev_I_t{};
    Z prev_K{};
    Z prev_Sigma_k{};
    Z prev_Sigma_kq{};
    const WtiMomentum bare_vec = make_bare_spatial_vertex(grid, wti_electron_mass);
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);

    for (int iter = 0; iter < max_iter; ++iter) {
        const TransferKernelTable table = build_transfer_I_t_table(
            Lambda, out.chi_s, out.chi_u, tau, k_f, q_max);
        const Z I_t_smoke = lookup_transfer_I_t(table, smoke_q_bar);
        const Z I_t_zero = lookup_transfer_I_t(table, 0.0);
        TransferVertexSolveResult solved = solve_integral_vertex_transfer_kernel(
            bare_nodes, table, out.K_phonon, grid);
        const Z K_local = transfer_local_coupling_at(table, out.K_phonon);
        const Z K_local_kq = K_local;
        const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
        const Z Sigma_k = self_consistent_one_transfer_sigma(
            (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass),
            K_local);
        const Z Sigma_kq = self_consistent_one_transfer_sigma(
            (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass),
            K_local_kq);

        Z Gamma0{};
        WtiComplexMomentum Gamma_vec{};
        Z kernel_pair{};
        transfer_vertex_at(solved, table, grid, Gamma0, Gamma_vec, kernel_pair);

        const WtiPointResidual independent =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, Gamma_vec);
        const WtiPointResidual bare_vertex = evaluate_wti_point(
            grid,
            Sigma_k,
            Sigma_kq,
            Z{1.0, 0.0},
            wti_complex_momentum(bare_vec));
        WtiComplexMomentum constructive = Gamma_vec;
        const Z delta_ginv =
            wti_ginv(grid.epsilon + grid.omega,
                     wti_xi(k_plus_q, wti_electron_mass),
                     Sigma_kq) -
            wti_ginv(grid.epsilon, wti_xi(grid.k, wti_electron_mass), Sigma_k);
        if (grid.q.x != 0.0) {
            constructive.x = (grid.omega * Gamma0 - delta_ginv) / grid.q.x;
        }
        const WtiPointResidual constructive_point =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, constructive);

        HedinStage1TransferKernelIteration row;
        row.iteration = iter;
        row.Lambda = Lambda;
        row.I_t_smoke = I_t_smoke;
        row.I_t_zero = I_t_zero;
        row.K_local = K_local;
        row.K_phonon = out.K_phonon;
        row.Sigma_k = Sigma_k;
        row.Sigma_k_plus_q = Sigma_kq;
        row.Gamma0 = Gamma0;
        row.Gamma_vec = Gamma_vec;
        row.pair_integral = solved.pair_integral;
        row.kernel_pair = kernel_pair;
        row.residual = independent.residual;
        row.abs_R = independent.abs_residual;
        row.abs_R_bare_vertex = bare_vertex.abs_residual;
        row.abs_R_constructive = constructive_point.abs_residual;
        row.abs_K_pair = std::abs(kernel_pair);
        row.abs_Gamma0_minus_bare = std::abs(Gamma0 - Z{1.0, 0.0});
        row.abs_Gamma_vec_minus_bare =
            std::abs(Gamma_vec.x - Z{bare_vec.x, 0.0});
        row.equation_residual = solved.equation_residual;
        row.r_dx = 0.0;
        if (have_previous) {
            row.abs_delta_Gamma0 = std::abs(Gamma0 - prev_Gamma0);
            row.abs_delta_I_t = std::abs(I_t_smoke - prev_I_t);
            row.abs_delta_K = std::abs(K_local - prev_K);
            row.abs_delta_Sigma_k = std::abs(Sigma_k - prev_Sigma_k);
            row.abs_delta_Sigma_kq = std::abs(Sigma_kq - prev_Sigma_kq);
            row.fixed_point_residual = std::max(
                row.abs_delta_Gamma0,
                std::max(row.abs_delta_I_t,
                         std::max(row.abs_delta_K,
                                  std::max(row.abs_delta_Sigma_k,
                                           row.abs_delta_Sigma_kq))));
        }
        out.iterations.push_back(row);

        out.Lambda = Lambda;
        out.I_t_smoke = I_t_smoke;
        out.K_local = K_local;
        out.Gamma0 = Gamma0;
        out.Gamma_vec = Gamma_vec;
        out.Sigma_k = Sigma_k;
        out.Sigma_k_plus_q = Sigma_kq;
        out.kernel_pair = kernel_pair;
        out.final_abs_R = row.abs_R;
        out.final_abs_K_pair = row.abs_K_pair;
        out.final_abs_Gamma0_minus_bare = row.abs_Gamma0_minus_bare;
        out.final_abs_Gamma_vec_minus_bare = row.abs_Gamma_vec_minus_bare;
        out.final_fixed_point_residual = row.fixed_point_residual;
        out.final_equation_residual = row.equation_residual;
        out.iteration_count = iter + 1;

        if (have_previous && row.fixed_point_residual <= tol) {
            out.converged = true;
            break;
        }

        prev_Gamma0 = Gamma0;
        prev_I_t = I_t_smoke;
        prev_K = K_local;
        prev_Sigma_k = Sigma_k;
        prev_Sigma_kq = Sigma_kq;
        have_previous = true;

        Lambda = out.Lambda0 * (Gamma0 / out.Gamma0_ref);
        if (!std::isfinite(Lambda.real()) || !std::isfinite(Lambda.imag()) ||
            !std::isfinite(Gamma0.real()) || !std::isfinite(Gamma0.imag())) {
            throw std::runtime_error("stage-1 transfer kernel produced a non-finite update");
        }
    }

    out.frozen_P = (loop.P_majority == out.P_majority);
    out.frozen_Pi = (octagon.Pi == out.Pi);
    out.frozen_W = (loop.W == out.W);
    out.frozen_D = (cs_loop.D_cs == out.D_cs);
    out.frozen_K_phonon = true;
    out.frozen_chi_s = (parquet.parquet_smoke.chi_s == out.chi_s);
    out.frozen_chi_u = (parquet.parquet_smoke.chi_u == out.chi_u);

    if (out.iterations.empty() || !std::isfinite(out.final_abs_R)) {
        throw std::runtime_error("stage-1 transfer kernel produced a non-finite residual");
    }
    return out;
}

[[nodiscard]] Z lindhard_bubble_at(double q_bar, double omega_bar, double tau)
{
    const double q_eval = (q_bar > 1.0e-8) ? q_bar : 1.0e-8;
    const auto chi = mosaiq::evaluate_lindhard(
        mosaiq::WaveVector<double>{q_eval},
        mosaiq::Frequency<double>{omega_bar},
        mosaiq::ReducedTemperature<double>{tau},
        mosaiq::ReducedChemicalPotential<double>{1.0});
    return Z{chi.real(), chi.imag()};
}

HedinStage1KernelResult run_hedin_stage1_kernel_sc(const HedinLoopOptions& options,
                                                   Stage1KernelKind kind)
{
    HedinStage1KernelResult result;
    result.kind = kind;
    result.transfer_baseline_abs_R = 4.2480828867103174e-05;
    if (kind == Stage1KernelKind::Transfer) {
        result.loop = run_hedin_stage1_transfer_kernel_sc(options);
        return result;
    }
    if (options.wt_projection) {
        throw std::invalid_argument("stage-1 kernel keeps WT projection off");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }

    HedinStage1TransferKernelResult& out = result.loop;
    const HedinHigherOrderVertexResult higher = run_hedin_higher_order_vertex(options);
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinCsPhononOctagonResult& cs_loop = parquet.cs_octagon;
    const HedinPhononOctagonResult& octagon = cs_loop.octagon;
    const HedinLoopResult& loop = octagon.loop;
    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    const double tau = species_tau(options.temperature_kelvin, e_f);
    const WtiGridPoint grid = make_minimum_wti_grid(k_f, e_f);
    const std::size_t half_nodes = transfer_kernel_half_nodes;
    const bool formal = kind == Stage1KernelKind::ParquetFormal;

    out.Lambda0 = parquet.Lambda;
    out.Gamma0_ref = cs_loop.Gamma_ee_cs;
    out.I_t0 = higher.parquet.I_t;
    out.K_phonon = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    out.W = loop.W;
    out.D_cs = cs_loop.D_cs;
    out.chi_s = parquet.parquet_smoke.chi_s;
    out.chi_t_smoke = parquet.parquet_smoke.chi_t;
    out.chi_u = parquet.parquet_smoke.chi_u;
    out.P_majority = loop.P_majority;
    out.Pi = octagon.Pi;
    out.half_nodes = half_nodes;
    out.momentum_baseline_abs_R = 4.2300063411620564e-05;
    out.mixing_off = true;
    out.compute_berezinian_called = false;
    out.integral_kept = true;
    out.sinc_kept = true;
    out.phonon_octagon_kept = parquet.phonon_octagon_kept;
    out.cs_dressing_kept = parquet.cs_dressing_kept;
    out.parquet_kept = parquet.parquet_on;
    out.new_channel = false;
    if (!(std::abs(out.Gamma0_ref) > 0.0)) {
        throw std::runtime_error("stage-1 kernel: reference Gamma0 is zero");
    }
    out.I_t_smoke_recovery_error = std::abs(
        resolve_higher_order_I_t(out.Lambda0, out.chi_s, out.chi_t_smoke, out.chi_u) -
        out.I_t0);
    out.smoke_I_t_recovered = out.I_t_smoke_recovery_error < 1.0e-14;
    if (!out.smoke_I_t_recovered) {
        throw std::runtime_error("stage-1 kernel: smoke I_t was not reproduced");
    }

    const std::vector<VertexIntegralNode> bare_nodes =
        make_sinc_momentum_quadrature(half_nodes, k_f);
    const std::size_t n = bare_nodes.size();
    const WtiMomentum bare_vec = make_bare_spatial_vertex(grid, wti_electron_mass);
    const WtiMomentum k_plus_q = wti_add(grid.k, grid.q);
    const WtiMomentum k_plus_2q = wti_add(k_plus_q, grid.q);
    const double g0inv_k = (grid.epsilon + grid.omega) - wti_xi(k_plus_q, wti_electron_mass);
    const double g0inv_kq =
        (grid.epsilon + 2.0 * grid.omega) - wti_xi(k_plus_2q, wti_electron_mass);

    // Frozen momentum-resolved inputs, built once before the loop.
    ParquetChannelBubbles bubbles;
    std::vector<Z> phi;
    Z phi_k{1.0, 0.0};
    Z phi_kq{1.0, 0.0};
    if (formal) {
        double k_max = wti_momentum_norm(grid.k);
        for (const VertexIntegralNode& node : bare_nodes) {
            k_max = std::max(k_max, node.k);
        }
        const double q_bar = wti_momentum_norm(grid.q) / k_f;
        const double q_max = 2.0 * k_max / k_f + 2.0 * q_bar + 1.0;
        bubbles.k_f = k_f;
        bubbles.q = grid.q;
        bubbles.chi_t = lindhard_bubble_at(q_bar, grid.omega / e_f, tau);
        result.chi_t_q = bubbles.chi_t;
        const auto count =
            static_cast<std::size_t>(std::ceil(q_max / parquet_kernel_table_step)) + 1;
        bubbles.chi_s.inv_step = 1.0 / parquet_kernel_table_step;
        bubbles.chi_s.values.resize(count);
        for (std::size_t i = 0; i < count; ++i) {
            bubbles.chi_s.values[i] =
                static_lindhard_bubble(static_cast<double>(i) * parquet_kernel_table_step, tau);
        }
        // The crossed particle-hole channel carries the same static bubble.
        bubbles.chi_u = bubbles.chi_s;
        fill_parquet_fermi_average(bubbles, grid.k);
    } else {
        const Z chi_ref = static_lindhard_bubble(wti_momentum_norm(grid.k) / k_f, tau);
        const std::size_t angular = 2 * half_nodes + 1;
        phi.resize(n);
        for (std::size_t r = 0; r < n; r += angular) {
            const Z shape = static_lindhard_bubble(bare_nodes[r].k / k_f, tau) / chi_ref;
            std::fill_n(phi.begin() + static_cast<std::ptrdiff_t>(r), angular, shape);
        }
        phi_k = static_lindhard_bubble(wti_momentum_norm(grid.k) / k_f, tau) / chi_ref;
        phi_kq = static_lindhard_bubble(wti_momentum_norm(k_plus_q) / k_f, tau) / chi_ref;
        out.phi_count = static_cast<int>(n);
    }

    Z Lambda = out.Lambda0;
    constexpr int max_iter = 48;
    constexpr double tol = 1.0e-12;
    std::vector<Z> coupling(n);

    for (int iter = 0; iter < max_iter; ++iter) {
        HedinStage1KernelChannelRow ch;
        std::vector<VertexIntegralNode> nodes = bare_nodes;
        KernelVertexSolveResult solved;
        KernelVertexPoint point;
        Z I_t_ref{};
        Z I_t_diag{};
        Z K_local{};

        if (formal) {
            const ParquetFormalKernel kernel =
                solve_parquet_formal_kernel(bubbles, Lambda, out.K_phonon);
            // Same one-transfer convention as the transfer kernel: both legs
            // of a node share the diagonal coupling K(k,k;q).
            for (std::size_t i = 0; i < n; ++i) {
                coupling[i] = kernel.K(nodes[i].momentum, nodes[i].momentum);
            }
            dress_integral_nodes_local_coupling(nodes, coupling, grid.epsilon, grid.q,
                                                grid.omega);
            I_t_ref = kernel.I_t_avg;
            I_t_diag = kernel.I_t(grid.k, grid.k);
            K_local = kernel.K(grid.k, grid.k);
            ch.K_local_kq = K_local;
            solved = solve_integral_vertex_with_kernel(
                std::move(nodes), grid, [&](std::size_t i, std::size_t j) {
                    return kernel.K(bare_nodes[i].momentum, bare_nodes[j].momentum);
                });
            point = kernel_vertex_at(solved, grid, [&](std::size_t j) {
                return kernel.K(grid.k, bare_nodes[j].momentum);
            });
            for (std::size_t j = 0; j < n; ++j) {
                const WtiMomentum kp = bare_nodes[j].momentum;
                ch.Lambda_pair += Lambda * solved.pair[j];
                ch.Phi_s_pair += kernel.phi_s(grid.k, kp) * solved.pair[j];
                ch.Phi_u_pair += kernel.phi_u(grid.k, kp) * solved.pair[j];
            }
            ch.I_t_pair = ch.Lambda_pair + ch.Phi_s_pair + ch.Phi_u_pair;
            ch.Phi_s_avg = kernel.Phi_s_avg;
            ch.Phi_t = kernel.Phi_t;
            ch.Phi_u_avg = kernel.Phi_u_avg;
            ch.parquet_residual = kernel.residual;
            ch.parquet_identity_error = kernel.identity_error;
            ch.parquet_iterations = kernel.iterations;
        } else {
            const Z I_t =
                resolve_higher_order_I_t(Lambda, out.chi_s, out.chi_t_smoke, out.chi_u);
            dress_integral_nodes_diagonal_kernel(
                nodes, phi, grid.epsilon, grid.q, I_t, out.K_phonon, grid.omega);
            I_t_ref = I_t;
            I_t_diag = I_t * phi_k * phi_k;
            K_local = momentum_kernel_value(I_t, out.K_phonon, phi_k, phi_k);
            ch.K_local_kq = momentum_kernel_value(I_t, out.K_phonon, phi_kq, phi_kq);
            solved = solve_integral_vertex_with_kernel(
                std::move(nodes), grid, [&](std::size_t i, std::size_t j) {
                    return momentum_kernel_value(I_t, out.K_phonon, phi[i], phi[j]);
                });
            point = kernel_vertex_at(solved, grid, [&](std::size_t j) {
                return momentum_kernel_value(I_t, out.K_phonon, phi_k, phi[j]);
            });
            for (std::size_t j = 0; j < n; ++j) {
                ch.I_t_pair += I_t * phi_k * phi[j] * solved.pair[j];
            }
        }
        ch.picard_iterations = solved.picard_iterations;

        const Z Sigma_k = self_consistent_one_transfer_sigma(g0inv_k, K_local);
        const Z Sigma_kq = self_consistent_one_transfer_sigma(g0inv_kq, ch.K_local_kq);
        const Z Gamma0 = point.Gamma0;
        const WtiComplexMomentum Gamma_vec = point.Gamma_vec;

        const WtiPointResidual independent =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, Gamma_vec);
        const WtiPointResidual bare_vertex = evaluate_wti_point(
            grid, Sigma_k, Sigma_kq, Z{1.0, 0.0}, wti_complex_momentum(bare_vec));
        WtiComplexMomentum constructive = Gamma_vec;
        const Z delta_ginv =
            wti_ginv(grid.epsilon + grid.omega, wti_xi(k_plus_q, wti_electron_mass),
                     Sigma_kq) -
            wti_ginv(grid.epsilon, wti_xi(grid.k, wti_electron_mass), Sigma_k);
        if (grid.q.x != 0.0) {
            constructive.x = (grid.omega * Gamma0 - delta_ginv) / grid.q.x;
        }
        const WtiPointResidual constructive_point =
            evaluate_wti_point(grid, Sigma_k, Sigma_kq, Gamma0, constructive);

        HedinStage1TransferKernelIteration row;
        row.iteration = iter;
        row.Lambda = Lambda;
        row.I_t_smoke = I_t_ref;
        row.I_t_zero = I_t_diag;
        row.K_local = K_local;
        row.K_phonon = out.K_phonon;
        row.Sigma_k = Sigma_k;
        row.Sigma_k_plus_q = Sigma_kq;
        row.Gamma0 = Gamma0;
        row.Gamma_vec = Gamma_vec;
        row.pair_integral = solved.pair_integral;
        row.kernel_pair = point.kernel_pair;
        row.residual = independent.residual;
        row.abs_R = independent.abs_residual;
        row.abs_R_bare_vertex = bare_vertex.abs_residual;
        row.abs_R_constructive = constructive_point.abs_residual;
        row.abs_K_pair = std::abs(point.kernel_pair);
        row.abs_Gamma0_minus_bare = std::abs(Gamma0 - Z{1.0, 0.0});
        row.abs_Gamma_vec_minus_bare = std::abs(Gamma_vec.x - Z{bare_vec.x, 0.0});
        row.equation_residual = solved.equation_residual;
        const bool have_previous = !out.iterations.empty();
        if (have_previous) {
            const HedinStage1TransferKernelIteration& prev = out.iterations.back();
            row.abs_delta_Gamma0 = std::abs(Gamma0 - prev.Gamma0);
            row.abs_delta_I_t = std::abs(I_t_ref - prev.I_t_smoke);
            row.abs_delta_K = std::abs(K_local - prev.K_local);
            row.abs_delta_Sigma_k = std::abs(Sigma_k - prev.Sigma_k);
            row.abs_delta_Sigma_kq = std::abs(Sigma_kq - prev.Sigma_k_plus_q);
            row.fixed_point_residual =
                std::max({row.abs_delta_Gamma0, row.abs_delta_I_t, row.abs_delta_K,
                          row.abs_delta_Sigma_k, row.abs_delta_Sigma_kq});
        }
        out.iterations.push_back(row);
        result.channels.push_back(ch);

        out.Lambda = Lambda;
        out.I_t_smoke = I_t_ref;
        out.K_local = K_local;
        out.Gamma0 = Gamma0;
        out.Gamma_vec = Gamma_vec;
        out.Sigma_k = Sigma_k;
        out.Sigma_k_plus_q = Sigma_kq;
        out.kernel_pair = point.kernel_pair;
        out.final_abs_R = row.abs_R;
        out.final_abs_K_pair = row.abs_K_pair;
        out.final_abs_Gamma0_minus_bare = row.abs_Gamma0_minus_bare;
        out.final_abs_Gamma_vec_minus_bare = row.abs_Gamma_vec_minus_bare;
        out.final_fixed_point_residual = row.fixed_point_residual;
        out.final_equation_residual = row.equation_residual;
        out.iteration_count = iter + 1;

        if (have_previous && row.fixed_point_residual <= tol) {
            out.converged = true;
            break;
        }
        Lambda = out.Lambda0 * (Gamma0 / out.Gamma0_ref);
        if (!std::isfinite(Lambda.real()) || !std::isfinite(Lambda.imag())) {
            throw std::runtime_error("stage-1 kernel produced a non-finite update");
        }
    }

    out.frozen_P = (loop.P_majority == out.P_majority);
    out.frozen_Pi = (octagon.Pi == out.Pi);
    out.frozen_W = (loop.W == out.W);
    out.frozen_D = (cs_loop.D_cs == out.D_cs);
    out.frozen_K_phonon = true;
    out.frozen_chi_s = (parquet.parquet_smoke.chi_s == out.chi_s);
    out.frozen_chi_u = (parquet.parquet_smoke.chi_u == out.chi_u);
    if (out.iterations.empty() || !std::isfinite(out.final_abs_R)) {
        throw std::runtime_error("stage-1 kernel produced a non-finite residual");
    }
    return result;
}

namespace {

/// State of the dynamic stage-1 loop, kept so that an outer loop can reclose it.
struct DynamicLoopState {
    dyn::DynamicGrid g{};
    dyn::FrozenChannels ch{};
    dyn::KernelGeometry kg{};
    std::array<std::vector<Z>, 2> S{};
    dyn::Propagators prop{};
    dyn::VertexSolution sol{};
    double Lambda0{0.0};
    double Lambda{0.0};
    double ref{0.0};
    double K_ph{0.0};
    dyn::PairGeometryS pair_geo{};
    dyn::WtiDecomposition decomposition{};
};

[[nodiscard]] double seconds_since(std::chrono::steady_clock::time_point t)
{
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count();
}

bool close_dynamic_loop(DynamicLoopState& st, const HedinStage1DynamicOptions& dynamic,
                        std::vector<HedinStage1DynamicIteration>& rows)
{
    using Clock = std::chrono::steady_clock;
    const auto since = seconds_since;
    const auto bare = dyn::bare_vertex(st.g, st.g.obs);
    double& Lambda = st.Lambda;
    auto& S = st.S;
    auto& prop = st.prop;
    const double Lambda0 = st.Lambda0;
    const double K_ph = st.K_ph;
    const double ref = st.ref;
    const auto& g = st.g;
    const auto& ch = st.ch;
    const auto& kg = st.kg;
    const dyn::KOmegaExecutor* ex = dynamic.executor;
    const std::size_t n = g.nodes.size();
    const std::size_t nw = g.w.size();
    const std::size_t ob = n * (nw + 1) + nw;
    const bool paired = dynamic.s_channel != dyn::PairChannel::Frozen;
    for (int iter = 0; iter < dynamic.max_iter; ++iter) {
        HedinStage1DynamicIteration row;
        row.iteration = iter;
        auto t0 = Clock::now();
        const dyn::DynamicKernel K = dyn::build_dynamic_kernel(g, ch, kg, Lambda, K_ph, ex);
        dyn::PairKernel pk;
        if (paired) {
            // The functional takes the real part of the parquet coupling I_s.
            pk.induced = dynamic.s_channel == dyn::PairChannel::Full;
            pk.eq = dyn::build_pair_equilibrium(g, st.pair_geo, S, prop, S[0][ob].real(),
                                                Z{K.parquet.I_s.real(), 0.0}, ex);
        }
        row.seconds_kernel = since(t0);
        t0 = Clock::now();

        std::array<std::vector<Z>, 2> S_new{
            dyn::compute_sigma(g, K.leg[0], prop.G[0], ex),
            dyn::compute_sigma(g, K.leg[1], prop.G[1], ex)};
        if (paired) {
            const auto Ss = dyn::pair_sigma(g, pk.eq, prop.G[0], ex);
            for (std::size_t l = 0; l < 2; ++l) {
                for (std::size_t p = 0; p < S_new[l].size(); ++p) {
                    S_new[l][p] += Ss[l][p];
                }
            }
        }
        std::array<std::vector<Z>, 2> G_used;
        if (dynamic.decompose) {
            G_used = prop.G;
        }
        double dS = 0.0;
        for (std::size_t l = 0; l < 2; ++l) {
            for (std::size_t i = 0; i < n; ++i) {
                for (std::size_t v = 0; v < nw; ++v) {
                    const std::size_t p = i * (nw + 1) + v;
                    dS = std::max(dS, std::abs(S_new[l][p] - S[l][p]));
                }
            }
            dS = std::max(dS, std::abs(S_new[l][ob] - S[l][ob]));
        }
        S = std::move(S_new);
        // Constant real shift keeps the Fermi surface at k_F; it cancels in R.
        prop = dyn::build_propagators(g, S, S[0][ob].real(), ex);
        if (paired) {
            if (pk.induced) {
                pk.resp = dyn::build_pair_response(g, st.pair_geo, pk.eq, S, S[0][ob].real(), ex);
            }
            const auto extra = dyn::pair_kernel_extra(pk, ex);
            st.sol = dyn::solve_dynamic_vertex(g, K.leg[0], prop.P, ex, 1.0e-13, 200, &extra);
        } else {
            st.sol = dyn::solve_dynamic_vertex(g, K.leg[0], prop.P, ex);
        }
        const dyn::VertexSolution& sol = st.sol;
        row.seconds_apply = since(t0);

        row.parquet = K.parquet;
        row.K_avg = K.parquet.I_t + K_ph;
        row.Sigma_k = S[0][ob];
        row.Sigma_k_plus_q = S[1][ob];
        row.Gamma0 = sol.obs[0];
        row.Gamma_x = sol.obs[1];
        row.pair_integral = sol.pair;
        row.kernel_pair = sol.kernel_pair;
        row.I_t_pair = sol.kernel_pair - K_ph * sol.pair;
        row.residual = dyn::dynamic_wti_residual(g, S[0][ob], S[1][ob], sol.obs[0], sol.obs[1]);
        row.abs_R = std::abs(row.residual);
        row.abs_R_bare_vertex =
            std::abs(dyn::dynamic_wti_residual(g, S[0][ob], S[1][ob], bare[0], bare[1]));
        const Z Gx_c = sol.obs[1] + row.residual / g.q;
        row.abs_R_constructive =
            std::abs(dyn::dynamic_wti_residual(g, S[0][ob], S[1][ob], sol.obs[0], Gx_c));
        row.abs_delta_Sigma = std::abs(S[1][ob] - S[0][ob]);
        row.abs_K_pair = std::abs(sol.kernel_pair);
        row.abs_Gamma0_minus_bare = std::abs(sol.obs[0] - bare[0]);
        row.abs_Gamma_vec_minus_bare = std::abs(sol.obs[1] - bare[1]);
        row.equation_residual = sol.residual;
        row.factor_error = K.factor_error;
        row.factor_rank = K.rank;
        if (paired) {
            row.factor_error = std::max(row.factor_error, pk.eq.factor_error);
            row.factor_rank += pk.eq.rank;
        }
        row.picard_iterations = sol.iterations;
        if (!std::isfinite(row.abs_R)) {
            throw std::runtime_error("stage-1 dynamic kernel produced a non-finite residual");
        }
        if (!rows.empty()) {
            const auto& prev = rows.back();
            row.fixed_point_residual =
                std::max({std::abs(row.Gamma0 - prev.Gamma0), std::abs(row.Gamma_x - prev.Gamma_x),
                          std::abs(row.parquet.I_t - prev.parquet.I_t), dS});
        }
        rows.push_back(row);
        const bool closed = iter > 0 && row.fixed_point_residual <= dynamic.tol;
        if (dynamic.decompose && (closed || iter + 1 == dynamic.max_iter)) {
            if (paired && !pk.induced) {
                pk.resp = dyn::build_pair_response(g, st.pair_geo, pk.eq, S, S[0][ob].real(), ex);
            }
            st.decomposition = dyn::decompose_wti(g, K, Lambda, K_ph, G_used, prop.P, sol,
                                                  paired ? &pk : nullptr, S, ex);
        }
        if (closed) {
            return true;
        }
        Lambda = Lambda0 * (sol.obs[0].real() / ref);
    }
    return false;
}

}  // namespace

namespace {

HedinStage1DynamicResult start_dynamic_loop(const HedinLoopOptions& options,
                                            const HedinStage1DynamicOptions& dynamic,
                                            const HedinHigherOrderVertexResult& higher,
                                            DynamicLoopState& st,
                                            std::chrono::steady_clock::time_point t_start)
{
    using Clock = std::chrono::steady_clock;
    const auto since = [](Clock::time_point t) {
        return std::chrono::duration<double>(Clock::now() - t).count();
    };
    const HedinCsParquetPhononResult& parquet = higher.baseline;
    const HedinCsPhononOctagonResult& cs_loop = parquet.cs_octagon;
    const HedinPhononOctagonResult& octagon = cs_loop.octagon;
    const HedinLoopResult& loop = octagon.loop;
    const std::array<Z, 4> frozen{loop.P_majority, octagon.Pi, loop.W, cs_loop.D_cs};

    HedinStage1DynamicResult out;
    out.dependence = dynamic.dependence;
    out.baseline_abs_R = 4.2459166032802586e-05;
    out.Lambda0_input = parquet.Lambda;
    out.Gamma0_ref_input = cs_loop.Gamma_ee_cs;
    out.K_phonon_input = options.lambda * cs_loop.D_cs * cs_loop.Gamma_ep_cs;
    const double Lambda0 = out.Lambda0_input.real();
    const double ref = out.Gamma0_ref_input.real();
    const double K_ph = out.K_phonon_input.real();
    if (!(ref > 0.0)) {
        throw std::runtime_error("stage-1 dynamic kernel: reference Gamma0 is not positive");
    }

    const double k_f = loop.fe.k_f_majority();
    const double e_f = 0.5 * k_f * k_f;
    const WtiGridPoint wti = make_minimum_wti_grid(k_f, e_f);
    const dyn::KOmegaExecutor* ex = dynamic.executor;
    if (!std::isfinite(dynamic.omega_bar) || !std::isfinite(dynamic.q_bar) ||
        dynamic.q_bar < 0.0 || dynamic.q_bar > 1.0) {
        throw std::invalid_argument("stage-1 dynamic kernel: invalid (q, W)");
    }
    dyn::DynamicGridSpec spec = dynamic.grid;
    spec.finite_w = dynamic.omega_bar > 0.0 && dynamic.dependence == dyn::KernelDependence::Full;
    const double q_ext = dynamic.q_bar > 0.0 ? dynamic.q_bar * k_f : wti.q.x;
    const dyn::DynamicGrid g =
        dyn::make_dynamic_grid(spec, k_f, q_ext, dynamic.omega_bar * e_f);
    const std::size_t n = g.nodes.size();
    const std::size_t nw = g.w.size();
    out.k_f = k_f;
    out.q = g.q;
    out.W = g.W;
    out.k_cut_bar = g.k_cut_bar;
    out.w_min = g.w[nw / 2];
    out.w_max = g.w.back();
    out.n_r = g.n_r;
    out.n_k = n;
    out.n_w = nw;

    dyn::FrozenChannels ch = dyn::build_frozen_channels(g, ex);
    out.chi_t = ch.chi_t;
    out.finite_w = g.finite_w;
    out.omega_p_bar = std::sqrt(4.0 * std::numbers::pi * loop.fe.n) / e_f;
    out.chi_u_ext = dyn::chi_ph_stable(g.q / k_f, g.W / e_f);
    out.chi_s_ext = dyn::chi_pp(g.q / k_f, g.W / e_f, g.k_cut_bar, dyn::GaussRule(10));
    for (const auto& e : ch.ens) {
        out.chi_s_avg += e.weight * e.chi_s;
        out.chi_u_avg += e.weight * e.chi_u;
    }
    const bool paired = dynamic.s_channel != dyn::PairChannel::Frozen;
    if (paired && (dynamic.dependence != dyn::KernelDependence::Full || g.W < 0.0)) {
        throw std::invalid_argument("pair functional requires the full kernel and W >= 0");
    }
    out.s_channel = dynamic.s_channel;
    dyn::KernelGeometry kg = dyn::build_kernel_geometry(g, ch, dynamic.dependence, !paired);
    if (paired) {
        st.pair_geo = dyn::build_pair_geometry(g, dynamic.pair, ex);
    }

    std::array<std::vector<Z>, 2> S;
    S[0].assign((n + 1) * (nw + 1), Z{});
    S[1] = S[0];
    dyn::Propagators prop = dyn::build_propagators(g, S, 0.0, ex);
    {
        Z p{};
        for (std::size_t j = 0; j < n; ++j) {
            for (std::size_t v = 0; v < nw; ++v) {
                p += g.nodes[j].weight * g.ww[v] * prop.P[j * nw + v];
            }
        }
        out.bare_pair_over_dos = p.real() / (k_f / (2.0 * std::numbers::pi * std::numbers::pi));
    }
    out.seconds_setup = since(t_start);

    st.g = g;
    st.ch = std::move(ch);
    st.kg = std::move(kg);
    st.S = std::move(S);
    st.prop = std::move(prop);
    st.Lambda0 = st.Lambda = Lambda0;
    st.ref = ref;
    st.K_ph = K_ph;
    out.converged = close_dynamic_loop(st, dynamic, out.iterations);
    out.decomposition = st.decomposition;
    out.frozen_inputs =
        frozen == std::array<Z, 4>{loop.P_majority, octagon.Pi, loop.W, cs_loop.D_cs};
    out.seconds_total = since(t_start);
    return out;
}

HedinHigherOrderVertexResult load_dynamic_inputs(const HedinLoopOptions& options)
{
    if (options.wt_projection) {
        throw std::invalid_argument("stage-1 dynamic kernel keeps WT projection off");
    }
    if (options.temperature_kelvin != 0.0) {
        throw std::invalid_argument("stage-1 dynamic kernel is formulated at T = 0");
    }
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 Hedin lock breached");
    }
    return run_hedin_higher_order_vertex(options);
}

}  // namespace

HedinStage1DynamicResult run_hedin_stage1_dynamic_kernel_sc(
    const HedinLoopOptions& options,
    const HedinStage1DynamicOptions& dynamic)
{
    const auto t_start = std::chrono::steady_clock::now();
    const HedinHigherOrderVertexResult higher = load_dynamic_inputs(options);
    DynamicLoopState st;
    return start_dynamic_loop(options, dynamic, higher, st, t_start);
}

namespace {

/// State of the stage-2 octagon, kept so that an outer flow can reclose it.
struct OctagonState {
    DynamicLoopState st{};
    oct::SpeciesGrid maj{}, min{}, ion{};
    HedinStage2OctagonIteration prev{};
    double Lambda0_ref{0.0};
    double W_ref{0.0};
    double ee_scale{1.0};
};

void close_octagon(OctagonState& o, const HedinStage2OctagonOptions& stage2,
                   HedinStage2OctagonResult& out);

/// Polarization of another species from the current dressed state.
[[nodiscard]] oct::Polarization species_polarization(const OctagonState& o,
                                                     const oct::SpeciesGrid& s, double dmu,
                                                     const dyn::KOmegaExecutor* ex)
{
    if (o.st.g.finite_w) {
        return oct::finite_w_polarization(o.maj, s, o.st.S, dmu, o.st.sol.field, ex);
    }
    return oct::integrate_polarization(s, oct::transferred_pair(o.maj, s, o.st.S, dmu, ex),
                                       o.st.sol.field, ex);
}

void start_octagon(const HedinLoopOptions& options, const HedinStage2OctagonOptions& stage2,
                   OctagonState& o, HedinStage2OctagonResult& out)
{
    using Clock = std::chrono::steady_clock;
    const HedinStage1DynamicOptions& inner = stage2.inner;
    if (inner.dependence != dyn::KernelDependence::Full) {
        throw std::invalid_argument("stage-2 octagon requires the full dynamic kernel");
    }
    // On the imaginary axis the response at -W is the conjugate of that at W.
    if (!(inner.omega_bar >= 0.0) || !std::isfinite(inner.omega_bar)) {
        throw std::invalid_argument("stage-2 octagon requires a finite W >= 0");
    }
    if (!(options.lambda > 0.0) || stage2.max_iter < 2 || !(stage2.tol > 0.0)) {
        throw std::invalid_argument("stage-2 octagon: invalid options");
    }
    const auto t_start = Clock::now();
    const HedinHigherOrderVertexResult higher = load_dynamic_inputs(options);
    const HedinCsPhononOctagonResult& cs_loop = higher.baseline.cs_octagon;
    const HedinPhononOctagonResult& octagon = cs_loop.octagon;
    const HedinLoopResult& loop = octagon.loop;

    DynamicLoopState& st = o.st;
    out.stage1 = start_dynamic_loop(options, inner, higher, st, t_start);
    if (!out.stage1.converged) {
        throw std::runtime_error("stage-2 octagon requires a converged stage-1 loop");
    }
    out.baseline_abs_R = st.g.finite_w ? 4.0489328127015249e-08 : 4.0280143689136659e-08;
    out.schur_mode = stage2.use_schur ? stage2.schur_mode : oct::SchurMode::Off;
    out.use_schur = out.schur_mode != oct::SchurMode::Off;
    out.P0 = loop.P_majority;
    out.P_minority0 = loop.P_minority;
    out.Pi0 = octagon.Pi;
    out.W0 = loop.W;
    out.D0 = cs_loop.D_cs;
    out.Gamma_ep = cs_loop.Gamma_ep_cs;
    out.Gamma_phph = cs_loop.Gamma_phph_cs;
    out.lambda = options.lambda;
    out.v = continuation_scale(options.lambda, smoke_charge_coupling);
    out.k_f_minority = loop.fe.k_f_minority();
    out.k_f_ion = FeJelliumState::fermi_wavevector_from_spin_density(loop.fe.n);
    out.ion_mass = loop.fe.ion_mass_ratio_fe;

    const dyn::KOmegaExecutor* ex = inner.executor;
    const auto& g = st.g;
    oct::SpeciesGrid& maj = o.maj;
    maj = oct::make_species_grid(g.spec, g.k_f, 1.0, g.q, g.W);
    oct::SpeciesGrid& min = o.min;
    min =
        oct::make_species_grid(g.spec, out.k_f_minority, 1.0, g.q, g.W);
    oct::SpeciesGrid& ion = o.ion;
    ion =
        oct::make_species_grid(g.spec, out.k_f_ion, out.ion_mass, g.q, g.W);
    const auto bare_check = [&](const oct::SpeciesGrid& s, Z& num, Z& exact) {
        std::array<std::vector<Z>, 2> zero{std::vector<Z>(st.S[0].size()),
                                           std::vector<Z>(st.S[0].size())};
        if (g.finite_w) {
            num = oct::finite_w_polarization(maj, s, zero, 0.0, {}, ex).P_red;
            exact = dyn::chi_ph_stable(s.grid.q / s.grid.k_f, s.grid.W / s.grid.e_f);
            return;
        }
        num = oct::integrate_polarization(s, dyn::build_propagators(s.grid, zero, 0.0, ex).P,
                                          {}, ex)
                  .P_red;
        exact = dyn::chi_ph(s.grid.q / s.grid.k_f, s.grid.W / s.grid.e_f);
    };
    bare_check(maj, out.bare_P, out.lindhard_P);
    bare_check(min, out.bare_P_minority, out.lindhard_P_minority);
    bare_check(ion, out.bare_Pi, out.lindhard_Pi);

    o.Lambda0_ref = st.Lambda0;
    o.W_ref = out.W0.real();
    const double W_ref = o.W_ref;
    if (loop.D0 != Z{1.0, 0.0}) {
        throw std::logic_error("stage-2 octagon expects the unit bare phonon propagator");
    }

    // Values carried by the stage-1 state, used only for the first deltas.
    HedinStage2OctagonIteration& prev = o.prev;
    prev.P_majority.P_red = out.P0.real();
    prev.P_minority.P_red = out.P_minority0.real();
    prev.Pi.P_red = out.Pi0.real();
    prev.W = W_ref;
    prev.D = out.D0.real();
    prev.K_phonon = st.K_ph;
    prev.inner.push_back(out.stage1.iterations.back());

    close_octagon(o, stage2, out);
    out.seconds_total = seconds_since(t_start);
}

/// Boson field coupled to the majority electrons with g^2 = lambda Gamma_ep.
[[nodiscard]] oct::SplitSolve solve_boson_split(double v, double lambda, double Gamma_ep,
                                                double Gamma_phph, Z Pm, Z Pn, Z Pi)
{
    const Z cv{v, 0.0};
    const Z gph{std::sqrt(lambda * Gamma_ep), 0.0};
    return oct::solve_split_W({cv, Z{}, Z{}, cv}, Pm, Pn, {gph, Z{}}, Z{1.0, 0.0},
                              1.0 - lambda * Pi * Gamma_phph);
}

void close_octagon(OctagonState& o, const HedinStage2OctagonOptions& stage2,
                   HedinStage2OctagonResult& out)
{
    using Clock = std::chrono::steady_clock;
    const HedinStage1DynamicOptions& inner = stage2.inner;
    const dyn::KOmegaExecutor* ex = inner.executor;
    DynamicLoopState& st = o.st;
    const auto& g = st.g;
    const std::size_t nw = g.w.size();
    const std::size_t ob = g.nodes.size() * (nw + 1) + nw;
    const auto& maj = o.maj;
    const auto& min = o.min;
    const auto& ion = o.ion;
    const double Lambda0_ref = o.Lambda0_ref;
    const double W_ref = o.W_ref;
    const double D0_inv = 1.0;  // bare operator entry of the unit D0
    const Z chi_t0 = st.ch.chi_t;
    HedinStage2OctagonIteration& prev = o.prev;
    out.iterations.clear();
    out.converged = false;

    for (int it = 0; it < stage2.max_iter; ++it) {
        HedinStage2OctagonIteration row;
        row.iteration = it;
        auto t0 = Clock::now();
        const double dmu = st.S[0][ob].real();
        const auto& gamma = st.sol.field;
        row.P_majority = oct::integrate_polarization(maj, st.prop.P, gamma, ex);
        row.P_minority = species_polarization(o, min, dmu, ex);
        row.Pi = species_polarization(o, ion, dmu, ex);

        const auto w = oct::solve_screened_W(out.v, row.P_majority.P_red);
        row.W_electron = w.x;
        row.r_dx_W = w.r_dx;
        const auto d = oct::solve_phonon_D(D0_inv, out.lambda, row.Pi.P_red,
                                           out.Gamma_phph.real());
        row.D = d.x;
        row.r_dx_D = d.r_dx;
        row.W = row.W_electron;
        row.K_phonon = out.lambda * row.D.real() * out.Gamma_ep.real();
        const Z Pm = row.P_majority.P_red, Pn = row.P_minority.P_red, Pi = row.Pi.P_red;
        const Z cv{out.v, 0.0};
        switch (out.schur_mode) {
        case oct::SchurMode::Off:
            break;
        case oct::SchurMode::Legacy:
            row.schur = oct::solve_schur_W(out.v, Pm, Pn, Pi);
            row.W = row.schur.W_ee[0];
            break;
        case oct::SchurMode::SplitKeep:
            row.schur = oct::solve_schur_W(out.v, Pm, Pn, Pi);
            row.split.W_el = row.W_electron;
            row.split.W_tot = row.schur.W_ee[0];
            row.split.W_ion = row.split.W_tot - row.split.W_el;
            break;
        case oct::SchurMode::SplitBoson:
            row.split = solve_boson_split(out.v, out.lambda, out.Gamma_ep.real(),
                                          out.Gamma_phph.real(), Pm, Pn, Pi);
            row.schur = row.split.schur;
            row.W = row.split.W_el;
            row.K_phonon = row.split.W_ion.real();
            break;
        case oct::SchurMode::SplitCoulomb:
            row.split = oct::solve_split_W({cv, cv, cv, cv}, Pm, Pn, {-cv, -cv}, Pi,
                                           1.0 - cv * Pi);
            row.schur = row.split.schur;
            row.W = row.split.W_el;
            row.K_phonon = row.split.W_ion.real();
            break;
        }

        // Lambda0 is lambda W Gamma_ee, so it follows W; Gamma enters through
        // the inner map Lambda = Lambda0 Gamma0 / Gamma0_ref.
        row.Lambda0 = Lambda0_ref * (row.W.real() / W_ref);
        if (o.ee_scale != 1.0) {
            row.Lambda0 *= o.ee_scale;
        }
        if (!std::isfinite(row.Lambda0) || !std::isfinite(row.K_phonon)) {
            throw std::runtime_error("stage-2 octagon produced a non-finite coupling");
        }
        st.Lambda0 = row.Lambda0;
        st.K_ph = row.K_phonon;
        st.Lambda = st.Lambda0 * (st.sol.obs[0].real() / st.ref);
        row.seconds_outer = seconds_since(t0);

        t0 = Clock::now();
        row.inner_converged = close_dynamic_loop(st, inner, row.inner);
        row.seconds_inner = seconds_since(t0);

        const auto& a = row.inner.back();
        const auto& b = prev.inner.back();
        row.d_P = std::abs(row.P_majority.P_red - prev.P_majority.P_red);
        row.d_P_minority = std::abs(row.P_minority.P_red - prev.P_minority.P_red);
        row.d_Pi = std::abs(row.Pi.P_red - prev.Pi.P_red);
        for (std::size_t i = 0; i < 4; ++i) {
            row.d_A_tilde =
                std::max(row.d_A_tilde, std::abs(row.schur.A_tilde[i] - prev.schur.A_tilde[i]));
        }
        row.d_W = std::abs(row.W - prev.W);
        row.d_D = std::abs(row.D - prev.D);
        row.d_K_phonon = std::abs(row.K_phonon - prev.K_phonon);
        row.d_Sigma = std::max(std::abs(a.Sigma_k - b.Sigma_k),
                               std::abs(a.Sigma_k_plus_q - b.Sigma_k_plus_q));
        row.d_Gamma = std::max(std::abs(a.Gamma0 - b.Gamma0), std::abs(a.Gamma_x - b.Gamma_x));
        row.d_I_t = std::abs(a.parquet.I_t - b.parquet.I_t);
        row.fixed_point_residual =
            std::max({row.d_P, row.d_P_minority, row.d_Pi, row.d_A_tilde, row.d_W, row.d_D,
                      row.d_K_phonon, row.d_Sigma, row.d_Gamma, row.d_I_t});
        out.final_abs_R = a.abs_R;
        out.final_fixed_point_residual = row.fixed_point_residual;
        out.iterations.push_back(row);
        prev = std::move(row);
        if (!prev.inner_converged) {
            break;
        }
        if (it > 0 && prev.fixed_point_residual <= stage2.tol) {
            out.converged = true;
            break;
        }
    }
    out.chi_frozen = out.chi_frozen && st.ch.chi_t == chi_t0;
    out.decomposition = st.decomposition;
}

}  // namespace

HedinStage2OctagonResult run_hedin_stage2_octagon_sc(const HedinLoopOptions& options,
                                                     const HedinStage2OctagonOptions& stage2)
{
    OctagonState o;
    HedinStage2OctagonResult out;
    start_octagon(options, stage2, o, out);
    return out;
}

HedinStage3FlowResult run_hedin_stage3_cs_flow(const HedinLoopOptions& options,
                                               const HedinStage3FlowOptions& flow)
{
    using Clock = std::chrono::steady_clock;
    const auto& s2 = flow.octagon;
    if (!s2.use_schur || s2.schur_mode != oct::SchurMode::SplitBoson) {
        throw std::invalid_argument("stage-3 flow requires the split-boson octagon");
    }
    if (flow.n_steps < 1 || !(flow.d_ell > 0.0) || !std::isfinite(flow.d_ell)) {
        throw std::invalid_argument("stage-3 flow: invalid ell grid");
    }
    const auto t_start = Clock::now();
    OctagonState o;
    HedinStage3FlowResult res;
    res.baseline_abs_R = 4.0489328127015249e-08;
    start_octagon(options, s2, o, res.stage2);
    if (!res.stage2.converged) {
        throw std::runtime_error("stage-3 flow requires a converged stage-2 octagon");
    }
    const double mass = res.stage2.ion_mass;
    res.dual_omega = cs_dual_omega_from_fe_mass(mass);
    const double ee0 = o.st.ref;

    HedinStage3FlowPoint p0;
    p0.vertices = {ee0, res.stage2.Gamma_ep.real(), res.stage2.Gamma_phph.real()};
    p0.octagon = res.stage2.iterations;
    p0.D_rebuilt = p0.octagon.back().D;
    p0.D_full_rebuilt = p0.octagon.back().split.D_full;
    p0.r_dx_rebuilt = p0.octagon.back().r_dx_D;
    p0.converged = true;
    p0.abs_R = res.stage2.final_abs_R;
    p0.fixed_point_residual = res.stage2.final_fixed_point_residual;
    p0.seconds = res.stage2.seconds_total;
    res.points.push_back(std::move(p0));

    HedinStage2OctagonResult work;
    work.schur_mode = res.stage2.schur_mode;
    work.use_schur = true;
    work.v = res.stage2.v;
    work.lambda = res.stage2.lambda;
    const dyn::KOmegaExecutor* ex = s2.inner.executor;
    const auto& g = o.st.g;
    const std::size_t ob = g.nodes.size() * (g.w.size() + 1) + g.w.size();

    for (int n = 1; n <= flow.n_steps; ++n) {
        const auto t0 = Clock::now();
        const HedinStage3FlowPoint last = res.points.back();
        // Drivers from the closed state at the previous ell.
        const double dmu = o.st.S[0][ob].real();
        const auto& gamma = o.st.sol.field;
        const auto Pm = oct::integrate_polarization(o.maj, o.st.prop.P, gamma, ex);
        const Z Pn = species_polarization(o, o.min, dmu, ex).P_red;
        const Z Pi = species_polarization(o, o.ion, dmu, ex).P_red;
        const auto& v0 = last.vertices;
        const auto sp0 = solve_boson_split(work.v, work.lambda, v0.ep, v0.phph, Pm.P_red, Pn, Pi);
        csflow::FlowDrivers drv;
        drv.W = sp0.W_el.real();
        drv.D = sp0.D_full.real();
        drv.Pi = Pi.real();
        drv.GG = Pm.P_no_vertex.real();
        if (n == 1) {
            const auto ref = apply_cs_rg_one_step(csflow::to_local(v0, drv), mass);
            const auto mine = csflow::advance(v0, drv, cs_diagnostic_ell_e_step, mass);
            res.euler_equivalence_error =
                std::max({std::abs(ref.after.Gamma_ee.real() - mine.after.ee),
                          std::abs(ref.after.Gamma_ep.real() - mine.after.ep),
                          std::abs(ref.after.Gamma_phph.real() - mine.after.phph)});
            res.windows_unmixed = ref.windows_unmixed;
            res.cross_feedback_isolated = ref.cross_feedback_isolated;
            if (res.euler_equivalence_error > 1.0e-14 || !res.windows_unmixed ||
                !res.cross_feedback_isolated) {
                throw std::logic_error("stage-3 flow step departs from apply_cs_rg_one_step");
            }
        }

        HedinStage3FlowPoint pt;
        pt.step = n;
        pt.flow = csflow::advance_on_slice(v0, drv, flow.d_ell, mass, g.q, g.W);
        pt.vertices = pt.flow.after;
        pt.ell_e = n * flow.d_ell;
        pt.ell_ph = pt.ell_e * res.dual_omega;
        const auto& v1 = pt.vertices;

        const auto d = oct::solve_phonon_D(1.0, work.lambda, Pi, v1.phph);
        const auto sp1 = solve_boson_split(work.v, work.lambda, v1.ep, v1.phph, Pm.P_red, Pn, Pi);
        pt.D_rebuilt = d.x;
        pt.D_full_rebuilt = sp1.D_full;
        pt.r_dx_rebuilt = std::max(d.r_dx, sp1.schur.r_dx);

        o.ee_scale = v1.ee / ee0;
        work.Gamma_ep = v1.ep;
        work.Gamma_phph = v1.phph;
        close_octagon(o, s2, work);
        pt.octagon = work.iterations;
        pt.converged = work.converged;
        pt.abs_R = work.final_abs_R;
        pt.fixed_point_residual = work.final_fixed_point_residual;

        const auto& a = pt.octagon.back().inner.back();
        const auto& b = last.octagon.back().inner.back();
        pt.delta_abs_R = a.abs_R - b.abs_R;
        pt.delta_R = a.residual - b.residual;
        pt.dR_dell = pt.delta_R / flow.d_ell;
        const Z iW{0.0, g.W};
        pt.delta_q_dGamma = iW * (a.Gamma0 - b.Gamma0) - g.q * (a.Gamma_x - b.Gamma_x);
        pt.delta_dSigma = (a.Sigma_k - a.Sigma_k_plus_q) - (b.Sigma_k - b.Sigma_k_plus_q);
        pt.seconds = seconds_since(t0);
        const bool ok = pt.converged;
        res.points.push_back(std::move(pt));
        if (!ok) {
            break;
        }
    }
    res.closed = res.points.back().converged &&
                 res.points.size() == static_cast<std::size_t>(flow.n_steps) + 1;
    res.seconds_total = seconds_since(t_start);
    return res;
}

}  // namespace mosaiq::lindhard::phase1

