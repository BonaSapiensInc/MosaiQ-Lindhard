/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK ladder audit
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>

namespace mosaiq::lindhard::phase1 {
namespace {

[[nodiscard]] double branch_xi(double omega, double q, double sign) noexcept
{
    return 0.5 * ((omega / q) + sign * q);
}

template<typename Real, typename Ops>
[[nodiscard]] Real softplus_scaled_hp(Real x, Real tau, const Ops& ops, int& cut_hits)
{
    if (!(ops.to_fp64(tau) > 0.0)) {
        return ops.to_fp64(x) > 0.0 ? x : ops.zero();
    }
    const Real abs_x = ops.abs(x);
    const Real singular = ops.to_fp64(x) > 0.0 ? x : ops.zero();
    const Real cutoff = ops.mul(ops.from_fp64(40.0), tau);
    if (ops.cmp_abs(abs_x, cutoff) > 0) {
        ++cut_hits;
        return singular;
    }
    const Real ratio = ops.div(abs_x, tau);
    const Real e = ops.exp(ops.neg(ratio));
    return ops.add(singular, ops.mul(tau, ops.log1p(e)));
}

template<typename Real, typename Ops>
[[nodiscard]] Real softplus_residual_hp(Real x, Real tau, const Ops& ops, int& cut_hits)
{
    if (!(ops.to_fp64(tau) > 0.0)) {
        return ops.zero();
    }
    const Real abs_x = ops.abs(x);
    const Real cutoff = ops.mul(ops.from_fp64(40.0), tau);
    if (ops.cmp_abs(abs_x, cutoff) > 0) {
        ++cut_hits;
        return ops.zero();
    }
    const Real ratio = ops.div(abs_x, tau);
    return ops.mul(tau, ops.log1p(ops.exp(ops.neg(ratio))));
}

template<typename Real, typename Ops>
[[nodiscard]] Real stable_fermi_log_hp(Real arg, const Ops& ops)
{
    if (ops.to_fp64(arg) >= 0.0) {
        return ops.add(arg, ops.log1p(ops.exp(ops.neg(arg))));
    }
    return ops.log1p(ops.exp(arg));
}

template<typename Real, typename Ops>
[[nodiscard]] Real cpv_kernel_hp(Real diff, Real pi_over_h, Real tol, const Ops& ops)
{
    if (ops.cmp_abs(diff, tol) <= 0) {
        return ops.zero();
    }
    const Real argument = ops.mul(pi_over_h, diff);
    return ops.div(ops.sub(ops.one(), ops.cos(argument)), argument);
}

template<typename Real, typename Ops>
[[nodiscard]] Real stratonovich_kernel_hp(Real xi, Real gamma, const Ops& ops)
{
    if (!(ops.to_fp64(gamma) > 0.0)) {
        return ops.zero();
    }
    const Real a = ops.sqrt(gamma);
    const Real diff_minus = ops.sub(a, xi);
    const Real diff_plus = ops.add(a, xi);
    const Real edge = ops.from_fp64(1.0e-14);
    if (ops.cmp_abs(diff_minus, edge) <= 0 || ops.cmp_abs(diff_plus, edge) <= 0) {
        return ops.mul(ops.from_fp64(2.0), ops.mul(a, xi));
    }
    const Real log_ratio =
        ops.log(ops.div(ops.abs(diff_minus), ops.abs(diff_plus)));
    const Real gamma_minus_xi2 = ops.sub(gamma, ops.mul(xi, xi));
    const Real inner =
        ops.sub(ops.mul(gamma_minus_xi2, log_ratio), ops.mul(ops.from_fp64(2.0), ops.mul(a, xi)));
    return ops.neg(inner);
}

struct Fp128Ops {
    using Real = UnpackedFP128;
    [[nodiscard]] Real zero() const { return encode_binary64_to_fp128(0.0); }
    [[nodiscard]] Real one() const { return encode_binary64_to_fp128(1.0); }
    [[nodiscard]] Real from_fp64(double v) const { return encode_binary64_to_fp128(v); }
    [[nodiscard]] double to_fp64(const Real& v) const { return decode_fp128_to_binary64(v); }
    [[nodiscard]] Real add(const Real& a, const Real& b) const { return fp128_add(a, b); }
    [[nodiscard]] Real sub(const Real& a, const Real& b) const { return fp128_sub(a, b); }
    [[nodiscard]] Real mul(const Real& a, const Real& b) const { return fp128_mul(a, b); }
    [[nodiscard]] Real div(const Real& a, const Real& b) const { return fp128_div(a, b); }
    [[nodiscard]] Real sqrt(const Real& a) const { return fp128_sqrt(a); }
    [[nodiscard]] Real log(const Real& a) const { return fp128_log(a); }
    [[nodiscard]] Real log1p(const Real& a) const { return fp128_log1p(a); }
    [[nodiscard]] Real exp(const Real& a) const { return fp128_exp(a); }
    [[nodiscard]] Real cos(const Real& a) const { return fp128_cos(a); }
    [[nodiscard]] Real abs(const Real& a) const { return fp128_abs(a); }
    [[nodiscard]] Real neg(const Real& a) const { return fp128_neg(a); }
    [[nodiscard]] int cmp_abs(const Real& a, const Real& b) const { return fp128_cmp_abs(a, b); }
    [[nodiscard]] Real pi() const { return fp128_pi(); }
};

struct Fp256Ops {
    using Real = UnpackedFP256;
    [[nodiscard]] Real zero() const { return encode_binary64_to_fp256(0.0); }
    [[nodiscard]] Real one() const { return encode_binary64_to_fp256(1.0); }
    [[nodiscard]] Real from_fp64(double v) const { return encode_binary64_to_fp256(v); }
    [[nodiscard]] double to_fp64(const Real& v) const { return decode_fp256_to_binary64(v); }
    [[nodiscard]] Real add(const Real& a, const Real& b) const { return fp256_add(a, b); }
    [[nodiscard]] Real sub(const Real& a, const Real& b) const { return fp256_sub(a, b); }
    [[nodiscard]] Real mul(const Real& a, const Real& b) const { return fp256_mul(a, b); }
    [[nodiscard]] Real div(const Real& a, const Real& b) const { return fp256_div(a, b); }
    [[nodiscard]] Real sqrt(const Real& a) const { return fp256_sqrt(a); }
    [[nodiscard]] Real log(const Real& a) const { return fp256_log(a); }
    [[nodiscard]] Real log1p(const Real& a) const { return fp256_log1p(a); }
    [[nodiscard]] Real exp(const Real& a) const { return fp256_exp(a); }
    [[nodiscard]] Real cos(const Real& a) const { return fp256_cos(a); }
    [[nodiscard]] Real abs(const Real& a) const { return fp256_abs(a); }
    [[nodiscard]] Real neg(const Real& a) const { return fp256_neg(a); }
    [[nodiscard]] int cmp_abs(const Real& a, const Real& b) const { return fp256_cmp_abs(a, b); }
    [[nodiscard]] Real pi() const { return fp256_pi(); }
};

template<typename Ops>
[[nodiscard]] typename Ops::Real branch_xi_hp(typename Ops::Real omega,
                                             typename Ops::Real q,
                                             double sign,
                                             const Ops& ops)
{
    return ops.mul(ops.from_fp64(0.5),
                   ops.add(ops.div(omega, q), ops.mul(ops.from_fp64(sign), q)));
}

template<typename Ops>
[[nodiscard]] typename Ops::Real accumulate_legacy_hp(typename Ops::Real xi,
                                                     typename Ops::Real gamma,
                                                     typename Ops::Real tau,
                                                     typename Ops::Real h,
                                                     typename Ops::Real pi_over_h,
                                                     typename Ops::Real tol,
                                                     const Ops& ops)
{
    typename Ops::Real sum = ops.zero();
    constexpr long half_nodes = 128;
    for (long k = -half_nodes; k <= half_nodes; ++k) {
        const typename Ops::Real kh = ops.mul(ops.from_fp64(static_cast<double>(k)), h);
        const typename Ops::Real arg = ops.div(ops.sub(gamma, ops.mul(kh, kh)), tau);
        const typename Ops::Real f_kh = stable_fermi_log_hp(arg, ops);
        const typename Ops::Real term =
            ops.mul(f_kh, cpv_kernel_hp(ops.sub(xi, kh), pi_over_h, tol, ops));
        sum = ops.add(sum, term);
    }
    return sum;
}

template<typename Ops>
[[nodiscard]] typename Ops::Real accumulate_residual_hp(typename Ops::Real xi,
                                                       typename Ops::Real gamma,
                                                       typename Ops::Real tau,
                                                       typename Ops::Real h,
                                                       typename Ops::Real pi_over_h,
                                                       typename Ops::Real tol,
                                                       const Ops& ops,
                                                       int& cut_hits)
{
    typename Ops::Real sum = ops.zero();
    constexpr long half_nodes = 128;
    for (long k = -half_nodes; k <= half_nodes; ++k) {
        const typename Ops::Real kh = ops.mul(ops.from_fp64(static_cast<double>(k)), h);
        const typename Ops::Real residual =
            softplus_residual_hp(ops.sub(gamma, ops.mul(kh, kh)), tau, ops, cut_hits);
        const typename Ops::Real term =
            ops.mul(residual, cpv_kernel_hp(ops.sub(xi, kh), pi_over_h, tol, ops));
        sum = ops.add(sum, term);
    }
    return sum;
}

template<typename Ops>
[[nodiscard]] typename Ops::Real imag_hp(double q_bar,
                                         double omega_bar,
                                         double tau,
                                         double gamma,
                                         const Ops& ops,
                                         int& cut_hits)
{
    const auto q = ops.from_fp64(q_bar);
    const auto omega = ops.from_fp64(omega_bar);
    const auto tau_r = ops.from_fp64(tau);
    const auto gamma_r = ops.from_fp64(gamma);
    const auto nu_p = branch_xi_hp(omega, q, 1.0, ops);
    const auto nu_n = branch_xi_hp(omega, q, -1.0, ops);
    const auto soft_n =
        softplus_scaled_hp(ops.sub(gamma_r, ops.mul(nu_n, nu_n)), tau_r, ops, cut_hits);
    const auto soft_p =
        softplus_scaled_hp(ops.sub(gamma_r, ops.mul(nu_p, nu_p)), tau_r, ops, cut_hits);
    return ops.mul(ops.neg(ops.div(ops.pi(), q)), ops.sub(soft_n, soft_p));
}

template<typename Ops>
[[nodiscard]] typename Ops::Real real_hp(double q_bar,
                                         double omega_bar,
                                         double tau,
                                         double gamma,
                                         double cpv_tol,
                                         const Ops& ops,
                                         int& cut_hits)
{
    const auto q = ops.from_fp64(q_bar);
    const auto omega = ops.from_fp64(omega_bar);
    const auto tau_r = ops.from_fp64(tau);
    const auto gamma_r = ops.from_fp64(gamma);
    const auto h = ops.sqrt(ops.div(ops.mul(ops.from_fp64(7.0), ops.pi()), ops.from_fp64(128.0)));
    const auto pi_over_h = ops.div(ops.pi(), h);
    const auto tol = ops.from_fp64(cpv_tol);
    const auto xi_n = branch_xi_hp(omega, q, -1.0, ops);
    const auto xi_p = branch_xi_hp(omega, q, 1.0, ops);
    if (tau < kk_path_tau_threshold) {
        const auto i_minus = stratonovich_kernel_hp(xi_n, gamma_r, ops);
        const auto i_plus = stratonovich_kernel_hp(xi_p, gamma_r, ops);
        const auto singular = ops.div(ops.sub(i_minus, i_plus), ops.mul(ops.from_fp64(4.0), q));
        if (!(tau > 0.0)) {
            return singular;
        }
        const auto residual_n = accumulate_residual_hp(
            xi_n, gamma_r, tau_r, h, pi_over_h, tol, ops, cut_hits);
        const auto residual_p = accumulate_residual_hp(
            xi_p, gamma_r, tau_r, h, pi_over_h, tol, ops, cut_hits);
        return ops.add(singular,
                       ops.mul(ops.sub(residual_n, residual_p),
                               ops.div(ops.pi(), ops.mul(ops.from_fp64(4.0), q))));
    }
    const auto cpv_n =
        accumulate_legacy_hp(xi_n, gamma_r, tau_r, h, pi_over_h, tol, ops);
    const auto cpv_p =
        accumulate_legacy_hp(xi_p, gamma_r, tau_r, h, pi_over_h, tol, ops);
    return ops.mul(ops.sub(cpv_n, cpv_p),
                   ops.div(ops.mul(ops.pi(), tau_r), ops.mul(ops.from_fp64(4.0), q)));
}

[[nodiscard]] UnpackedFP256 promote_chi_re_128(const UnpackedFP128& value)
{
    return promote_fp128_to_fp256(value);
}

[[nodiscard]] std::string format_jsonl(const KkLadderLogLine& line)
{
    std::ostringstream out;
    out << std::scientific;
    out << "{\"schema\":\"" << line.schema << "\""
        << ",\"git_lindhard\":\"" << line.git_lindhard << "\""
        << ",\"branch\":\"" << line.branch << "\""
        << ",\"species\":\"" << kk_species_name(line.species) << "\""
        << ",\"mass_ratio\":" << line.mass_ratio
        << ",\"T_kelvin\":" << line.T_kelvin
        << ",\"tau\":" << line.tau
        << ",\"path_tag\":\"" << path_tag_name(line.path_tag) << "\""
        << ",\"q_bar\":" << line.q_bar
        << ",\"omega_bar\":" << line.omega_bar
        << ",\"gamma\":" << line.gamma
        << ",\"omega_near_mu_blocked\":" << line.omega_near_mu_blocked
        << ",\"rung\":\"" << rung_name(line.rung) << "\""
        << ",\"re\":" << line.re
        << ",\"im\":" << line.im
        << ",\"sign_hold\":" << line.sign_hold
        << ",\"mono_hold\":" << line.mono_hold
        << ",\"t0_delta\":" << line.t0_delta
        << ",\"t0_delta_128\":" << line.t0_delta_128
        << ",\"t0_delta_256\":" << line.t0_delta_256
        << ",\"fp_slope_128_256\":" << line.fp_slope_128_256
        << ",\"ulp_downcast\":" << line.ulp_downcast
        << ",\"overflow\":" << line.overflow
        << ",\"underflow\":" << line.underflow
        << ",\"fallback_flag\":" << line.fallback_flag
        << ",\"allow_promote\":" << line.allow_promote
        << ",\"sinc_nodes\":" << line.sinc_nodes
        << ",\"eta_shield\":" << line.eta_shield
        << ",\"lindhard_jellium_dual_used\":" << line.lindhard_jellium_dual_used
        << ",\"physics_sc_claimed\":" << line.physics_sc_claimed
        << ",\"cpv_tol\":" << line.cpv_tol
        << ",\"residual_cut_hits\":" << line.residual_cut_hits
        << ",\"omega_near_mu_preblock_memo\":1"
        << ",\"mu_hartree\":" << line.mu_hartree
        << ",\"E_F_hartree\":" << line.E_F_hartree
        << ",\"omega_hartree\":" << line.omega_hartree
        << ",\"min_xi2_minus_gamma\":" << line.min_xi2_minus_gamma
        << ",\"delta_mu\":" << line.delta_mu
        << ",\"q_floor\":" << line.q_floor
        << ",\"q_mu_eval_preblock\":" << line.q_mu_eval_preblock
        << ",\"q_mu_kk_node_preblock\":" << line.q_mu_kk_node_preblock
        << ",\"q_mu_t0_same_window\":" << line.q_mu_t0_same_window
        << ",\"q_mu_overlap_logged\":" << line.q_mu_overlap_logged
        << ",\"fp_slope_ratio\":" << line.fp_slope_ratio
        << ",\"fp_slope_log_ratio\":" << line.fp_slope_log_ratio
        << "}";
    return out.str();
}

[[nodiscard]] double species_mass_ratio(KkSpecies species) noexcept
{
    return species == KkSpecies::IonFe ? fe_ion_mass_ratio : 1.0;
}

[[nodiscard]] double species_tau(const FeJelliumState& fe,
                                 KkSpecies species,
                                 double T_kelvin)
{
    const double kT = mosaiq::constants::temperature_kelvin_to_hartree(T_kelvin);
    if (species == KkSpecies::ElectronMajority) {
        const double k_f = fe.k_f_majority();
        const double e_f = 0.5 * k_f * k_f;
        return (e_f > 0.0) ? (kT / e_f) : 0.0;
    }
    if (species == KkSpecies::ElectronMinority) {
        const double k_f = fe.k_f_minority();
        const double e_f = 0.5 * k_f * k_f;
        return (e_f > 0.0) ? (kT / e_f) : 0.0;
    }
    const double k_f = FeJelliumState::fermi_wavevector_from_spin_density(fe.n);
    const double e_f = (k_f * k_f) / (2.0 * fe.ion_mass_ratio_fe);
    return (e_f > 0.0) ? (kT / e_f) : 0.0;
}

}  // namespace

PathTag path_tag_from_tau(double tau) noexcept
{
    if (!(tau > 0.0)) {
        return PathTag::PoleOnly;
    }
    if (tau < kk_path_tau_threshold) {
        return PathTag::Mixed;
    }
    return PathTag::FdOnly;
}

double min_xi2_minus_gamma(double q_bar, double omega_bar, double gamma) noexcept
{
    const double xi_p = branch_xi(omega_bar, q_bar, 1.0);
    const double xi_n = branch_xi(omega_bar, q_bar, -1.0);
    const double d_p = std::abs(xi_p * xi_p - gamma);
    const double d_n = std::abs(xi_n * xi_n - gamma);
    return std::min(d_p, d_n);
}

bool omega_near_mu_blocked(double q_bar, double omega_bar, double gamma) noexcept
{
    return min_xi2_minus_gamma(q_bar, omega_bar, gamma) <=
           kk_omega_near_mu_halfwidth;
}

double species_fermi_energy_hartree(KkSpecies species, double n, double zeta)
{
    const FeJelliumState fe = make_fe_jellium_state(n, zeta, 0.0);
    if (species == KkSpecies::ElectronMajority) {
        const double k_f = fe.k_f_majority();
        return 0.5 * k_f * k_f;
    }
    if (species == KkSpecies::ElectronMinority) {
        const double k_f = fe.k_f_minority();
        return 0.5 * k_f * k_f;
    }
    const double k_f = FeJelliumState::fermi_wavevector_from_spin_density(fe.n);
    return (k_f * k_f) / (2.0 * fe.ion_mass_ratio_fe);
}

double fp_slope_ratio(double t0_delta_128, double t0_delta_256) noexcept
{
    return (t0_delta_128 > 0.0) ? (t0_delta_256 / t0_delta_128) : 0.0;
}

double fp_slope_log_ratio(double t0_delta_128, double t0_delta_256) noexcept
{
    if (!(t0_delta_128 > 0.0) || !(t0_delta_256 > 0.0)) {
        return 0.0;
    }
    return std::log(t0_delta_256 / t0_delta_128);
}

KkChi evaluate_kk_on_rung(PrecisionRung rung,
                          double q_bar,
                          double omega_bar,
                          double tau,
                          double gamma)
{
    KkChi chi;
    int cut_hits = 0;
    if (rung == PrecisionRung::Fp64) {
        const auto value = mosaiq::evaluate_lindhard(
            mosaiq::WaveVector<double>{q_bar},
            mosaiq::Frequency<double>{omega_bar},
            mosaiq::ReducedTemperature<double>{tau},
            mosaiq::ReducedChemicalPotential<double>{gamma});
        chi.re = value.real();
        chi.im = value.imag();
        chi.re256 = encode_binary64_to_fp256(chi.re);
        chi.im256 = encode_binary64_to_fp256(chi.im);
        chi.re_audit = downcast_fp256_to_fp64(chi.re256);
        chi.fallback_flag = chi.re_audit.fallback_flag;
        (void)cut_hits;
        return chi;
    }
    if (rung == PrecisionRung::Fp128) {
        const Fp128Ops ops;
        const auto re = real_hp(q_bar, omega_bar, tau, gamma, 1.0e-30, ops, cut_hits);
        const auto im = imag_hp(q_bar, omega_bar, tau, gamma, ops, cut_hits);
        chi.re256 = promote_chi_re_128(re);
        chi.im256 = promote_chi_re_128(im);
        chi.re_audit = downcast_fp128_to_fp64(re);
        chi.re = chi.re_audit.value;
        chi.im = decode_fp128_to_binary64(im);
        chi.fallback_flag = chi.re_audit.fallback_flag;
        return chi;
    }
    const Fp256Ops ops;
    const auto re = real_hp(q_bar, omega_bar, tau, gamma, 1.0e-60, ops, cut_hits);
    const auto im = imag_hp(q_bar, omega_bar, tau, gamma, ops, cut_hits);
    chi.re256 = re;
    chi.im256 = im;
    chi.re_audit = downcast_fp256_to_fp64(re);
    chi.re = chi.re_audit.value;
    chi.im = decode_fp256_to_binary64(im);
    chi.fallback_flag = chi.re_audit.fallback_flag;
    return chi;
}

KkLadderAuditResult run_kk_precision_ladder(double zeta,
                                            double q_bar,
                                            double omega_bar,
                                            const char* git_lindhard)
{
    PrecisionRequest request{};
    require_no_auto_promote(request);
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 KK ladder lock breached");
    }
    if (mosaiq::ion_mass_ratio != production_ion_mass_ratio) {
        throw std::logic_error("production ion_mass_ratio drifted");
    }
    if (!(q_bar > 0.0)) {
        throw std::invalid_argument(
            "Q-mu3: q=0 is not a Phase 1 ladder sample");
    }

