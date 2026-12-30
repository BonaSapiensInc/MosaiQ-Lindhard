/* ==========================================================================
 * Stage-2 octagon feedback check. Not a promotion gate.
 *   stage2_octagon_check --out=<record> [--schur=split-boson|legacy|off|split-keep|split-coulomb]
 *     [--exec=kokkos|mpi|serial]
 *     [--nr=<n>] [--nmu=<n>] [--nw=<n>] [--nphi=<n>] [--nq=<n>] [--kmax=<x>]
 *     [--max-iter=<n>] [--tol=<x>]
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

void put_pol(std::ostream& o, const std::string& k, const oct::Polarization& p)
{
    put(o, k.c_str(), p.P_red);
    put(o, (k + "_abs").c_str(), p.P);
    put(o, (k + "_no_vertex").c_str(), p.P_no_vertex);
}

}  // namespace

int main(int argc, char** argv)
{
    std::map<std::string, std::string> arg{{"schur", "split-boson"},
                                           {"exec", "kokkos"}};
    const std::vector<std::string> known{"schur", "exec", "tol", "out", "nr", "nmu", "nw", "nphi",
                                         "nq", "kmax", "max-iter"};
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
        std::cerr << "usage: --out=<record> [--schur=split-boson|legacy|off|split-keep|split-coulomb] [--exec=kokkos|mpi|serial]\n";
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

        HedinStage2OctagonOptions s2;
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
        getd("kmax", opt.grid.k_max_bar);

        const std::map<std::string, oct::SchurMode> modes{
            {"legacy", oct::SchurMode::Legacy}, {"off", oct::SchurMode::Off},
            {"split-keep", oct::SchurMode::SplitKeep},
            {"split-boson", oct::SchurMode::SplitBoson},
            {"split-coulomb", oct::SchurMode::SplitCoulomb}};
        if (modes.count(arg["schur"]) == 0) {
            throw std::invalid_argument("unknown schur mode");
        }
        s2.schur_mode = modes.at(arg["schur"]);
        s2.use_schur = s2.schur_mode != oct::SchurMode::Off;
        const bool split = arg["schur"].starts_with("split");
        const bool exact = split && s2.schur_mode != oct::SchurMode::SplitKeep;
        const auto r = run_hedin_stage2_octagon_sc(HedinLoopOptions{}, s2);
        if (!r.mixing_off || r.compute_berezinian_called || !r.chi_frozen) {
            throw std::runtime_error("stage-2 constraints violated");
        }
        if (mode != "serial" && exec.calls == 0) {
            throw std::runtime_error("parallel path was not used");
        }
        if (env.rank() != 0) {
            return r.converged ? 0 : 3;
        }
        std::ofstream o(path);
        o << std::scientific << std::setprecision(16);
        const auto& s1 = r.stage1;
        const auto& f1 = s1.iterations.back();
        const auto& f = r.iterations.back();
        const auto& fi = f.inner.back();
        o << "claim=plausibility_only\nphysics_sc_claimed=0\nstage=2_hedin_octagon_sc\n"
          << "mixing=off\nupdate=direct_substitution\nkernel=full\nsignature="
          << dyn::dependence_signature(s1.dependence) << '\n'
          << "feedback=G,Gamma->P,Pi->W,D->Lambda0,K_phonon->K->Sigma->G->Gamma\n"
          << "frozen=chi_s,chi_t,chi_u,Gamma_ee_ref,Gamma_ep,Gamma_phph,v,D0\n"
          << "cs_flow=held_at_stage1_values\n"
          << "new_channel=0\ns_0=unassigned\nepsilon_WTI=unassigned\nr_WTI=undefined\n"
          << "wt_projection=off\ncomputeBerezinian_called=0\n"
          << "constructive_residual_kept_separate=1\nconvergence_uses_R_WTI=0\n"
          << "frequency_axis=imaginary_T0\n"
          << "P=-i*int_G(k+q,w+W)G(k,w)Gamma0_d3k_dw/(2pi)^4;(-i)(i)=1_after_Wick_rotation\n"
          << "P_units=reduced_by_species_DOS_m*k_F/(2pi^2)\n"
          << "evaluation_point=external_(q,W)_of_the_WTI_point\n"
          << "minority_and_ion=own_k_F_and_mass_same_absolute_(q,W);"
             "majority_Sigma/E_F_and_Gamma0_carried_at_equal_reduced_(k,w)\n"
          << "W_electron=(1-v*P)W=v\nD=(D0^-1-lambda*Pi*Gamma_phph)D=1\n"
          << "solver=solve_dx_eq_c\nrail=plain\n"
          << "schur_mode=" << arg["schur"] << '\n'
          << "schur_retained=" << r.use_schur << '\n'
          << "schur_merged_into_W=" << (r.schur_mode == oct::SchurMode::Legacy) << '\n';
        if (s2.schur_mode == oct::SchurMode::SplitBoson) {
            o << "schur_blocks=A_ee=I-V*P;B=-g;C=-g^T*P;D_b=D0^-1-lambda*Pi*Gamma_phph;"
                 "V=v*I;g^2=lambda*Gamma_ep_on_majority\n"
              << "D_field=ion_dressed_D_before_electron_screening\n";
        } else if (s2.schur_mode == oct::SchurMode::SplitCoulomb) {
            o << "schur_blocks=(I-V*P)W=V;V=v*z*z^T;z=(1,1,-1);per_species_reduced_P\n";
        } else {
            o << "schur_blocks=A_ee=diag(1-v*P_maj,1-v*P_min);B_ep=C_pe=v;D_pp=1-v*Pi\n"
              << "schur_W=A_tilde*W_ee=v*I;majority=W_ee[0,0]\n";
        }
        if (split) {
            o << "split=W_tot=W_el+W_ion;W=W_el\n";
        }
        if (exact) {
            o << "W_el=solve(A_ee,V_ee)->Lambda0_only\n"
              << "W_tot=solve(A_tilde,V_ee-B*solve(D_b,R))\n"
              << "D_tilde=compute_schur_dx_eq_c(D_b,C,B,A_ee);D_full=solve(D_tilde,1)\n"
              << "W_ion=g_left*D_full*g_right\n";
        }
        o << "Lambda0_n=Lambda0*Re(W_n)/Re(W_0)\nLambda=Lambda0_n*Gamma0/Gamma0_ref\n"
          << "K_phonon=" << (exact ? "W_ion" : "lambda*D*Gamma_ep")
          << "\nSigma=int_(I_t+K_phonon)*G\n"
          << "inner_start=previous_outer_state\n"
          << "momentum_quadrature=sinc_k=k_F(1+c_sinh(u)),mu=tanh(s),cell_averaged_G\n"
          << "frequency_quadrature=gauss_legendre_w=E_F*t/(1-t)\n"
          << "n_r=" << s1.n_r << " n_mu=" << opt.grid.n_mu << " n_k=" << s1.n_k
          << " n_w=" << s1.n_w << " n_phi=" << opt.grid.n_phi
          << " n_q_table=" << opt.grid.n_q_table << '\n'
          << "k_cut_bar=" << s1.k_cut_bar << "\nq=" << s1.q << "\nW_ext=" << s1.W << '\n'
          << "k_f=" << s1.k_f << " k_f_minority=" << r.k_f_minority << " k_f_ion=" << r.k_f_ion
          << " ion_mass=" << r.ion_mass << '\n'
          << "v=" << r.v << " lambda=" << r.lambda << '\n'
          << "inner_tol=" << opt.tol << "\nouter_tol=" << s2.tol << "\nouter_max_iter="
          << s2.max_iter << '\n'
          << "exec=" << mode << " ranks=" << d.ranks() << " threads_per_rank="
          << env.host_threads() << " backend=" << env.host_backend()
          << " parallel_calls=" << exec.calls << '\n'
          << "baseline_abs_R_WTI=" << r.baseline_abs_R
          << "\nbaseline_source=stage1_dynamic_full\nstage1_inputs";
        put(o, "P", r.P0);
        put(o, "P_min", r.P_minority0);
        put(o, "Pi", r.Pi0);
        put(o, "W", r.W0);
        put(o, "D", r.D0);
        put(o, "Lambda0", s1.Lambda0_input);
        put(o, "K_phonon", s1.K_phonon_input);
        put(o, "Gamma0_ref", s1.Gamma0_ref_input);
        put(o, "Gamma_ep", r.Gamma_ep);
        put(o, "Gamma_phph", r.Gamma_phph);
        o << "\nbare_check P=" << r.bare_P.real() << " P_lindhard=" << r.lindhard_P.real()
          << " P_min=" << r.bare_P_minority.real()
          << " P_min_lindhard=" << r.lindhard_P_minority.real() << " Pi=" << r.bare_Pi.real()
          << " Pi_lindhard=" << r.lindhard_Pi.real() << "\n\n";
        o << "summary converged=" << r.converged << " iterations=" << r.iterations.size()
          << " fixed_point_residual=" << r.final_fixed_point_residual
          << " abs_R_WTI=" << r.final_abs_R << " stage1_abs_R_WTI=" << f1.abs_R
          << " delta_vs_baseline=" << r.final_abs_R - r.baseline_abs_R
          << " ratio_vs_baseline=" << r.final_abs_R / r.baseline_abs_R
          << " abs_R_bare=" << fi.abs_R_bare_vertex << " abs_K_pair=" << fi.abs_K_pair
          << " abs_I_t_pair=" << std::abs(fi.I_t_pair)
          << " abs_G0_m_bare=" << fi.abs_Gamma0_minus_bare
          << " abs_Gvec_m_bare=" << fi.abs_Gamma_vec_minus_bare
          << " W=" << f.W.real() << " K_phonon=" << f.K_phonon;
        if (split) {
            o << " W_el=" << f.split.W_el.real() << " W_ion=" << f.split.W_ion.real()
              << " W_tot=" << f.split.W_tot.real();
        }
        o << " seconds=" << r.seconds_total << " stage1_s=" << s1.seconds_total << "\n\n";
        o << "[stage1]\n";
        for (const auto& it : s1.iterations) {
            o << "inner=" << it.iteration;
            put_inner(o, it);
            o << '\n';
        }
        o << "\n[stage2]\n# P,Pi,W,D of row n come from the state of row n-1;"
             " Sigma,Gamma,R are the reclosed state of row n\n"
             "# deltas of iter=0 are against the stage-1 inputs\n";
        for (const auto& it : r.iterations) {
            o << "iter=" << it.iteration;
            put_pol(o, "P", it.P_majority);
            put_pol(o, "P_min", it.P_minority);
            put_pol(o, "Pi", it.Pi);
            put(o, "P_x0_abs", it.P_majority.P_x);
            o << " abs_continuity=" << std::abs(it.P_majority.continuity);
            put(o, "W_electron", it.W_electron);
            put(o, "W", it.W);
            put(o, "D", it.D);
            o << " r_dx_W=" << it.r_dx_W << " r_dx_D=" << it.r_dx_D;
            if (r.use_schur) {
                const auto& c = it.schur;
                put(o, "A_ee00", c.A_ee[0]);
                put(o, "A_ee11", c.A_ee[3]);
                put(o, "D_pp", c.D_pp);
                put(o, "X0", c.X[0]);
                put(o, "A_tilde00", c.A_tilde[0]);
                put(o, "A_tilde01", c.A_tilde[1]);
                put(o, "A_tilde10", c.A_tilde[2]);
                put(o, "A_tilde11", c.A_tilde[3]);
                put(o, "W_ee00", c.W_ee[0]);
                put(o, "W_ee01", c.W_ee[1]);
                put(o, "W_ee11", c.W_ee[3]);
                o << " r_schur=" << c.r_schur << " r_dx_W_ee=" << c.r_dx
                  << " ldlt_fallback=" << c.ldlt_fallback;
            }
            if (split) {
                o << " W_el=" << it.split.W_el.real() << " W_tot=" << it.split.W_tot.real()
                  << " W_ion=" << it.split.W_ion.real();
                if (exact) {
                    o << " g_left=" << it.split.g_left.real()
                      << " g_right=" << it.split.g_right.real()
                      << " D_tilde=" << it.split.D_tilde.real()
                      << " r_schur_D=" << it.split.r_schur_D
                      << " D_full=" << it.split.D_full.real()
                      << " split_identity_error=" << it.split.identity_error;
                }
            }
            o << " Lambda0=" << it.Lambda0 << " K_phonon=" << it.K_phonon;
            put_inner(o, it.inner.back());
            o << " inner_converged=" << it.inner_converged << " inner_iterations="
              << it.inner.size() << " d_P=" << it.d_P << " d_P_min=" << it.d_P_minority
              << " d_Pi=" << it.d_Pi << " d_A_tilde=" << it.d_A_tilde << " d_W=" << it.d_W
              << " d_D=" << it.d_D << " d_K_phonon=" << it.d_K_phonon
              << " d_Sigma=" << it.d_Sigma << " d_Gamma=" << it.d_Gamma << " d_I_t=" << it.d_I_t
              << " fixed_point_residual=" << it.fixed_point_residual
              << " outer_s=" << it.seconds_outer << " inner_s=" << it.seconds_inner << '\n';
        }
        o << "\n[stage2_inner]\n";
        for (const auto& it : r.iterations) {
            for (const auto& in : it.inner) {
                o << "outer=" << it.iteration << " inner=" << in.iteration;
                put_inner(o, in);
                o << '\n';
            }
        }
        o.flush();
        if (!o) {
            throw std::runtime_error("failed to write " + path);
        }
        std::cout << std::scientific << std::setprecision(10) << "stage2 conv=" << r.converged
                  << " it=" << r.iterations.size() << " R1=" << f1.abs_R << " R2=" << r.final_abs_R
                  << " fp=" << r.final_fixed_point_residual << " t=" << r.seconds_total
                  << std::endl;
        return r.converged ? 0 : 3;
    } catch (const std::exception& e) {
        std::cerr << "stage-2 octagon check failed: " << e.what() << '\n';
        env.abort(1);
    }
}
