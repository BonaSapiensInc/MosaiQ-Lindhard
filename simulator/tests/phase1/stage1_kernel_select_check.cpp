/* ==========================================================================
 * Stage-1 kernel selection check. Not a promotion gate.
 *   stage1_kernel_select_check [--kernel=parquet|transfer|separable|all]
 *                              [--exec=kokkos|mpi|serial] --out=<record>
 * Existing files are never overwritten.
 * ========================================================================== */

#include "mosaiq/lindhard/concurrency/MpiEnvironment.hpp"
#include "mosaiq/lindhard/concurrency/ParallelDispatcher.hpp"
#include "mosaiq/lindhard/phase1/HedinLoop.hpp"

#include <chrono>
#include <cmath>
#include <complex>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#ifndef MOSAIQ_LINDHARD_STAGE1_KERNEL
#define MOSAIQ_LINDHARD_STAGE1_KERNEL "parquet"
#endif

namespace {

using namespace mosaiq::lindhard::phase1;
namespace cc = mosaiq::lindhard::concurrency;
using Z = std::complex<double>;

class DispatcherExecutor final : public TransferRowExecutor {
public:
    explicit DispatcherExecutor(cc::ParallelDispatcher d)
        : dispatcher_{d}
    {
    }
    void map_rows(std::size_t rows, std::size_t width, std::span<double> out,
                  const RowKernel& kernel) const override
    {
        dispatcher_.map_rows(rows, width, out, kernel);
        ++sweeps;
    }
    mutable int sweeps{0};

private:
    cc::ParallelDispatcher dispatcher_;
};

void put(std::ostream& o, const char* key, Z v)
{
    o << ' ' << key << "_re=" << v.real() << ' ' << key << "_im=" << v.imag();
}

const char* describe(Stage1KernelKind kind)
{
    switch (kind) {
    case Stage1KernelKind::ParquetFormal:
        return "I_t(k,kp;q)=Lambda+Phi_s(|k+kp+q|)+Phi_u(|k-kp|)";
    case Stage1KernelKind::Transfer:
        return "I_t(|k-kp|)";
    case Stage1KernelKind::Separable:
        return "I_t*phi(k)*phi(kp)";
    }
    return "unknown";
}

void write_run(std::ostream& o, const HedinStage1KernelResult& res, double seconds,
               int sweeps)
{
    const auto& r = res.loop;
    o << "\n[kernel=" << stage1_kernel_name(res.kind) << "]\n"
      << "I_t_form=" << describe(res.kind) << '\n'
      << "K=I_t+K_phonon_frozen\n";
    if (res.kind == Stage1KernelKind::ParquetFormal) {
        o << "parquet_solve=channel_projected_coupled_single_closure\n"
          << "channel_coupling=fermi_surface_average_of_other_channels\n"
          << "Q_t=q\nQ_u=k-kp\nQ_s=k+kp+q\n"
          << "chi_t=lindhard_at_grid_q_omega\n"
          << "chi_u=static_lindhard_crossed_particle_hole\n"
          << "chi_s=static_lindhard_proxy_as_in_smoke\n"
          << "chi_t_q_re=" << res.chi_t_q.real() << "\nchi_t_q_im=" << res.chi_t_q.imag()
          << "\ntable_step_qbar=" << parquet_kernel_table_step
          << "\naverage_nodes=" << parquet_kernel_average_nodes
          << "\nI_t_ref=fermi_surface_average_I_t\nI_t_diag=I_t(k,k;q)\n"
          << "sigma_coupling=shared_K(k,k;q)\n"
          << "geometry=stored_sinc_node_momenta\n";
    } else if (res.kind == Stage1KernelKind::Transfer) {
        o << "parquet_solve=one_point_nested_8\nchi_t=lindhard_at_smoke_omega\n"
          << "chi_s=frozen_smoke\nchi_u=frozen_smoke\n"
          << "I_t_ref=I_t(smoke_q)\nI_t_diag=I_t(0)\nsigma_coupling=shared_K_local\n";
    } else {
        o << "parquet_solve=one_point_nested_8\nchi=frozen_smoke\n"
          << "I_t_ref=scalar_I_t\nI_t_diag=I_t*phi(k)^2\n"
          << "sigma_coupling=shared_on_nodes_per_leg_at_wti_point\n";
    }
    o << "half_nodes=" << r.half_nodes << '\n'
      << "frozen_P=" << r.frozen_P << " frozen_Pi=" << r.frozen_Pi
      << " frozen_W=" << r.frozen_W << " frozen_D=" << r.frozen_D
      << " frozen_K_phonon=" << r.frozen_K_phonon << '\n'
      << "iteration_count=" << r.iteration_count << '\n'
      << "converged=" << r.converged << '\n'
      << "parallel_sweeps=" << sweeps << '\n'
      << "wall_seconds=" << seconds << '\n'
      << "final_abs_R_WTI=" << r.final_abs_R << '\n'
      << "delta_final_abs_R_vs_baseline=" << r.final_abs_R - res.transfer_baseline_abs_R
      << '\n'
      << "final_abs_R_bare_vertex=" << r.iterations.back().abs_R_bare_vertex << '\n'
      << "final_abs_K_pair=" << r.final_abs_K_pair << '\n'
      << "final_abs_Gamma0_minus_bare=" << r.final_abs_Gamma0_minus_bare << '\n'
      << "final_abs_Gamma_vec_minus_bare=" << r.final_abs_Gamma_vec_minus_bare << '\n'
      << "final_fixed_point_residual=" << r.final_fixed_point_residual << '\n'
      << "final_equation_residual=" << r.final_equation_residual << '\n';
    for (std::size_t i = 0; i < r.iterations.size(); ++i) {
        const auto& it = r.iterations[i];
        o << "iter=" << it.iteration << " abs_R=" << it.abs_R;
        put(o, "R", it.residual);
        put(o, "Lambda", it.Lambda);
        put(o, "I_t_ref", it.I_t_smoke);
        put(o, "I_t_diag", it.I_t_zero);
        put(o, "K_local", it.K_local);
        put(o, "Sigma_k", it.Sigma_k);
        put(o, "Sigma_kq", it.Sigma_k_plus_q);
        put(o, "Gamma0", it.Gamma0);
        put(o, "Gamma_vec_x", it.Gamma_vec.x);
        put(o, "kernel_pair", it.kernel_pair);
        o << " abs_K_pair=" << it.abs_K_pair
          << " abs_Gamma0_minus_bare=" << it.abs_Gamma0_minus_bare
          << " abs_Gamma_vec_minus_bare=" << it.abs_Gamma_vec_minus_bare
          << " abs_R_bare_vertex=" << it.abs_R_bare_vertex
          << " abs_R_constructive=" << it.abs_R_constructive
          << " fixed_point_residual=" << it.fixed_point_residual
          << " equation_residual=" << it.equation_residual;
        if (i < res.channels.size()) {
            const auto& c = res.channels[i];
            put(o, "K_local_kq", c.K_local_kq);
            put(o, "I_t_pair", c.I_t_pair);
            o << " abs_I_t_pair=" << std::abs(c.I_t_pair)
              << " picard=" << c.picard_iterations;
            if (res.kind == Stage1KernelKind::ParquetFormal) {
                put(o, "Lambda_pair", c.Lambda_pair);
                put(o, "Phi_s_pair", c.Phi_s_pair);
                put(o, "Phi_u_pair", c.Phi_u_pair);
                put(o, "Phi_s_avg", c.Phi_s_avg);
                put(o, "Phi_t", c.Phi_t);
                put(o, "Phi_u_avg", c.Phi_u_avg);
                o << " parquet_residual=" << c.parquet_residual
                  << " parquet_identity_error=" << c.parquet_identity_error
                  << " parquet_iterations=" << c.parquet_iterations;
            }
        }
        o << '\n';
    }
}

/// With equal constant bubbles and no channel distinction the projected
/// parquet must reproduce the one-point parquet.
double one_point_limit_error()
{
    ParquetOnePointInputs in;
    in.Lambda = Z{0.29, -0.07};
    in.chi_s = Z{-0.9, 0.0};
    in.chi_t = Z{-0.8, -0.3};
    in.chi_u = Z{-0.5, 0.0};
    ParquetChannelBubbles b;
    b.k_f = 1.0;
    b.chi_t = in.chi_t;
    b.chi_s = ParquetChannelTable{{in.chi_s, in.chi_s}, 1.0};
    b.chi_u = ParquetChannelTable{{in.chi_u, in.chi_u}, 1.0};
    fill_parquet_fermi_average(b, WtiMomentum{1.0, 0.0, 0.0});
    const auto k = solve_parquet_formal_kernel(b, in.Lambda, Z{});
    const auto ref = solve_one_point_parquet(in, 400, 1.0e-16);
    return std::abs(k.I_t(WtiMomentum{1, 0, 0}, WtiMomentum{0, 1, 0}) - ref.I_t);
}

}  // namespace

