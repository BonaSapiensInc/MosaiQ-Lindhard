/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

// Regression test for NUM-R0-XI-DIFF-001. The engine source is included so that the internal
// branch boundaries of Re chi can be located. Reference values are the FP256 oracle of that
// ticket rounded to double.

#include "engine/Lindhard.cpp"

#include <bit>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <limits>
#include <utility>

using namespace mosaiq;

namespace {

constexpr bool wide_reference = std::numeric_limits<long double>::digits > std::numeric_limits<double>::digits;

bool same_bits(double a, double b) { return std::bit_cast<std::uint64_t>(a) == std::bit_cast<std::uint64_t>(b); }

// Whether this build fuses multiply-add pairs. Fused builds may round the two omega signs apart.
bool contracts()
{
    volatile double a = 1.0 + 0x1p-30, c = -(1.0 + 0x1p-29);
    const double x = a, y = c;
    return x * x + y != 0.0;
}

double xi_n_of(double q, double w) { return branch_xi(Frequency<>{w}, WaveVector<>{q}, -1.0); }
double xi_p_of(double q, double w) { return branch_xi(Frequency<>{w}, WaveVector<>{q}, 1.0); }

int failures = 0;

void check(bool ok, const char* what, double value, double limit)
{
    std::printf("%s %s value=%.6e limit=%.1e\n", ok ? "pass" : "FAIL", what, value, limit);
    if (!ok) ++failures;
}

double re(double q, double w, double t, double g)
{
    return real_lindhard_kk(WaveVector<>{q}, Frequency<>{w}, ReducedTemperature<>{t}, ReducedChemicalPotential<>{g});
}

double im(double q, double w, double t, double g)
{
    return imaginary_lindhard(WaveVector<>{q}, Frequency<>{w}, ReducedTemperature<>{t}, ReducedChemicalPotential<>{g});
}

// The formula before the change, in long double.
template <class T = long double>
T before(double q, double w, double t, double g)
{
    const T Q = q, W = w, Tt = t, G = g;
    const T xn = (W / Q - Q) / 2, xp = (W / Q + Q) / 2;
    auto far = [&](T x) { return G > 0 && x * x > 4 * G; };
    auto h = [&](T x) { return far(x) ? far_step_hilbert(x, G) : stratonovich_step_hilbert_kernel(x, G); };
    return (h(xn) - h(xp)) / (4 * Q) + (remainder_hilbert(xn, G, Tt) - remainder_hilbert(xp, G, Tt)) / (4 * Q);
}

template <class T>
T before_step(double q, double w, double g)
{
    const T Q = q, W = w, G = g;
    const T xn = (W / Q - Q) / 2, xp = (W / Q + Q) / 2;
    auto far = [&](T x) { return G > 0 && x * x > 4 * G; };
    auto h = [&](T x) { return far(x) ? far_step_hilbert(x, G) : stratonovich_step_hilbert_kernel(x, G); };
    return (h(xn) - h(xp)) / (4 * Q);
}

double rel(double a, long double b) { return double(std::abs(a - b) / std::abs(b)); }

struct Ref { double q, w, t, g, v; };
const Ref refs[] = {
    {0.00010000000000000002, 0.010000000000000002, 0.017196125319744009, 0.99975668425672204, 0.00013336538140669627},
    {0.00010000000000000002, 0.15000000000000005, 0.017196125319744009, 0.99975668425672204, 5.9259322546048971e-07},
    {0.0010000000000000002, 0.05000000000000001, 0.017196125319744009, 0.99975668425672204, 0.00053384654375829039},
    {0.0010000000000000002, 0.10000000000000002, 0.017196125319744009, 0.99975668425672204, 0.00013336538141990687},
    {0.0010000000000000002, 0.15000000000000005, 0.017196125319744009, 0.99975668425672204, 5.9265588738293755e-05},
    {0.00010000000000000002, 0.010000000000000002, 0.068784501278976035, 0.99608029282373889, 0.00013336596110579199},
    {0.00010000000000000002, 0.15000000000000005, 0.068784501278976035, 0.99608029282373889, 5.9259323690217413e-07},
    {0.0010000000000000002, 0.05000000000000001, 0.068784501278976035, 0.99608029282373889, 0.00053385584135967525},
    {0.0010000000000000002, 0.10000000000000002, 0.068784501278976035, 0.99608029282373889, 0.00013336596111900278},
    {0.0010000000000000002, 0.15000000000000005, 0.068784501278976035, 0.99608029282373889, 5.9265703195620259e-05},
    {0.00010000000000000002, 0.010000000000000005, 0.42990313299360033, 0.81359573336002666, 0.00013338323637085273},
    {0.00010000000000000002, 0.15000000000000005, 0.42990313299360033, 0.81359573336002666, 5.9259357780360932e-07},
    {0.0010000000000000002, 0.050000000000000024, 0.42990313299360033, 0.81359573336002666, 0.00053413307445706443},
    {0.0010000000000000002, 0.10000000000000005, 0.42990313299360033, 0.81359573336002666, 0.00013338323638406924},
    {0.0010000000000000002, 0.15000000000000005, 0.42990313299360033, 0.81359573336002666, 5.9269113704707059e-05},
};

bool step_free(double q, double w, double g)
{
    const double xn = (w / q - q) / 2, xp = (w / q + q) / 2;
    return g > 0 && xn * xn > 4 * g && xp * xp > 4 * g && xn * xp > 0;
}

bool pair_on(double q, double w, double t, double g)
{
    double out = 0;
    return remainder_pair((w / q - q) / 2, (w / q + q) / 2, g, t, out);
}

struct Boundary {
    double jump = 0, new_side = 0, old_side = 0, excess = 0;
    double outside_at_jump = 0, inside_at_jump = 0;
    int cases = 0, outside_previous = 0;
};

// Across a branch boundary at omega = w0. The jump is measured against the previous formula in
// long double, and excess is the part of it beyond the rounding error of the previous double formula.
template <class On>
void boundary(double q, double w0, double t, double g, On on, Boundary& r, bool step_only = false)
{
    double lo = w0 * (1 - 1e-6), hi = w0 * (1 + 1e-6);
    if (on(lo) || !on(hi)) {
        std::printf("FAIL boundary not bracketed q=%g w=%g t=%g g=%g\n", q, w0, t, g);
        ++failures;
        return;
    }
    for (;;) {
        const double m = 0.5 * (lo + hi);
        if (m == lo || m == hi) break;
        (on(m) ? hi : lo) = m;
    }
    auto ref = [&](double w) { return step_only ? before_step<long double>(q, w, g) : before(q, w, t, g); };
    auto old = [&](double w) { return step_only ? before_step<double>(q, w, g) : before<double>(q, w, t, g); };
    auto now = [&](double w) {
        return step_only ? step_contribution(xi_n_of(q, w), xi_p_of(q, w), g, q) : re(q, w, t, g);
    };
    const double n0 = now(lo), n1 = now(hi);
    // Outside the boundary the term in question is still the previous formula.
    const auto hilbert = [&](double x) {
        return g > 0 && x * x > 4 * g ? far_step_hilbert(x, g) : stratonovich_step_hilbert_kernel(x, g);
    };
    const double outside = step_only ? (hilbert(xi_n_of(q, lo)) - hilbert(xi_p_of(q, lo))) / (4 * q)
                                     : step_contribution(xi_n_of(q, lo), xi_p_of(q, lo), g, q) +
                                           (remainder_hilbert(xi_n_of(q, lo), g, t) -
                                            remainder_hilbert(xi_p_of(q, lo), g, t)) /
                                               (4 * q);
    ++r.cases;
    r.outside_previous += same_bits(n0, outside) ? 1 : 0;
    if (!wide_reference) return;
    const long double b0 = ref(lo), b1 = ref(hi);
    const double jump = double(std::abs((n1 - n0) - (b1 - b0)) / std::abs(b0));
    const double old_err = std::max(rel(old(lo), b0), rel(old(hi), b1));
    if (jump > r.jump) {
        r.jump = jump;
        r.outside_at_jump = rel(n0, b0);
        r.inside_at_jump = rel(n1, b1);
    }
    r.new_side = std::max(r.new_side, rel(n1, b1));
    r.old_side = std::max(r.old_side, old_err);
    r.excess = std::max(r.excess, jump - old_err);
}

}  // namespace

