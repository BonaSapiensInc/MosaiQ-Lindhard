/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK quadrature / cutoff sensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

#include "KkGridRung.hpp"
#include "core/SincQuadrature.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {
namespace {

constexpr double pi = mosaiq::constants::pi;

[[nodiscard]] double branch(const KkSample& s, double sign) noexcept
{
    return 0.5 * (s.omega_bar / s.q_bar + sign * s.q_bar);
}

void require_sample(const KkSample& s)
{
    if (!(s.q_bar > 0.0) || !(s.tau >= 0.0) ||
        !std::isfinite(s.q_bar) || !std::isfinite(s.omega_bar) ||
        !std::isfinite(s.gamma) || !std::isfinite(s.tau)) {
        throw std::invalid_argument("KK sensitivity sample is outside its domain");
    }
    if ((s.gamma <= 0.0) != s.gamma_nonpositive_audit) {
        throw std::invalid_argument(
            "gamma <= 0 needs gamma_nonpositive_audit, and gamma > 0 must not set it");
    }
}

void require_grid(const KkGrid& grid)
{
    if (!(grid.step > 0.0) || !std::isfinite(grid.step) || grid.half_nodes < 1 ||
        !(grid.cut_multiplier > 0.0) || !(std::abs(grid.grid_shift) <= 0.5)) {
        throw std::invalid_argument("KK audit grid is outside its domain");
    }
}

[[nodiscard]] double node_at(const KkGrid& grid, long k) noexcept
{
    return (static_cast<double>(k) + grid.grid_shift) * grid.step;
}

/// tau ln(1+e^{x/tau}) without the 40 tau cut.
[[nodiscard]] double softplus_uncut(double x, double tau) noexcept
{
    const double step = std::max(x, 0.0);
    return tau > 0.0 ? step + tau * std::log1p(std::exp(-std::abs(x) / tau)) : step;
}

template<typename F>
[[nodiscard]] double sinc_branch_difference(const KkSample& s, const KkGrid& grid, F f)
{
    const double xi_n = branch(s, -1.0);
    const double xi_p = branch(s, 1.0);
    const double pi_over_h = pi / grid.step;
    double sum_n = 0.0;
    double sum_p = 0.0;
    for (long k = -grid.half_nodes; k <= grid.half_nodes; ++k) {
        const double kh = node_at(grid, k);
        const double value = f(s.gamma - kh * kh);
        sum_n += value * mosaiq::cauchy_principal_value_kernel(xi_n - kh, pi_over_h);
        sum_p += value * mosaiq::cauchy_principal_value_kernel(xi_p - kh, pi_over_h);
    }
    return (sum_n - sum_p) * pi / (4.0 * s.q_bar);
}

// 10-point Gauss-Legendre, positive half.
constexpr double gl_x[5] = {0.1488743389816312, 0.4333953941292472, 0.6794095682990244,
                            0.8650633666889845, 0.9739065285171717};
constexpr double gl_w[5] = {0.2955242247147529, 0.2692667193099963, 0.2190863625159820,
                            0.1494513491505806, 0.0666713443086881};

/// P int g(s)/(xi-s) ds = int_0^inf [g(xi-u)-g(xi+u)]/u du.
[[nodiscard]] double hilbert_reference(const KkSample& s, double xi, int subdivisions)
{
    // For gamma <= 0 there is no Fermi edge; the integrand peaks at s=0 instead.
    const double occupied = std::max(s.gamma, 0.0);
    const double edge = std::sqrt(occupied);
    const double upper = std::sqrt(occupied + 60.0 * s.tau) + std::abs(xi) + 1.0;
    std::vector<double> nodes{0.0, upper};
    for (int i = 1; i < 40; ++i) {
        nodes.push_back(upper * i / 40.0);
    }
    for (const double center : {std::abs(edge - xi), std::abs(edge + xi)}) {
        nodes.push_back(center);
        if (s.tau > 0.0) {
            for (double d = 0.05 * s.tau; d < upper; d *= 1.5) {
                nodes.push_back(center - d);
                nodes.push_back(center + d);
            }
        }
    }
    std::erase_if(nodes, [upper](double u) { return u < 0.0 || u > upper; });
    std::sort(nodes.begin(), nodes.end());

    const auto integrand = [&](double u) {
        const double lo = xi - u;
        const double hi = xi + u;
        return (softplus_uncut(s.gamma - lo * lo, s.tau) -
                softplus_uncut(s.gamma - hi * hi, s.tau)) /
               u;
    };
    double total = 0.0;
    for (std::size_t i = 1; i < nodes.size(); ++i) {
        const double width = (nodes[i] - nodes[i - 1]) / subdivisions;
        if (!(width > 0.0)) {
            continue;
        }
        for (int j = 0; j < subdivisions; ++j) {
            const double mid = nodes[i - 1] + (j + 0.5) * width;
            for (int g = 0; g < 5; ++g) {
                const double offset = 0.5 * width * gl_x[g];
                total += 0.5 * width * gl_w[g] *
                         (integrand(mid - offset) + integrand(mid + offset));
            }
        }
    }
    return total;
}

template<typename F>
[[nodiscard]] double integrate_panels(double upper, int panels, F f)
{
    const double half = 0.5 * upper / panels;
    double total = 0.0;
    for (int i = 0; i < panels; ++i) {
        const double mid = (2.0 * i + 1.0) * half;
        for (int g = 0; g < 5; ++g) {
            total += half * gl_w[g] * (f(mid - half * gl_x[g]) + f(mid + half * gl_x[g]));
        }
    }
    return total;
}

/// Occupation tails beyond this many tau are below binary64 resolution of 2/3.
constexpr double density_tail = 60.0;

}  // namespace

