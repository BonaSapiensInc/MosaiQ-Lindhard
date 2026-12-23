/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK quadrature / cutoff sensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"

#include "KkGridRung.hpp"
#include "core/SincQuadrature.hpp"
#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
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

KkSample kk_fixed_density_sample(double q_bar, double omega_bar, double tau,
                                 bool allow_gamma_nonpositive_audit)
{
    KkSample sample;
    sample.q_bar = q_bar;
    sample.omega_bar = omega_bar;
    sample.tau = tau;
    sample.gamma = solve_kk_fixed_density_gamma(tau, allow_gamma_nonpositive_audit).gamma;
    sample.gamma_nonpositive_audit = sample.gamma <= 0.0;
    sample.gamma_rule = KkGammaRule::FixedDensity;
    return sample;
}

KkGrid kk_production_grid() noexcept
{
    constexpr long n = static_cast<long>(mosaiq::constants::default_kk_sinc_nodes);
    return KkGrid{std::sqrt(mosaiq::constants::sinc_strip_factor * pi /
                            static_cast<double>(n)),
                  n, 40.0};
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
    return row;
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
    std::ostringstream out;
    out << "{\"schema\":\"lindhard.phase1.kk_quadrature_diag.v1\",\"audit_only\":1"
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
        << ",\"gamma_nonpositive_audit\":" << (row.sample.gamma_nonpositive_audit ? 1 : 0)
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
