/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#include "mosaiq/lindhard/fp256/PolylogFp256.hpp"

#include <gmp.h>
#include <mpfr.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

const mpfr_prec_t PREC = 320;
const mpfr_rnd_t RND = MPFR_RNDN;

struct R {
    mpfr_t v;
    R() { mpfr_init2(v, PREC); mpfr_set_zero(v, 1); }
    R(const R& o) { mpfr_init2(v, PREC); mpfr_set(v, o.v, RND); }
    R(R&& o) noexcept { mpfr_init2(v, 2); mpfr_swap(v, o.v); }
    R& operator=(const R& o) { mpfr_set(v, o.v, RND); return *this; }
    R& operator=(R&& o) noexcept { mpfr_swap(v, o.v); return *this; }
    ~R() { mpfr_clear(v); }
};
R num(long x) { R r; mpfr_set_si(r.v, x, RND); return r; }
R p2(long e) { R r; mpfr_set_ui_2exp(r.v, 1, e, RND); return r; }
R str(const char* s) { R r; if (mpfr_set_str(r.v, s, 10, RND)) throw std::runtime_error("bad number"); return r; }
#define BIN(op, fn) R op(const R& a, const R& b) { R r; fn(r.v, a.v, b.v, RND); return r; }
#define UN(op, fn) R op(const R& a) { R r; fn(r.v, a.v, RND); return r; }
BIN(operator+, mpfr_add) BIN(operator-, mpfr_sub) BIN(operator*, mpfr_mul) BIN(operator/, mpfr_div)
UN(operator-, mpfr_neg) UN(rlog, mpfr_log) UN(rexp, mpfr_exp) UN(rgamma, mpfr_gamma) UN(rzeta, mpfr_zeta)
UN(rabs, mpfr_abs)
int cmp(const R& a, const R& b) { return mpfr_cmp(a.v, b.v); }
int sgn(const R& a) { return mpfr_sgn(a.v); }
bool isint(const R& a) { return mpfr_integer_p(a.v) != 0; }

struct C {
    R re, im;
    C() {}
    C(R a, R b) : re(std::move(a)), im(std::move(b)) {}
    explicit C(R a) : re(std::move(a)) {}
};
C operator+(const C& a, const C& b) { return C(a.re + b.re, a.im + b.im); }
C operator-(const C& a, const C& b) { return C(a.re - b.re, a.im - b.im); }
C operator-(const C& a) { return C(-a.re, -a.im); }
C operator*(const C& a, const C& b) { return C(a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re); }
C operator*(const C& a, const R& k) { return C(a.re * k, a.im * k); }
C operator/(const C& a, const R& k) { return C(a.re / k, a.im / k); }
C operator/(const C& a, const C& b)
{
    R d = b.re * b.re + b.im * b.im;
    return C((a.re * b.re + a.im * b.im) / d, (a.im * b.re - a.re * b.im) / d);
}
R cabs_(const C& a) { R r; mpfr_hypot(r.v, a.re.v, a.im.v, RND); return r; }
C clog_(const C& a) { C r; r.re = rlog(cabs_(a)); mpfr_atan2(r.im.v, a.im.v, a.re.v, RND); return r; }
C cis(const R& t) { C r; mpfr_sin_cos(r.im.v, r.re.v, t.v, RND); return r; }
C cexp_(const C& a) { return cis(a.im) * rexp(a.re); }

R rpow(const R& x, const R& y)
{
    if (isint(y) && mpfr_fits_slong_p(y.v, RND)) {
        long n = mpfr_get_si(y.v, RND);
        bool neg = n < 0;
        if (neg) n = -n;
        R acc = num(1), b = x;
        while (n) {
            if (n & 1) acc = acc * b;
            n >>= 1;
            if (n) b = b * b;
        }
        return neg ? num(1) / acc : acc;
    }
    return rexp(y * rlog(x));
}
C cpow(const C& x, const R& y)
{
    if (isint(y) && mpfr_fits_slong_p(y.v, RND)) {
        long n = mpfr_get_si(y.v, RND);
        bool neg = n < 0;
        if (neg) n = -n;
        C acc(num(1)), b = x;
        while (n) {
            if (n & 1) acc = acc * b;
            n >>= 1;
            if (n) b = b * b;
        }
        return neg ? C(num(1)) / acc : acc;
    }
    return cexp_(clog_(x) * y);
}