double kk_density_residual(double gamma, double tau, int subdivisions)
{
    if (!std::isfinite(gamma) || !std::isfinite(tau) || !(tau >= 0.0) || subdivisions < 1) {
        throw std::invalid_argument("density residual is outside its domain");
    }
    // (2/3)(gamma^{3/2} - 1) without cancellation near gamma=1.
    const double filled =
        gamma > 0.0 ? kk_density_target * std::expm1(1.5 * std::log(gamma)) : -kk_density_target;
    if (!(tau > 0.0)) {
        return filled;
    }
    const double eta = gamma / tau;
    if (eta >= density_tail) {
        // Particle-hole form: only the small thermal part is integrated.
        return filled + tau * integrate_panels(density_tail, 60 * subdivisions, [&](double t) {
                   const double x = tau * t;
                   const double root_difference =
                       2.0 * x / (std::sqrt(gamma + x) + std::sqrt(std::max(gamma - x, 0.0)));
                   return root_difference / (std::exp(t) + 1.0);
               });
    }
    // x = tau u^2 removes the square-root endpoint.
    const double upper = std::sqrt(std::max(eta, 0.0) + density_tail);
    return tau * std::sqrt(tau) * integrate_panels(upper, 128 * subdivisions, [&](double u) {
               return 2.0 * u * u / (std::exp(u * u - eta) + 1.0);
           }) -
           kk_density_target;
}

KkFixedDensityGamma solve_kk_fixed_density_gamma(double tau, bool allow_gamma_nonpositive_audit)
{
    if (!std::isfinite(tau) || !(tau >= 0.0)) {
        throw std::invalid_argument("fixed-density solver needs finite tau >= 0");
    }
    KkFixedDensityGamma result;
    result.tau = tau;
    if (tau > 0.0) {
        // The residual rises with gamma and is positive at gamma=1 for tau > 0.
        double high = 1.0;
        double width = tau;
        double low = high - width;
        while (kk_density_residual(low, tau) > 0.0) {
            high = low;
            width *= 2.0;
            low = high - width;
        }
        for (double mid = low + 0.5 * (high - low); mid > low && mid < high;
             mid = low + 0.5 * (high - low)) {
            (kk_density_residual(mid, tau) > 0.0 ? high : low) = mid;
        }
        result.gamma = std::abs(kk_density_residual(low, tau)) <
                               std::abs(kk_density_residual(high, tau))
                           ? low
                           : high;
    }
    if (result.gamma <= 0.0 && !allow_gamma_nonpositive_audit) {
        throw std::invalid_argument(
            "fixed-density gamma <= 0 needs allow_gamma_nonpositive_audit");
    }
    result.density_residual = kk_density_residual(result.gamma, tau);
    result.quadrature_error =
        std::abs(result.density_residual - kk_density_residual(result.gamma, tau, 2));
    result.within_tol_n =
        std::abs(result.density_residual) + result.quadrature_error <= kk_tol_n;
    return result;
}

KkSample kk_fixed_density_sample(KkSpecies species, double q_bar, double omega_bar,
                                 double tau, bool allow_gamma_nonpositive_audit)
{
    KkSample sample;
    sample.q_bar = q_bar;
    sample.omega_bar = omega_bar;
    sample.tau = tau;
    sample.gamma = solve_kk_fixed_density_gamma(tau, allow_gamma_nonpositive_audit).gamma;
    sample.gamma_nonpositive_audit = sample.gamma <= 0.0;
    sample.gamma_rule = KkGammaRule::FixedDensity;
    sample.species = species;
    return sample;
}

const char* kk_gamma_unity_status_name(KkGammaUnityStatus status) noexcept
{
    switch (status) {
    case KkGammaUnityStatus::NotApplicable:
        return "n/a";
    case KkGammaUnityStatus::ExactZeroT:
        return "exact_zero_t";
    case KkGammaUnityStatus::Unresolved:
        return "unresolved";
    case KkGammaUnityStatus::Distinct:
        return "distinct";
    case KkGammaUnityStatus::NotDistinct:
        return "not_distinct";
    }
    return "not_distinct";
}

bool kk_gamma_unity_allows(KkGammaUnityStatus status) noexcept
{
    return status == KkGammaUnityStatus::NotApplicable ||
           status == KkGammaUnityStatus::ExactZeroT || status == KkGammaUnityStatus::Distinct;
}

KkGammaUnityCheck evaluate_kk_gamma_unity(const KkSample& sample)
{
    KkGammaUnityCheck check;
    if (sample.gamma_rule != KkGammaRule::FixedDensity || sample.species == KkSpecies::IonFe) {
        return check;
    }
    const auto residual = [&](double gamma, double error_sign) {
        const double value = kk_density_residual(gamma, sample.tau);
        const double error = std::abs(value - kk_density_residual(gamma, sample.tau, 2));
        return std::abs(value) + error_sign * error;
    };
    check.residual = residual(sample.gamma, 1.0);
    check.residual_unity = residual(1.0, -1.0);
    const double limit = kk_gamma_unity_ratio * check.residual_unity;
    if (!sample.species.has_value()) {
        // Electron or ion is unknown, so the row must not pass by default.
        check.status = KkGammaUnityStatus::Unresolved;
    } else if (sample.tau == 0.0 && sample.gamma == 1.0) {
        check.status = KkGammaUnityStatus::ExactZeroT;
    } else if (!(limit >= kk_density_floor)) {
        check.status = KkGammaUnityStatus::Unresolved;
    } else {
        check.status = check.residual <= limit ? KkGammaUnityStatus::Distinct
                                               : KkGammaUnityStatus::NotDistinct;
    }
    return check;
}

