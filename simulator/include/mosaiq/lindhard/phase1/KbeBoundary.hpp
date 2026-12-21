/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 KBE boundary marker
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * SteadyQOmega is the Phase 1 production boundary.
 * TwoTimeContour is a type-only marker; the stepper is disallowed.
 * No Wigner–Moyal time axis. No KbeStepper time advance.
 * ========================================================================== */

#pragma once

#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

enum class KbeBoundaryKind {
    SteadyQOmega,
    TwoTimeContour,
};

/// Boundary marker. Owns no time-stepper and no Wigner–Moyal axis.
struct KbeBoundary {
    KbeBoundaryKind kind{KbeBoundaryKind::SteadyQOmega};
    bool connected{false};

    [[nodiscard]] constexpr bool is_production() const noexcept
    {
        return kind == KbeBoundaryKind::SteadyQOmega;
    }

    [[nodiscard]] constexpr bool stepper_allowed() const noexcept
    {
        return false;
    }
};

[[nodiscard]] inline constexpr KbeBoundary make_steady_qomega_boundary() noexcept
{
    return KbeBoundary{KbeBoundaryKind::SteadyQOmega, true};
}

/// TwoTimeContour is retained as an unconnected entry type only.
[[nodiscard]] inline constexpr KbeBoundary make_twotime_contour_marker() noexcept
{
    return KbeBoundary{KbeBoundaryKind::TwoTimeContour, false};
}

inline void require_steady_qomega(const KbeBoundary& boundary)
{
    if (boundary.kind != KbeBoundaryKind::SteadyQOmega) {
        throw std::invalid_argument(
            "Phase 1 Hedin loop runs only on SteadyQOmega");
    }
}

/// Explicit Phase 1 ban: no TwoTimeContour stepper, no time advance.
inline void forbid_twotime_stepper(const KbeBoundary& boundary)
{
    if (boundary.kind == KbeBoundaryKind::TwoTimeContour ||
        !boundary.stepper_allowed()) {
        if (boundary.kind == KbeBoundaryKind::TwoTimeContour) {
            throw std::invalid_argument(
                "Phase 1 disallows the TwoTimeContour stepper");
        }
    }
}

inline void invoke_kbe_stepper(const KbeBoundary& boundary)
{
    if (boundary.kind == KbeBoundaryKind::TwoTimeContour) {
        throw std::invalid_argument(
            "Phase 1 disallows the TwoTimeContour stepper");
    }
    throw std::invalid_argument(
        "Phase 1 has no KBE time stepper on SteadyQOmega either");
}

}  // namespace mosaiq::lindhard::phase1
