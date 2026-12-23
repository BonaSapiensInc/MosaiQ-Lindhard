/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK ladder audit
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"

#include "KkGridRung.hpp"
#include "core/SincQuadrature.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <iomanip>
#include <limits>
#include <numeric>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <string>

namespace mosaiq::lindhard::phase1 {
namespace {

std::atomic<long> kernel_evaluations{0};

/// Node layout of a high-rung sum. The defaults are the frozen legacy ladder grid.
struct HpNodes {
    long half_nodes{kk_legacy_half_nodes};
    double shift{0.0};
    double cut_multiplier{kk_legacy_cut_multiplier};
};

template<typename Ops>
[[nodiscard]] typename Ops::Real node_hp(const HpNodes& nodes,
                                         long k,
                                         typename Ops::Real h,
                                         const Ops& ops)
{
    return ops.mul(ops.add(ops.from_fp64(static_cast<double>(k)), ops.from_fp64(nodes.shift)), h);
}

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
    const Real cutoff = ops.mul(ops.from_fp64(kk_legacy_cut_multiplier), tau);
    if (ops.cmp_abs(abs_x, cutoff) > 0) {
        ++cut_hits;
        return singular;
    }
    const Real ratio = ops.div(abs_x, tau);
    const Real e = ops.exp(ops.neg(ratio));
    return ops.add(singular, ops.mul(tau, ops.log1p(e)));
}

template<typename Real, typename Ops>
[[nodiscard]] Real softplus_residual_hp(Real x, Real tau, double cut_multiplier,
                                        const Ops& ops, int& cut_hits)
{
    if (!(ops.to_fp64(tau) > 0.0)) {
        return ops.zero();
    }
    const Real abs_x = ops.abs(x);
    const Real cutoff = ops.mul(ops.from_fp64(cut_multiplier), tau);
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
                                                     const HpNodes& nodes,
                                                     const Ops& ops)
{
    typename Ops::Real sum = ops.zero();
    for (long k = -nodes.half_nodes; k <= nodes.half_nodes; ++k) {
        const typename Ops::Real kh = node_hp(nodes, k, h, ops);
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
                                                       const HpNodes& nodes,
                                                       const Ops& ops,
                                                       int& cut_hits)
{
    typename Ops::Real sum = ops.zero();
    for (long k = -nodes.half_nodes; k <= nodes.half_nodes; ++k) {
        const typename Ops::Real kh = node_hp(nodes, k, h, ops);
        const typename Ops::Real residual =
            softplus_residual_hp(ops.sub(gamma, ops.mul(kh, kh)), tau, nodes.cut_multiplier, ops,
                                 cut_hits);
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
                                         int& cut_hits,
                                         int& residual_nodes)
{
    const auto q = ops.from_fp64(q_bar);
    const auto omega = ops.from_fp64(omega_bar);
    const auto tau_r = ops.from_fp64(tau);
    const auto gamma_r = ops.from_fp64(gamma);
    const auto h = ops.sqrt(
        ops.div(ops.mul(ops.from_fp64(kk_legacy_strip_factor), ops.pi()),
                ops.from_fp64(static_cast<double>(kk_legacy_half_nodes))));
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
        residual_nodes = 2 * (2 * static_cast<int>(kk_legacy_half_nodes) + 1);
        const auto residual_n = accumulate_residual_hp(
            xi_n, gamma_r, tau_r, h, pi_over_h, tol, HpNodes{}, ops, cut_hits);
        const auto residual_p = accumulate_residual_hp(
            xi_p, gamma_r, tau_r, h, pi_over_h, tol, HpNodes{}, ops, cut_hits);
        return ops.add(singular,
                       ops.mul(ops.sub(residual_n, residual_p),
                               ops.div(ops.pi(), ops.mul(ops.from_fp64(4.0), q))));
    }
    const auto cpv_n =
        accumulate_legacy_hp(xi_n, gamma_r, tau_r, h, pi_over_h, tol, HpNodes{}, ops);
    const auto cpv_p =
        accumulate_legacy_hp(xi_p, gamma_r, tau_r, h, pi_over_h, tol, HpNodes{}, ops);
    return ops.mul(ops.sub(cpv_n, cpv_p),
                   ops.div(ops.mul(ops.pi(), tau_r), ops.mul(ops.from_fp64(4.0), q)));
}

/// Re chi on an audit grid. The step is the caller's binary64 value on every rung,
/// so rungs share one grid. The ladder instead rounds sqrt(7 pi/128) on each rung.
template<typename Ops>
[[nodiscard]] typename Ops::Real real_on_grid_hp(const KkSample& s,
                                                 const KkGrid& grid,
                                                 KkDiagnosticPath path,
                                                 double cpv_tol,
                                                 const Ops& ops)
{
    const auto q = ops.from_fp64(s.q_bar);
    const auto omega = ops.from_fp64(s.omega_bar);
    const auto tau = ops.from_fp64(s.tau);
    const auto gamma = ops.from_fp64(s.gamma);
    const auto h = ops.from_fp64(grid.step);
    const auto pi_over_h = ops.div(ops.pi(), h);
    const auto tol = ops.from_fp64(cpv_tol);
    const auto xi_n = branch_xi_hp(omega, q, -1.0, ops);
    const auto xi_p = branch_xi_hp(omega, q, 1.0, ops);
    const auto four_q = ops.mul(ops.from_fp64(4.0), q);
    const HpNodes nodes{grid.half_nodes, grid.grid_shift, grid.cut_multiplier};
    if (path == KkDiagnosticPath::FdOnly) {
        const auto sum_n = accumulate_legacy_hp(xi_n, gamma, tau, h, pi_over_h, tol, nodes, ops);
        const auto sum_p = accumulate_legacy_hp(xi_p, gamma, tau, h, pi_over_h, tol, nodes, ops);
        return ops.mul(ops.sub(sum_n, sum_p), ops.div(ops.mul(ops.pi(), tau), four_q));
    }
    const auto singular = ops.div(ops.sub(stratonovich_kernel_hp(xi_n, gamma, ops),
                                          stratonovich_kernel_hp(xi_p, gamma, ops)),
                                  four_q);
    if (!(s.tau > 0.0)) {
        return singular;
    }
    int cut_hits = 0;
    const auto sum_n =
        accumulate_residual_hp(xi_n, gamma, tau, h, pi_over_h, tol, nodes, ops, cut_hits);
    const auto sum_p =
        accumulate_residual_hp(xi_p, gamma, tau, h, pi_over_h, tol, nodes, ops, cut_hits);
    return ops.add(singular, ops.mul(ops.sub(sum_n, sum_p), ops.div(ops.pi(), four_q)));
}

/// Binary64 step of the frozen legacy grid.
[[nodiscard]] double legacy_step() noexcept
{
    return std::sqrt(kk_legacy_strip_factor * mosaiq::constants::pi /
                     static_cast<double>(kk_legacy_half_nodes));
}

/// tau ln(1+e^{-|x|/tau}) with the frozen cut.
[[nodiscard]] double legacy_residual(double x, double tau) noexcept
{
    const double abs_x = std::abs(x);
    if (!(tau > 0.0) || abs_x > kk_legacy_cut_multiplier * tau) {
        return 0.0;
    }
    return tau * std::log1p(std::exp(-abs_x / tau));
}

[[nodiscard]] double legacy_fermi_log(double arg) noexcept
{
    return arg >= 0.0 ? arg + std::log1p(std::exp(-arg)) : std::log1p(std::exp(arg));
}

template<typename F>
[[nodiscard]] double legacy_sum(double xi, double h, F f)
{
    const double pi_over_h = mosaiq::constants::pi / h;
    const auto indices = std::views::iota(-kk_legacy_half_nodes, kk_legacy_half_nodes + 1);
    return std::transform_reduce(
        std::ranges::begin(indices), std::ranges::end(indices), 0.0, std::plus{}, [&](long k) {
            const double kh = static_cast<double>(k) * h;
            return f(kh) * mosaiq::cauchy_principal_value_kernel(xi - kh, pi_over_h);
        });
}

/// Frozen binary64 copy of the former evaluate_lindhard on the legacy grid. Re chi at
/// tau = 0 still equals production bit for bit, and production Im chi is a quarter of this one,
/// both of which Phase1KkShiftGammaAudit checks. Re chi at tau > 0 is a historical record;
/// production no longer computes it so.
void legacy_fp64_chi(double q, double omega, double tau, double gamma, KkChi& chi)
{
    using mosaiq::constants::pi;
    const double xi_n = ((omega / q) + -1.0 * q) / 2.0;
    const double xi_p = ((omega / q) + 1.0 * q) / 2.0;
    const double h = legacy_step();
    if (tau < kk_path_tau_threshold) {
        chi.re = mosaiq::analytic_stratonovich_re_contribution(xi_n, xi_p, gamma, q);
        if (tau > 0.0) {
            const auto f = [&](double kh) { return legacy_residual(gamma - kh * kh, tau); };
            const double sum_n = legacy_sum(xi_n, h, f);
            const double sum_p = legacy_sum(xi_p, h, f);
            chi.re = chi.re + (sum_n - sum_p) * pi / (4.0 * q);
        }
    } else {
        const auto f = [&](double kh) { return legacy_fermi_log((gamma - kh * kh) / tau); };
        const double sum_n = legacy_sum(xi_n, h, f);
        const double sum_p = legacy_sum(xi_p, h, f);
        chi.re = (sum_n - sum_p) * (pi * tau) / (4.0 * q);
    }
    const auto soft = [&](double nu) {
        const double x = gamma - nu * nu;
        return (x > 0.0 ? x : 0.0) + legacy_residual(x, tau);
    };
    chi.im = -(pi / q) * (soft(xi_n) - soft(xi_p));
}

/// Count |x| > 40 tau cuts on the same frozen binary64 grid.
void count_fp64_cuts(double q_bar, double omega_bar, double tau, double gamma, KkChi& chi)
{
    if (!(tau > 0.0)) {
        return;
    }
    const auto is_cut = [tau](double x) { return std::abs(x) > kk_legacy_cut_multiplier * tau; };
    const double nu_p = branch_xi(omega_bar, q_bar, 1.0);
    const double nu_n = branch_xi(omega_bar, q_bar, -1.0);
    chi.im_cut_hits = (is_cut(gamma - nu_n * nu_n) ? 1 : 0) +
                      (is_cut(gamma - nu_p * nu_p) ? 1 : 0);
    if (tau >= kk_path_tau_threshold) {
        return;
    }
    constexpr long half_nodes = kk_legacy_half_nodes;
    const double h = legacy_step();
    int cut = 0;
    for (long k = -half_nodes; k <= half_nodes; ++k) {
        const double kh = static_cast<double>(k) * h;
        cut += is_cut(gamma - kh * kh) ? 1 : 0;
    }
    // The same grid is summed once for each xi branch.
    chi.re_cut_hits = 2 * cut;
    chi.re_residual_nodes = 2 * static_cast<int>(2 * half_nodes + 1);
}

[[nodiscard]] UnpackedFP256 promote_chi_re_128(const UnpackedFP128& value)
{
    return promote_fp128_to_fp256(value);
}

[[nodiscard]] std::string format_jsonl(const KkLadderLogLine& line)
{
    std::ostringstream out;
    out << std::scientific << std::setprecision(16);
    // A row whose kernel never ran logs "n/a". It is not a numeric zero.
    const auto num = [&line](double value) {
        if (line.kernel_evaluated == 0) {
            return std::string{"\"n/a\""};
        }
        std::ostringstream field;
        field << std::scientific << std::setprecision(16) << value;
        return field.str();
    };
    const auto integer = [&line](int value) {
        return line.kernel_evaluated == 0 ? std::string{"\"n/a\""}
                                          : std::to_string(value);
    };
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
        << ",\"re\":" << num(line.re)
        << ",\"im\":" << num(line.im)
        << ",\"sign_hold\":" << (line.sign_hold < 0 ? std::string{"\"n/a\""} : std::to_string(line.sign_hold))
        << ",\"mono_hold\":" << integer(line.mono_hold)
        << ",\"t0_delta\":" << num(line.t0_delta)
        << ",\"t0_delta_128\":" << num(line.t0_delta_128)
        << ",\"t0_delta_256\":" << num(line.t0_delta_256)
        << ",\"fp_slope_128_256\":" << num(line.fp_slope_128_256)
        << ",\"ulp_downcast\":" << integer(line.ulp_downcast)
        << ",\"overflow\":" << integer(line.overflow)
        << ",\"underflow\":" << integer(line.underflow)
        << ",\"fallback_flag\":" << integer(line.fallback_flag)
        << ",\"allow_promote\":" << line.allow_promote
        << ",\"sinc_nodes\":" << line.sinc_nodes
        << ",\"eta_shield\":" << line.eta_shield
        << ",\"lindhard_jellium_dual_used\":" << line.lindhard_jellium_dual_used
        << ",\"physics_sc_claimed\":" << line.physics_sc_claimed
        << ",\"cpv_tol\":" << line.cpv_tol
        << ",\"residual_cut_hits\":" << integer(line.residual_cut_hits)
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
        << ",\"fp_slope_ratio\":" << num(line.fp_slope_ratio)
        << ",\"fp_slope_log_ratio\":" << num(line.fp_slope_log_ratio)
        << ",\"rung_request\":\"" << rung_name(line.rung_request) << "\""
        << ",\"PRECISION_HOLD\":" << integer(line.precision_hold.held ? 1 : 0)
        << ",\"precision_hold_reason\":\""
        << (line.kernel_evaluated == 0
                ? "n/a"
                : precision_hold_reason_name(line.precision_hold.reason))
        << "\""
        << ",\"freq_window_tag\":\"" << line.freq_window_tag << "\""
        << ",\"residual_nodes_total\":" << integer(line.residual_nodes_total)
        << ",\"residual_nodes_survived\":" << integer(line.residual_nodes_survived)
        << ",\"row_disposition\":\"" << row_disposition_name(line.row_disposition)
        << "\""
        << ",\"kernel_evaluated\":" << line.kernel_evaluated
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

KkInputGate evaluate_kk_input_gate(double q_bar,
                                   double omega_bar,
                                   double gamma) noexcept
{
    if (q_bar == 0.0) {
        return KkInputGate::RejectedQZero;
    }
    if (!std::isfinite(q_bar) || !std::isfinite(omega_bar) || !std::isfinite(gamma)) {
        return KkInputGate::RejectedNonFinite;
    }
    if (q_bar < kk_q_floor_stage0) {
        return KkInputGate::RejectedBelowQFloor;
    }
    if (!(gamma > 0.0)) {
        return KkInputGate::RejectedGammaNonPositive;
    }
    if (omega_near_mu_blocked(q_bar, omega_bar, gamma)) {
        return KkInputGate::BlockedOmegaNearMu;
    }
    return KkInputGate::Accepted;
}

long kk_kernel_evaluation_count() noexcept
{
    return kernel_evaluations.load();
}

bool kk_ladder_is_clean(const KkLadderAuditResult& result) noexcept
{
    return !result.lines.empty() && !result.precision_hold &&
           std::all_of(result.lines.begin(), result.lines.end(),
                       [](const KkLadderLogLine& line) {
                           return line.row_disposition == RowDisposition::AuditOnly;
                       });
}

void forbid_unresolved_ladder_promotion(const KkLadderAuditResult& result)
{
    if (!kk_ladder_is_clean(result)) {
        throw std::runtime_error(
            "Q-mu HOLD: ladder has unresolved rows and must not be promoted");
    }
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

KkGridValue detail::evaluate_kk_re_on_grid_hp(PrecisionRung rung,
                                              const KkSample& sample,
                                              const KkGrid& grid,
                                              KkDiagnosticPath path)
{
    KkGridValue value;
    value.rung = rung;
    if (rung == PrecisionRung::Fp128) {
        const auto re = real_on_grid_hp(sample, grid, path, 1.0e-30, Fp128Ops{});
        value.re256 = promote_chi_re_128(re);
        value.audit = downcast_fp128_to_fp64(re);
    } else if (rung == PrecisionRung::Fp256) {
        value.re256 = real_on_grid_hp(sample, grid, path, 1.0e-60, Fp256Ops{});
        value.audit = downcast_fp256_to_fp64(value.re256);
    } else {
        throw std::invalid_argument("high-rung grid sum needs Fp128 or Fp256");
    }
    value.re = value.audit.value;
    return value;
}

KkChi evaluate_kk_on_rung(PrecisionRung rung,
                          double q_bar,
                          double omega_bar,
                          double tau,
                          double gamma)
{
    kernel_evaluations.fetch_add(1);
    KkChi chi;
    chi.rung_executed = rung;
    if (rung == PrecisionRung::Fp64) {
        legacy_fp64_chi(q_bar, omega_bar, tau, gamma, chi);
        chi.re256 = encode_binary64_to_fp256(chi.re);
        chi.im256 = encode_binary64_to_fp256(chi.im);
        chi.re_audit = downcast_fp256_to_fp64(chi.re256);
        chi.im_audit = downcast_fp256_to_fp64(chi.im256);
        chi.fallback_flag = chi.re_audit.fallback_flag || chi.im_audit.fallback_flag;
        count_fp64_cuts(q_bar, omega_bar, tau, gamma, chi);
        return chi;
    }
    if (rung == PrecisionRung::Fp128) {
        const Fp128Ops ops;
        const auto re = real_hp(q_bar, omega_bar, tau, gamma, 1.0e-30, ops,
                                chi.re_cut_hits, chi.re_residual_nodes);
        const auto im = imag_hp(q_bar, omega_bar, tau, gamma, ops, chi.im_cut_hits);
        chi.re256 = promote_chi_re_128(re);
        chi.im256 = promote_chi_re_128(im);
        chi.re_audit = downcast_fp128_to_fp64(re);
        chi.im_audit = downcast_fp128_to_fp64(im);
    } else {
        const Fp256Ops ops;
        chi.re256 = real_hp(q_bar, omega_bar, tau, gamma, 1.0e-60, ops,
                            chi.re_cut_hits, chi.re_residual_nodes);
        chi.im256 = imag_hp(q_bar, omega_bar, tau, gamma, ops, chi.im_cut_hits);
        chi.re_audit = downcast_fp256_to_fp64(chi.re256);
        chi.im_audit = downcast_fp256_to_fp64(chi.im256);
    }
    chi.re = chi.re_audit.value;
    chi.im = chi.im_audit.value;
    chi.fallback_flag = chi.re_audit.fallback_flag || chi.im_audit.fallback_flag;
    return chi;
}

KkChi evaluate_kk_request(const PrecisionRequest& request,
                          double q_bar,
                          double omega_bar,
                          double tau,
                          double gamma)
{
    require_no_auto_promote(request);
    return evaluate_kk_on_rung(request.rung_request, q_bar, omega_bar, tau, gamma);
}

KkLadderAuditResult run_kk_precision_ladder(double zeta,
                                            double q_bar,
                                            double omega_bar,
                                            const char* git_lindhard)
{
    KkLadderConfig config;
    config.zeta = zeta;
    config.q_bar = q_bar;
    config.omega_bar = omega_bar;
    config.git_lindhard = git_lindhard;
    return run_kk_precision_ladder(config);
}

KkLadderAuditResult run_kk_precision_ladder(const KkLadderConfig& config)
{
    const double q_bar = config.q_bar;
    const double omega_bar = config.omega_bar;
    const double gamma = config.gamma;
    if (lindhard_jellium_dual_used != 0 || physics_sc_claimed) {
        throw std::logic_error("Phase 1 KK ladder lock breached");
    }
    if (mosaiq::ion_mass_ratio != production_ion_mass_ratio) {
        throw std::logic_error("production ion_mass_ratio drifted");
    }

    // Every reject below happens before the first kernel evaluation.
    const KkInputGate gate = evaluate_kk_input_gate(q_bar, omega_bar, gamma);
    switch (gate) {
    case KkInputGate::RejectedQZero:
        throw KkInputRejected(gate, "Q-mu3: q=0 is not a Phase 1 ladder sample");
    case KkInputGate::RejectedBelowQFloor:
        throw KkInputRejected(gate, "Q-mu3: q is below the Stage 0 q_floor=1.0e-4");
    case KkInputGate::RejectedNonFinite:
        throw KkInputRejected(gate, "Q-mu3: non-finite ladder input");
    case KkInputGate::RejectedGammaNonPositive:
        throw KkInputRejected(gate, "gamma <= 0 is limited to the audit diagnostic path");
    case KkInputGate::Accepted:
    case KkInputGate::BlockedOmegaNearMu:
        break;
    }
    const bool blocked = gate == KkInputGate::BlockedOmegaNearMu;
    // sign_hold uses the static point, which has its own Q-mu window.
    const bool static_allowed =
        !blocked && evaluate_kk_input_gate(q_bar, 0.0, gamma) == KkInputGate::Accepted;

    const double n = mosaiq::number_density_from_rs(hodge_bcc_fe_rs_seed);
    KkLadderAuditResult result;
    const PrecisionRequest requests[3] = {{PrecisionRung::Fp64, false},
                                          {PrecisionRung::Fp128, false},
                                          {PrecisionRung::Fp256, false}};

    // Counted edge probe. The predicate runs; the kernel does not.
    if (evaluate_kk_input_gate(1.0, 1.0, kk_default_gamma) ==
        KkInputGate::BlockedOmegaNearMu) {
        result.omega_near_mu_blocked_count += 1;
    }
    const double omega_abs_majority =
        omega_bar *
        species_fermi_energy_hartree(KkSpecies::ElectronMajority, n, config.zeta);
    const double omega_bar_ion_from_electron =
        omega_abs_majority / species_fermi_energy_hartree(KkSpecies::IonFe, n, config.zeta);
    const int overlap_logged =
        omega_near_mu_blocked(q_bar, omega_bar_ion_from_electron, gamma) ? 1 : 0;

    for (const KkSpecies species : config.species) {
        double previous_re[3] = {0.0, 0.0, 0.0};
        bool have_previous[3] = {false, false, false};
        int direction[3] = {0, 0, 0};
        const double e_f = species_fermi_energy_hartree(species, n, config.zeta);

        // Evaluate T=0 first so t0_delta is available on every rung.
        UnpackedFP256 re_at_t0[3]{};
        if (!blocked) {
            for (int r = 0; r < 3; ++r) {
                re_at_t0[r] =
                    evaluate_kk_request(requests[r], q_bar, omega_bar, 0.0, gamma).re256;
            }
        }

        for (const double T : kk_ladder_temperatures_k) {
            const double tau =
                species_tau(make_fe_jellium_state(n, config.zeta, T), species, T);
            KkLadderLogLine row;
            row.git_lindhard = config.git_lindhard;
            row.species = species;
            row.mass_ratio = species_mass_ratio(species);
            row.T_kelvin = T;
            row.tau = tau;
            row.path_tag = path_tag_from_tau(tau);
            row.q_bar = q_bar;
            row.omega_bar = omega_bar;
            row.gamma = gamma;
            row.omega_near_mu_blocked = blocked ? 1 : 0;
            row.freq_window_tag = freq_window_tag(species);
            row.mu_hartree = gamma * e_f;
            row.E_F_hartree = e_f;
            row.omega_hartree = omega_bar * e_f;
            row.min_xi2_minus_gamma = min_xi2_minus_gamma(q_bar, omega_bar, gamma);
            row.q_mu_overlap_logged = overlap_logged;
            row.sign_hold = -1;

            if (blocked) {
                // Counted and logged, never evaluated and never dropped.
                result.omega_near_mu_blocked_count += 1;
                row.kernel_evaluated = 0;
                row.row_disposition = RowDisposition::OmegaNearMuBlocked;
                row.re = std::numeric_limits<double>::quiet_NaN();
                row.im = std::numeric_limits<double>::quiet_NaN();
                for (const PrecisionRequest& request : requests) {
                    KkLadderLogLine line = row;
                    line.rung_request = request.rung_request;
                    line.rung = request.rung_request;
                    line.jsonl = format_jsonl(line);
                    result.lines.push_back(line);
                }
                continue;
            }

            KkChi chis[3];
            for (int r = 0; r < 3; ++r) {
                chis[r] = evaluate_kk_request(requests[r], q_bar, omega_bar, tau, gamma);
            }
            row.t0_delta_128 = fp256_abs_diff_fp64(chis[1].re256, chis[0].re256);
            row.t0_delta_256 = fp256_abs_diff_fp64(chis[2].re256, chis[1].re256);
            row.fp_slope_ratio = fp_slope_ratio(row.t0_delta_128, row.t0_delta_256);
            row.fp_slope_128_256 = row.fp_slope_ratio;
            row.fp_slope_log_ratio =
                fp_slope_log_ratio(row.t0_delta_128, row.t0_delta_256);
            if (static_allowed) {
                row.sign_hold =
                    evaluate_kk_request(requests[0], q_bar, 0.0, tau, gamma).re < 0.0 ? 1 : 0;
            }

            for (int r = 0; r < 3; ++r) {
                const KkChi& chi = chis[r];
                KkLadderLogLine line = row;
                line.rung_request = requests[r].rung_request;
                line.rung = chi.rung_executed;
                line.re = chi.re;
                line.im = chi.im;
                line.t0_delta = fp256_abs_diff_fp64(chi.re256, re_at_t0[r]);
                line.ulp_downcast = chi.re_audit.ulp_error;
                line.overflow = (chi.re_audit.overflow || chi.im_audit.overflow) ? 1 : 0;
                line.underflow = (chi.re_audit.underflow || chi.im_audit.underflow) ? 1 : 0;
                line.fallback_flag = chi.fallback_flag ? 1 : 0;
                line.residual_cut_hits = chi.re_cut_hits + chi.im_cut_hits;
                line.residual_nodes_total = chi.re_residual_nodes;
                line.residual_nodes_survived = chi.re_residual_nodes - chi.re_cut_hits;
                line.cpv_tol = (line.rung == PrecisionRung::Fp64)
                                   ? 1.0e-13
                                   : (line.rung == PrecisionRung::Fp128 ? 1.0e-30
                                                                        : 1.0e-60);
                line.precision_hold = precision_hold_from_audit(chi.re_audit);
                if (!line.precision_hold.held) {
                    line.precision_hold = precision_hold_from_audit(chi.im_audit);
                }

                line.mono_hold = 1;
                if (have_previous[r]) {
                    const double delta = chi.re - previous_re[r];
                    const int step = (delta > 0.0) ? 1 : ((delta < 0.0) ? -1 : 0);
                    if (direction[r] == 0) {
                        direction[r] = step;
                    } else {
                        line.mono_hold = (step == 0 || step == direction[r]) ? 1 : 0;
                    }
                }
                previous_re[r] = chi.re;
                have_previous[r] = true;

                if (line.mono_hold == 0) {
                    line.row_disposition = RowDisposition::MonoExceptionOpen;
                    result.mono_exception_open_count += 1;
                }
                if (line.precision_hold.held) {
                    line.row_disposition = RowDisposition::PrecisionHold;
                    result.precision_hold = true;
                }
                if (r == 0 && T == kk_ladder_temperatures_k[0]) {
                    if (species == KkSpecies::ElectronMajority) {
                        result.t0_delta_baseline_majority = line.t0_delta;
                    } else if (species == KkSpecies::ElectronMinority) {
                        result.t0_delta_baseline_minority = line.t0_delta;
                    } else {
                        result.t0_delta_baseline_ion = line.t0_delta;
                    }
                }
                line.jsonl = format_jsonl(line);
                result.lines.push_back(line);
            }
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
                          "\"rung_request\"",
                          "\"PRECISION_HOLD\"",
                          "\"precision_hold_reason\"",
                          "\"freq_window_tag\"",
                          "\"residual_cut_hits\"",
                          "\"residual_nodes_total\"",
                          "\"residual_nodes_survived\"",
                          "\"row_disposition\"",
                          "\"kernel_evaluated\"",
                          "lindhard.phase1.kk_ladder.v1"};
    for (const char* key : keys) {
        if (jsonl.find(key) == std::string::npos) {
            return false;
        }
    }
    return true;
}

}  // namespace mosaiq::lindhard::phase1
