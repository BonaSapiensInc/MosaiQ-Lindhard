/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

/// Opt-in FP256 polylogarithm Li_s(z).
/// Internal arithmetic is MPFR at 320 bits; the result is rounded once to 256 bits.
/// Requires user-installed MPFR 4.2.2 and GMP 6.3.0 shared libraries (LGPL), linked dynamically.
/// Enabled by MOSAIQ_LINDHARD_BUILD_FP256=ON. The FP64 evaluator in core/ComplexPolylogarithm.hpp
/// remains the production default.

#pragma once

#include <string>

namespace mosaiq::lindhard::fp256 {

enum class Fp256Status {
    Ok,
    Rejected,     ///< s <= 0, non-finite input, unparsable input, or real z >= 1
    Unsupported,  ///< s > 0.5 and |s - round(s)| < 2^-20 on |z| = 1
    Failed,       ///< backend mismatch or no convergence
};

/// Numbers are MPFR hexadecimal strings ("%Ra").
struct Fp256Result {
    Fp256Status status{Fp256Status::Failed};
    std::string path;
    std::string info;
    std::string re;         ///< 256-bit real part
    std::string im;         ///< 256-bit imaginary part
    std::string kappa;      ///< max|T_i| / |Q| before the floor of 1
    std::string remainder;  ///< truncation remainder bound in Q units
};

/// Evaluate Li_s(re + i im) from decimal strings.
/// Near-integer s (s > 0.5 and 0 < |s - round(s)| < 2^-20) off the unit circle is
/// evaluated but unverified, and no runtime warning is emitted.
/// Exact integer s off the unit circle was verified only at s = 2 and s = 3.
[[nodiscard]] Fp256Result evaluate_polylog_fp256(const std::string& s,
                                                 const std::string& re,
                                                 const std::string& im);

/// Evaluate Li_s(exp(sign i pi num/den)) on the unit circle.
/// Integer and near-integer s are unverified here and return Unsupported.
[[nodiscard]] Fp256Result evaluate_polylog_fp256_unit(const std::string& s, long num, long den, int sign);

}  // namespace mosaiq::lindhard::fp256
