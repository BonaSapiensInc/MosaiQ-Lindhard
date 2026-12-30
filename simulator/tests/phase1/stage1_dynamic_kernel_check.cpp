/* ==========================================================================
 * Stage-1 dynamic kernel check. Not a promotion gate.
 *   stage1_dynamic_kernel_check --out=<record>
 *     [--kernel=full|k_indep_omega_transfer|k_transfer_omega_indep|both_transfer|all]
 *     [--exec=kokkos|mpi|serial] [--nr=<n>] [--nmu=<n>] [--nw=<n>] [--nphi=<n>]
 *     [--nq=<n>] [--kmax=<x>] [--omega=<W/E_F>] [--q=<q/k_F>] [--max-iter=<n>]
 * Existing files are never overwritten.
 * ========================================================================== */

#include "mosaiq/lindhard/concurrency/MpiEnvironment.hpp"
#include "mosaiq/lindhard/concurrency/ParallelDispatcher.hpp"
#include "mosaiq/lindhard/phase1/HedinLoop.hpp"

#include <cmath>
#include <complex>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef MOSAIQ_LINDHARD_DYNAMIC_KERNEL
#define MOSAIQ_LINDHARD_DYNAMIC_KERNEL "full"
#endif

namespace {

using namespace mosaiq::lindhard::phase1;
namespace cc = mosaiq::lindhard::concurrency;
using Z = std::complex<double>;

class Executor final : public dyn::KOmegaExecutor {
public:
    explicit Executor(cc::ParallelDispatcher d)
        : d_{d}
    {
    }
    void map_kw(std::size_t n_k, std::size_t n_w, std::size_t width, std::span<double> out,
                const CellKernel& fn) const override
    {
        d_.map_kw(n_k, n_w, width, out, fn);
        ++calls;
    }
    mutable long calls{0};

private:
    cc::ParallelDispatcher d_;
};

void put(std::ostream& o, const char* key, Z v)
{
    o << ' ' << key << "_re=" << v.real() << ' ' << key << "_im=" << v.imag();
}

}  // namespace