// Neumaier compensated sum. Acc keeps one for the real part and one for the imaginary part.
// Convention and lineage: docs/spin_polarization/phase1_port/q_mu_sinc_fp_audit/polylog_g3_mellin_lineage_note.md
struct Neu {
    R s, c;
    void add(const R& x)
    {
        R t = s + x;
        if (mpfr_cmpabs(s.v, x.v) >= 0) c = c + ((s - t) + x);
        else c = c + ((x - t) + s);
        s = std::move(t);
    }
    R val() const { return s + c; }
};
struct Acc {
    Neu r, i;
    R mx;
    long n = 0;
    void add(const C& t)
    {
        r.add(t.re); i.add(t.im); ++n;
        R m = cabs_(t);
        if (cmp(m, mx) > 0) mx = m;
    }
    C val() const { return C(r.val(), i.val()); }
};
void upd(R& mx, const R& m) { if (cmp(m, mx) > 0) mx = m; }
R tau(const R& S) { return p2(-296) * (num(1) + S); }

R PI, TWOPI;
std::vector<R> BERN;  // B2, B4, ... B200

void init_consts()
{
    mpfr_const_pi(PI.v, RND);
    TWOPI = PI * num(2);
    const int n = 200;
    mpq_t A[n + 1];
    for (auto& q : A) mpq_init(q);
    mpq_t t; mpq_init(t);
    for (int m = 0; m <= n; ++m) {
        mpq_set_ui(A[m], 1, m + 1);
        for (int j = m; j >= 1; --j) {
            mpq_sub(A[j - 1], A[j - 1], A[j]);
            mpq_set_ui(t, j, 1);
            mpq_mul(A[j - 1], A[j - 1], t);
        }
        if (m >= 2 && m % 2 == 0) {
            R b; mpfr_set_q(b.v, A[0], RND);
            BERN.push_back(b);
        }
    }
    for (auto& q : A) mpq_clear(q);
    mpq_clear(t);
}

struct K { C v; R rem; R mx; long terms = 0; long extra = 0; };

K series(const R& s, const C& w)
{
    R aw = cabs_(w), omw = num(1) - aw;
    Acc acc;
    C wk = w;
    R awk = aw;
    long k = 1;
    R kp = rpow(num(1), s);
    while (true) {
        acc.add(wk / kp);
        R kn = rpow(num(k + 1), s);
        R an = awk * aw;
        R rem = an / (kn * omw);
        C S = acc.val();
        if (cmp(rem, tau(cabs_(S))) <= 0) return K{S, rem, acc.mx, k, 0};
        wk = wk * w; awk = an; kp = kn; ++k;
        if (k > 2000000) throw std::runtime_error("series did not converge");
    }
}