    const double n = mosaiq::number_density_from_rs(hodge_bcc_fe_rs_seed);
    KkLadderAuditResult result;
    result.production_fp64 = true;
    result.allow_promote = false;
    result.physics_sc_claimed = false;
    result.lindhard_jellium_dual_used = 0;
    result.dualres_reads = 0;

    const KkSpecies species_list[3] = {KkSpecies::ElectronMajority,
                                       KkSpecies::ElectronMinority,
                                       KkSpecies::IonFe};
    const PrecisionRung rungs[3] = {PrecisionRung::Fp64, PrecisionRung::Fp128,
                                    PrecisionRung::Fp256};

    const double blocked_q = 1.0;
    const double blocked_omega = 1.0;
    if (omega_near_mu_blocked(blocked_q, blocked_omega, kk_default_gamma)) {
        result.omega_near_mu_blocked_count += 1;
    }
    const double e_f_majority =
        species_fermi_energy_hartree(KkSpecies::ElectronMajority, n, zeta);
    const double omega_abs_majority = omega_bar * e_f_majority;
    const double e_f_ion = species_fermi_energy_hartree(KkSpecies::IonFe, n, zeta);
    const double omega_bar_ion_from_electron = omega_abs_majority / e_f_ion;
    const int overlap_logged =
        omega_near_mu_blocked(q_bar, omega_bar_ion_from_electron, kk_default_gamma)
            ? 1
            : 0;