/// The name is historical. This is the frozen legacy grid in KkLadderAudit.hpp. It does
/// not follow later changes to the production constants.
KkGrid kk_production_grid() noexcept
{
    return KkGrid{std::sqrt(kk_legacy_strip_factor * pi /
                            static_cast<double>(kk_legacy_half_nodes)),
                  kk_legacy_half_nodes, kk_legacy_cut_multiplier};
}

KkGrid kk_refined_grid(long factor) noexcept
{
    KkGrid grid = kk_production_grid();
    grid.step /= static_cast<double>(factor);
    grid.half_nodes *= factor;
    return grid;
}

double kk_re_fd_only(const KkSample& sample, const KkGrid& grid)
{
    require_sample(sample);
    require_grid(grid);
    if (!(sample.tau > 0.0)) {
        throw std::invalid_argument("fd_only path needs tau > 0");
    }
    return sinc_branch_difference(
        sample, grid, [&](double x) { return softplus_uncut(x, sample.tau); });
}

double kk_re_excised(const KkSample& sample, const KkGrid& grid)
{
    require_sample(sample);
    require_grid(grid);
    const double singular = mosaiq::analytic_stratonovich_re_contribution(
        branch(sample, -1.0), branch(sample, 1.0), sample.gamma, sample.q_bar);
    if (!(sample.tau > 0.0)) {
        return singular;
    }
    return singular + sinc_branch_difference(sample, grid, [&](double x) {
               const double a = std::abs(x);
               return a > grid.cut_multiplier * sample.tau
                          ? 0.0
                          : sample.tau * std::log1p(std::exp(-a / sample.tau));
           });
}

int kk_surviving_nodes(const KkSample& sample, const KkGrid& grid)
{
    require_sample(sample);
    require_grid(grid);
    int count = 0;
    for (long k = -grid.half_nodes; k <= grid.half_nodes; ++k) {
        const double kh = node_at(grid, k);
        count += std::abs(sample.gamma - kh * kh) <= grid.cut_multiplier * sample.tau ? 1 : 0;
    }
    return count;
}

KkEdgeNodes kk_residual_nodes_near_edge(const KkSample& sample, const KkGrid& grid)
{
    require_sample(sample);
    require_grid(grid);
    if (!(sample.tau > 0.0) || !(sample.gamma > 0.0)) {
        throw std::invalid_argument("near-edge count needs tau > 0 and gamma > 0");
    }
    const double window = std::min(kk_near_edge_window, grid.cut_multiplier) * sample.tau;
    KkEdgeNodes count;
    for (long k = -grid.half_nodes; k <= grid.half_nodes; ++k) {
        const double node = node_at(grid, k);
        if (std::abs(sample.gamma - node * node) <= window) {
            // s=0 is inside the window only if the two edge layers overlap.
            count.minus += node <= 0.0 ? 1 : 0;
            count.plus += node >= 0.0 ? 1 : 0;
        }
    }
    return count;
}

double kk_re_reference(const KkSample& sample, int subdivisions)
{
    require_sample(sample);
    if (subdivisions < 1) {
        throw std::invalid_argument("reference needs subdivisions >= 1");
    }
    return (hilbert_reference(sample, branch(sample, -1.0), subdivisions) -
            hilbert_reference(sample, branch(sample, 1.0), subdivisions)) /
           (4.0 * sample.q_bar);
}

double kk_trend_floor(PrecisionRung rung, double re_previous, double re_next)
{
    int exponent = -52;
    if (rung == PrecisionRung::Fp128) {
        exponent = -112;
    } else if (rung == PrecisionRung::Fp256) {
        exponent = -236;
    }
    return kk_trend_floor_factor * std::ldexp(1.0, exponent) *
           std::max({1.0, std::abs(re_previous), std::abs(re_next)});
}

const char* kk_trend_status_name(KkTrendStatus status) noexcept
{
    switch (status) {
    case KkTrendStatus::NotEvaluated:
        return "n/a";
    case KkTrendStatus::Unresolved:
        return "unresolved";
    case KkTrendStatus::Pending:
        return "pending";
    case KkTrendStatus::Decreasing:
        return "decreasing";
    case KkTrendStatus::FloorReached:
        return "floor_reached";
    case KkTrendStatus::Failed:
        return "failed";
    }
    return "failed";
}

