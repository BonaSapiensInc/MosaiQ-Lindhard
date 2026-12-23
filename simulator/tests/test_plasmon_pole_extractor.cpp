/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

#include "core/Concepts.hpp"
#include "engine/PlasmonPoleExtractor.hpp"
#include "engine/StructureFactor.hpp"
#include "physics/ChemicalPotential.hpp"
#include "physics/Constants.hpp"

#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>

namespace {

using namespace mosaiq;

inline constexpr double ion_mass_ratio = 1836.15267343;

[[nodiscard]] double number_density_from_rs(double rs) noexcept
{
    return 3.0 / (4.0 * constants::pi * rs * rs * rs);
}

[[nodiscard]] double fermi_energy_from_kf(double k_f, double mass) noexcept
{
    return k_f * k_f / (2.0 * mass);
}

[[nodiscard]] double reduced_temperature_from_kelvin(double T_kelvin, double E_F) noexcept
{
    return constants::temperature_kelvin_to_hartree(T_kelvin) / E_F;
}

[[nodiscard]] bool build_inputs(double rs,
                                double T_kelvin,
                                double q,
                                PlasmonPoleInputs<>& out) noexcept
{
    const double density = number_density_from_rs(rs);
    const double k_f = constants::fermi_wavevector_from_rs(rs);

    const double E_F_e = fermi_energy_from_kf(k_f, constants::electron_mass_amu);
    const double E_F_i = fermi_energy_from_kf(k_f, ion_mass_ratio);

    const auto gamma_e = find_chemical_potential(ChemicalPotentialInputs<>{
        ReducedTemperature<>{reduced_temperature_from_kelvin(T_kelvin, E_F_e)},
        Density<>{density},
        WaveVector<>{k_f},
    });
    const auto gamma_i = find_chemical_potential(ChemicalPotentialInputs<>{
        ReducedTemperature<>{reduced_temperature_from_kelvin(T_kelvin, E_F_i)},
        Density<>{density},
        WaveVector<>{k_f},
    });

    if (!gamma_e || !gamma_i) {
        return false;
    }

    PlasmaContext plasma{};
    plasma.n = density;
    plasma.electron.k_f = k_f;
    plasma.electron.E_F = E_F_e;
    plasma.ion.E_F = E_F_i;

    out = PlasmonPoleInputs<>{
        .q = WaveVector<>{q},
        .electron = PlasmonSpeciesParams<>{
            .tau = ReducedTemperature<>{reduced_temperature_from_kelvin(T_kelvin, E_F_e)},
            .gamma = *gamma_e,
            .fermi_energy = E_F_e,
            .mass = constants::electron_mass_amu,
        },
        .ion = PlasmonSpeciesParams<>{
            .tau = ReducedTemperature<>{reduced_temperature_from_kelvin(T_kelvin, E_F_i)},
            .gamma = *gamma_i,
            .fermi_energy = E_F_i,
            .mass = ion_mass_ratio,
        },
        .potentials = reduced_coulomb_potentials(q, plasma),
        .wigner_seitz_radius = rs,
    };
    return true;
}

void test_bohm_gross_positive()
{
    const double rs = 2.0;
    const double tau = 0.05;
    const double q = 0.5;

    const double omega_bg =
        PlasmonPoleExtractor::bohm_gross_frequency(WaveVector<>{q}, ReducedTemperature<>{tau}, rs);

    assert(std::isfinite(omega_bg));
    assert(omega_bg > 0.0);
    std::cout << "Bohm–Gross estimate at q=" << q << ": omega_BG=" << omega_bg << '\n';
}

void test_brent_on_known_root()
{
    const auto linear = [](double x) noexcept { return x - 1.25; };
    const auto root = brent_root(linear, 0.5, 2.0);
    assert(root.has_value());
    assert(std::abs(*root - 1.25) < 1.0e-10);
    std::cout << "Brent verified on linear function: root=" << *root << '\n';

    // The iterate reaches the root to within the tolerance while the far end of the bracket
    // stays put. A minimum step away from that end never closes the bracket.
    const auto steep = [](double x) noexcept { return 20.0 * std::atan(9.0 * (1.0 - x)); };
    const auto closed = brent_root(steep, 0.8, 1.5);
    assert(closed.has_value());
    assert(std::abs(*closed - 1.0) < 1.0e-11);
    std::cout << "Brent closes a one-sided bracket: root=" << *closed << '\n';
}

void test_plasmon_extraction()
{
    const double rs = 2.0;
    const double T_kelvin = 10000.0;
    const double q = 0.5;

    PlasmonPoleInputs<> inputs{};
    assert(build_inputs(rs, T_kelvin, q, inputs));

    const auto state = PlasmonPoleExtractor::extract(inputs);
    assert(state.has_value());

    const double omega_p = state->omega_raw();
    const double re_at_pole =
        PlasmonPoleExtractor::evaluate_epsilon(inputs, state->omega_p).real();

    assert(std::isfinite(omega_p));
    assert(std::isfinite(state->landau_damping));
    assert(std::abs(re_at_pole) < 1.0e-8);

    std::cout << "Plasmon pole at q=" << q << ": omega_p=" << omega_p
              << "  Im(eps)=" << state->landau_damping
              << "  Re(eps)=" << re_at_pole << '\n';
}

/// The branch at three densities, against a downward scan that shares no code with the extractor.
void test_weakly_damped_branch()
{
    // Set before the first run.
    constexpr double tolerance_root = 1.0e-9;
    constexpr double scan_top = 6.0;
    constexpr double scan_step = 0.005;

    for (const double rs : {1.0, 2.0, 5.0}) {
        double previous = 0.0;
        double q_last = 0.0;
        for (int i = 1; i <= 40; ++i) {
            const double q = 0.05 * i;
            PlasmonPoleInputs<> inputs{};
            assert(build_inputs(rs, 10000.0, q, inputs));
            const auto real_part = [&](double omega) {
                return PlasmonPoleExtractor::evaluate_epsilon(inputs, Frequency<>{omega}).real();
            };

            double highest = 0.0;
            for (double high = scan_top; high > 0.5; high -= scan_step) {
                double low = high - scan_step;
                if (real_part(low) < 0.0) {
                    double top = high;
                    for (int k = 0; k < 60; ++k) {
                        const double mid = 0.5 * (low + top);
                        (real_part(mid) < 0.0 ? low : top) = mid;
                    }
                    highest = 0.5 * (low + top);
                    break;
                }
            }

            const auto state = PlasmonPoleExtractor::extract(inputs);
            assert(highest == 0.0 || state.has_value());
            if (!state) {
                continue;
            }
            const double omega = state->omega_raw();
            assert(highest == 0.0 || std::abs(omega - highest) < tolerance_root);
            assert(std::abs(real_part(omega)) < 1.0e-8);
            // One branch: it rises with q and does not come back once it has ended.
            assert(omega > previous);
            assert(i == 1 || q - q_last < 0.051);
            previous = omega;
            q_last = q;
        }
        assert(q_last > 0.0 && q_last < 2.0);
        std::cout << "Plasmon branch at r_s=" << rs << ": last q=" << q_last
                  << "  omega_p=" << previous << '\n';
    }
}

/// Selection rule alone, on ε with known zeros. RPA has one upward zero in the electron range, so
/// no plasma state above can test the ranking.
void test_selection_rule()
{
    constexpr double tolerance_root = 1.0e-9;  // Set before the first run
    // Upward zeros at 1 and 2, a downward one at 1.5.
    const auto select = [](double im_at_1, double im_at_2) {
        const auto epsilon = [=](double omega) {
            return std::complex<double>{(omega - 1.0) * (omega - 1.5) * (omega - 2.0),
                                        im_at_1 + (im_at_2 - im_at_1) * (omega - 1.0)};
        };
        const auto state = PlasmonPoleExtractor::weakly_damped_zero(WaveVector<>{0.5}, 1.3, epsilon);
        assert(state.has_value());
        return state->omega_raw();
    };
    assert(std::abs(select(0.01, 0.1) - 1.0) < tolerance_root);
    assert(std::abs(select(0.1, 0.01) - 2.0) < tolerance_root);
    assert(std::abs(select(0.0, 0.0) - 2.0) < tolerance_root);

    // A pair of zeros much closer together than the scan nodes, as where the plasmon ends.
    const auto narrow = [](double omega) {
        const double x = (omega - 1.0) / 1.0e-3;
        return std::complex<double>{1.0 - 1.1 / (1.0 + x * x), 0.0};
    };
    const auto state = PlasmonPoleExtractor::weakly_damped_zero(WaveVector<>{0.5}, 1.3, narrow);
    assert(state.has_value());
    assert(std::abs(state->omega_raw() - (1.0 + 1.0e-3 * std::sqrt(0.1))) < tolerance_root);
    std::cout << "Selection rule verified on known zeros.\n";
}

/// An ion mode survives after the plasmon has ended. It has the smaller |Im ε|, but it is not
/// the plasmon, so nothing is returned.
void test_ion_mode_is_not_returned()
{
    PlasmonPoleInputs<> inputs{};
    assert(build_inputs(1.0, 10000.0, 1.0, inputs));
    const auto real_part = [&](double omega) {
        return PlasmonPoleExtractor::evaluate_epsilon(inputs, Frequency<>{omega}).real();
    };
    assert(real_part(0.015) < 0.0 && real_part(0.025) > 0.0);
    assert(!PlasmonPoleExtractor::extract(inputs).has_value());
    std::cout << "Ion mode at r_s=1, q=1 is not returned as a plasmon.\n";
}

}  // namespace

int main()
{
    test_bohm_gross_positive();
    test_brent_on_known_root();
    test_plasmon_extraction();
    test_weakly_damped_branch();
    test_ion_mode_is_not_returned();
    test_selection_rule();
    std::cout << "PlasmonPoleExtractor tests passed.\n";
    return 0;
}
