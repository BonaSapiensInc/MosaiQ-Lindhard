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
#include "core/SincQuadrature.hpp"
#include "engine/Lindhard.hpp"
#include "physics/Constants.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {

using namespace mosaiq;

WaveVector<> reference_q{1.0};
Frequency<> reference_omega{0.5};
ReducedTemperature<> reference_tau{0.05};
ReducedChemicalPotential<> reference_gamma{1.0};

/// Independent Re χ at τ > 0: thermal average of the closed T = 0 form over chemical
/// potential, ∫ Re χ₀(μ) sech²((μ−γ)/2τ)/(4τ) dμ. It shares no quadrature with production.
[[nodiscard]] double thermal_average_re(double q, double omega, double tau, double gamma)
{
    constexpr int intervals = 80000;
    constexpr double extent = 40.0;
    const double step = 2.0 * extent / intervals;
    double sum = 0.0;
    double weight_sum = 0.0;
    for (int i = 0; i <= intervals; ++i) {
        const double t = -extent + step * i;
        const double sech = 1.0 / std::cosh(0.5 * t);
        const double weight = 0.25 * sech * sech;
        weight_sum += weight;
        sum += weight * real_lindhard_kk(WaveVector<>{q},
                                         Frequency<>{omega},
                                         ReducedTemperature<>{0.0},
                                         ReducedChemicalPotential<>{gamma + tau * t});
    }
    return sum / weight_sum;
}

/// Verbatim legacy `get_KKrealLindhard` loop (N = 128). Historical value, not a target.
double reference_legacy_kk_real(double q, double omega, double tau, double gamma)
{
    constexpr long half_nodes = static_cast<long>(constants::default_kk_sinc_nodes);
    const double h = std::sqrt(constants::sinc_strip_factor * constants::pi / static_cast<double>(half_nodes));
    const double pi_over_h = constants::pi / h;

    const double xi_n = ((omega / q) - q) / 2.0;
    const double xi_p = ((omega / q) + q) / 2.0;

    double cpv_n = 0.0;
    double cpv_p = 0.0;
    for (long k = -half_nodes; k <= half_nodes; ++k) {
        const double kh = static_cast<double>(k) * h;
        const double arg4exp = (gamma - kh * kh) / tau;
        const double f_kh = std::log(1.0 + std::exp(arg4exp));

        const double delta_n = xi_n - kh;
        if (std::abs(delta_n) > 1.0e-13) {
            cpv_n += f_kh * ((1.0 - std::cos(pi_over_h * delta_n)) / (pi_over_h * delta_n));
        }

        const double delta_p = xi_p - kh;
        if (std::abs(delta_p) > 1.0e-13) {
            cpv_p += f_kh * ((1.0 - std::cos(pi_over_h * delta_p)) / (pi_over_h * delta_p));
        }
    }

    return (cpv_n - cpv_p) * (constants::pi * tau) / (4.0 * q);
}

void test_imaginary_lindhard_finite()
{
    const double imag = imaginary_lindhard(
        reference_q, reference_omega, reference_tau, reference_gamma);

    assert(std::isfinite(imag));
    assert(!std::isnan(imag));
    assert(!std::isinf(imag));
    assert(imag < 0.0);
    assert(std::abs(imag) < 10.0);

    std::cout << "Im χ^L (GV, q=1, w=0.5, tau=0.05, gamma=1) = " << imag << '\n';
}

void test_evaluate_lindhard_bundle()
{
    const LindhardResult<> chi = evaluate_lindhard(
        reference_q, reference_omega, reference_tau, reference_gamma);

    assert(std::isfinite(chi.real()));
    assert(std::isfinite(chi.imag()));
    assert(chi.imag() < 0.0);
    assert(chi.real() == real_lindhard_kk(
               reference_q, reference_omega, reference_tau, reference_gamma));
    assert(chi.imag() == imaginary_lindhard(
               reference_q, reference_omega, reference_tau, reference_gamma));

    std::cout << "Re χ^L (KK) = " << chi.real() << ", Im χ^L (GV) = " << chi.imag() << '\n';
}