K hurwitz(const R& sig, C a)
{
    R ms = -sig;
    std::vector<C> shift;
    while (cmp(a.re, num(8)) < 0) {
        shift.push_back(cpow(a, ms));
        a = a + C(num(1));
    }
    for (long U = 64; U <= 4096; U *= 2) {
        Acc acc;
        for (const C& t : shift) acc.add(t);
        for (long k = 0; k < U; ++k) acc.add(cpow(a + C(num(k)), ms));
        C aN = a + C(num(U));
        C base = cpow(aN, ms);  // aN^{-sig}
        acc.add((base * aN) / (sig - num(1)));
        acc.add(base / num(2));
        C inv = C(num(1)) / aN, inv2 = inv * inv;
        C pw = base * inv;  // aN^{-(sig+1)}
        R poch = sig;
        R prev;
        bool retry = false;
        long used = 0;
        for (int m = 1; m <= 100; ++m) {
            R f; mpfr_fac_ui(f.v, 2 * m, RND);
            C t = pw * (BERN[m - 1] / f * poch);
            R mt = cabs_(t);
            if (m > 1 && cmp(mt, prev) > 0) { retry = true; break; }
            acc.add(t);
            used = m;
            C S = acc.val();
            if (cmp(mt, tau(cabs_(S))) <= 0) return K{S, mt, acc.mx, acc.n, U};
            prev = mt;
            poch = poch * (sig + num(2 * m - 1)) * (sig + num(2 * m));
            pw = pw * inv2;
        }
        (void)used; (void)retry;
    }
    throw std::runtime_error("hurwitz did not converge");
}

struct Out { std::string path; C q; R rem; R mx; std::string info; };

Out evaluate(const R& s, const C& z)
{
    if (sgn(s) <= 0 || !mpfr_number_p(s.v) || !mpfr_number_p(z.re.v) || !mpfr_number_p(z.im.v))
        return Out{"D0_reject", {}, {}, {}, ""};
    if (sgn(z.im) == 0 && cmp(z.re, num(1)) >= 0) return Out{"D0_reject", {}, {}, {}, ""};
    R r = cabs_(z);
    bool unit = cmp(rabs(r - num(1)), p2(-200)) <= 0;
    R rs; mpfr_round(rs.v, s.v);
    bool near_int = cmp(s, p2(-1)) > 0 && cmp(rabs(s - rs), p2(-20)) < 0;

    auto d1 = [&]() {
        K k = series(s, z);
        return Out{"D1_series", k.v, k.rem, k.mx, "series_terms=" + std::to_string(k.terms)};
    };
    if (cmp(r, p2(-1)) <= 0) return d1();
    C lz = clog_(z);
    R alz = cabs_(lz);
    if (!near_int && cmp(alz, num(2)) <= 0) {
        Acc acc;
        acc.add(cpow(-lz, s - num(1)) * rgamma(num(1) - s));
        R rr = alz / TWOPI, fac = num(2) * rr / (num(1) - rr);
        C pw(num(1));
        int run = 0;
        for (long n = 0; n < 100000; ++n) {
            if (n > 0) pw = (pw * lz) / num(n);
            C t = pw * rzeta(s - num(n));
            acc.add(t);
            R rem = cabs_(t) * fac;
            C S = acc.val();
            run = (n > 8 && cmp(rem, tau(cabs_(S))) <= 0) ? run + 1 : 0;
            if (run == 3) return Out{"D2_jonquiere", S, rem, acc.mx, "n_last=" + std::to_string(n)};
        }
        throw std::runtime_error("jonquiere did not converge");
    }
    if (!unit && cmp(r, num(1)) > 0) {
        long sg = sgn(z.im) < 0 ? -1 : 1;
        R sgr = num(sg);
        C a(lz.im / TWOPI * sgr, -(lz.re / TWOPI) * sgr);
        R one_ms = num(1) - s;
        K h = hurwitz(one_ms, a);
        K l = series(s, C(num(1)) / z);
        C coeff = cis(PI * s / num(2) * sgr) * (rpow(TWOPI, s) / rgamma(s));
        C phase = cis(PI * s * sgr);
        C rhs = coeff * h.v, lhs = phase * l.v;
        R mx = h.mx; upd(mx, l.mx); upd(mx, cabs_(rhs)); upd(mx, cabs_(lhs));
        return Out{"D3_inversion_lerch", rhs - lhs, cabs_(coeff) * h.rem + l.rem, mx,
                   "sigma=" + std::to_string(sg) + " hurwitz_terms=" + std::to_string(h.terms) +
                   " U=" + std::to_string(h.extra) + " lerch_terms=" + std::to_string(l.terms)};
    }
    if (!unit) return d1();
    if (near_int) return Out{"D5_unsupported", {}, {}, {}, ""};
    R one_ms = num(1) - s;
    C lm = clog_(-z);
    C d(lm.im / TWOPI, -(lm.re / TWOPI));
    K h1 = hurwitz(one_ms, C(p2(-1)) + d);
    K h2 = hurwitz(one_ms, C(p2(-1)) - d);
    R c0 = rgamma(one_ms) / rpow(TWOPI, one_ms);
    C w1 = (cis(PI / num(2) * one_ms) * h1.v) * c0;
    C w2 = (cis(-(PI / num(2) * one_ms)) * h2.v) * c0;
    R mx = h1.mx; upd(mx, h2.mx); upd(mx, cabs_(w1)); upd(mx, cabs_(w2));
    return Out{"D4_two_hurwitz", w1 + w2, rabs(c0) * (h1.rem + h2.rem), mx,
               "hurwitz_terms=" + std::to_string(h1.terms) + "," + std::to_string(h2.terms) +
               " U=" + std::to_string(h1.extra) + "," + std::to_string(h2.extra)};
}