int main()
{
    double worst = 0;
    for (const Ref& r : refs) worst = std::max(worst, rel(re(r.q, r.w, r.t, r.g), r.v));
    check(worst <= 1e-14, "fp256_reference_max_rel_error", worst, 1e-14);

    Boundary sb, pb;
    int nb = 0;
    for (double g : {0.1, 0.5, 0.8, 1.0})
        for (double t : {1e-3, 0.017, 0.07, 0.43, 2.0})
            for (double q : {1e-3, 0.01, 0.1, 0.5}) {
                const double a = std::sqrt(g), outer = std::sqrt(g + 60 * t);
                boundary(q, q * (4 * a + q), t, g, [&](double w) { return step_free(q, w, g); }, sb, true);
                const double xb = std::max(outer, a + 2 * outer);
                boundary(q, q * (2 * xb + q), t, g, [&](double w) { return pair_on(q, w, t, g); }, pb);
                ++nb;
            }
    for (double g : {-0.5, -2.0, -100.0})
        for (double t : {1.0, 10.0, 100.0})
            for (double q : {1e-3, 0.1}) {
                if (g + 60 * t <= 0) continue;
                const double outer = std::sqrt(g + 60 * t);
                boundary(q, q * (2 * outer + q), t, g, [&](double w) { return pair_on(q, w, t, g); }, pb);
                ++nb;
            }
    std::printf("info boundary_cases=%d\n", nb);
    for (auto [name, b] : {std::pair{"far_step", sb}, std::pair{"paired_remainder", pb}}) {
        const bool far = name[0] == 'f';
        std::printf("info %s_boundary cases=%d jump=%.6e outside_error_at_jump=%.6e inside_error_at_jump=%.6e "
                    "new_side_error=%.6e previous_double_error=%.6e\n",
                    name, b.cases, b.jump, b.outside_at_jump, b.inside_at_jump, b.new_side, b.old_side);
        check(b.cases > 0 && b.outside_previous == b.cases,
              far ? "far_step_outside_is_previous_formula" : "paired_remainder_outside_is_previous_formula",
              b.cases - b.outside_previous, 0.0);
        if (wide_reference) {
            check(b.excess <= 1e-13, far ? "far_step_boundary_excess_jump" : "paired_remainder_boundary_excess_jump",
                  b.excess, 1e-13);
        }
    }
    if (wide_reference) {
        check(sb.new_side <= 1e-13, "far_step_new_side_max_rel_error", sb.new_side, 1e-13);
        check(pb.new_side <= 1e-13, "paired_remainder_new_side_max_rel_error", pb.new_side, 1e-13);
    } else {
        std::printf("info boundary_jump_measurement skipped: long double is not wider than double\n");
    }

    // Re chi_L is even and Im chi_L is odd in omega.
    double sym_new = 0, sym_old = 0, sym_prev = 0, sym_im = 0, worse = 0;
    int n_new = 0, n_old = 0;
    for (double g : {-2.0, 0.1, 0.5, 1.0})
        for (double t : {1e-3, 0.017, 0.43, 10.0})
            for (double q = 1e-4; q < 10; q *= 2.3)
                for (double x = 0.3; x < 3e3; x *= 1.9) {
                    const double w = 2 * q * x;
                    const double p = re(q, w, t, g), m = re(q, -w, t, g);
                    const double s = std::abs(p - m) / std::abs(p);
                    const double op = before<double>(q, w, t, g), om = before<double>(q, -w, t, g);
                    const double os = std::abs(op - om) / std::abs(op);
                    sym_prev = std::max(sym_prev, os);
                    if (pair_on(q, w, t, g) && (g <= 0 || step_free(q, w, g))) {
                        sym_new = std::max(sym_new, s);
                        ++n_new;
                    } else {
                        sym_old = std::max(sym_old, s);
                        worse = std::max(worse, s - os);
                        ++n_old;
                    }
                    sym_im = std::max(sym_im, std::abs(im(q, w, t, g) + im(q, -w, t, g)));
                }
    std::printf("info symmetry_cases reformulated=%d fallback=%d previous_formula_max_rel=%.6e\n", n_new, n_old, sym_prev);
    check(n_new > 0 && sym_new <= 1e-13, "omega_sign_symmetry_re_reformulated_max_rel", sym_new, 1e-13);
    std::printf("info omega_sign_symmetry_re_fallback_max_rel=%.6e\n", sym_old);
    check(worse <= 1e-11, "omega_sign_symmetry_re_fallback_excess_over_previous", worse, 1e-11);
    const double im_limit = contracts() ? 1e-14 : 0.0;
    check(sym_im <= im_limit, "omega_sign_antisymmetry_im_max_abs", sym_im, im_limit);

    // tau = 0 keeps the closed form bit for bit.
    bool same = true;
    for (double q : {1e-4, 1e-3, 0.1, 1.0, 3.0})
        for (double w : {0.0, 0.01, 0.1, 1.0, 5.0}) {
            same = same && same_bits(re(q, w, 0.0, 1.0),
                                     analytic_stratonovich_re_contribution(xi_n_of(q, w), xi_p_of(q, w), 1.0, q));
        }
    check(same, "tau0_closed_form_bitwise", same ? 0.0 : 1.0, 0.0);

    std::printf("%s failures=%d\n", failures ? "FAIL" : "pass", failures);
    return failures ? 1 : 0;
}
