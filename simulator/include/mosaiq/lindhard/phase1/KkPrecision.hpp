/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KK-scoped IEEE precision ladder
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * binary64 -> binary128 -> binary256 audit arithmetic.
 * Production evaluate_lindhard remains FP64. Apple long double is not Fp128.
 * UnpackedFP256 uses uint64_t limbs[4] with limbs[0] as LSB.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"

#include <cstdint>

namespace mosaiq::lindhard::phase1 {

inline constexpr int fp128_significand_bits = 128;
inline constexpr int fp256_significand_bits = 256;

[[nodiscard]] UnpackedFP128 encode_binary64_to_fp128(double value);
[[nodiscard]] UnpackedFP256 encode_binary64_to_fp256(double value);

[[nodiscard]] UnpackedFP256 promote_fp128_to_fp256(const UnpackedFP128& value);

[[nodiscard]] DowncastAudit downcast_fp256_to_fp64(const UnpackedFP256& value);
[[nodiscard]] DowncastAudit downcast_fp128_to_fp64(const UnpackedFP128& value);

[[nodiscard]] double decode_fp256_to_binary64(const UnpackedFP256& value);
[[nodiscard]] double decode_fp128_to_binary64(const UnpackedFP128& value);

[[nodiscard]] bool unpacked_fp256_normalized(const UnpackedFP256& value) noexcept;
[[nodiscard]] bool unpacked_fp128_normalized(const UnpackedFP128& value) noexcept;

void require_unpacked_fp256_convention(const UnpackedFP256& value);
void require_unpacked_fp128_convention(const UnpackedFP128& value);

[[nodiscard]] UnpackedFP256 fp256_abs(UnpackedFP256 value) noexcept;
[[nodiscard]] UnpackedFP256 fp256_neg(UnpackedFP256 value) noexcept;
[[nodiscard]] UnpackedFP128 fp128_abs(UnpackedFP128 value) noexcept;
[[nodiscard]] UnpackedFP128 fp128_neg(UnpackedFP128 value) noexcept;

[[nodiscard]] UnpackedFP256 fp256_add(const UnpackedFP256& a, const UnpackedFP256& b);
[[nodiscard]] UnpackedFP256 fp256_sub(const UnpackedFP256& a, const UnpackedFP256& b);
[[nodiscard]] UnpackedFP256 fp256_mul(const UnpackedFP256& a, const UnpackedFP256& b);
[[nodiscard]] UnpackedFP256 fp256_div(const UnpackedFP256& a, const UnpackedFP256& b);
[[nodiscard]] UnpackedFP256 fp256_sqrt(const UnpackedFP256& a);
[[nodiscard]] UnpackedFP256 fp256_log(const UnpackedFP256& a);
[[nodiscard]] UnpackedFP256 fp256_log1p(const UnpackedFP256& a);
[[nodiscard]] UnpackedFP256 fp256_exp(const UnpackedFP256& a);
[[nodiscard]] UnpackedFP256 fp256_cos(const UnpackedFP256& a);

[[nodiscard]] UnpackedFP128 fp128_add(const UnpackedFP128& a, const UnpackedFP128& b);
[[nodiscard]] UnpackedFP128 fp128_sub(const UnpackedFP128& a, const UnpackedFP128& b);
[[nodiscard]] UnpackedFP128 fp128_mul(const UnpackedFP128& a, const UnpackedFP128& b);
[[nodiscard]] UnpackedFP128 fp128_div(const UnpackedFP128& a, const UnpackedFP128& b);
[[nodiscard]] UnpackedFP128 fp128_sqrt(const UnpackedFP128& a);
[[nodiscard]] UnpackedFP128 fp128_log(const UnpackedFP128& a);
[[nodiscard]] UnpackedFP128 fp128_log1p(const UnpackedFP128& a);
[[nodiscard]] UnpackedFP128 fp128_exp(const UnpackedFP128& a);
[[nodiscard]] UnpackedFP128 fp128_cos(const UnpackedFP128& a);

[[nodiscard]] int fp256_cmp_abs(const UnpackedFP256& a, const UnpackedFP256& b);
[[nodiscard]] int fp128_cmp_abs(const UnpackedFP128& a, const UnpackedFP128& b);

[[nodiscard]] UnpackedFP256 fp256_from_i64(std::int64_t value);
[[nodiscard]] UnpackedFP128 fp128_from_i64(std::int64_t value);

[[nodiscard]] UnpackedFP256 fp256_pi();
[[nodiscard]] UnpackedFP256 fp256_ln2();
[[nodiscard]] UnpackedFP128 fp128_pi();
[[nodiscard]] UnpackedFP128 fp128_ln2();

/// |a-b| converted to binary64 for audit deltas. Non-finite results set fallback.
[[nodiscard]] double fp256_abs_diff_fp64(const UnpackedFP256& a, const UnpackedFP256& b);
[[nodiscard]] double fp128_abs_diff_fp64(const UnpackedFP128& a, const UnpackedFP128& b);

}  // namespace mosaiq::lindhard::phase1