std::string hex(mpfr_srcptr x)
{
    char* p = nullptr;
    mpfr_asprintf(&p, "%Ra", x);
    std::string s(p);
    mpfr_free_str(p);
    return s;
}
std::string out256(const R& x)
{
    mpfr_t o; mpfr_init2(o, 256); mpfr_set(o, x.v, RND);
    std::string s = hex(o); mpfr_clear(o); return s;
}


using mosaiq::lindhard::fp256::Fp256Result;
using mosaiq::lindhard::fp256::Fp256Status;

std::mutex g_mutex;
bool g_ready = false;

template <typename MakeZ>
Fp256Result run(const std::string& s_text, MakeZ make_z)
{
    Fp256Result out;
    if (std::strcmp(mpfr_get_version(), "4.2.2") != 0 || std::strcmp(gmp_version, "6.3.0") != 0) {
        out.path = "backend";
        out.info = "requires MPFR 4.2.2 and GMP 6.3.0";
        return out;
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_ready) {
        init_consts();
        g_ready = true;
    }
    R s;
    C z;
    try {
        s = str(s_text.c_str());
        z = make_z();
    } catch (const std::exception& e) {
        out.status = Fp256Status::Rejected;
        out.path = "D0_reject";
        out.info = e.what();
        return out;
    }
    try {
        Out o = evaluate(s, z);
        out.path = o.path;
        out.info = o.info;
        if (o.path == "D0_reject") {
            out.status = Fp256Status::Rejected;
            return out;
        }
        if (o.path == "D5_unsupported") {
            out.status = Fp256Status::Unsupported;
            return out;
        }
        if (!mpfr_number_p(o.q.re.v) || !mpfr_number_p(o.q.im.v)) throw std::runtime_error("non-finite");
        R kappa = o.mx / cabs_(o.q);
        out.kappa = hex(kappa.v);
        out.remainder = hex(o.rem.v);
        out.re = out256(o.q.re);
        out.im = out256(o.q.im);
        out.status = Fp256Status::Ok;
    } catch (const std::exception& e) {
        out = Fp256Result{};
        out.path = "error";
        out.info = e.what();
    }
    return out;
}

}  // namespace

namespace mosaiq::lindhard::fp256 {

Fp256Result evaluate_polylog_fp256(const std::string& s, const std::string& re, const std::string& im)
{
    return run(s, [&] { return C(str(re.c_str()), str(im.c_str())); });
}

Fp256Result evaluate_polylog_fp256_unit(const std::string& s, long num_, long den, int sign)
{
    return run(s, [&] {
        if (den == 0 || (sign != 1 && sign != -1)) throw std::runtime_error("bad angle");
        R th = PI * num(num_) / num(den) * num(sign);
        return cis(th);
    });
}

}  // namespace mosaiq::lindhard::fp256