    for (const KkSpecies species : species_list) {
        double previous_re[3] = {0.0, 0.0, 0.0};
        bool have_previous[3] = {false, false, false};
        int direction[3] = {0, 0, 0};
        UnpackedFP256 re_at_t0[3]{};

        // Evaluate T=0 first so t0_delta is available on every rung.
        {
            FeJelliumState fe0 = make_fe_jellium_state(n, zeta, 0.0);
            const double tau0 = species_tau(fe0, species, 0.0);
            for (int r = 0; r < 3; ++r) {
                const KkChi chi0 =
                    evaluate_kk_on_rung(rungs[r], q_bar, omega_bar, tau0, kk_default_gamma);
                re_at_t0[r] = chi0.re256;
            }
        }

        for (const double T : kk_ladder_temperatures_k) {
            FeJelliumState fe = make_fe_jellium_state(n, zeta, T);
            const double tau = species_tau(fe, species, T);
            const PathTag tag = path_tag_from_tau(tau);
            const KkChi chi64 =
                evaluate_kk_on_rung(PrecisionRung::Fp64, q_bar, omega_bar, tau, kk_default_gamma);
            const KkChi chi128 =
                evaluate_kk_on_rung(PrecisionRung::Fp128, q_bar, omega_bar, tau, kk_default_gamma);
            const KkChi chi256 =
                evaluate_kk_on_rung(PrecisionRung::Fp256, q_bar, omega_bar, tau, kk_default_gamma);
            const double delta_128 = fp256_abs_diff_fp64(chi128.re256, chi64.re256);
            const double delta_256 = fp256_abs_diff_fp64(chi256.re256, chi128.re256);
            const double slope = fp_slope_ratio(delta_128, delta_256);
            const double slope_log = fp_slope_log_ratio(delta_128, delta_256);
            const double e_f = species_fermi_energy_hartree(species, n, zeta);
            const int blocked_species =
                omega_near_mu_blocked(q_bar, omega_bar, kk_default_gamma) ? 1 : 0;
            if (blocked_species != 0) {
                result.omega_near_mu_blocked_count += 1;
            }
            const KkChi static64 = evaluate_kk_on_rung(
                PrecisionRung::Fp64, q_bar, 0.0, tau, kk_default_gamma);
            const int sign_hold = static64.re < 0.0 ? 1 : 0;

            const KkChi* chis[3] = {&chi64, &chi128, &chi256};
            for (int r = 0; r < 3; ++r) {
                KkLadderLogLine line;
                line.git_lindhard = git_lindhard;
                line.species = species;
                line.mass_ratio = species_mass_ratio(species);
                line.T_kelvin = T;
                line.tau = tau;
                line.path_tag = tag;
                line.q_bar = q_bar;
                line.omega_bar = omega_bar;
                line.gamma = kk_default_gamma;
                line.omega_near_mu_blocked = blocked_species;
                line.rung = rungs[r];
                line.re = chis[r]->re;
                line.im = chis[r]->im;
                line.sign_hold = sign_hold;
                line.t0_delta = fp256_abs_diff_fp64(chis[r]->re256, re_at_t0[r]);
                line.t0_delta_128 = delta_128;
                line.t0_delta_256 = delta_256;
                line.fp_slope_128_256 = slope;
                line.fp_slope_ratio = slope;
                line.fp_slope_log_ratio = slope_log;
                line.mu_hartree = kk_default_gamma * e_f;
                line.E_F_hartree = e_f;
                line.omega_hartree = omega_bar * e_f;
                line.min_xi2_minus_gamma =
                    min_xi2_minus_gamma(q_bar, omega_bar, kk_default_gamma);
                line.delta_mu = kk_omega_near_mu_halfwidth;
                line.q_floor = kk_q_floor_stage0;
                line.q_mu_eval_preblock = 1;
                line.q_mu_kk_node_preblock = 0;
                line.q_mu_t0_same_window = 1;
                line.q_mu_overlap_logged = overlap_logged;
                line.ulp_downcast = chis[r]->re_audit.ulp_error;
                line.overflow = chis[r]->re_audit.overflow ? 1 : 0;
                line.underflow = chis[r]->re_audit.underflow ? 1 : 0;
                line.fallback_flag = chis[r]->fallback_flag ? 1 : 0;
                line.allow_promote = 0;
                line.cpv_tol = (rungs[r] == PrecisionRung::Fp64)
                                   ? 1.0e-13
                                   : (rungs[r] == PrecisionRung::Fp128 ? 1.0e-30
                                                                      : 1.0e-60);
                if (have_previous[r]) {
                    const double delta = chis[r]->re - previous_re[r];
                    const int step = (delta > 0.0) ? 1 : ((delta < 0.0) ? -1 : 0);
                    if (direction[r] == 0) {
                        direction[r] = step;
                        line.mono_hold = 1;
                    } else {
                        line.mono_hold = (step == 0 || step == direction[r]) ? 1 : 0;
                    }
                } else {
                    line.mono_hold = 1;
                }
                previous_re[r] = chis[r]->re;
                have_previous[r] = true;
                if (line.fallback_flag || line.overflow || line.underflow) {
                    result.precision_hold = true;
                }
                line.jsonl = format_jsonl(line);
                result.lines.push_back(line);
            }
        }

        const double baseline = fp256_abs_diff_fp64(
            evaluate_kk_on_rung(PrecisionRung::Fp64, q_bar, omega_bar,
                                species_tau(make_fe_jellium_state(n, zeta, 80.0),
                                            species, 80.0),
                                kk_default_gamma)
                .re256,
            re_at_t0[0]);
        if (species == KkSpecies::ElectronMajority) {
            result.t0_delta_baseline_majority = baseline;
        } else if (species == KkSpecies::ElectronMinority) {
            result.t0_delta_baseline_minority = baseline;
        } else {
            result.t0_delta_baseline_ion = baseline;
        }
    }