namespace {

/// change(i) is |Re_i - Re_{i-1}|.
template<typename Change>
[[nodiscard]] std::vector<KkTrendStep> trend_steps(PrecisionRung rung,
                                                   const std::vector<double>& re_values,
                                                   bool any_fallback,
                                                   Change change)
{
    bool failed = any_fallback || !std::all_of(re_values.begin(), re_values.end(),
                                               [](double v) { return std::isfinite(v); });
    bool resolved = false;
    bool at_floor = false;
    double previous_change = 0.0;
    std::vector<KkTrendStep> steps;
    for (std::size_t i = 1; i < re_values.size(); ++i) {
        KkTrendStep step;
        step.change = change(i);
        step.floor = kk_trend_floor(rung, re_values[i - 1], re_values[i]);
        step.trend_floor_reached = step.change <= step.floor;
        if (failed) {
            step.status = KkTrendStatus::Failed;
        } else if (step.trend_floor_reached) {
            step.status = resolved ? KkTrendStatus::FloorReached : KkTrendStatus::Unresolved;
            at_floor = resolved;
        } else if (!resolved) {
            step.status = KkTrendStatus::Pending;
            resolved = true;
        } else if (at_floor || !(step.change < previous_change)) {
            step.status = KkTrendStatus::Failed;
            failed = true;
        } else {
            step.status = KkTrendStatus::Decreasing;
        }
        previous_change = step.change;
        steps.push_back(step);
    }
    return steps;
}

}  // namespace

std::vector<KkTrendStep> evaluate_kk_trend(const std::vector<double>& re_values,
                                           bool any_fallback)
{
    return trend_steps(PrecisionRung::Fp64, re_values, any_fallback, [&](std::size_t i) {
        return std::abs(re_values[i] - re_values[i - 1]);
    });
}

std::vector<KkTrendStep> evaluate_kk_trend(PrecisionRung rung,
                                           const std::vector<UnpackedFP256>& re_values,
                                           bool any_fallback)
{
    std::vector<double> rounded;
    for (const UnpackedFP256& value : re_values) {
        rounded.push_back(decode_fp256_to_binary64(value));
    }
    return trend_steps(rung, rounded, any_fallback, [&](std::size_t i) {
        return fp256_abs_diff_fp64(re_values[i], re_values[i - 1]);
    });
}

bool kk_trend_passes(const std::vector<KkTrendStep>& steps) noexcept
{
    return !steps.empty() && (steps.back().status == KkTrendStatus::Decreasing ||
                              steps.back().status == KkTrendStatus::FloorReached);
}

KkGridValue evaluate_kk_re_on_grid(const PrecisionRequest& request,
                                   const KkSample& sample,
                                   const KkGrid& grid,
                                   KkDiagnosticPath path)
{
    require_no_auto_promote(request);
    require_sample(sample);
    require_grid(grid);
    if (path == KkDiagnosticPath::FdOnly && !(sample.tau > 0.0)) {
        throw std::invalid_argument("fd_only path needs tau > 0");
    }
    if (request.rung_request != PrecisionRung::Fp64) {
        return detail::evaluate_kk_re_on_grid_hp(request.rung_request, sample, grid, path);
    }
    KkGridValue value;
    value.re = path == KkDiagnosticPath::FdOnly ? kk_re_fd_only(sample, grid)
                                                : kk_re_excised(sample, grid);
    value.re256 = encode_binary64_to_fp256(value.re);
    value.audit = downcast_fp256_to_fp64(value.re256);
    return value;
}

KkRungComparison compare_kk_rungs(const KkDiagnosticRow& fp64,
                                  const KkDiagnosticRow& fp128,
                                  const KkDiagnosticRow& fp256)
{
    if (fp64.value.rung != PrecisionRung::Fp64 || fp128.value.rung != PrecisionRung::Fp128 ||
        fp256.value.rung != PrecisionRung::Fp256) {
        throw std::invalid_argument("rung comparison needs Fp64, Fp128, and Fp256 rows");
    }
    for (const KkDiagnosticRow* row : {&fp128, &fp256}) {
        if (!(row->sample == fp64.sample) || !(row->grid == fp64.grid) ||
            row->path != fp64.path) {
            throw std::invalid_argument("rung comparison needs one sample, grid, and path");
        }
    }
    KkRungComparison result;
    result.fp128_minus_fp64 = fp256_abs_diff_fp64(fp128.value.re256, fp64.value.re256);
    result.fp256_minus_fp128 = fp256_abs_diff_fp64(fp256.value.re256, fp128.value.re256);
    bool held = false;
    for (const KkDiagnosticRow* row : {&fp64, &fp128, &fp256}) {
        held = held || row->fallback_flag || row->precision_hold.held;
    }
    result.within_tol_rung = !held && result.fp128_minus_fp64 <= kk_tol_rung_128_64 &&
                             result.fp256_minus_fp128 <= kk_tol_rung_256_128;
    return result;
}

KkDiagnosticRow make_kk_diagnostic_row(const KkSample& sample,
                                       const KkGrid& grid,
                                       KkDiagnosticPath path,
                                       const PrecisionRequest& request)
{
    KkDiagnosticRow row;
    row.sample = sample;
    row.grid = grid;
    row.path = path;
    row.rung_request = request.rung_request;
    row.value = evaluate_kk_re_on_grid(request, sample, grid, path);
    row.re = row.value.re;
    if (path == KkDiagnosticPath::Excised) {
        row.surviving_nodes = kk_surviving_nodes(sample, grid);
        if (sample.tau > 0.0 && sample.gamma > 0.0) {
            row.near_edge = kk_residual_nodes_near_edge(sample, grid);
        }
    }
    row.reference = kk_re_reference(sample, 3);
    row.reference_error = std::abs(row.reference - kk_re_reference(sample, 1));
    row.precision_hold = precision_hold_from_audit(row.value.audit);
    row.fallback_flag = row.value.audit.fallback_flag || !std::isfinite(row.re) ||
                        !std::isfinite(row.reference);
    if (row.fallback_flag && !row.precision_hold.held) {
        row.precision_hold = {true, PrecisionHoldReason::NonFinite};
    }
    if (sample.gamma_rule == KkGammaRule::FixedDensity) {
        row.density_residual = kk_density_residual(sample.gamma, sample.tau);
        const double error =
            std::abs(row.density_residual - kk_density_residual(sample.gamma, sample.tau, 2));
        row.within_tol_n = std::abs(row.density_residual) + error <= kk_tol_n;
    }
    row.gamma_unity = evaluate_kk_gamma_unity(sample);
    return row;
}