int main(int argc, char** argv)
{
    std::map<std::string, std::string> arg{{"kernel", MOSAIQ_LINDHARD_DYNAMIC_KERNEL},
                                           {"exec", "kokkos"}};
    const std::vector<std::string> known{"kernel", "exec", "out", "nr", "nmu", "nw", "nphi",
                                         "nq", "kmax", "omega", "q", "max-iter"};
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        const auto eq = a.find('=');
        const std::string key = (a.starts_with("--") && eq != std::string::npos)
                                    ? a.substr(2, eq - 2)
                                    : std::string{};
        bool ok = false;
        for (const auto& k : known) {
            ok = ok || k == key;
        }
        if (!ok) {
            std::cerr << "unknown argument " << a << '\n';
            return 2;
        }
        arg[key] = a.substr(eq + 1);
    }
    if (arg["out"].empty()) {
        std::cerr << "usage: --out=<record> [--kernel=full|k_indep_omega_transfer|"
                     "k_transfer_omega_indep|both_transfer|all] [--exec=kokkos|mpi|serial]\n";
        return 2;
    }
    const std::string mode = arg["exec"];
    const std::string path = arg["out"];
    cc::MpiEnvironment env{argc, argv, mode != "serial"};
    try {
        if (std::filesystem::exists(path)) {
            throw std::runtime_error("output exists; refusing to overwrite " + path);
        }
        cc::ParallelDispatcher d;
        if (mode == "kokkos") {
            d = cc::ParallelDispatcher{cc::KokkosHostPolicy{}};
        } else if (mode == "mpi") {
            d = cc::ParallelDispatcher{cc::MpiKokkosPolicy{}};
            if (!cc::ParallelDispatcher::mpi_runtime_available()) {
                throw std::runtime_error("built without MPI");
            }
        } else if (mode != "serial") {
            throw std::invalid_argument("unknown exec");
        }
        if (mode != "serial" && !d.uses_kokkos()) {
            throw std::runtime_error("built without Kokkos");
        }
        if (mode != "mpi" && env.size() > 1) {
            throw std::runtime_error("multiple ranks need --exec=mpi");
        }
        const Executor exec{d};

        HedinStage1DynamicOptions opt;
        opt.executor = mode == "serial" ? nullptr : &exec;
        const auto geti = [&](const char* k, int& v) {
            if (arg.count(k) != 0) {
                v = std::stoi(arg[k]);
            }
        };
        const auto getd = [&](const char* k, double& v) {
            if (arg.count(k) != 0) {
                v = std::stod(arg[k]);
            }
        };
        geti("nr", opt.grid.n_below);
        geti("nmu", opt.grid.n_mu);
        geti("nw", opt.grid.n_w_half);
        geti("nphi", opt.grid.n_phi);
        geti("nq", opt.grid.n_q_table);
        geti("max-iter", opt.max_iter);
        getd("kmax", opt.grid.k_max_bar);
        getd("omega", opt.omega_bar);
        getd("q", opt.q_bar);

        std::vector<dyn::KernelDependence> kinds;
        if (arg["kernel"] == "all") {
            kinds.assign(dyn::all_dependences.begin(), dyn::all_dependences.end());
        } else {
            kinds.push_back(dyn::parse_dependence(arg["kernel"]));
        }

        std::ostringstream head, summary, body;
        for (auto* s : {&head, &summary, &body}) {
            *s << std::scientific << std::setprecision(16);
        }
        bool all_ok = true;
        for (const auto kind : kinds) {
            opt.dependence = kind;
            exec.calls = 0;
            const auto r = run_hedin_stage1_dynamic_kernel_sc(HedinLoopOptions{}, opt);
            if (!r.mixing_off || r.compute_berezinian_called || !r.frozen_inputs) {
                throw std::runtime_error("stage-1 constraints violated");
            }
            if (mode != "serial" && exec.calls == 0) {
                throw std::runtime_error("parallel path was not used");
            }
            all_ok = all_ok && r.converged;
            if (head.tellp() == 0) {
                head << "claim=plausibility_only\nphysics_sc_claimed=0\n"
                     << "stage=1_dynamic_kernel\nmixing=off\nupdate=direct_substitution\n"
                     << "feedback=Gamma0->Lambda->I_t->K->Sigma->G->Gamma\n"
                     << "frozen=P,Pi,W,D,K_phonon,chi_s,chi_t,chi_u\n"
                     << "new_channel=0\ns_0=unassigned\nepsilon_WTI=unassigned\nr_WTI=undefined\n"
                     << "wt_projection=off\ncomputeBerezinian_called=0\n"
                     << "constructive_residual_kept_separate=1\n"
                     << "frequency_axis=imaginary_T0\n"
                     << "measure=d3k/(2pi)^3*dw/(2pi)\n"
                     << "I_t_full=Lambda+Phi_u(|k-k'|,w-w')+Phi_s(|k+k'+q|,w+w'+W)\n"
                     << "K=I_t+K_phonon\n"
                     << "reduction=reference_cut_outer_leg_on_fermi_surface_w=0\n"
                     << "chi_t_u=lindhard_imaginary_axis\n"
                     << "chi_s=-particle_particle_bubble_states_below_k_cut\n"
                     << "pp_nu_floor_EF=" << dyn::pp_nu_floor << '\n'
                     << "parquet=channel_projected_coupled\n"
                     << "Sigma=int_K_G_dk_dw\nchemical_potential_shift=Re_Sigma(k_F,0)\n"
                     << "couplings=real_parts_of_frozen_inputs\n"
                     << "momentum_quadrature=sinc_k=k_F(1+c_sinh(u)),mu=tanh(s),cell_averaged_G\n"
                     << "frequency_quadrature=gauss_legendre_w=E_F*t/(1-t)\n"
                     << "azimuth=averaged_m0_m1\n"
                     << "n_r=" << r.n_r << " n_mu=" << opt.grid.n_mu << " n_k=" << r.n_k
                     << " n_w=" << r.n_w << " n_phi=" << opt.grid.n_phi
                     << " n_q_table=" << opt.grid.n_q_table << '\n'
                     << "k_cut_bar=" << r.k_cut_bar << "\nw_min=" << r.w_min
                     << "\nw_max=" << r.w_max << "\nq=" << r.q << "\nW_ext=" << r.W << '\n'
                     << "factor_tol=" << opt.grid.factor_tol << "\nfixed_point_tol=" << opt.tol
                     << "\nbare_pair_over_dos=" << r.bare_pair_over_dos << '\n';
                if (r.finite_w) {
                    head << "finite_w_pair_quadrature=composite_gauss_legendre_breakpoints_w=-W,0;"
                            "rearranged_GG_identity;both_sigma_legs_on_common_nodes\n";
                }
                head
                     << "inputs";
                put(head, "Lambda0", r.Lambda0_input);
                put(head, "Gamma0_ref", r.Gamma0_ref_input);
                put(head, "K_phonon", r.K_phonon_input);
                put(head, "chi_t", r.chi_t);
                head << "\nexec=" << mode << " ranks=" << d.ranks()
                     << " threads_per_rank=" << env.host_threads()
                     << " backend=" << env.host_backend() << '\n'
                     << "baseline_abs_R_WTI=" << r.baseline_abs_R
                     << "\nbaseline_source=static_slice_parquet_kernel_local_sigma\n\n";
            }
            const auto& f = r.iterations.back();
            double tk = 0.0, ta = 0.0;
            for (const auto& it : r.iterations) {
                tk += it.seconds_kernel;
                ta += it.seconds_apply;
            }
            summary << "summary kernel=" << dyn::dependence_name(kind)
                    << " converged=" << r.converged << " iterations=" << r.iterations.size()
                    << " abs_R_WTI=" << f.abs_R << " delta_vs_baseline=" << f.abs_R - r.baseline_abs_R
                    << " abs_R_bare=" << f.abs_R_bare_vertex << " abs_dSigma=" << f.abs_delta_Sigma
                    << " abs_K_pair=" << f.abs_K_pair << " abs_I_t_pair=" << std::abs(f.I_t_pair)
                    << " abs_G0_m_bare=" << f.abs_Gamma0_minus_bare
                    << " abs_Gvec_m_bare=" << f.abs_Gamma_vec_minus_bare
                    << " seconds=" << r.seconds_total
                    << " setup_s=" << r.seconds_setup << " kernel_s=" << tk << " apply_s=" << ta
                    << '\n';
            body << "\n[kernel=" << dyn::dependence_name(kind) << "]\nsignature="
                 << dyn::dependence_signature(kind) << "\nparallel_calls=" << exec.calls << '\n';
            for (const auto& it : r.iterations) {
                body << "iter=" << it.iteration << " abs_R=" << it.abs_R;
                put(body, "R", it.residual);
                put(body, "Lambda", it.parquet.Lambda);
                put(body, "I_t_avg", it.parquet.I_t);
                put(body, "Phi_s_avg", it.parquet.Phi_s);
                put(body, "Phi_t", it.parquet.Phi_t);
                put(body, "Phi_u_avg", it.parquet.Phi_u);
                put(body, "K_avg", it.K_avg);
                put(body, "Sigma_k", it.Sigma_k);
                put(body, "Sigma_kq", it.Sigma_k_plus_q);
                put(body, "Gamma0", it.Gamma0);
                put(body, "Gamma_x", it.Gamma_x);
                put(body, "pair", it.pair_integral);
                put(body, "K_pair", it.kernel_pair);
                put(body, "I_t_pair", it.I_t_pair);
                body << " abs_K_pair=" << it.abs_K_pair
                     << " abs_G0_m_bare=" << it.abs_Gamma0_minus_bare
                     << " abs_Gvec_m_bare=" << it.abs_Gamma_vec_minus_bare
                     << " abs_dSigma=" << it.abs_delta_Sigma
                     << " abs_R_bare=" << it.abs_R_bare_vertex
                     << " abs_R_constructive=" << it.abs_R_constructive
                     << " fixed_point_residual=" << it.fixed_point_residual
                     << " equation_residual=" << it.equation_residual
                     << " picard=" << it.picard_iterations
                     << " parquet_residual=" << it.parquet.residual
                     << " rank=" << it.factor_rank << " factor_error=" << it.factor_error
                     << " kernel_s=" << it.seconds_kernel << " apply_s=" << it.seconds_apply
                     << '\n';
            }
            if (env.rank() == 0) {
                std::cout << dyn::dependence_name(kind) << " conv=" << r.converged
                          << " it=" << r.iterations.size() << std::scientific
                          << std::setprecision(10) << " R=" << f.abs_R
                          << " Rb=" << f.abs_R_bare_vertex << " KP=" << f.abs_K_pair
                          << " dG0=" << f.abs_Gamma0_minus_bare
                          << " dGv=" << f.abs_Gamma_vec_minus_bare
                          << " pairD=" << r.bare_pair_over_dos << " rank=" << f.factor_rank
                          << std::setprecision(3) << " t=" << r.seconds_total << " setup="
                          << r.seconds_setup << " ker=" << tk << " app=" << ta << std::endl;
            }
        }
        if (env.rank() == 0) {
            std::ofstream o(path);
            o << head.str() << summary.str() << body.str();
            if (!o) {
                throw std::runtime_error("failed to write " + path);
            }
        }
        return all_ok ? 0 : 3;
    } catch (const std::exception& e) {
        std::cerr << "dynamic kernel check failed: " << e.what() << '\n';
        env.abort(1);
    }
}