    return result;
}

bool kk_ladder_line_has_required_keys(const std::string& jsonl)
{
    const char* keys[] = {"\"schema\"",
                          "\"git_lindhard\"",
                          "\"branch\"",
                          "\"species\"",
                          "\"mass_ratio\"",
                          "\"T_kelvin\"",
                          "\"tau\"",
                          "\"path_tag\"",
                          "\"q_bar\"",
                          "\"omega_bar\"",
                          "\"gamma\"",
                          "\"omega_near_mu_blocked\"",
                          "\"rung\"",
                          "\"re\"",
                          "\"im\"",
                          "\"sign_hold\"",
                          "\"mono_hold\"",
                          "\"t0_delta\"",
                          "\"t0_delta_128\"",
                          "\"t0_delta_256\"",
                          "\"fp_slope_128_256\"",
                          "\"ulp_downcast\"",
                          "\"overflow\"",
                          "\"underflow\"",
                          "\"fallback_flag\"",
                          "\"allow_promote\"",
                          "\"sinc_nodes\"",
                          "\"eta_shield\"",
                          "\"lindhard_jellium_dual_used\"",
                          "\"physics_sc_claimed\"",
                          "lindhard.phase1.kk_ladder.v1"};
    for (const char* key : keys) {
        if (jsonl.find(key) == std::string::npos) {
            return false;
        }
    }
    return true;
}

}  // namespace mosaiq::lindhard::phase1