void test_kk_vs_gv_real_isomorphism()
{
    const double real_kk = real_lindhard_kk(
        reference_q, reference_omega, reference_tau, reference_gamma);

    SincQuadrature<> gv_quadrature;
    const double real_gv = gv_quadrature.evaluate_gv_real_lindhard(GvLindhardSincArgs<>{
        reference_q,
        reference_omega,
        reference_tau,
        reference_gamma,
    });

    const double legacy_kk = reference_legacy_kk_real(
        reference_q.raw(),
        reference_omega.raw(),
        reference_tau.raw(),
        reference_gamma.raw());

    assert(std::isfinite(real_kk));
    assert(std::isfinite(real_gv));
    assert(std::isfinite(legacy_kk));

    std::cout << "Re χ^L (KK pipeline) = " << real_kk << '\n';
    std::cout << "Re χ^L (GV direct, Phase 1) = " << real_gv << '\n';
    std::cout << "Re χ^L (legacy KK loop) = " << legacy_kk << '\n';

    // Production must match an independent value. It used to be compared with the legacy
    // loop, which is itself wrong here by about 0.028.
    const double independent = thermal_average_re(
        reference_q.raw(), reference_omega.raw(), reference_tau.raw(), reference_gamma.raw());
    const double delta_kk = std::abs(real_kk - independent);
    std::cout << "Re χ^L (thermal average of T=0) = " << independent << '\n';
    std::cout << "|Δ Re| (KK pipeline vs thermal average) = " << delta_kk << '\n';
    std::cout << "|Δ Re| (legacy KK vs thermal average) = " << std::abs(legacy_kk - independent)
              << '\n';
    assert(delta_kk < 1.0e-8);
    assert(std::abs(legacy_kk - independent) > 1.0e-2);

    // Cross-route guardrail at the stable reference point (canonical KK vs grand-canonical GV).
    assert(real_kk < 0.0);
    assert(real_gv < 0.0);
    assert(std::abs(real_kk) < 10.0);
    assert(std::abs(real_gv) < 10.0);

    const double delta_cross = std::abs(real_kk - real_gv);
    std::cout << "|Δ Re| (KK vs GV direct) = " << delta_cross << " (distinct legacy routes)\n";
}

void test_singularity_excision_extreme_cold()
{
    // Below 100 K (and down to 0.01 K-class τ) the real part must stay finite.
    const WaveVector<> q{1.0};
    const Frequency<> omega{0.5};
    const ReducedChemicalPotential<> gamma{1.0};

    for (double tau_raw : {1.0e-2, 1.0e-4, 1.0e-6, 1.0e-8, 1.0e-12, 1.0e-20, 0.0}) {
        const LindhardResult<> chi = evaluate_lindhard(
            q, omega, ReducedTemperature<>{tau_raw}, gamma);
        assert(std::isfinite(chi.real()));
        assert(std::isfinite(chi.imag()));
        assert(!std::isnan(chi.real()));
        assert(!std::isnan(chi.imag()));
    }

    const LindhardResult<> chi_t0 =
        evaluate_lindhard(q, omega, ReducedTemperature<>{0.0}, gamma);
    const LindhardResult<> chi_cold =
        evaluate_lindhard(q, omega, ReducedTemperature<>{1.0e-12}, gamma);
    assert(std::abs(chi_cold.real() - chi_t0.real()) < 1.0e-8);
    assert(std::abs(chi_cold.imag() - chi_t0.imag()) < 1.0e-8);

    std::cout << "Singularity excision extreme-cold Re = " << chi_cold.real()
              << ", Im = " << chi_cold.imag() << '\n';
}

}  // namespace

int main()
{
    test_imaginary_lindhard_finite();
    test_evaluate_lindhard_bundle();
    test_kk_vs_gv_real_isomorphism();
    test_singularity_excision_extreme_cold();

    std::cout << "All Lindhard tests passed.\n";
    return 0;
}