bool kk_row_usable(const KkDiagnosticRow& row) noexcept
{
    return !row.fallback_flag && !row.precision_hold.held && row.within_tol_n &&
           kk_gamma_unity_allows(row.gamma_unity.status);
}

const char* kk_shift_kind_name(KkShiftKind kind) noexcept
{
    switch (kind) {
    case KkShiftKind::None:
        return "n/a";
    case KkShiftKind::Fixed:
        return "fixed";
    case KkShiftKind::EdgePlus:
        return "edge_plus";
    case KkShiftKind::EdgeMinus:
        return "edge_minus";
    }
    return "n/a";
}

const char* kk_shift_status_name(KkShiftStatus status) noexcept
{
    switch (status) {
    case KkShiftStatus::NotApplicable:
        return "n/a";
    case KkShiftStatus::Unresolved:
        return "unresolved";
    case KkShiftStatus::LayerMissed:
        return "layer_missed";
    case KkShiftStatus::AlignmentSensitive:
        return "alignment_sensitive";
    case KkShiftStatus::StableButWrong:
        return "stable_but_wrong";
    case KkShiftStatus::ShiftStable:
        return "shift_stable";
    }
    return "unresolved";
}

KkShiftStatus classify_kk_shift(const KkShiftEvidence& e) noexcept
{
    const double reference = std::abs(e.reference_shift);
    const double limit = std::min(kk_tol_th_relative * reference, kk_tol_th_absolute);
    // The reference decides tol_th only if its error is at most a tenth of the limit.
    // The binary64 floor covers rounding that self-convergence cannot show.
    const double reference_error =
        std::max(e.reference_shift_error, kk_trend_floor(PrecisionRung::Fp64, 0.0, 0.0));
    if (!e.complete || !std::isfinite(reference) || !std::isfinite(e.spread) ||
        !std::isfinite(e.worst_deviation) || !(reference_error <= kk_tol_ref) ||
        !(reference_error <= 0.1 * limit)) {
        return KkShiftStatus::Unresolved;
    }
    if (e.residual_nodes_near_edge <= 0) {
        return KkShiftStatus::LayerMissed;
    }
    if (e.spread > limit) {
        return KkShiftStatus::AlignmentSensitive;
    }
    return e.worst_deviation > limit ? KkShiftStatus::StableButWrong
                                     : KkShiftStatus::ShiftStable;
}

KkShiftSet evaluate_kk_shift_set(const KkSample& sample,
                                 const KkGrid& grid,
                                 KkDiagnosticPath path,
                                 const PrecisionRequest& request)
{
    require_sample(sample);
    require_grid(grid);
    if (!(sample.tau > 0.0) || grid.grid_shift != 0.0) {
        throw std::invalid_argument("shift set needs tau > 0 and an unshifted base grid");
    }
    KkSample cold = sample;
    cold.tau = 0.0;
    // Re chi(0) is the pole part on both paths and does not depend on the grid.
    const KkGridValue zero =
        evaluate_kk_re_on_grid(request, cold, grid, KkDiagnosticPath::Excised);

    KkShiftSet set;
    KkShiftEvidence& evidence = set.evidence;
    evidence.reference_shift = kk_re_reference(sample, 3) - kk_re_reference(cold, 3);
    evidence.reference_shift_error =
        std::abs(evidence.reference_shift -
                 (kk_re_reference(sample, 1) - kk_re_reference(cold, 1)));
    evidence.complete = !precision_hold_from_audit(zero.audit).held;

    const auto add = [&](KkShiftKind kind, double shift) {
        KkGrid shifted = grid;
        shifted.grid_shift = shift;
        KkDiagnosticRow row = make_kk_diagnostic_row(sample, shifted, path, request);
        row.shift.kind = kind;
        row.shift.thermal_shift =
            decode_fp256_to_binary64(fp256_sub(row.value.re256, zero.re256));
        row.shift.reference_shift = evidence.reference_shift;
        row.shift.deviation = std::abs(row.shift.thermal_shift - evidence.reference_shift);
        evidence.complete = evidence.complete && kk_row_usable(row);
        set.rows.push_back(row);
    };
    for (const double shift : {0.0, 0.125, 0.25, 0.375, 0.5}) {
        add(KkShiftKind::Fixed, shift);
    }
    if (sample.gamma > 0.0) {
        const double edge = std::sqrt(sample.gamma) / grid.step;
        const double aligned = edge - std::round(edge);
        add(KkShiftKind::EdgePlus, aligned);
        add(KkShiftKind::EdgeMinus, -aligned);
    }

    double low = set.rows.front().shift.thermal_shift;
    double high = low;
    bool counted = true;
    int fewest = std::numeric_limits<int>::max();
    for (const KkDiagnosticRow& row : set.rows) {
        low = std::min(low, row.shift.thermal_shift);
        high = std::max(high, row.shift.thermal_shift);
        evidence.worst_deviation = std::max(evidence.worst_deviation, row.shift.deviation);
        counted = counted && row.near_edge.has_value();
        fewest = std::min(fewest, row.near_edge ? row.near_edge->smaller() : 0);
    }
    evidence.spread = high - low;
    evidence.residual_nodes_near_edge = fewest;
    set.status = counted ? classify_kk_shift(evidence) : KkShiftStatus::NotApplicable;
    for (KkDiagnosticRow& row : set.rows) {
        row.shift.spread = evidence.spread;
        row.shift.status = set.status;
    }
    return set;
}

