/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#pragma once

#include "core/ComplexPolylogarithm.hpp"
#include "engine/PlasmonPoleExtractor.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <complex>
#include <cstddef>
#include <limits>
#include <optional>

namespace mosaiq {

/// Status of one PolyLog zero of Re ε. None of these means that the zero is a plasmon. For s ≥ 1,
/// ε = 1/Li_s has no zero at all, and for s < 1 its only zero is the StandardRPA one.
enum class PolyLogRootStatus {
    NoRoot,
    EvaluatorUnverified,   ///< Li_s not confirmed within 1% at the root
    MultipleZeros,         ///< more than one upward zero at this q
    StronglyDamped,        ///< width / ω above 0.1
    BelowPlasmaFrequency,  ///< ω below 0.9 of the plasma frequency
    ChecksPassed,
};

struct PolyLogRootLimits {
    double evaluator_error{0.01};
    double width_over_omega{0.1};
    double omega_over_plasma{0.9};
};

struct PolyLogRootRow {
    double omega{std::numeric_limits<double>::quiet_NaN()};
    double im_epsilon{std::numeric_limits<double>::quiet_NaN()};
    std::size_t upward_zeros{};
    double width_over_omega{std::numeric_limits<double>::quiet_NaN()};
    double omega_over_plasma{std::numeric_limits<double>::quiet_NaN()};
    double s_parameter{std::numeric_limits<double>::quiet_NaN()};
    double evaluator_error{std::numeric_limits<double>::quiet_NaN()};  ///< NaN: no reference
    PolyLogRootStatus status{PolyLogRootStatus::NoRoot};
};

[[nodiscard]] inline const char* polylog_root_status_name(PolyLogRootStatus status) noexcept
{
    switch (status) {
    case PolyLogRootStatus::NoRoot:
        return "no_root";
    case PolyLogRootStatus::EvaluatorUnverified:
        return "evaluator_unverified";
    case PolyLogRootStatus::MultipleZeros:
        return "multiple_zeros";
    case PolyLogRootStatus::StronglyDamped:
        return "strongly_damped";
    case PolyLogRootStatus::BelowPlasmaFrequency:
        return "below_plasma_frequency";
    case PolyLogRootStatus::ChecksPassed:
        return "checks_passed";
    }
    return "evaluator_unverified";
}

/// First failed check, in the order of the enum. NaN fails its check.
[[nodiscard]] inline PolyLogRootStatus classify_polylog_root(const PolyLogRootRow& row,
                                                             PolyLogRootLimits limits = {}) noexcept
{
    if (!std::isfinite(row.omega)) {
        return PolyLogRootStatus::NoRoot;
    }
    if (!(row.evaluator_error <= limits.evaluator_error)) {
        return PolyLogRootStatus::EvaluatorUnverified;
    }
    if (row.upward_zeros != 1) {
        return PolyLogRootStatus::MultipleZeros;
    }
    if (!(row.width_over_omega <= limits.width_over_omega)) {
        return PolyLogRootStatus::StronglyDamped;
    }
    if (!(row.omega_over_plasma >= limits.omega_over_plasma)) {
        return PolyLogRootStatus::BelowPlasmaFrequency;
    }
    return PolyLogRootStatus::ChecksPassed;
}

/// Zero of Re ε returned by the extractor for PolyLog at one q, with its checks.
/// \p plasma_frequency is in electron reduced units, like ω.
[[nodiscard]] inline PolyLogRootRow diagnose_polylog_root(PlasmonPoleZetaInputs<> inputs,
                                                          double plasma_frequency,
                                                          PlasmonPolePolicy<> policy = {})
{
    inputs.pathway = ResponsePathway::PolyLogRPA;
    const auto epsilon = [&inputs](double omega) -> std::complex<double> {
        return PlasmonPoleExtractor::evaluate_epsilon_scalar(inputs, Frequency<>{omega});
    };

    PolyLogRootRow row;
    row.s_parameter = evaluate_coupling_shape_factor(inputs.regime, inputs.weight_params)
                          .value_or(std::numeric_limits<double>::quiet_NaN());
    row.upward_zeros = PlasmonPoleExtractor::bracket_upward_zeros(
                           PlasmonPoleExtractor::bohm_gross_frequency(
                               inputs.q, inputs.tau, inputs.wigner_seitz_radius),
                           epsilon,
                           policy.bracket)
                           .size();

    const auto root = PlasmonPoleExtractor::extract(inputs, policy);
    if (!root) {
        return row;
    }
    const double omega = root->omega_raw();
    row.omega = omega;
    row.im_epsilon = root->landau_damping;
    row.omega_over_plasma = omega / plasma_frequency;

    const double h = 1.0e-5 * omega;
    const double slope = (epsilon(omega + h).real() - epsilon(omega - h).real()) / (2.0 * h);
    row.width_over_omega = std::abs(row.im_epsilon / slope) / omega;

    if (row.s_parameter <= constants::zeta_weight_f_floor) {
        row.evaluator_error = 0.0;  // closed form 1 − z, Li_s is not evaluated
    } else {
        const std::complex<double> z =
            inputs.bare_potential *
            as_complex(evaluate_lindhard(inputs.q, Frequency<>{omega}, inputs.tau, inputs.gamma));
        const auto value = evaluate_complex_polylog(row.s_parameter, z);
        const auto reference = evaluate_polylog_reference(row.s_parameter, z);
        if (value && reference) {
            row.evaluator_error = std::abs(*value - *reference) / std::abs(*reference);
        }
    }
    row.status = classify_polylog_root(row);
    return row;
}

}  // namespace mosaiq
