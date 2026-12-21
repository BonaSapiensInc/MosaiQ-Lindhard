/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 port guards
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Compile-time / constexpr locks for the lindhard/phase1 track.
 * Design contracts: docs/spin_polarization/phase1_port/governance_lock.md
 * Public bridge <mosaiq_lindhard/...> is not modified by this header.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/KbeBoundary.hpp"

#include <cstddef>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

/// AUTH-K1 lock. Dual-Res / jellium dual use stays off.
inline constexpr int lindhard_jellium_dual_used = 0;

/// Phase 1 never claims self-consistent physics closure.
inline constexpr bool physics_sc_claimed = false;
inline constexpr bool parquet_sc_claimed = false;
inline constexpr bool a5_sc_complete = false;

/// Continuum default: one orbital per channel. Spin is a field split, not norb=2.
inline constexpr std::size_t phase1_default_norb = 1;

/// AE Device Outer dimension. Porting this loop is forbidden.
inline constexpr std::size_t forbidden_device_outer_norb = 26;
inline constexpr std::size_t forbidden_device_outer_super = 676;

/// Compile-time rejection of the norb==8 lock-in.
template<std::size_t Norb>
struct Phase1Norb {
    static_assert(Norb != 8, "Phase 1 forbids a norb==8 lock-in");
    static_assert(Norb != forbidden_device_outer_norb,
                  "Phase 1 forbids the 676 Device Outer norb=26 lock-in");
    static constexpr std::size_t value = Norb;
};

inline constexpr Phase1Norb<phase1_default_norb> phase1_channel_norb{};

/// Runtime companion of the norb==8 / 676 guards.
inline void require_phase1_norb(std::size_t norb)
{
    if (norb == 8) {
        throw std::invalid_argument("Phase 1 forbids norb==8");
    }
    if (norb == forbidden_device_outer_norb) {
        throw std::invalid_argument("Phase 1 forbids Device Outer norb=26");
    }
}

/// SteadyQOmega is the only Phase 1 production boundary.
inline constexpr KbeBoundaryKind phase1_production_boundary =
    KbeBoundaryKind::SteadyQOmega;

inline void require_phase1_boundary(KbeBoundaryKind kind)
{
    if (kind != KbeBoundaryKind::SteadyQOmega) {
        throw std::invalid_argument(
            "Phase 1 production boundary is SteadyQOmega");
    }
}

/// Marker guard: TwoTimeContour may exist as a type; stepper is disallowed.
inline void require_twotime_stepper_disallowed(KbeBoundaryKind kind)
{
    if (kind == KbeBoundaryKind::TwoTimeContour) {
        throw std::invalid_argument(
            "Phase 1 disallows the TwoTimeContour stepper");
    }
}

static_assert(lindhard_jellium_dual_used == 0);
static_assert(physics_sc_claimed == false);
static_assert(phase1_default_norb != 8);
static_assert(phase1_production_boundary == KbeBoundaryKind::SteadyQOmega);

}  // namespace mosaiq::lindhard::phase1
