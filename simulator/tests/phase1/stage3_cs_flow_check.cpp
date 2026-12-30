/* ==========================================================================
 * Stage-3 outer CS flow check. Not a promotion gate.
 *   stage3_cs_flow_check --out=<record> [--steps=<n>] [--dell=<x>]
 *     [--exec=kokkos|mpi|serial] [--nr=<n>] [--nmu=<n>] [--nw=<n>] [--nphi=<n>]
 *     [--nq=<n>] [--kmax=<x>] [--max-iter=<n>] [--tol=<x>]
 *     [--omega=<W/E_F>] [--q=<q/k_F>] [--npair=<n>] [--slice=1]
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

void put_inner(std::ostream& o, const HedinStage1DynamicIteration& it)
{
    o << " abs_R=" << it.abs_R;
    put(o, "R", it.residual);
    put(o, "Lambda", it.parquet.Lambda);
    put(o, "I_t_avg", it.parquet.I_t);
    put(o, "Phi_s_avg", it.parquet.Phi_s);
    put(o, "Phi_t", it.parquet.Phi_t);
    put(o, "Phi_u_avg", it.parquet.Phi_u);
    put(o, "K_avg", it.K_avg);
    put(o, "Sigma_k", it.Sigma_k);
    put(o, "Sigma_kq", it.Sigma_k_plus_q);
    put(o, "Gamma0", it.Gamma0);
    put(o, "Gamma_x", it.Gamma_x);
    put(o, "pair", it.pair_integral);
    put(o, "K_pair", it.kernel_pair);
    put(o, "I_t_pair", it.I_t_pair);
    o << " abs_K_pair=" << it.abs_K_pair << " abs_G0_m_bare=" << it.abs_Gamma0_minus_bare
      << " abs_Gvec_m_bare=" << it.abs_Gamma_vec_minus_bare << " abs_dSigma=" << it.abs_delta_Sigma
      << " abs_R_bare=" << it.abs_R_bare_vertex << " abs_R_constructive=" << it.abs_R_constructive
      << " inner_fixed_point_residual=" << it.fixed_point_residual
      << " equation_residual=" << it.equation_residual << " parquet_residual=" << it.parquet.residual
      << " rank=" << it.factor_rank << " factor_error=" << it.factor_error;
}

void put_slice(std::ostream& o, const HedinStage2OctagonResult& r,
                  const HedinStage1DynamicOptions& opt, bool force)
{
    const auto& s1 = r.stage1;
    if (!s1.finite_w && !force) {
        return;
    }
    const double e_f = 0.5 * s1.k_f * s1.k_f;
    o << "\n[omega_slice]\nfinite_w_path=" << s1.finite_w << '\n'
      << "q_bar=" << s1.q / s1.k_f << " omega_bar=" << s1.W / e_f
      << " omega_p_bar=" << s1.omega_p_bar << " omega_over_omega_p=" << s1.W / e_f / s1.omega_p_bar
      << '\n';
    if (s1.finite_w) {
        o << "pair_quadrature=composite_gauss_legendre_breakpoints_w=-W,0"
          << " n_sub=" << opt.grid.n_pair_sub << '\n'
          << "pair_identity=int_f*GG=int_f*(Ga-Gb)/D0+int_(f(w)-f(w-W))*Gb/D0+int_f*GG*(D0-d)/D0\n"
          << "sigma_legs=both_on_common_absolute_nodes;C1_cubic_hermite_in_asinh(w/(0.05E_F))\n"
          << "transfer=equal_reduced_(k,w);edge_value_held_beyond_source_range\n";
    }
    o << "channels=chi_t(q,W);chi_s(|k+k'+q|,w+w'+W);chi_u(|k-k'|,w-w')_via_I_u\n"
      << "baseline_W0_split_boson_abs_R=4.0489328127015249e-08\n"
      << "bare_check P=" << r.bare_P.real() << " P_lindhard=" << r.lindhard_P.real()
      << " P_min=" << r.bare_P_minority.real()
      << " P_min_lindhard=" << r.lindhard_P_minority.real() << " Pi=" << r.bare_Pi.real()
      << " Pi_lindhard=" << r.lindhard_Pi.real() << "\nchannels";
    put(o, "chi_t", s1.chi_t);
    put(o, "chi_s_ext", s1.chi_s_ext);
    put(o, "chi_u_ext", s1.chi_u_ext);
    put(o, "chi_s_avg", s1.chi_s_avg);
    put(o, "chi_u_avg", s1.chi_u_avg);
    const auto& f = r.iterations.back();
    o << "\nstage1_abs_R=" << s1.iterations.back().abs_R << "\nstage2";
    put(o, "P", f.P_majority.P_red);
    put(o, "P_no_vertex", f.P_majority.P_no_vertex);
    put(o, "P_min", f.P_minority.P_red);
    put(o, "Pi", f.Pi.P_red);
    put(o, "Pi_no_vertex", f.Pi.P_no_vertex);
    put(o, "P_abs", f.P_majority.P);
    put(o, "continuity", f.P_majority.continuity);
    put(o, "W_el", f.split.W_el);
    put(o, "W_ion", f.split.W_ion);
    put(o, "D", f.D);
    put(o, "D_full", f.split.D_full);
    o << "\n\n";
}

}  // namespace

int main(int argc, char** argv)
{
    std::map<std::string, std::string> arg{{"exec", "kokkos"}};
    const std::vector<std::string> known{"steps", "dell", "exec", "tol", "out", "nr", "nmu", "nw", "nphi",
                                         "nq", "kmax", "max-iter", "omega", "q", "npair", "slice"};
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
        std::cerr << "usage: --out=<record> [--steps=<n>] [--dell=<x>] [--exec=kokkos|mpi|serial]\n";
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

        HedinStage3FlowOptions fl;
        HedinStage2OctagonOptions& s2 = fl.octagon;
        HedinStage1DynamicOptions& opt = s2.inner;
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
        geti("max-iter", s2.max_iter);
        getd("tol", s2.tol);
        geti("steps", fl.n_steps);
        getd("dell", fl.d_ell);
        getd("kmax", opt.grid.k_max_bar);
        getd("omega", opt.omega_bar);
        getd("q", opt.q_bar);
        if (arg.count("npair") != 0) {
            opt.grid.n_pair_sub = std::stoi(arg["npair"]);
        }

        const auto r = run_hedin_stage3_cs_flow(HedinLoopOptions{}, fl);
        if (!r.mixing_off || r.compute_berezinian_called || !r.windows_unmixed ||
            !r.cross_feedback_isolated) {
            throw std::runtime_error("stage-3 constraints violated");
        }
        if (mode != "serial" && exec.calls == 0) {
            throw std::runtime_error("parallel path was not used");
        }
        if (env.rank() != 0) {
            return r.closed ? 0 : 3;
        }
        std::ofstream o(path);
        o << std::scientific << std::setprecision(16);
        const auto& s1 = r.stage2.stage1;
        const auto& p0 = r.points.front();
        const auto& pf = r.points.back();
        o << "claim=plausibility_only\nphysics_sc_claimed=0\nstage=3_cs_outer_flow\n"
          << "mixing=off\nupdate=direct_substitution\nkernel=full\nsignature="
          << dyn::dependence_signature(s1.dependence) << '\n'
          << "nesting=ell_flow>stage2_split_boson_octagon>stage1_full\n"
          << "ell=0_is_stage2_fixed_point;initial_vertices_carry_the_stage1_diagnostic_CS_step\n"
          << "integrator=forward_euler_equivalent_to_apply_cs_rg_one_step\n"
          << "euler_equivalence_error=" << r.euler_equivalence_error << '\n'
          << "beta_ee=Gamma_ee*W*GG\nbeta_eph=Gamma_ep*D*GG\nbeta_phph=Gamma_phph*Pi*D\n"
          << "driver_W=W_el\ndriver_D=D_full\ndriver_Pi=Pi_reduced\n"
          << "driver_GG=integrated_dressed_pair/DOS\n"
          << "windows_unmixed=1\nd_ell_ph=d_ell_e*dual_omega\ncross_feedback=isolated\n"
          << "Gamma_ee->Lambda0*=Gamma_ee(ell)/Gamma_ee(0);Gamma0_ref_held_at_ell=0\n"
          << "Gamma_ep->g^2=lambda*Gamma_ep\nGamma_phph->D_b=D0^-1-lambda*Pi*Gamma_phph\n"
          << "step_order=advance_vertices;rebuild_D_by_solve_dx_eq_c;reclose_stage2;"
             "reclose_stage1_inside\n"
          << "frozen=chi_s,chi_t,chi_u,v,D0\n"
          << "new_channel=0\ns_0=unassigned\nepsilon_WTI=unassigned\nr_WTI=undefined\n"
          << "wt_projection=off\ncomputeBerezinian_called=0\n"
          << "constructive_residual_kept_separate=1\nconvergence_uses_R_WTI=0\n"
          << "flow_wti_tracking=delta_abs_R=|R(ell)|-|R(ell-d_ell)|;no_acceptance_gate\n"
          << "n_steps=" << fl.n_steps << " d_ell_e=" << fl.d_ell
          << " dual_omega=" << r.dual_omega << '\n'
          << "n_r=" << s1.n_r << " n_mu=" << opt.grid.n_mu << " n_k=" << s1.n_k
          << " n_w=" << s1.n_w << " n_phi=" << opt.grid.n_phi
          << " n_q_table=" << opt.grid.n_q_table << '\n'
          << "k_cut_bar=" << s1.k_cut_bar << " q=" << s1.q << " W_ext=" << s1.W << '\n'
          << "inner_tol=" << opt.tol << " octagon_tol=" << s2.tol << '\n'
          << "exec=" << mode << " ranks=" << d.ranks() << " threads_per_rank="
          << env.host_threads() << " backend=" << env.host_backend()
          << " parallel_calls=" << exec.calls << '\n'
          << "baseline_abs_R_WTI=" << r.baseline_abs_R
          << "\nbaseline_source=stage2_split_boson\n\n";
        double max_step = 0.0, max_fp = 0.0;
        for (const auto& p : r.points) {
            max_step = std::max(max_step, std::abs(p.delta_abs_R));
            max_fp = std::max(max_fp, p.fixed_point_residual);
        }
        put_slice(o, r.stage2, opt, arg.count("slice") != 0);
        o << "summary closed=" << r.closed << " steps_done=" << r.points.size() - 1
          << " ell_e=" << pf.ell_e << " ell_ph=" << pf.ell_ph << " abs_R_WTI=" << pf.abs_R
          << " ell0_abs_R_WTI=" << p0.abs_R
          << " delta_vs_baseline=" << pf.abs_R - r.baseline_abs_R
          << " ratio_vs_baseline=" << pf.abs_R / r.baseline_abs_R
          << " max_abs_step_delta_R=" << max_step
          << " final_fixed_point_residual=" << pf.fixed_point_residual
          << " max_fixed_point_residual=" << max_fp << " Gamma_ee=" << pf.vertices.ee
          << " Gamma_ep=" << pf.vertices.ep << " Gamma_phph=" << pf.vertices.phph
          << " seconds=" << r.seconds_total << "\n\n[flow]\n";
        for (const auto& p : r.points) {
            const auto& it = p.octagon.back();
            o << "step=" << p.step << " ell_e=" << p.ell_e << " ell_ph=" << p.ell_ph
              << " Gamma_ee=" << p.vertices.ee << " Gamma_ep=" << p.vertices.ep
              << " Gamma_phph=" << p.vertices.phph;
            if (p.step > 0) {
                o << " beta_ee=" << p.flow.beta.ee << " beta_eph=" << p.flow.beta.ep
                  << " beta_phph=" << p.flow.beta.phph << " drv_W=" << p.flow.drivers.W
                  << " drv_D=" << p.flow.drivers.D << " drv_Pi=" << p.flow.drivers.Pi
                  << " drv_GG=" << p.flow.drivers.GG;
                if (s1.finite_w) {
                    o << " slice_q=" << p.flow.q << " slice_W=" << p.flow.W;
                }
            }
            o << " D_rebuilt=" << p.D_rebuilt.real() << " D_full_rebuilt=" << p.D_full_rebuilt.real()
              << " r_dx_rebuilt=" << p.r_dx_rebuilt << " P=" << it.P_majority.P_red.real()
              << " Pi=" << it.Pi.P_red.real() << " W_el=" << it.split.W_el.real()
              << " W_ion=" << it.split.W_ion.real() << " W_tot=" << it.split.W_tot.real()
              << " D=" << it.D.real() << " D_full=" << it.split.D_full.real()
              << " Lambda0=" << it.Lambda0 << " K_phonon=" << it.K_phonon
              << " r_schur=" << it.schur.r_schur;
            put_inner(o, it.inner.back());
            if (p.step > 0) {
                o << " delta_abs_R=" << p.delta_abs_R
                  << " d_abs_R_dell=" << p.delta_abs_R / fl.d_ell;
                put(o, "delta_R", p.delta_R);
                put(o, "dR_dell", p.dR_dell);
                put(o, "delta_q_dGamma", p.delta_q_dGamma);
                put(o, "delta_Sigma1_m_Sigma2", p.delta_dSigma);
            } else {
                o << " delta_abs_R=n/a d_abs_R_dell=n/a";
            }
            o << " converged=" << p.converged << " octagon_iterations=" << p.octagon.size()
              << " fixed_point_residual=" << p.fixed_point_residual << " seconds=" << p.seconds
              << '\n';
        }
        o << "\n[octagon_iterations]\n";
        for (const auto& p : r.points) {
            for (const auto& it : p.octagon) {
                const auto& in = it.inner.back();
                o << "flow_step=" << p.step << " iter=" << it.iteration << " abs_R=" << in.abs_R
                  << " P=" << it.P_majority.P_red.real() << " Pi=" << it.Pi.P_red.real()
                  << " W_el=" << it.split.W_el.real() << " K_phonon=" << it.K_phonon
                  << " D_full=" << it.split.D_full.real() << " inner_iterations="
                  << it.inner.size() << " inner_converged=" << it.inner_converged
                  << " inner_fixed_point_residual=" << in.fixed_point_residual
                  << " fixed_point_residual=" << it.fixed_point_residual << '\n';
            }
        }
        o.flush();
        if (!o) {
            throw std::runtime_error("failed to write " + path);
        }
        std::cout << std::scientific << std::setprecision(10) << "stage3 closed=" << r.closed
                  << " R0=" << p0.abs_R << " R=" << pf.abs_R
                  << " fp=" << pf.fixed_point_residual << " t=" << r.seconds_total << std::endl;
        return r.closed ? 0 : 3;
    } catch (const std::exception& e) {
        std::cerr << "stage-3 flow check failed: " << e.what() << '\n';
        env.abort(1);
    }
}