int main(int argc, char** argv)
{
    std::string kernel = MOSAIQ_LINDHARD_STAGE1_KERNEL;
    std::string exec_name = "kokkos";
    std::string path;
    for (int i = 1; i < argc; ++i) {
        const std::string_view a = argv[i];
        if (a.starts_with("--kernel=")) {
            kernel = a.substr(9);
        } else if (a.starts_with("--exec=")) {
            exec_name = a.substr(7);
        } else if (a.starts_with("--out=")) {
            path = a.substr(6);
        } else {
            path.clear();
            break;
        }
    }
    if (path.empty()) {
        std::cerr << "usage: [--kernel=parquet|transfer|separable|all] "
                     "[--exec=kokkos|mpi|serial] --out=<record>\n";
        return 2;
    }
    cc::MpiEnvironment env{argc, argv, exec_name != "serial"};
    try {
        if (std::filesystem::exists(path)) {
            throw std::runtime_error("output exists; refusing to overwrite " + path);
        }
        std::vector<Stage1KernelKind> kinds;
        if (kernel == "all") {
            kinds = {Stage1KernelKind::ParquetFormal, Stage1KernelKind::Transfer,
                     Stage1KernelKind::Separable};
        } else {
            kinds = {parse_stage1_kernel(kernel)};
        }
        cc::ParallelDispatcher d;
        if (exec_name == "kokkos") {
            d = cc::ParallelDispatcher{cc::KokkosHostPolicy{}};
        } else if (exec_name == "mpi") {
            d = cc::ParallelDispatcher{cc::MpiKokkosPolicy{}};
            if (!cc::ParallelDispatcher::mpi_runtime_available()) {
                throw std::runtime_error("built without MPI");
            }
        } else if (exec_name != "serial") {
            throw std::invalid_argument("unknown exec");
        }
        if (exec_name != "serial" && !d.uses_kokkos()) {
            throw std::runtime_error("built without Kokkos");
        }
        if (exec_name != "mpi" && env.size() > 1) {
            throw std::runtime_error("multiple ranks need --exec=mpi");
        }
        const DispatcherExecutor exec{d};
        if (exec_name != "serial") {
            set_transfer_row_executor(&exec);
        }
        const double limit_error = one_point_limit_error();
        if (!(limit_error < 1.0e-12)) {
            throw std::runtime_error("one-point parquet limit not recovered");
        }

        std::ostringstream body;
        std::ostringstream summary;
        body << std::scientific << std::setprecision(16);
        summary << std::scientific << std::setprecision(16);
        double baseline = 0.0;
        bool all_converged = true;
        for (const Stage1KernelKind kind : kinds) {
            exec.sweeps = 0;
            const auto t0 = std::chrono::steady_clock::now();
            const auto res = run_hedin_stage1_kernel_sc(HedinLoopOptions{}, kind);
            const double seconds =
                std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            const auto& r = res.loop;
            if (!r.mixing_off || r.compute_berezinian_called) {
                throw std::runtime_error("stage-1 constraints violated");
            }
            if (exec_name != "serial" && exec.sweeps == 0) {
                throw std::runtime_error("parallel path was not used");
            }
            if (kind == Stage1KernelKind::Transfer &&
                std::abs(r.final_abs_R - res.transfer_baseline_abs_R) > 1.0e-12) {
                throw std::runtime_error("transfer option does not match baseline");
            }
            baseline = res.transfer_baseline_abs_R;
            all_converged = all_converged && r.converged;
            write_run(body, res, seconds, exec.sweeps);
            summary << "summary kernel=" << stage1_kernel_name(kind)
                    << " converged=" << r.converged << " iterations=" << r.iteration_count
                    << " abs_R_WTI=" << r.final_abs_R
                    << " delta=" << r.final_abs_R - baseline
                    << " abs_K_pair=" << r.final_abs_K_pair
                    << " abs_Gamma0_minus_bare=" << r.final_abs_Gamma0_minus_bare
                    << " seconds=" << seconds << '\n';
            if (env.rank() == 0) {
                std::cout << stage1_kernel_name(kind) << " converged=" << r.converged
                          << " iters=" << r.iteration_count << std::scientific
                          << std::setprecision(16) << " abs_R=" << r.final_abs_R
                          << " seconds=" << seconds << std::endl;
            }
        }
        set_transfer_row_executor(nullptr);
        if (env.rank() == 0) {
            std::ofstream o(path);
            o << std::scientific << std::setprecision(16)
              << "claim=plausibility_only\nphysics_sc_claimed=0\n"
              << "stage=1_kernel_select\nmixing=off\nupdate=direct_substitution\n"
              << "feedback=Gamma0->Lambda->I_t->K->Sigma->G->Gamma\n"
              << "quadrature=sinc\nnew_channel=0\ns_0=unassigned\nepsilon_WTI=unassigned\n"
              << "r_WTI=undefined\nwt_projection=off\ncomputeBerezinian_called=0\n"
              << "constructive_residual_kept_separate=1\n"
              << "exec=" << exec_name << "\nranks=" << d.ranks()
              << "\nthreads_per_rank=" << env.host_threads()
              << "\nhost_backend=" << env.host_backend()
              << "\nbaseline_abs_R_WTI=" << baseline
              << "\nbaseline_source=serial_transfer_kernel_fixed_point"
              << "\none_point_parquet_limit_error=" << limit_error << "\n\n"
              << summary.str() << body.str();
            if (!o) {
                throw std::runtime_error("failed to write " + path);
            }
        }
        return all_converged ? 0 : 3;
    } catch (const std::exception& e) {
        std::cerr << "kernel select check failed: " << e.what() << '\n';
        env.abort(1);
    }
}
