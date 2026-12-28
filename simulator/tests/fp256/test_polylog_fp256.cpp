/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

/// FP256 polylogarithm gates against the frozen P3 reference set.

#include "mosaiq/lindhard/fp256/PolylogFp256.hpp"

#include <mpfr.h>

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

using namespace mosaiq::lindhard::fp256;

struct Ref {
    const char *id, *side, *s, *kind, *a, *b, *c, *path, *re, *im, *kappa, *remainder, *li_re, *li_im;
};

const Ref kRefs[] = {
#include "p3_reference.inc"
};

constexpr mpfr_prec_t kScore = 512;
constexpr mpfr_rnd_t kRnd = MPFR_RNDN;

struct N {
    mpfr_t v;
    N() { mpfr_init2(v, kScore); mpfr_set_zero(v, 1); }
    N(const N& o) { mpfr_init2(v, kScore); mpfr_set(v, o.v, kRnd); }
    N& operator=(const N& o) { mpfr_set(v, o.v, kRnd); return *this; }
    ~N() { mpfr_clear(v); }
};

int g_fail = 0;
void check(bool ok, const std::string& what)
{
    if (!ok) {
        ++g_fail;
        std::cerr << "FAIL " << what << '\n';
    }
}

N parse(const std::string& t, int base)
{
    N n;
    check(mpfr_set_str(n.v, t.c_str(), base, kRnd) == 0, "parse " + t);
    return n;
}
N sub(const N& a, const N& b) { N r; mpfr_sub(r.v, a.v, b.v, kRnd); return r; }
N mul(const N& a, const N& b) { N r; mpfr_mul(r.v, a.v, b.v, kRnd); return r; }
N hyp(const N& a, const N& b) { N r; mpfr_hypot(r.v, a.v, b.v, kRnd); return r; }
bool le(const N& a, const N& b) { return mpfr_cmp(a.v, b.v) <= 0; }

struct Scored {
    Fp256Result q;
    N re, im, bound;
};

Fp256Result eval(const Ref& r)
{
    if (std::string(r.kind) == "unit")
        return evaluate_polylog_fp256_unit(r.s, std::atol(r.a), std::atol(r.b), std::atoi(r.c));
    return evaluate_polylog_fp256(r.s, r.a, r.b);
}

Scored score(const Ref& r)
{
    const std::string tag = std::string(r.id) + r.side;
    Scored x;
    x.q = eval(r);
    check(x.q.status == Fp256Status::Ok, tag + " status");
    if (x.q.status != Fp256Status::Ok) return x;
    check(x.q.path == r.path, tag + " path");
    check(x.q.re == r.re && x.q.im == r.im, tag + " value");
    check(x.q.kappa == r.kappa, tag + " kappa");
    check(x.q.remainder == r.remainder, tag + " remainder");
    x.re = parse(x.q.re, 16);
    x.im = parse(x.q.im, 16);
    N lr = parse(r.li_re, 10), li = parse(r.li_im, 10);
    N k = parse(x.q.kappa, 16);
    if (mpfr_cmp_ui(k.v, 1) < 0) mpfr_set_ui(k.v, 1, kRnd);
    N m = hyp(lr, li);
    mpfr_add_ui(m.v, m.v, 1, kRnd);
    x.bound = mul(k, m);
    mpfr_mul_2si(x.bound.v, x.bound.v, -256, kRnd);
    N res = hyp(sub(x.re, lr), sub(x.im, li));
    check(le(res, x.bound), tag + " C1 residual");
    check(le(parse(x.q.remainder, 16), x.bound), tag + " C1 remainder");
    return x;
}

void check_z2(const std::string& id, const Scored& p, const Scored& m)
{
    N nim;
    mpfr_neg(nim.v, p.im.v, kRnd);
    check(le(hyp(sub(m.re, p.re), sub(m.im, nim)), p.bound), id + " z2");
}