const char* kk_trend_gate_status_name(KkTrendGateStatus status) noexcept
{
    switch (status) {
    case KkTrendGateStatus::Passes:
        return "passes";
    case KkTrendGateStatus::NoOrigin:
        return "no_origin";
    case KkTrendGateStatus::LayerLostAfterOrigin:
        return "layer_lost_after_origin";
    case KkTrendGateStatus::TooFewGrids:
        return "too_few_grids";
    case KkTrendGateStatus::RowExcluded:
        return "row_excluded";
    case KkTrendGateStatus::TrendNotPassed:
        return "trend_not_passed";
    case KkTrendGateStatus::UnresolvedAtFloor:
        return "unresolved_at_floor";
    case KkTrendGateStatus::FloorTooHigh:
        return "floor_too_high";
    }
    return "trend_not_passed";
}

bool kk_layer_resolved(const KkShiftSet& set) noexcept
{
    return set.evidence.residual_nodes_near_edge > 0 &&
           (set.status == KkShiftStatus::AlignmentSensitive ||
            set.status == KkShiftStatus::StableButWrong ||
            set.status == KkShiftStatus::ShiftStable);
}

namespace {

void require_trend_sets(const std::vector<KkShiftSet>& sets, std::size_t fixed_shift)
{
    const auto check = [](bool ok, const char* message) {
        if (!ok) {
            throw std::invalid_argument(message);
        }
    };
    check(!sets.empty() && fixed_shift < 5, "trend gate needs shift sets and a fixed shift");
    check(!sets.front().rows.empty(), "trend gate needs full shift sets");
    const KkDiagnosticRow& first = sets.front().rows.front();
    check(first.sample.species.has_value(), "trend gate needs a species");
    const std::size_t shifts = first.sample.gamma > 0.0 ? 7 : 5;
    const double extent = first.grid.step * static_cast<double>(first.grid.half_nodes);
    double previous_step = std::numeric_limits<double>::infinity();
    for (const KkShiftSet& set : sets) {
        check(set.rows.size() == shifts, "trend gate needs full shift sets");
        const KkGrid& base = set.rows.front().grid;
        check(base.step < previous_step, "trend gate needs steps from coarse to fine");
        check(std::abs(base.step * static_cast<double>(base.half_nodes) - extent) <=
                      1.0e-12 * extent &&
                  base.cut_multiplier == first.grid.cut_multiplier,
              "trend gate needs one extent and one cut");
        previous_step = base.step;
        for (const KkDiagnosticRow& row : set.rows) {
            check(row.sample == first.sample && row.path == first.path &&
                      row.rung_request == first.rung_request &&
                      row.value.rung == first.rung_request && row.grid.step == base.step &&
                      row.grid.half_nodes == base.half_nodes &&
                      row.grid.cut_multiplier == base.cut_multiplier,
                  "trend gate needs one sample, path, and rung");
        }
        const KkDiagnosticRow& followed = set.rows[fixed_shift];
        check(followed.shift.kind == KkShiftKind::Fixed &&
                  followed.grid.grid_shift ==
                      sets.front().rows[fixed_shift].grid.grid_shift,
              "trend gate follows one fixed shift");
    }
}

/// Section 4.2, conditions 2 to 5, on one grid.
[[nodiscard]] bool meets_floor_conditions(const KkShiftSet& set, const KkDiagnosticRow& row)
{
    const double limit = std::min(kk_tol_th_relative * std::abs(set.evidence.reference_shift),
                                  kk_tol_th_absolute);
    const double shift_error = std::max(set.evidence.reference_shift_error,
                                        kk_trend_floor(PrecisionRung::Fp64, 0.0, 0.0));
    // Written so that a NaN fails.
    return kk_row_usable(row) && std::abs(row.re - row.reference) <= kk_tol_abs &&
           std::abs(row.shift.thermal_shift - set.evidence.reference_shift) <= limit &&
           row.reference_error <= kk_tol_ref && shift_error <= kk_tol_ref &&
           shift_error <= 0.1 * limit;
}

}  // namespace

