/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "engine/StructureFactor.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <numbers>
#include <utility>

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
    constexpr double omega_step = 0.05;

    const auto s_low = integrate_static_structure_factor(
        q, plasma, /*omega_cut=*/3.0, omega_step, ResponsePathway::ZetaRPA,
        OmegaBoundMode::HardCeiling);
    const auto s_high = integrate_static_structure_factor(
        q, plasma, /*omega_cut=*/30.0, omega_step, ResponsePathway::ZetaRPA,
        OmegaBoundMode::HardCeiling);

    expect(std::isfinite(s_low.S_ee) && std::isfinite(s_high.S_ee), "S_ee_finite");
    expect(s_high.S_ee > s_low.S_ee + 1.0e-8, "wider_cut_recovers_more_S_ee");
    expect(s_low.S_ee > 0.0 && s_high.S_ee > 0.0, "S_ee_positive");

    // Floor mode at omega_max=30 must remain finite.
    const auto s_legacy = integrate_static_structure_factor(
        q, plasma, 30.0, omega_step, ResponsePathway::ZetaRPA,
        OmegaBoundMode::FloorThenKinematic);
    expect(std::isfinite(s_legacy.S_ee), "legacy_floor_finite");

    // The cut is symmetric: compare with a direct sum over both signs of ω, |ω| <= cut. The
    // reference evaluates ω < 0 itself and shares no quadrature with production.
    const auto direct = [&](double cut, double sign) {
        constexpr int intervals = 20000;
        constexpr double omega_low = 1.0e-9;
        const double step = std::log(cut / omega_low) / intervals;
        const double mass_ratio = plasma.electron.E_F / plasma.ion.E_F;
        const double normalization = 3.0 / (2.0 * std::numbers::pi);
        mosaiq::StaticStructureFactor sum{};
        for (int i = 0; i <= intervals; ++i) {
            const double omega = omega_low * std::exp(step * i);
            const double weight =
                normalization * omega * step * ((i == 0 || i == intervals) ? 0.5 : 1.0);
            const auto s = mosaiq::evaluate_dynamic_sample(q, sign * omega, plasma,
                                                           ResponsePathway::ZetaRPA);
            sum.S_ee += weight * s.S_ee;
            sum.S_ii += weight * s.S_ii * mass_ratio;
            sum.S_ei += weight * s.S_ei * std::sqrt(mass_ratio);
        }
        return sum;
    };
    // Set before the first run.
    constexpr double tolerance_symmetric_cut = 1.0e-6;
    for (const auto& [cut, value] : {std::pair{3.0, s_low}, {30.0, s_high}}) {
        const auto up = direct(cut, 1.0);
        const auto down = direct(cut, -1.0);
        std::cout << "cut=" << cut << "  S_ee=" << value.S_ee << "  S_ii=" << value.S_ii
                  << "  S_ei=" << value.S_ei << "  omega<0 part: ee=" << down.S_ee
                  << " ii=" << down.S_ii << " ei=" << down.S_ei << "  difference: "
                  << value.S_ee - up.S_ee - down.S_ee << ' ' << value.S_ii - up.S_ii - down.S_ii
                  << ' ' << value.S_ei - up.S_ei - down.S_ei << '\n';
        expect(std::abs(value.S_ee - up.S_ee - down.S_ee) < tolerance_symmetric_cut,
               "S_ee_covers_both_signs_up_to_cut");
        expect(std::abs(value.S_ii - up.S_ii - down.S_ii) < tolerance_symmetric_cut,
               "S_ii_covers_both_signs_up_to_cut");
        expect(std::abs(value.S_ei - up.S_ei - down.S_ei) < tolerance_symmetric_cut,
               "S_ei_covers_both_signs_up_to_cut");
    }

    std::cout << "S_ee(cut=3)=" << s_low.S_ee << "  S_ee(cut=30)=" << s_high.S_ee
              << "  S_ee(legacy)=" << s_legacy.S_ee << '\n';
    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