const Ref& find(const std::string& id, const std::string& side)
{
    for (const Ref& r : kRefs)
        if (id == r.id && side == r.side) return r;
    std::cerr << "missing " << id << side << '\n';
    std::exit(1);
}

void test_reference()
{
    std::map<std::string, Scored> plus;
    int n = 0;
    for (const Ref& r : kRefs) {
        Scored x = score(r);
        ++n;
        const std::string side = r.side;
        if (side == "+") plus[r.id] = x;
        if (side == "-") check_z2(r.id, plus.at(r.id), x);
    }
    check(n == 67, "reference count");
    std::cout << "Fp256P3ReferenceTest points=" << n << '\n';
}

double phase(const Scored& x)
{
    N a;
    mpfr_atan2(a.v, x.im.v, x.re.v, kRnd);
    return mpfr_get_d(a.v, kRnd);
}

void test_g3()
{
    const char* ids[] = {"G3s_1e-2", "G3s_1e-3", "G3", "G3s_1e-6"};
    std::vector<Scored> p, m;
    for (const char* id : ids) {
        p.push_back(score(find(id, "+")));
        m.push_back(score(find(id, "-")));
        check_z2(id, p.back(), m.back());
    }
    const double pi = 3.14159265358979323846;
    for (const auto* v : {&p, &m}) {
        for (std::size_t i = 1; i < v->size(); ++i) {
            double d = std::remainder(phase((*v)[i]) - phase((*v)[i - 1]), 2 * pi);
            check(std::fabs(std::fabs(d) - pi) >= 0.5, "G3 continuity");
        }
    }
    std::cout << "Fp256G3ConjugacyTest done\n";
}

void test_g6()
{
    Scored p = score(find("G6", "+"));
    Scored m = score(find("G6", "-"));
    check_z2("G6", p, m);
    N k = parse(p.q.kappa, 16);
    check(std::fabs(mpfr_get_d(k.v, kRnd) - 790.462588) < 5e-7, "G6 kappa");
    check(p.q.path == "D3_inversion_lerch", "G6 path");
    std::cout << "Fp256G6CancellationTest done\n";
}

void expect(const Fp256Result& r, Fp256Status st, const std::string& what)
{
    check(r.status == st, what);
    check(r.re.empty() && r.im.empty(), what + " no value");
}

void test_unsupported()
{
    expect(evaluate_polylog_fp256("0", "0.5", "0.1"), Fp256Status::Rejected, "s=0");
    expect(evaluate_polylog_fp256("-1", "0.5", "0.1"), Fp256Status::Rejected, "s<0");
    expect(evaluate_polylog_fp256("nan", "0.5", "0.1"), Fp256Status::Rejected, "s=nan");
    expect(evaluate_polylog_fp256("0.5", "inf", "0.1"), Fp256Status::Rejected, "z=inf");
    expect(evaluate_polylog_fp256("abc", "0.5", "0.1"), Fp256Status::Rejected, "unparsable");
    expect(evaluate_polylog_fp256("0.5", "1", "0"), Fp256Status::Rejected, "z=1");
    expect(evaluate_polylog_fp256("0.5", "2", "0"), Fp256Status::Rejected, "branch cut");
    expect(evaluate_polylog_fp256_unit("2", 3, 4, 1), Fp256Status::Unsupported, "integer s on unit circle");
    expect(evaluate_polylog_fp256_unit("2.0000001", 3, 4, -1), Fp256Status::Unsupported, "near-integer s on unit circle");
    expect(evaluate_polylog_fp256_unit("0.5", 1, 0, 1), Fp256Status::Rejected, "bad angle");
    std::cout << "Fp256UnsupportedTest done\n";
}

}  // namespace

int main(int argc, char** argv)
{
    const std::string which = argc > 1 ? argv[1] : "";
    if (which == "reference") test_reference();
    else if (which == "g3") test_g3();
    else if (which == "g6") test_g6();
    else if (which == "unsupported") test_unsupported();
    else return 2;
    return g_fail == 0 ? 0 : 1;
}