KkTrendGate evaluate_kk_trend_gate(const std::vector<KkShiftSet>& sets, std::size_t fixed_shift)
{
    require_trend_sets(sets, fixed_shift);
    const KkDiagnosticRow& first = sets.front().rows[fixed_shift];
    KkTrendGate gate;
    gate.species = *first.sample.species;
    gate.tau = first.sample.tau;
    gate.path = first.path;
    gate.rung = first.value.rung;
    gate.grid_shift = first.grid.grid_shift;
    gate.origin_rule =
        first.path == KkDiagnosticPath::Excised && gate.species != KkSpecies::IonFe;

    const std::size_t grids = sets.size();
    std::size_t start = 0;
    while (gate.origin_rule && start < grids && !kk_layer_resolved(sets[start])) {
        ++start;
    }
    if (start < grids) {
        gate.origin = start;
    }

    const auto changes = [&](std::size_t begin, std::size_t end, bool excluded) {
        std::vector<double> re;
        std::vector<UnpackedFP256> re256;
        for (std::size_t i = begin; i < end; ++i) {
            re.push_back(sets[i].rows[fixed_shift].re);
            re256.push_back(sets[i].rows[fixed_shift].value.re256);
        }
        return gate.rung == PrecisionRung::Fp64 ? evaluate_kk_trend(re, excluded)
                                                : evaluate_kk_trend(gate.rung, re256, excluded);
    };
    for (KkTrendStep step : changes(0, std::min(start + 1, grids), false)) {
        step.status = KkTrendStatus::NotEvaluated;
        gate.steps.push_back({step, true});
    }
    if (!gate.origin) {
        return gate;
    }

    bool excluded = false;
    bool layer_lost = false;
    bool conditions = grids - start >= kk_trend_min_grids;
    for (std::size_t i = start; i < grids; ++i) {
        const KkDiagnosticRow& row = sets[i].rows[fixed_shift];
        excluded = excluded || !kk_row_usable(row);
        layer_lost = layer_lost || (gate.origin_rule && !kk_layer_resolved(sets[i]));
        conditions = conditions && meets_floor_conditions(sets[i], row);
    }
    const std::vector<KkTrendStep> judged = changes(start, grids, excluded);
    bool all_at_floor = !judged.empty();
    bool floor_below_shift = true;
    for (const KkTrendStep& step : judged) {
        gate.steps.push_back({step, false});
        all_at_floor = all_at_floor && step.trend_floor_reached;
        floor_below_shift =
            floor_below_shift &&
            step.floor < 0.1 * std::abs(sets[start].evidence.reference_shift);
    }
    gate.unresolved_at_floor = !judged.empty() && judged.front().trend_floor_reached;
    gate.floor_conditions_met = all_at_floor && conditions && floor_below_shift;

    if (layer_lost) {
        gate.status = KkTrendGateStatus::LayerLostAfterOrigin;
    } else if (excluded) {
        gate.status = KkTrendGateStatus::RowExcluded;
    } else if (grids - start < kk_trend_min_grids) {
        gate.status = KkTrendGateStatus::TooFewGrids;
    } else if (all_at_floor) {
        gate.status = gate.floor_conditions_met ? KkTrendGateStatus::Passes
                                                : KkTrendGateStatus::UnresolvedAtFloor;
    } else if (!kk_trend_passes(judged)) {
        gate.status = KkTrendGateStatus::TrendNotPassed;
    } else if (judged.back().status == KkTrendStatus::FloorReached && !floor_below_shift) {
        gate.status = KkTrendGateStatus::FloorTooHigh;
    } else {
        gate.status = KkTrendGateStatus::Passes;
    }
    return gate;
}

std::string format_kk_trend_gate(const KkTrendGate& gate)
{
    std::ostringstream out;
    out << std::scientific << std::setprecision(16);
    const auto number = [&out](double value) {
        if (std::isfinite(value)) {
            out << value;
        } else {
            out << "\"n/a\"";
        }
    };
    out << "{\"schema\":\"lindhard.phase1.kk_trend_gate.v1\",\"audit_only\":1"
        << ",\"tolerance\":\"v5\",\"species\":\"" << kk_species_name(gate.species)
        << "\",\"tau\":";
    number(gate.tau);
    out << ",\"diagnostic_path\":\""
        << (gate.path == KkDiagnosticPath::FdOnly ? "fd_only" : "excised")
        << "\",\"rung\":\"" << rung_name(gate.rung) << "\",\"grid_shift\":";
    number(gate.grid_shift);
    out << ",\"origin_rule\":" << (gate.origin_rule ? 1 : 0) << ",\"trend_origin\":";
    if (gate.origin) {
        out << *gate.origin;
    } else {
        out << "\"n/a\"";
    }
    out << ",\"steps\":[";
    for (std::size_t i = 0; i < gate.steps.size(); ++i) {
        const KkTrendGateStep& step = gate.steps[i];
        out << (i == 0 ? "" : ",") << "{\"trend_change\":";
        number(step.trend.change);
        out << ",\"trend_floor\":";
        number(step.trend.floor);
        out << ",\"trend_floor_reached\":" << (step.trend.trend_floor_reached ? 1 : 0)
            << ",\"trend_status\":\""
            << (step.pre_resolution ? "pre_resolution"
                                    : kk_trend_status_name(step.trend.status))
            << "\"}";
    }
    out << "],\"unresolved_at_floor\":" << (gate.unresolved_at_floor ? 1 : 0)
        << ",\"floor_conditions_met\":" << (gate.floor_conditions_met ? 1 : 0)
        << ",\"trend_gate\":\"" << kk_trend_gate_status_name(gate.status)
        << "\",\"t_min\":\"not_established\",\"allow_promote\":0"
        << ",\"physics_sc_claimed\":0}";
    return out.str();
}

