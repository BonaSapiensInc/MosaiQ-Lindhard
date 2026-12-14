/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "engine/StructureFactor.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {

using mosaiq::OmegaBoundMode;
using mosaiq::PlasmaContext;
using mosaiq::ResponsePathway;
using mosaiq::build_plasma_context;
using mosaiq::integrate_static_structure_factor;

int g_failed = 0;

void expect(bool cond, const char* name)
{
    if (cond) {
        std::cout << "[PASS] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << '\n';
        ++g_failed;
    }
}

}  // namespace

int main()
{
    PlasmaContext plasma{};
    // Moderate coupling / temperature so kinematic ω̄_max(q) exceeds a low cut.
    expect(build_plasma_context(/*rs=*/1.0, /*T_kelvin=*/31177.5, plasma),
           "build_plasma_context");

    constexpr double q = 2.0;
    constexpr double omega_min = 0.01;
    constexpr double omega_step = 0.05;

    const auto s_low = integrate_static_structure_factor(
        q, plasma, omega_min, /*omega_cut=*/3.0, omega_step, ResponsePathway::ZetaRPA,
        OmegaBoundMode::HardCeiling);
    const auto s_high = integrate_static_structure_factor(
        q, plasma, omega_min, /*omega_cut=*/30.0, omega_step, ResponsePathway::ZetaRPA,
        OmegaBoundMode::HardCeiling);

    expect(std::isfinite(s_low.S_ee) && std::isfinite(s_high.S_ee), "S_ee_finite");
    expect(s_high.S_ee > s_low.S_ee + 1.0e-8, "wider_cut_recovers_more_S_ee");
    expect(s_low.S_ee > 0.0 && s_high.S_ee > 0.0, "S_ee_positive");

    // Legacy floor mode at omega_max=30 must remain finite (unchanged path).
    const auto s_legacy = integrate_static_structure_factor(
        q, plasma, omega_min, 30.0, omega_step, ResponsePathway::ZetaRPA,
        OmegaBoundMode::FloorThenKinematic);
    expect(std::isfinite(s_legacy.S_ee), "legacy_floor_finite");

    std::cout << "S_ee(cut=3)=" << s_low.S_ee << "  S_ee(cut=30)=" << s_high.S_ee
              << "  S_ee(legacy)=" << s_legacy.S_ee << '\n';
    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
