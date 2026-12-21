/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK-scoped IEEE precision ladder
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/KkPrecision.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {
namespace {

template<int N>
struct Limb {
    std::uint64_t w[N]{};
    std::int32_t exp2{0};
    std::uint8_t sign{0};
    UnpackedKlass klass{UnpackedKlass::Zero};
    std::uint32_t flags{0};

    [[nodiscard]] constexpr int bits() const noexcept { return 64 * N; }
};

template<int N>
[[nodiscard]] bool limb_is_zero_words(const Limb<N>& x) noexcept
{
    for (int i = 0; i < N; ++i) {
        if (x.w[i] != 0) {
            return false;
        }
    }
    return true;
}

template<int N>
void limb_clear(Limb<N>& x) noexcept
{
    for (int i = 0; i < N; ++i) {
        x.w[i] = 0;
    }
}

template<int N>
[[nodiscard]] int limb_clz(const Limb<N>& x) noexcept
{
    for (int i = N - 1; i >= 0; --i) {
        if (x.w[i] != 0) {
            return (N - 1 - i) * 64 + __builtin_clzll(x.w[i]);
        }
    }
    return 64 * N;
}

template<int N>
void limb_shl(Limb<N>& x, int shift) noexcept
{
    if (shift <= 0) {
        return;
    }
    if (shift >= 64 * N) {
        limb_clear(x);
        return;
    }
    const int limb_shift = shift / 64;
    const int bit_shift = shift % 64;
    if (limb_shift > 0) {
        for (int i = N - 1; i >= 0; --i) {
            x.w[i] = (i >= limb_shift) ? x.w[i - limb_shift] : 0;
        }
    }
    if (bit_shift > 0) {
        std::uint64_t carry = 0;
        for (int i = 0; i < N; ++i) {
            const std::uint64_t next = x.w[i] >> (64 - bit_shift);
            x.w[i] = (x.w[i] << bit_shift) | carry;
            carry = next;
        }
    }
}

template<int N>
[[nodiscard]] std::uint64_t limb_shr(Limb<N>& x, int shift) noexcept
{
    if (shift <= 0) {
        return 0;
    }
    if (shift >= 64 * N) {
        const bool sticky = !limb_is_zero_words(x);
        limb_clear(x);
        return sticky ? 1u : 0u;
    }
    const int limb_shift = shift / 64;
    const int bit_shift = shift % 64;
    std::uint64_t sticky = 0;
    if (limb_shift > 0) {
        for (int i = 0; i < limb_shift; ++i) {
            sticky |= x.w[i];
        }
        for (int i = 0; i < N; ++i) {
            x.w[i] = (i + limb_shift < N) ? x.w[i + limb_shift] : 0;
        }
    }
    std::uint64_t lost = 0;
    if (bit_shift > 0) {
        lost = x.w[0] & ((std::uint64_t{1} << bit_shift) - 1u);
        std::uint64_t carry = 0;
        for (int i = N - 1; i >= 0; --i) {
            const std::uint64_t next = x.w[i] << (64 - bit_shift);
            x.w[i] = (x.w[i] >> bit_shift) | carry;
            carry = next;
        }
    }
    return (sticky != 0 || lost != 0) ? 1u : 0u;
}

template<int N>
[[nodiscard]] int limb_cmp_words(const Limb<N>& a, const Limb<N>& b) noexcept
{
    for (int i = N - 1; i >= 0; --i) {
        if (a.w[i] > b.w[i]) {
            return 1;
        }
        if (a.w[i] < b.w[i]) {
            return -1;
        }
    }
    return 0;
}

template<int N>
void limb_add_words(Limb<N>& a, const Limb<N>& b, std::uint64_t& carry_out) noexcept
{
    std::uint64_t carry = 0;
    for (int i = 0; i < N; ++i) {
        const __uint128_t sum =
            static_cast<__uint128_t>(a.w[i]) + b.w[i] + carry;
        a.w[i] = static_cast<std::uint64_t>(sum);
        carry = static_cast<std::uint64_t>(sum >> 64);
    }
    carry_out = carry;
}

template<int N>
void limb_sub_words(Limb<N>& a, const Limb<N>& b) noexcept
{
    std::uint64_t borrow = 0;
    for (int i = 0; i < N; ++i) {
        const __uint128_t ai = a.w[i];
        const __uint128_t bi = static_cast<__uint128_t>(b.w[i]) + borrow;
        if (ai >= bi) {
            a.w[i] = static_cast<std::uint64_t>(ai - bi);
            borrow = 0;
        } else {
            a.w[i] = static_cast<std::uint64_t>(
                (static_cast<__uint128_t>(1) << 64) + ai - bi);
            borrow = 1;
        }
    }
}

template<int N>
void normalize(Limb<N>& x) noexcept
{
    if (x.klass != UnpackedKlass::Finite) {
        if (x.klass == UnpackedKlass::Zero) {
            limb_clear(x);
            x.exp2 = 0;
        }
        return;
    }
    if (limb_is_zero_words(x)) {
        x.klass = UnpackedKlass::Zero;
        x.exp2 = 0;
        return;
    }
    const int lz = limb_clz(x);
    if (lz > 0) {
        limb_shl(x, lz);
        x.exp2 -= lz;
    }
}

template<int N>
[[nodiscard]] Limb<N> make_zero(std::uint8_t sign = 0) noexcept
{
    Limb<N> z;
    z.sign = sign;
    z.klass = UnpackedKlass::Zero;
    return z;
}

template<int N>
[[nodiscard]] Limb<N> make_nan() noexcept
{
    Limb<N> z;
    z.klass = UnpackedKlass::Nan;
    z.flags = unpacked_flag_fallback;
    return z;
}

template<int N>
[[nodiscard]] Limb<N> from_u64(std::uint64_t value, std::uint8_t sign = 0) noexcept
{
    if (value == 0) {
        return make_zero<N>(sign);
    }
    Limb<N> x;
    x.klass = UnpackedKlass::Finite;
    x.sign = sign;
    x.w[0] = value;
    x.exp2 = 64 * N - 1;
    normalize(x);
    return x;
}

template<int N>
[[nodiscard]] Limb<N> from_fp64(double value) noexcept
{
    if (std::isnan(value)) {
        return make_nan<N>();
    }
    Limb<N> x;
    if (std::isinf(value)) {
        x.klass = UnpackedKlass::Inf;
        x.sign = std::signbit(value) ? 1 : 0;
        return x;
    }
    if (value == 0.0) {
        return make_zero<N>(std::signbit(value) ? 1 : 0);
    }
    x.sign = std::signbit(value) ? 1 : 0;
    x.klass = UnpackedKlass::Finite;
    std::uint64_t bits = 0;
    const double abs_value = std::fabs(value);
    std::memcpy(&bits, &abs_value, sizeof(bits));
    const int raw_exp = static_cast<int>((bits >> 52) & 0x7FFu);
    std::uint64_t frac = bits & 0x000FFFFFFFFFFFFFull;
    int unbiased = 0;
    if (raw_exp == 0) {
        unbiased = -1022;
        while ((frac & (1ull << 52)) == 0) {
            frac <<= 1;
            --unbiased;
        }
        frac &= 0x000FFFFFFFFFFFFFull;
    } else {
        unbiased = raw_exp - 1023;
    }
    const std::uint64_t mantissa = (1ull << 52) | frac;
    x.w[0] = mantissa;
    limb_shl(x, 64 * N - 53);
    x.exp2 = unbiased;
    return x;
}

template<int N>
[[nodiscard]] double to_fp64(const Limb<N>& x, int* ulp_error, bool* overflow,
                             bool* underflow, bool* inexact, bool* sign_flip) noexcept
{
    if (ulp_error) {
        *ulp_error = 0;
    }
    if (overflow) {
        *overflow = false;
    }
    if (underflow) {
        *underflow = false;
    }
    if (inexact) {
        *inexact = false;
    }
    if (sign_flip) {
        *sign_flip = false;
    }
    if (x.klass == UnpackedKlass::Nan) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    if (x.klass == UnpackedKlass::Inf) {
        return x.sign ? -std::numeric_limits<double>::infinity()
                      : std::numeric_limits<double>::infinity();
    }
    if (x.klass == UnpackedKlass::Zero) {
        return x.sign ? -0.0 : 0.0;
    }

    const std::uint64_t hi = x.w[N - 1];
    std::uint64_t mant = hi >> 11;
    const std::uint64_t round_bit = (hi >> 10) & 1u;
    std::uint64_t sticky = hi & 0x3FFull;
    for (int i = 0; i < N - 1; ++i) {
        sticky |= x.w[i];
    }
    if (round_bit != 0 && (sticky != 0 || (mant & 1u) != 0)) {
        ++mant;
        if (inexact) {
            *inexact = true;
        }
    } else if ((round_bit != 0 || sticky != 0) && inexact) {
        *inexact = true;
    }

    int exp = x.exp2;
    if (mant == (1ull << 53)) {
        mant >>= 1;
        ++exp;
    }
    if (exp > 1023) {
        if (overflow) {
            *overflow = true;
        }
        return x.sign ? -std::numeric_limits<double>::infinity()
                      : std::numeric_limits<double>::infinity();
    }
    if (exp < -1022) {
        if (underflow) {
            *underflow = true;
        }
        return x.sign ? -0.0 : 0.0;
    }

    const std::uint64_t frac = mant & 0x000FFFFFFFFFFFFFull;
    const std::uint64_t raw_exp = static_cast<std::uint64_t>(exp + 1023);
    std::uint64_t bits = (raw_exp << 52) | frac;
    if (x.sign) {
        bits |= 1ull << 63;
    }
    double out = 0.0;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

template<int N>
[[nodiscard]] Limb<N> add_finite(Limb<N> a, Limb<N> b)
{
    if (a.klass == UnpackedKlass::Nan || b.klass == UnpackedKlass::Nan) {
        return make_nan<N>();
    }
    if (a.klass == UnpackedKlass::Zero) {
        return b;
    }
    if (b.klass == UnpackedKlass::Zero) {
        return a;
    }
    if (a.klass == UnpackedKlass::Inf || b.klass == UnpackedKlass::Inf) {
        if (a.klass == UnpackedKlass::Inf && b.klass == UnpackedKlass::Inf &&
            a.sign != b.sign) {
            return make_nan<N>();
        }
        return a.klass == UnpackedKlass::Inf ? a : b;
    }
    if (a.exp2 < b.exp2) {
        std::swap(a, b);
    }
    const int shift = a.exp2 - b.exp2;
    std::uint64_t sticky = 0;
    if (shift > 0) {
        sticky = limb_shr(b, shift);
    }
    Limb<N> out;
    out.klass = UnpackedKlass::Finite;
    out.exp2 = a.exp2;
    if (a.sign == b.sign) {
        out.sign = a.sign;
        out.w[0] = a.w[0];
        for (int i = 0; i < N; ++i) {
            out.w[i] = a.w[i];
        }
        std::uint64_t carry = 0;
        limb_add_words(out, b, carry);
        if (carry != 0) {
            const std::uint64_t lost = limb_shr(out, 1);
            out.w[N - 1] |= 1ull << 63;
            ++out.exp2;
            if (lost != 0) {
                out.flags |= unpacked_flag_inexact;
            }
        }
    } else {
        const int cmp = limb_cmp_words(a, b);
        if (cmp == 0 && sticky == 0) {
            return make_zero<N>();
        }
        if (cmp >= 0) {
            out.sign = a.sign;
            for (int i = 0; i < N; ++i) {
                out.w[i] = a.w[i];
            }
            limb_sub_words(out, b);
            if (sticky != 0) {
                // subtract an extra sticky ulp from the aligned smaller addend
                Limb<N> one = from_u64<N>(1);
                (void)one;
                if (out.w[0] > 0 || !limb_is_zero_words(out)) {
                    Limb<N> ulp{};
                    ulp.w[0] = 1;
                    limb_sub_words(out, ulp);
                }
                out.flags |= unpacked_flag_inexact;
            }
        } else {
            out.sign = b.sign;
            for (int i = 0; i < N; ++i) {
                out.w[i] = b.w[i];
            }
            limb_sub_words(out, a);
        }
        normalize(out);
    }
    if (out.exp2 > 1 << 20) {
        out.klass = UnpackedKlass::Inf;
        out.flags |= unpacked_flag_overflow;
    }
    return out;
}

template<int N>
[[nodiscard]] Limb<N> mul_finite(const Limb<N>& a, const Limb<N>& b)
{
    if (a.klass == UnpackedKlass::Nan || b.klass == UnpackedKlass::Nan) {
        return make_nan<N>();
    }
    if (a.klass == UnpackedKlass::Zero || b.klass == UnpackedKlass::Zero) {
        if (a.klass == UnpackedKlass::Inf || b.klass == UnpackedKlass::Inf) {
            return make_nan<N>();
        }
        return make_zero<N>(static_cast<std::uint8_t>(a.sign ^ b.sign));
    }
    if (a.klass == UnpackedKlass::Inf || b.klass == UnpackedKlass::Inf) {
        Limb<N> inf;
        inf.klass = UnpackedKlass::Inf;
        inf.sign = static_cast<std::uint8_t>(a.sign ^ b.sign);
        return inf;
    }
    std::uint64_t prod[2 * N]{};
    for (int i = 0; i < N; ++i) {
        std::uint64_t carry = 0;
        for (int j = 0; j < N; ++j) {
            const __uint128_t t = static_cast<__uint128_t>(a.w[i]) * b.w[j] +
                                  prod[i + j] + carry;
            prod[i + j] = static_cast<std::uint64_t>(t);
            carry = static_cast<std::uint64_t>(t >> 64);
        }
        prod[i + N] += carry;
    }
    Limb<N> out;
    out.klass = UnpackedKlass::Finite;
    out.sign = static_cast<std::uint8_t>(a.sign ^ b.sign);
    out.exp2 = a.exp2 + b.exp2;
    const bool high_bit = (prod[2 * N - 1] >> 63) != 0;
    bool sticky = false;
    if (high_bit) {
        for (int i = 0; i < N; ++i) {
            out.w[i] = prod[i + N];
        }
        ++out.exp2;
        for (int i = 0; i < N; ++i) {
            sticky = sticky || prod[i] != 0;
        }
    } else {
        std::uint64_t wide[2 * N];
        for (int i = 0; i < 2 * N; ++i) {
            wide[i] = prod[i];
        }
        std::uint64_t carry = 0;
        for (int i = 0; i < 2 * N; ++i) {
            const std::uint64_t next = wide[i] >> 63;
            wide[i] = (wide[i] << 1) | carry;
            carry = next;
        }
        for (int i = 0; i < N; ++i) {
            out.w[i] = wide[i + N];
        }
        for (int i = 0; i < N; ++i) {
            sticky = sticky || wide[i] != 0;
        }
    }
    if (sticky) {
        out.flags |= unpacked_flag_inexact;
    }
    normalize(out);
    return out;
}

template<int N>
[[nodiscard]] Limb<N> recip(const Limb<N>& a)
{
    if (a.klass == UnpackedKlass::Zero) {
        Limb<N> inf;
        inf.klass = UnpackedKlass::Inf;
        inf.sign = a.sign;
        inf.flags = unpacked_flag_fallback;
        return inf;
    }
    if (a.klass == UnpackedKlass::Inf) {
        return make_zero<N>(a.sign);
    }
    if (a.klass == UnpackedKlass::Nan) {
        return make_nan<N>();
    }
    int dummy_ulp = 0;
    bool of = false;
    bool uf = false;
    bool ix = false;
    bool sf = false;
    const double seed = to_fp64(a, &dummy_ulp, &of, &uf, &ix, &sf);
    Limb<N> r = from_fp64<N>(1.0 / seed);
    const Limb<N> two = from_u64<N>(2);
    const int iterations = (N == 2) ? 4 : 5;
    for (int i = 0; i < iterations; ++i) {
        r = mul_finite(r, add_finite(two, [&] {
                           Limb<N> t = mul_finite(a, r);
                           t.sign ^= 1u;
                           return t;
                       }()));
    }
    r.sign = a.sign;
    return r;
}

template<int N>
[[nodiscard]] Limb<N> div_finite(const Limb<N>& a, const Limb<N>& b)
{
    return mul_finite(a, recip(b));
}

template<int N>
[[nodiscard]] Limb<N> sqrt_finite(const Limb<N>& a)
{
    if (a.klass == UnpackedKlass::Nan || (a.klass == UnpackedKlass::Finite && a.sign)) {
        return make_nan<N>();
    }
    if (a.klass == UnpackedKlass::Zero || a.klass == UnpackedKlass::Inf) {
        return a;
    }
    int dummy_ulp = 0;
    bool of = false;
    bool uf = false;
    bool ix = false;
    bool sf = false;
    const double seed = to_fp64(a, &dummy_ulp, &of, &uf, &ix, &sf);
    Limb<N> r = from_fp64<N>(std::sqrt(seed));
    const Limb<N> half = from_fp64<N>(0.5);
    const int iterations = (N == 2) ? 4 : 5;
    for (int i = 0; i < iterations; ++i) {
        r = mul_finite(half, add_finite(r, div_finite(a, r)));
    }
    return r;
}

template<int N>
[[nodiscard]] int cmp_abs(const Limb<N>& a, const Limb<N>& b) noexcept
{
    if (a.klass == UnpackedKlass::Zero && b.klass == UnpackedKlass::Zero) {
        return 0;
    }
    if (a.klass == UnpackedKlass::Zero) {
        return -1;
    }
    if (b.klass == UnpackedKlass::Zero) {
        return 1;
    }
    if (a.exp2 != b.exp2) {
        return a.exp2 > b.exp2 ? 1 : -1;
    }
    return limb_cmp_words(a, b);
}

template<int N>
[[nodiscard]] Limb<N> abs_limb(Limb<N> x) noexcept
{
    x.sign = 0;
    return x;
}

template<int N>
[[nodiscard]] Limb<N> neg_limb(Limb<N> x) noexcept
{
    if (x.klass != UnpackedKlass::Zero || x.sign != 0) {
        x.sign ^= 1u;
    } else {
        x.sign = 1;
    }
    if (x.klass == UnpackedKlass::Zero) {
        x.sign ^= 1u;
        x.sign &= 1u;
    }
    return x;
}

template<int N>
Limb<N> compute_ln2();

template<int N>
Limb<N> compute_pi();

template<int N>
[[nodiscard]] Limb<N> ln2_const()
{
    static const Limb<N> value = compute_ln2<N>();
    return value;
}

template<int N>
[[nodiscard]] Limb<N> pi_const()
{
    static const Limb<N> value = compute_pi<N>();
    return value;
}

template<int N>
[[nodiscard]] Limb<N> atan_small(Limb<N> x)
{
    // atan(x) = x - x^3/3 + x^5/5 - ...
    Limb<N> x2 = mul_finite(x, x);
    Limb<N> term = x;
    Limb<N> sum = x;
    for (int k = 1; k < 180; ++k) {
        term = mul_finite(term, x2);
        term.sign ^= 1u;
        Limb<N> denom = from_u64<N>(static_cast<std::uint64_t>(2 * k + 1));
        Limb<N> addend = div_finite(term, denom);
        Limb<N> next = add_finite(sum, addend);
        if (cmp_abs(addend, from_fp64<N>(std::ldexp(1.0, -(64 * N - 8)))) < 0) {
            sum = next;
            break;
        }
        sum = next;
    }
    return sum;
}

template<int N>
Limb<N> compute_pi()
{
    // Machin: pi = 16 atan(1/5) - 4 atan(1/239)
    const Limb<N> a = atan_small(div_finite(from_u64<N>(1), from_u64<N>(5)));
    const Limb<N> b = atan_small(div_finite(from_u64<N>(1), from_u64<N>(239)));
    return add_finite(mul_finite(from_u64<N>(16), a),
                      neg_limb(mul_finite(from_u64<N>(4), b)));
}

template<int N>
Limb<N> compute_ln2()
{
    // ln2 = 2 atanh(1/3) = 2 (1/3 + 1/(3*3^3) + ...)
    const Limb<N> third = div_finite(from_u64<N>(1), from_u64<N>(3));
    Limb<N> term = third;
    Limb<N> sum = third;
    const Limb<N> ninth = mul_finite(third, third);
    for (int k = 1; k < 200; ++k) {
        term = mul_finite(term, ninth);
        Limb<N> addend = div_finite(term, from_u64<N>(static_cast<std::uint64_t>(2 * k + 1)));
        sum = add_finite(sum, addend);
        if (cmp_abs(addend, from_fp64<N>(std::ldexp(1.0, -(64 * N - 8)))) < 0) {
            break;
        }
    }
    return mul_finite(from_u64<N>(2), sum);
}

template<int N>
[[nodiscard]] Limb<N> from_i64_as(std::int64_t value)
{
    if (value < 0) {
        return from_u64<N>(static_cast<std::uint64_t>(-value), 1);
    }
    return from_u64<N>(static_cast<std::uint64_t>(value), 0);
}

template<int N>
[[nodiscard]] Limb<N> log_finite(const Limb<N>& a)
{
    if (a.klass == UnpackedKlass::Zero) {
        Limb<N> inf;
        inf.klass = UnpackedKlass::Inf;
        inf.sign = 1;
        inf.flags = unpacked_flag_fallback;
        return inf;
    }
    if (a.sign || a.klass == UnpackedKlass::Nan) {
        return make_nan<N>();
    }
    if (a.klass == UnpackedKlass::Inf) {
        return a;
    }
    // a = m * 2^{exp2}, m in [1,2) because normalized MSB is set and exp2 is the
    // unbiased exponent of that significand interpretation:
    // value = (mant / 2^{bits-1}) * 2^{exp2}
    Limb<N> m = a;
    m.exp2 = 0;
    m.sign = 0;
    const Limb<N> one = from_u64<N>(1);
    const Limb<N> num = add_finite(m, neg_limb(one));
    const Limb<N> den = add_finite(m, one);
    const Limb<N> y = div_finite(num, den);
    // log(m) = 2 atanh(y)
    Limb<N> y2 = mul_finite(y, y);
    Limb<N> term = y;
    Limb<N> sum = y;
    for (int k = 1; k < 220; ++k) {
        term = mul_finite(term, y2);
        Limb<N> addend = div_finite(term, from_u64<N>(static_cast<std::uint64_t>(2 * k + 1)));
        sum = add_finite(sum, addend);
        if (cmp_abs(addend, from_fp64<N>(std::ldexp(1.0, -(64 * N - 8)))) < 0) {
            break;
        }
    }
    Limb<N> log_m = mul_finite(from_u64<N>(2), sum);
    Limb<N> exp_term = mul_finite(from_i64_as<N>(a.exp2), ln2_const<N>());
    return add_finite(log_m, exp_term);
}

template<int N>
[[nodiscard]] Limb<N> exp_finite(const Limb<N>& a)
{
    if (a.klass == UnpackedKlass::Nan) {
        return make_nan<N>();
    }
    if (a.klass == UnpackedKlass::Zero) {
        return from_u64<N>(1);
    }
    if (a.klass == UnpackedKlass::Inf) {
        if (a.sign) {
            return make_zero<N>();
        }
        return a;
    }
    int dummy_ulp = 0;
    bool of = false;
    bool uf = false;
    bool ix = false;
    bool sf = false;
    const double xd = to_fp64(a, &dummy_ulp, &of, &uf, &ix, &sf);
    if (xd > 20000.0) {
        Limb<N> inf;
        inf.klass = UnpackedKlass::Inf;
        inf.flags = unpacked_flag_overflow;
        return inf;
    }
    if (xd < -20000.0) {
        Limb<N> z = make_zero<N>();
        z.flags = unpacked_flag_underflow;
        return z;
    }
    const Limb<N> ln2 = ln2_const<N>();
    // n = round(x / ln2)
    const double n_d = std::nearbyint(xd / 0.6931471805599453);
    const auto n = static_cast<std::int64_t>(n_d);
    Limb<N> r = add_finite(a, neg_limb(mul_finite(from_i64_as<N>(n), ln2)));
    // Taylor exp(r)
    Limb<N> term = from_u64<N>(1);
    Limb<N> sum = from_u64<N>(1);
    for (int k = 1; k < 220; ++k) {
        term = div_finite(mul_finite(term, r), from_u64<N>(static_cast<std::uint64_t>(k)));
        sum = add_finite(sum, term);
        if (cmp_abs(term, from_fp64<N>(std::ldexp(1.0, -(64 * N - 8)))) < 0) {
            break;
        }
    }
    sum.exp2 += static_cast<std::int32_t>(n);
    return sum;
}

template<int N>
[[nodiscard]] Limb<N> log1p_finite(const Limb<N>& a)
{
    if (a.klass == UnpackedKlass::Zero) {
        return a;
    }
    int dummy_ulp = 0;
    bool of = false;
    bool uf = false;
    bool ix = false;
    bool sf = false;
    const double xd = to_fp64(a, &dummy_ulp, &of, &uf, &ix, &sf);
    if (std::fabs(xd) < 1.0e-8) {
        // series x - x^2/2 + x^3/3 - ...
        Limb<N> term = a;
        Limb<N> sum = a;
        for (int k = 2; k < 220; ++k) {
            term = mul_finite(term, a);
            term.sign ^= 1u;
            Limb<N> addend = div_finite(term, from_u64<N>(static_cast<std::uint64_t>(k)));
            // restore alternating sign already applied to term
            sum = add_finite(sum, addend);
            if (cmp_abs(addend, from_fp64<N>(std::ldexp(1.0, -(64 * N - 8)))) < 0) {
                break;
            }
        }
        return sum;
    }
    return log_finite(add_finite(from_u64<N>(1), a));
}

template<int N>
[[nodiscard]] Limb<N> cos_finite(const Limb<N>& a)
{
    if (a.klass == UnpackedKlass::Nan || a.klass == UnpackedKlass::Inf) {
        return make_nan<N>();
    }
    const Limb<N> pi = pi_const<N>();
    const Limb<N> two_pi = mul_finite(from_u64<N>(2), pi);
    int dummy_ulp = 0;
    bool of = false;
    bool uf = false;
    bool ix = false;
    bool sf = false;
    const double xd = to_fp64(a, &dummy_ulp, &of, &uf, &ix, &sf);
    const double two_pi_d = 6.283185307179586;
    const double n_d = std::nearbyint(xd / two_pi_d);
    Limb<N> r = add_finite(a, neg_limb(mul_finite(from_fp64<N>(n_d), two_pi)));
    // reduce further into [-pi, pi]
    if (cmp_abs(r, pi) > 0) {
        if (r.sign) {
            r = add_finite(r, two_pi);
        } else {
            r = add_finite(r, neg_limb(two_pi));
        }
    }
    // cos Taylor
    Limb<N> r2 = mul_finite(r, r);
    Limb<N> term = from_u64<N>(1);
    Limb<N> sum = from_u64<N>(1);
    for (int k = 1; k < 180; ++k) {
        term = mul_finite(term, r2);
        term = div_finite(term, from_u64<N>(static_cast<std::uint64_t>((2 * k - 1) * (2 * k))));
        term.sign ^= 1u;
        sum = add_finite(sum, term);
        if (cmp_abs(term, from_fp64<N>(std::ldexp(1.0, -(64 * N - 8)))) < 0) {
            break;
        }
    }
    return sum;
}

UnpackedFP256 to_public256(const Limb<4>& x) noexcept
{
    UnpackedFP256 out;
    for (int i = 0; i < 4; ++i) {
        out.limbs[i] = x.w[i];
    }
    out.exp2 = x.exp2;
    out.sign = x.sign;
    out.klass = x.klass;
    out.flags = x.flags;
    return out;
}

UnpackedFP128 to_public128(const Limb<2>& x) noexcept
{
    UnpackedFP128 out;
    out.limbs[0] = x.w[0];
    out.limbs[1] = x.w[1];
    out.exp2 = x.exp2;
    out.sign = x.sign;
    out.klass = x.klass;
    out.flags = x.flags;
    return out;
}

Limb<4> from_public256(const UnpackedFP256& x) noexcept
{
    Limb<4> out;
    for (int i = 0; i < 4; ++i) {
        out.w[i] = x.limbs[i];
    }
    out.exp2 = x.exp2;
    out.sign = x.sign;
    out.klass = x.klass;
    out.flags = x.flags;
    return out;
}

Limb<2> from_public128(const UnpackedFP128& x) noexcept
{
    Limb<2> out;
    out.w[0] = x.limbs[0];
    out.w[1] = x.limbs[1];
    out.exp2 = x.exp2;
    out.sign = x.sign;
    out.klass = x.klass;
    out.flags = x.flags;
    return out;
}

template<int N>
[[nodiscard]] DowncastAudit downcast_limb(const Limb<N>& x)
{
    DowncastAudit audit;
    int ulp = 0;
    bool overflow = (x.flags & unpacked_flag_overflow) != 0;
    bool underflow = (x.flags & unpacked_flag_underflow) != 0;
    bool inexact = (x.flags & unpacked_flag_inexact) != 0;
    bool sign_flip = false;
    audit.value = to_fp64(x, &ulp, &overflow, &underflow, &inexact, &sign_flip);
    audit.ulp_error = ulp;
    audit.overflow = overflow;
    audit.underflow = underflow;
    audit.inexact = inexact;
    audit.fallback_flag = (x.flags & unpacked_flag_fallback) != 0;
    if (x.klass == UnpackedKlass::Finite && std::isfinite(audit.value) &&
        audit.value != 0.0) {
        const bool high_neg = x.sign != 0;
        const bool low_neg = std::signbit(audit.value);
        sign_flip = high_neg != low_neg;
    }
    audit.sign_flip = sign_flip ||
                      ((x.flags & unpacked_flag_sign_flip_on_downcast) != 0);
    if (!std::isfinite(audit.value) || audit.overflow || audit.underflow ||
        audit.sign_flip || audit.fallback_flag) {
        audit.audit_only = true;
        audit.fallback_flag = audit.fallback_flag || audit.overflow ||
                              audit.underflow || audit.sign_flip ||
                              !std::isfinite(audit.value);
    }
    if (audit.inexact && audit.ulp_error == 0 && x.klass == UnpackedKlass::Finite) {
        audit.ulp_error = 1;
    }
    return audit;
}

}  // namespace

UnpackedFP128 encode_binary64_to_fp128(double value)
{
    return to_public128(from_fp64<2>(value));
}

UnpackedFP256 encode_binary64_to_fp256(double value)
{
    return to_public256(from_fp64<4>(value));
}

UnpackedFP256 promote_fp128_to_fp256(const UnpackedFP128& value)
{
    UnpackedFP256 out;
    out.limbs[0] = 0;
    out.limbs[1] = 0;
    out.limbs[2] = value.limbs[0];
    out.limbs[3] = value.limbs[1];
    out.exp2 = value.exp2;
    out.sign = value.sign;
    out.klass = value.klass;
    out.flags = value.flags;
    if (out.klass == UnpackedKlass::Finite) {
        // 128-bit significand is already MSB-normalized in limbs[1].
        // After placing it in limbs[3:2], it is already at the top of 256 bits.
    }
    return out;
}

DowncastAudit downcast_fp256_to_fp64(const UnpackedFP256& value)
{
    return downcast_limb(from_public256(value));
}

DowncastAudit downcast_fp128_to_fp64(const UnpackedFP128& value)
{
    return downcast_limb(from_public128(value));
}

double decode_fp256_to_binary64(const UnpackedFP256& value)
{
    return downcast_fp256_to_fp64(value).value;
}

double decode_fp128_to_binary64(const UnpackedFP128& value)
{
    return downcast_fp128_to_fp64(value).value;
}

bool unpacked_fp256_normalized(const UnpackedFP256& value) noexcept
{
    if (value.klass != UnpackedKlass::Finite) {
        return value.klass == UnpackedKlass::Zero && value.limbs[0] == 0 &&
               value.limbs[1] == 0 && value.limbs[2] == 0 && value.limbs[3] == 0;
    }
    return (value.limbs[3] & (1ull << 63)) != 0;
}

bool unpacked_fp128_normalized(const UnpackedFP128& value) noexcept
{
    if (value.klass != UnpackedKlass::Finite) {
        return value.klass == UnpackedKlass::Zero && value.limbs[0] == 0 &&
               value.limbs[1] == 0;
    }
    return (value.limbs[1] & (1ull << 63)) != 0;
}

void require_unpacked_fp256_convention(const UnpackedFP256& value)
{
    if (sizeof(value.limbs) != 32) {
        throw std::logic_error("UnpackedFP256 limbs width must be 256 bits");
    }
    if (value.klass == UnpackedKlass::Finite && !unpacked_fp256_normalized(value)) {
        throw std::logic_error("UnpackedFP256 finite value is not MSB-normalized");
    }
}

void require_unpacked_fp128_convention(const UnpackedFP128& value)
{
    if (sizeof(value.limbs) != 16) {
        throw std::logic_error("UnpackedFP128 limbs width must be 128 bits");
    }
    if (value.klass == UnpackedKlass::Finite && !unpacked_fp128_normalized(value)) {
        throw std::logic_error("UnpackedFP128 finite value is not MSB-normalized");
    }
}

UnpackedFP256 fp256_abs(UnpackedFP256 value) noexcept
{
    value.sign = 0;
    return value;
}

UnpackedFP256 fp256_neg(UnpackedFP256 value) noexcept
{
    return to_public256(neg_limb(from_public256(value)));
}

UnpackedFP128 fp128_abs(UnpackedFP128 value) noexcept
{
    value.sign = 0;
    return value;
}

UnpackedFP128 fp128_neg(UnpackedFP128 value) noexcept
{
    return to_public128(neg_limb(from_public128(value)));
}

#define MOSAIQ_FP_BINOP(name, fn, N, Pub, ToPub, FromPub)                 \
    Pub name(const Pub& a, const Pub& b)                                 \
    {                                                                    \
        return ToPub(fn(FromPub(a), FromPub(b)));                        \
    }

MOSAIQ_FP_BINOP(fp256_add, add_finite<4>, 4, UnpackedFP256, to_public256, from_public256)
MOSAIQ_FP_BINOP(fp256_mul, mul_finite<4>, 4, UnpackedFP256, to_public256, from_public256)
MOSAIQ_FP_BINOP(fp256_div, div_finite<4>, 4, UnpackedFP256, to_public256, from_public256)
MOSAIQ_FP_BINOP(fp128_add, add_finite<2>, 2, UnpackedFP128, to_public128, from_public128)
MOSAIQ_FP_BINOP(fp128_mul, mul_finite<2>, 2, UnpackedFP128, to_public128, from_public128)
MOSAIQ_FP_BINOP(fp128_div, div_finite<2>, 2, UnpackedFP128, to_public128, from_public128)

UnpackedFP256 fp256_sub(const UnpackedFP256& a, const UnpackedFP256& b)
{
    return fp256_add(a, fp256_neg(b));
}

UnpackedFP128 fp128_sub(const UnpackedFP128& a, const UnpackedFP128& b)
{
    return fp128_add(a, fp128_neg(b));
}

UnpackedFP256 fp256_sqrt(const UnpackedFP256& a)
{
    return to_public256(sqrt_finite(from_public256(a)));
}
UnpackedFP128 fp128_sqrt(const UnpackedFP128& a)
{
    return to_public128(sqrt_finite(from_public128(a)));
}
UnpackedFP256 fp256_log(const UnpackedFP256& a)
{
    return to_public256(log_finite(from_public256(a)));
}
UnpackedFP128 fp128_log(const UnpackedFP128& a)
{
    return to_public128(log_finite(from_public128(a)));
}
UnpackedFP256 fp256_log1p(const UnpackedFP256& a)
{
    return to_public256(log1p_finite(from_public256(a)));
}
UnpackedFP128 fp128_log1p(const UnpackedFP128& a)
{
    return to_public128(log1p_finite(from_public128(a)));
}
UnpackedFP256 fp256_exp(const UnpackedFP256& a)
{
    return to_public256(exp_finite(from_public256(a)));
}
UnpackedFP128 fp128_exp(const UnpackedFP128& a)
{
    return to_public128(exp_finite(from_public128(a)));
}
UnpackedFP256 fp256_cos(const UnpackedFP256& a)
{
    return to_public256(cos_finite(from_public256(a)));
}
UnpackedFP128 fp128_cos(const UnpackedFP128& a)
{
    return to_public128(cos_finite(from_public128(a)));
}

int fp256_cmp_abs(const UnpackedFP256& a, const UnpackedFP256& b)
{
    return cmp_abs(from_public256(a), from_public256(b));
}
int fp128_cmp_abs(const UnpackedFP128& a, const UnpackedFP128& b)
{
    return cmp_abs(from_public128(a), from_public128(b));
}

UnpackedFP256 fp256_from_i64(std::int64_t value)
{
    return to_public256(from_i64_as<4>(value));
}
UnpackedFP128 fp128_from_i64(std::int64_t value)
{
    return to_public128(from_i64_as<2>(value));
}

UnpackedFP256 fp256_pi()
{
    return to_public256(pi_const<4>());
}
UnpackedFP256 fp256_ln2()
{
    return to_public256(ln2_const<4>());
}
UnpackedFP128 fp128_pi()
{
    return to_public128(pi_const<2>());
}
UnpackedFP128 fp128_ln2()
{
    return to_public128(ln2_const<2>());
}

double fp256_abs_diff_fp64(const UnpackedFP256& a, const UnpackedFP256& b)
{
    return decode_fp256_to_binary64(fp256_abs(fp256_sub(a, b)));
}

double fp128_abs_diff_fp64(const UnpackedFP128& a, const UnpackedFP128& b)
{
    return decode_fp128_to_binary64(fp128_abs(fp128_sub(a, b)));
}

}  // namespace mosaiq::lindhard::phase1