std::string format_kk_diagnostic_row(const KkDiagnosticRow& row)
{
    const bool has_trend = row.trend.status != KkTrendStatus::NotEvaluated;
    const bool fixed_density = row.sample.gamma_rule == KkGammaRule::FixedDensity;
    const auto number = [](double value, bool available) {
        if (!available || !std::isfinite(value)) {
            return std::string{"\"n/a\""};
        }
        std::ostringstream field;
        field << std::scientific << std::setprecision(16) << value;
        return field.str();
    };
    const auto count = [&row](int value) {
        return row.near_edge ? std::to_string(value) : std::string{"\"n/a\""};
    };
    const KkEdgeNodes edges = row.near_edge.value_or(KkEdgeNodes{});
    const bool has_unity = row.gamma_unity.status != KkGammaUnityStatus::NotApplicable;
    const bool has_shift = row.shift.kind != KkShiftKind::None;
    std::ostringstream out;
    out << "{\"schema\":\"lindhard.phase1.kk_quadrature_diag.v1\",\"audit_only\":1"
        << ",\"species\":\""
        << (row.sample.species ? kk_species_name(*row.sample.species) : "n/a") << "\""
        << ",\"tau\":" << number(row.sample.tau, true)
        << ",\"q_bar\":" << number(row.sample.q_bar, true)
        << ",\"omega_bar\":" << number(row.sample.omega_bar, true)
        << ",\"gamma\":" << number(row.sample.gamma, true)
        << ",\"gamma_rule\":\""
        << (fixed_density ? "fixed_density"
                          : (row.sample.gamma == 1.0 ? "fixed_unity" : "fixed_probe"))
        << "\",\"density_residual\":" << number(row.density_residual, fixed_density)
        << ",\"within_tol_n\":"
        << (fixed_density ? std::to_string(row.within_tol_n ? 1 : 0) : std::string{"\"n/a\""})
        << ",\"density_residual_unity\":"
        << number(row.gamma_unity.residual_unity, has_unity)
        << ",\"gamma_unity_status\":\"" << kk_gamma_unity_status_name(row.gamma_unity.status)
        << "\",\"gamma_nonpositive_audit\":" << (row.sample.gamma_nonpositive_audit ? 1 : 0)
        << ",\"diagnostic_path\":\""
        << (row.path == KkDiagnosticPath::FdOnly ? "fd_only" : "excised") << "\""
        << ",\"step\":" << number(row.grid.step, true)
        << ",\"half_nodes\":" << row.grid.half_nodes
        << ",\"cut_multiplier\":"
        << number(row.grid.cut_multiplier, row.path == KkDiagnosticPath::Excised)
        << ",\"grid_shift\":" << number(row.grid.grid_shift, true)
        << ",\"surviving_nodes\":"
        << (row.surviving_nodes < 0 ? std::string{"\"n/a\""}
                                    : std::to_string(row.surviving_nodes))
        << ",\"residual_nodes_near_edge\":" << count(edges.smaller())
        << ",\"residual_nodes_edge_minus\":" << count(edges.minus)
        << ",\"residual_nodes_edge_plus\":" << count(edges.plus)
        << ",\"shift_kind\":\"" << kk_shift_kind_name(row.shift.kind) << "\""
        << ",\"thermal_shift\":" << number(row.shift.thermal_shift, has_shift)
        << ",\"reference_thermal_shift\":" << number(row.shift.reference_shift, has_shift)
        << ",\"shift_deviation\":" << number(row.shift.deviation, has_shift)
        << ",\"shift_spread\":" << number(row.shift.spread, has_shift)
        << ",\"shift_status\":\"" << kk_shift_status_name(row.shift.status) << "\""
        << ",\"re\":" << number(row.re, true)
        << ",\"reference\":" << number(row.reference, true)
        << ",\"reference_error\":" << number(row.reference_error, true)
        << ",\"E_abs\":" << number(std::abs(row.re - row.reference), true)
        << ",\"trend_change\":" << number(row.trend.change, has_trend)
        << ",\"trend_floor\":" << number(row.trend.floor, has_trend)
        << ",\"trend_floor_reached\":"
        << (has_trend ? std::to_string(row.trend.trend_floor_reached ? 1 : 0)
                      : std::string{"\"n/a\""})
        << ",\"trend_status\":\"" << kk_trend_status_name(row.trend.status) << "\""
        << ",\"rung_request\":\"" << rung_name(row.rung_request) << "\""
        << ",\"rung\":\"" << rung_name(row.value.rung) << "\""
        << ",\"fallback_flag\":" << (row.fallback_flag ? 1 : 0)
        << ",\"PRECISION_HOLD\":" << (row.precision_hold.held ? 1 : 0)
        << ",\"precision_hold_reason\":\""
        << precision_hold_reason_name(row.precision_hold.reason) << "\""
        << ",\"ulp_downcast\":" << row.value.audit.ulp_error
        << ",\"row_disposition\":\""
        << (row.precision_hold.held ? "precision_hold_excluded"
            : !row.within_tol_n ? "density_residual_excluded"
            : !kk_gamma_unity_allows(row.gamma_unity.status) ? "gamma_unity_excluded"
            : row.sample.gamma_nonpositive_audit ? "gamma_nonpositive_non_promoting"
                                                 : "audit_only")
        << "\",\"allow_promote\":0,\"physics_sc_claimed\":0}";
    return out.str();
}

void forbid_diagnostic_feed_into_g(const KkDiagnosticRow& row)
{
    throw std::runtime_error(row.sample.gamma_nonpositive_audit
                                 ? "gamma <= 0 audit row must not feed G"
                                 : "quadrature diagnostic row must not feed G");
}

}  // namespace mosaiq::lindhard::phase1
