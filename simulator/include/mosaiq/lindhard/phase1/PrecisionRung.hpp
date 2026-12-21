/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK precision rungs
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Production default remains FP64 / binary64 / double.
 * KK storage: uint64_t limbs[4], limbs[0] is the least-significant limb.
 * grok_port_report.md §3.3.1 double limb[4] is a historical draft only.
 * Convention owner: docs/spin_polarization/phase1_port/kk_precision_ladder.md
 * Apple 80-bit long double is not Fp128.
 * ========================================================================== */

#pragma once

#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

enum class PrecisionRung {
    Fp64,
    Fp128,
    Fp256,
};

/// Auto-promote is forbidden on the Phase 1 default path.
inline constexpr bool allow_promote_default = false;

enum class UnpackedKlass : std::uint8_t {
    Finite = 0,
    Zero = 1,
    Inf = 2,
    Nan = 3,
};

inline constexpr std::uint32_t unpacked_flag_overflow = 1u << 0;
inline constexpr std::uint32_t unpacked_flag_underflow = 1u << 1;
inline constexpr std::uint32_t unpacked_flag_inexact = 1u << 2;
inline constexpr std::uint32_t unpacked_flag_fallback = 1u << 3;
inline constexpr std::uint32_t unpacked_flag_sign_flip_on_downcast = 1u << 4;

/// binary256 unpacked working representation.
/// limbs[0] = LSB, limbs[3] = MSB. Little-endian limb index, host-endian free.
struct UnpackedFP256 {
    std::uint64_t limbs[4]{0, 0, 0, 0};
    /// Unbiased power-of-two exponent. Document name: exp2.
    std::int32_t exp2{0};
    std::uint8_t sign{0};  ///< 0 = +, 1 = −
    UnpackedKlass klass{UnpackedKlass::Zero};
    std::uint32_t flags{0};

    [[nodiscard]] constexpr bool is_zero() const noexcept
    {
        return klass == UnpackedKlass::Zero;
    }
};

/// binary128 working representation uses the same limb convention, width 2.
struct UnpackedFP128 {
    std::uint64_t limbs[2]{0, 0};
    std::int32_t exp2{0};
    std::uint8_t sign{0};
    UnpackedKlass klass{UnpackedKlass::Zero};
    std::uint32_t flags{0};
};

struct PrecisionRequest {
    PrecisionRung rung_request{PrecisionRung::Fp64};
    bool allow_promote{allow_promote_default};
};

/// Explicit downcast audit. A hazardous downcast is audit_only and is not
/// written into a Hedin production buffer.
struct DowncastAudit {
    double value{0.0};
    int ulp_error{0};
    bool overflow{false};
    bool underflow{false};
    bool sign_flip{false};
    bool fallback_flag{false};
    bool audit_only{false};
    bool inexact{false};
};

enum class PrecisionHoldReason {
    None,
    Overflow,
    Underflow,
    SignFlip,
    Fallback,
    NonFinite,
    AutoPromote,
};

struct PrecisionHold {
    bool held{false};
    PrecisionHoldReason reason{PrecisionHoldReason::None};
};

[[nodiscard]] inline constexpr bool production_rung_is_fp64(
    PrecisionRung rung) noexcept
{
    return rung == PrecisionRung::Fp64;
}

inline void require_no_auto_promote(const PrecisionRequest& request)
{
    if (request.allow_promote) {
        throw std::invalid_argument(
            "Phase 1 forbids KK auto-promote; allow_promote must stay false");
    }
}

inline void attempt_kk_auto_promote(const PrecisionRequest& request)
{
    require_no_auto_promote(request);
    throw std::logic_error(
        "Phase 1 KK auto-promote is unreachable while allow_promote=false");
}

/// 80-bit extended long double is not binary128.
[[nodiscard]] inline constexpr bool long_double_is_binary128() noexcept
{
    return std::numeric_limits<long double>::digits == 113;
}

/// Flag-only downcast fence used by the M1 header smoke.
[[nodiscard]] inline DowncastAudit audit_downcast_fp256_to_fp64(
    const UnpackedFP256& value,
    double candidate) noexcept
{
    DowncastAudit audit;
    audit.value = candidate;
    audit.overflow = (value.flags & unpacked_flag_overflow) != 0;
    audit.underflow = (value.flags & unpacked_flag_underflow) != 0;
    audit.fallback_flag = (value.flags & unpacked_flag_fallback) != 0;
    audit.inexact = (value.flags & unpacked_flag_inexact) != 0;
    audit.sign_flip =
        (value.flags & unpacked_flag_sign_flip_on_downcast) != 0;
    if (!std::isfinite(candidate)) {
        audit.audit_only = true;
    }
    if (audit.overflow || audit.underflow || audit.sign_flip ||
        audit.fallback_flag || !std::isfinite(candidate)) {
        audit.audit_only = true;
    }
    return audit;
}

[[nodiscard]] inline PrecisionHold precision_hold_from_audit(
    const DowncastAudit& audit) noexcept
{
    PrecisionHold hold;
    if (audit.overflow) {
        hold.held = true;
        hold.reason = PrecisionHoldReason::Overflow;
    } else if (audit.underflow) {
        hold.held = true;
        hold.reason = PrecisionHoldReason::Underflow;
    } else if (audit.sign_flip) {
        hold.held = true;
        hold.reason = PrecisionHoldReason::SignFlip;
    } else if (audit.fallback_flag) {
        hold.held = true;
        hold.reason = PrecisionHoldReason::Fallback;
    } else if (audit.audit_only) {
        hold.held = true;
        hold.reason = PrecisionHoldReason::NonFinite;
    }
    return hold;
}

/// A fallback_flag=1 value is not inserted into the next Hedin G.
inline void forbid_fallback_feed_into_g(const DowncastAudit& audit)
{
    if (audit.fallback_flag || audit.audit_only) {
        throw std::runtime_error(
            "PRECISION_HOLD: fallback_flag/audit_only must not feed G");
    }
}

static_assert(sizeof(UnpackedFP256::limbs) == 32);
static_assert(sizeof(UnpackedFP128::limbs) == 16);
static_assert(allow_promote_default == false);
static_assert(std::numeric_limits<double>::digits == 53);

}  // namespace mosaiq::lindhard::phase1
