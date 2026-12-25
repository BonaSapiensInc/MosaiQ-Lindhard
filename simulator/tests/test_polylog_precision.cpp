/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

/// Precision of Li_s against the independent z = 1 expansion, plus τ = 0 and Im checks.

#include "core/ComplexPolylogarithm.hpp"
#include "engine/Lindhard.hpp"
#include "engine/PolyLogRPA.hpp"
#include "engine/RPA.hpp"

#include <cassert>
#include <cmath>
#include <complex>
#include <iomanip>
#include <iostream>

namespace {

using namespace mosaiq;

struct Sample {
    double s;
    std::complex<double> z;
};

}  // namespace

int main()
{
    const Sample samples[] = {
        {0.058, {-3.0, 0.5}},
        {0.754, {4.0, 0.01}},
        {1.5336, {6.0, 0.02}},
        {2.4577, {0.9, -0.8}},
        {0.5, {0.5, 0.0}},
        {1.5336, {1.2, 0.05}},
        {0.058, {2.0, 0.01}},
        {0.754, {4.0, -0.01}},
        {1.2, {-1.5, 0.25}},
    };

    double max_abs = 0.0;
    double max_rel = 0.0;
    std::size_t compared = 0;
    std::cout << std::scientific << std::setprecision(6);

    for (const Sample& sample : samples) {
        const auto value = evaluate_complex_polylog(sample.s, sample.z);
        const auto reference = evaluate_polylog_reference(sample.s, sample.z);
        assert(value.has_value());
        assert(reference.has_value());
        const double abs_err = std::abs(*value - *reference);
        const double rel_err = abs_err / std::max(std::abs(*reference), 1.0e-300);
        max_abs = std::max(max_abs, abs_err);
        max_rel = std::max(max_rel, rel_err);
        ++compared;
        std::cout << "Li_s sample abs=" << abs_err << " rel=" << rel_err << '\n';
        assert(rel_err < 1.0e-6);
    }

    // Real z inside the disk: Im Li_s must vanish.
    const auto real_disk = evaluate_complex_polylog(2.0, {0.5, 0.0});
    assert(real_disk.has_value());
    const double im_real_disk = std::abs(real_disk->imag());
    std::cout << "Im Li_2(0.5) abs=" << im_real_disk << '\n';
    assert(im_real_disk < 1.0e-14);

    // Complex z: Im part against the independent reference.
    const auto complex_value = evaluate_complex_polylog(2.4577, {0.9, -0.8});
    const auto complex_reference = evaluate_polylog_reference(2.4577, {0.9, -0.8});
    assert(complex_value.has_value() && complex_reference.has_value());
    const double im_abs = std::abs(complex_value->imag() - complex_reference->imag());
    std::cout << "Im Li_s complex abs=" << im_abs << '\n';
    assert(im_abs < 1.0e-12);

    // τ = 0 PolyLog-RPA stays finite. Production evaluate_lindhard keeps its 4-argument signature.
    const LindhardResult<> chi_tau0 = evaluate_lindhard(
        WaveVector<>{0.7},
        Frequency<>{0.4},
        ReducedTemperature<>{0.0},
        ReducedChemicalPotential<>{1.0});
    assert(std::isfinite(chi_tau0.real()) && std::isfinite(chi_tau0.imag()));
    PolyLogRpaInputs<> tau0_inputs{
        .q = WaveVector<>{0.7},
        .omega = Frequency<>{0.4},
        .chi_lindhard = chi_tau0,
        .bare_potential = 0.8,
        .regime = {.rs = 1.0, .gamma_plasma = 20.0, .tau = 0.0},
    };
    const auto pl_tau0 = evaluate_polylog_rpa(tau0_inputs);
    assert(pl_tau0.has_value());
    assert(std::isfinite(pl_tau0->chi.real()) && std::isfinite(pl_tau0->chi.imag()));
    assert(std::isfinite(pl_tau0->epsilon.real()) && std::isfinite(pl_tau0->epsilon.imag()));
    std::cout << "tau=0 PolyLog finite OK. chi_L Im=" << chi_tau0.imag()
              << " chi_PL Im=" << pl_tau0->chi.imag() << '\n';

    std::cout << "compared=" << compared << " max_abs=" << max_abs << " max_rel=" << max_rel
              << '\n';
    std::cout << "PolyLog precision vs independent reference OK.\n";
    return 0;
}
