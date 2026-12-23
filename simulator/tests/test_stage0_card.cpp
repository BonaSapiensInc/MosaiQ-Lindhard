/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Stage 0 numerical gates. These asserts fail when a wrong object is
 * accepted as the unpolarized card. They do not retune the kernel.
 * ========================================================================== */

#include "core/SincQuadrature.hpp"
#include "engine/Lindhard.hpp"
#include "mosaiq_lindhard/CausalPrimitives.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <iostream>

namespace {

using mosaiq::Frequency;
using mosaiq::GvLindhardSincArgs;
using mosaiq::ReducedChemicalPotential;
using mosaiq::ReducedTemperature;
using mosaiq::SincQuadrature;
using mosaiq::WaveVector;
using mosaiq::imaginary_lindhard;
using mosaiq::real_lindhard_kk;

constexpr double kPi = mosaiq::constants::pi;

[[nodiscard]] double fermi_log(double s, double gamma, double tau)
{
    const double arg = (gamma - s * s) / tau;
    if (arg >= 0.0) {
        return arg + std::log1p(std::exp(-std::min(arg, 700.0)));
    }
    return std::log1p(std::exp(arg));
}

/// Manuscript kernel (1/π) P∫ f(s)/(s−x) ds, with the constant term removed
/// so the integrand is [f(s)−f(x)]/(s−x).
[[nodiscard]] double manuscript_hilbert(const std::function<double(double)>& func,
                                        double x,
                                        double window,
                                        int intervals)
{
    const double span = 2.0 * window;
    const double step = span / static_cast<double>(intervals);
    const double fx = func(x);
    const double derivative =
        (func(x + step) - func(x - step)) / (2.0 * step);
    double acc = 0.0;
    for (int i = 0; i <= intervals; ++i) {
        const double s = -window + static_cast<double>(i) * step;
        const double den = s - x;
        const double weight = (i == 0 || i == intervals) ? 0.5 : 1.0;
        const double term =
            (std::abs(den) < 0.5 * step) ? derivative : (func(s) - fx) / den;
        acc += weight * term;
    }
    // ∫_{-W}^{W} ds/(s−x) = ln|(W−x)/(W+x)| is not zero for x ≠ 0.
    const double endpoint =
        std::log(std::abs(window - x) / std::abs(window + x));
    return (acc * step + fx * endpoint) / kPi;
}

[[nodiscard]] double production_step(int half_nodes)
{
    return std::sqrt(mosaiq::constants::sinc_strip_factor * kPi /
                     static_cast<double>(half_nodes));
}

[[nodiscard]] double sinc_of_im(double q, double omega, double tau, double gamma,
                                int half_nodes)
{
    const double step = production_step(half_nodes);
    const auto im = [=](double w) {
        return imaginary_lindhard(WaveVector<>{q},
                                  Frequency<>{w},
                                  ReducedTemperature<>{tau},
                                  ReducedChemicalPotential<>{gamma});
    };
    return mosaiq::lindhard::sinc_hilbert_transform(im, omega, step, half_nodes);
}

[[nodiscard]] double cold_re(double q, double omega, double gamma)
{
    return real_lindhard_kk(WaveVector<>{q},
                            Frequency<>{omega},
                            ReducedTemperature<>{0.0},
                            ReducedChemicalPotential<>{gamma});
}

void require(bool cond, const char* label)
{
    if (!cond) {
        std::cerr << "FAIL " << label << '\n';
        std::exit(1);
    }
    std::cout << "pass " << label << '\n';
}

}  // namespace

int main()
{
    std::cout << std::scientific;

    // Calibrator: (1/π) P∫ [1/(1+s²)]/(s−x) ds at x=1.
    const auto lorentz = [](double s) { return 1.0 / (1.0 + s * s); };
    const double h_lorentz = manuscript_hilbert(lorentz, 1.0, 2000.0, 2000000);
    const double lorentz_minus = -1.0 / 2.0;
    const double lorentz_plus = 1.0 / 2.0;
    std::cout << "calibrator H[1/(1+s^2)](1) = " << h_lorentz
              << "  target -1/2 = " << lorentz_minus
              << "  +1/2 = " << lorentz_plus << '\n';
    const double sinc_lorentz = mosaiq::lindhard::sinc_hilbert_transform(
        lorentz, 1.0, 0.02, 10000);
    std::cout << "sinc_hilbert[1/(1+s^2)](1) h=0.02 N=10000 = " << sinc_lorentz
              << "  delta(+1/2) = " << (sinc_lorentz - lorentz_plus)
              << "  delta(-1/2) = " << (sinc_lorentz - lorentz_minus) << '\n';

    constexpr double q_ref = 1.0;
    constexpr double w0 = 0.0;
    const double re0 = cold_re(q_ref, w0, 1.0);
    const double sinc128 = sinc_of_im(q_ref, w0, 0.0, 1.0, 128);
    const double sinc1024 = sinc_of_im(q_ref, w0, 0.0, 1.0, 1024);
    const double minus_four_re = -4.0 * re0;
    std::cout << "q=1 w=0 cold Re = " << re0 << '\n';
    std::cout << "sinc(Im) N=128 = " << sinc128
              << "  delta(-4 Re) = " << (sinc128 - minus_four_re) << '\n';
    std::cout << "sinc(Im) N=1024 = " << sinc1024
              << "  delta(-4 Re) = " << (sinc1024 - minus_four_re) << '\n';

    const auto im_tau0 = [](double w) {
        return imaginary_lindhard(WaveVector<>{1.0},
                                  Frequency<>{w},
                                  ReducedTemperature<>{0.0},
                                  ReducedChemicalPotential<>{1.0});
    };
    const double h_im = manuscript_hilbert(im_tau0, 0.0, 8.0, 400000);
    std::cout << "H[production Im](0) = " << h_im
              << "  4*cold Re = " << (4.0 * re0)
              << "  delta = " << (h_im - 4.0 * re0) << '\n';

    require(std::abs(re0 + 0.9119796082505411) < 1.0e-9, "cold Re at q=1, w=0");
    require(std::abs(sinc1024 - re0) > 1.0, "sinc(Im) N=1024 is not cold Re");
    require(std::abs(sinc128 - re0) > 1.0, "sinc(Im) N=128 is not cold Re");
    require(std::abs(sinc1024 - minus_four_re) < 2.0e-2,
            "sinc(Im) N=1024 tracks -4 * cold Re");
    require(std::abs(sinc128 - minus_four_re) < 8.0e-2,
            "sinc(Im) N=128 tracks -4 * cold Re within 0.08");
    require(std::abs(h_im - 4.0 * re0) < 2.0e-3,
            "manuscript kernel of production Im is 4 * cold Re");

    const double re_small = cold_re(0.05, 0.0, 1.0);
    const double sinc_small = sinc_of_im(0.05, 0.0, 0.0, 1.0, 1024);
    const double sinc_small_128 = sinc_of_im(0.05, 0.0, 0.0, 1.0, 128);
    std::cout << "q=0.05 w=0 cold Re = " << re_small
              << "  sinc N=1024 = " << sinc_small
              << "  sinc N=128 = " << sinc_small_128 << '\n';
    std::cout << "step N=128 = " << production_step(128)
              << "  step N=1024 = " << production_step(1024)
              << "  q(q+2) = " << (0.05 * 2.05) << '\n';
    require(std::abs(sinc_small) < 1.0e-12, "sinc sum is 0 at q=0.05, N=1024");
    require(std::abs(sinc_small_128) < 1.0e-12, "sinc sum is 0 at q=0.05, N=128");
    require(std::abs(re_small + 1.0) < 1.0e-3, "cold Re at q=0.05 is near -1");
    require(std::abs(sinc_small + 1.0) > 0.5, "that 0 is not the static -1");

    // Production Im versus manuscript (πτ)/(4q) (L− − L+) at τ=0, ω=0.5.
    const double im_engine = imaginary_lindhard(
        WaveVector<>{1.0}, Frequency<>{0.5}, ReducedTemperature<>{0.0},
        ReducedChemicalPotential<>{1.0});
    const auto step_g = [](double xi) {
        const double g = 1.0 - xi * xi;
        return g > 0.0 ? g : 0.0;
    };
    const double xi_m = 0.5 * ((0.5 / 1.0) - 1.0);
    const double xi_p = 0.5 * ((0.5 / 1.0) + 1.0);
    const double im_manuscript =
        (kPi / (4.0 * 1.0)) * (step_g(xi_m) - step_g(xi_p));
    std::cout << "Im engine = " << im_engine
              << "  Im manuscript (πτ)/(4q) = " << im_manuscript
              << "  ratio = " << (im_engine / im_manuscript) << '\n';
    require(std::abs(im_engine / im_manuscript + 4.0) < 1.0e-12,
            "production Im / manuscript Im = -4");

    // Finite-τ frequency Hilbert of production Im, then production Re and the historical
    // N=128 ξ-sum versus an independent principal-value integral of L.
    constexpr double tau_legacy = 0.05;
    const auto im_warm = [=](double w) {
        return imaginary_lindhard(WaveVector<>{1.0},
                                  Frequency<>{w},
                                  ReducedTemperature<>{tau_legacy},
                                  ReducedChemicalPotential<>{1.0});
    };
    const double h_im_warm = manuscript_hilbert(im_warm, 0.0, 20.0, 400000);
    const double re_warm_q1 = real_lindhard_kk(
        WaveVector<>{1.0}, Frequency<>{0.0}, ReducedTemperature<>{tau_legacy},
        ReducedChemicalPotential<>{1.0});
    std::cout << "tau=0.05 q=1 w=0  H[Im] = " << h_im_warm
              << "  production Re = " << re_warm_q1
              << "  H[Im]/4 = " << (h_im_warm / 4.0)
              << "  delta(H/4 - production) = " << (h_im_warm / 4.0 - re_warm_q1)
              << '\n';

    require(std::abs(h_im_warm / 4.0 - re_warm_q1) < 1.0e-10,
            "production Re at tau=0.05 is H[production Im]/4");

    const auto log_l = [=](double s) { return fermi_log(s, 1.0, tau_legacy); };
    const double xi_small = 0.5 * 0.02;
    const double h_plus = manuscript_hilbert(log_l, xi_small, 8.0, 400000);
    const double h_minus = manuscript_hilbert(log_l, -xi_small, 8.0, 400000);
    const double h_plus_fine = manuscript_hilbert(log_l, xi_small, 8.0, 800000);
    const double h_minus_fine = manuscript_hilbert(log_l, -xi_small, 8.0, 800000);
    const double manuscript_re_small =
        (kPi * tau_legacy) / (4.0 * 0.02) * (h_minus - h_plus);
    const double manuscript_re_fine =
        (kPi * tau_legacy) / (4.0 * 0.02) * (h_minus_fine - h_plus_fine);
    const double sinc_l_minus = mosaiq::lindhard::sinc_hilbert_transform(
        log_l, -xi_small, production_step(128), 128);
    const double sinc_l_plus = mosaiq::lindhard::sinc_hilbert_transform(
        log_l, xi_small, production_step(128), 128);
    const double sinc_re_small =
        (sinc_l_minus - sinc_l_plus) * (kPi * tau_legacy) / (4.0 * 0.02);
    const auto sinc_re_at = [&](int nodes) {
        const double step = production_step(nodes);
        const double sm = mosaiq::lindhard::sinc_hilbert_transform(
            log_l, -xi_small, step, nodes);
        const double sp = mosaiq::lindhard::sinc_hilbert_transform(
            log_l, xi_small, step, nodes);
        return (sm - sp) * (kPi * tau_legacy) / (4.0 * 0.02);
    };
    const double sinc_re_1024 = sinc_re_at(1024);
    const double sinc_re_4096 = sinc_re_at(4096);
    constexpr double h_resolved = 2.0e-3;
    const int nodes_resolved = static_cast<int>(std::ceil(8.0 / h_resolved));
    const double sinc_re_resolved = [&] {
        const double sm = mosaiq::lindhard::sinc_hilbert_transform(
            log_l, -xi_small, h_resolved, nodes_resolved);
        const double sp = mosaiq::lindhard::sinc_hilbert_transform(
            log_l, xi_small, h_resolved, nodes_resolved);
        return (sm - sp) * (kPi * tau_legacy) / (4.0 * 0.02);
    }();
    const double production_small = real_lindhard_kk(
        WaveVector<>{0.02}, Frequency<>{0.0}, ReducedTemperature<>{tau_legacy},
        ReducedChemicalPotential<>{1.0});
    const double cold_small_q = cold_re(0.02, 0.0, 1.0);
    // The former production value is the N=128 sum of L. It stays here as a recorded value.
    const double legacy_small = sinc_re_small;
    const double pv_fine =
        (kPi * tau_legacy) / (4.0 * 0.02) * (h_minus_fine - h_plus_fine);
    std::cout << "tau=0.05 q=0.02 w=0 production Re = " << production_small
              << "  legacy N=128 Re = " << legacy_small << '\n';
    std::cout << "independent (πτ)/(4q) (H[L]-) = " << manuscript_re_small
              << "  fine-grid = " << manuscript_re_fine
              << "  delta(legacy - independent) = "
              << (legacy_small - manuscript_re_small) << '\n';
    std::cout << "delta(production + independent) = "
              << (production_small + pv_fine)
              << "  delta(production - legacy) = " << (production_small - legacy_small)
              << '\n';
    std::cout << "sinc_hilbert(L) rebuilt Re N=1024 = " << sinc_re_1024
              << "  N=4096 = " << sinc_re_4096 << '\n';
    std::cout << "H[L](xi+) = " << h_plus
              << "  H[L](xi-) = " << h_minus
              << "  sum = " << (h_plus + h_minus) << '\n';
    const double sinc_resolved_plus = mosaiq::lindhard::sinc_hilbert_transform(
        log_l, xi_small, h_resolved, nodes_resolved);
    const double sinc_resolved_minus = mosaiq::lindhard::sinc_hilbert_transform(
        log_l, -xi_small, h_resolved, nodes_resolved);
    std::cout << "sinc(L) h=0.002 at xi+ = " << sinc_resolved_plus
              << "  at xi- = " << sinc_resolved_minus
              << "  sinc(xi+)+H(xi+) = " << (sinc_resolved_plus + h_plus)
              << '\n';
    const auto gauss = [](double s) { return std::exp(-s * s); };
    const double h_gauss = manuscript_hilbert(gauss, 0.5, 12.0, 400000);
    const double sinc_gauss =
        mosaiq::lindhard::sinc_hilbert_transform(gauss, 0.5, 0.01, 2000);
    const double sinc_l_fine = mosaiq::lindhard::sinc_hilbert_transform(
        log_l, xi_small, 5.0e-4, 8000);
    std::cout << "H[exp(-s^2)](0.5) = " << h_gauss
              << "  sinc = " << sinc_gauss
              << "  sinc+H = " << (sinc_gauss + h_gauss) << '\n';
    std::cout << "sinc(L) h=5e-4 at xi+ = " << sinc_l_fine
              << "  delta(sinc_fine - sinc_0.002) = "
              << (sinc_l_fine - sinc_resolved_plus) << '\n';
    std::cout << "sinc_hilbert(L) rebuilt Re h=0.002 = " << sinc_re_resolved
              << "  delta(resolved + independent) = "
              << (sinc_re_resolved + manuscript_re_small) << '\n';
    std::cout << "cold Re q=0.02 = " << cold_small_q
              << "  delta(legacy - cold) = " << (legacy_small - cold_small_q)
              << '\n';
    require(std::abs(legacy_small + 0.978325) < 2.0e-4,
            "legacy sum at tau=0.05, q=0.02 is -0.978325");
    require(std::abs(legacy_small - cold_small_q) > 1.0e-2,
            "that legacy sum is not the cold -1");
    require(std::abs(manuscript_re_fine - manuscript_re_small) < 1.0e-4,
            "independent PV of L is stable under grid refinement");
    require(std::abs(production_small + pv_fine) < 1.0e-8,
            "production Re is minus the independent PV of L");
    require(std::abs(production_small - legacy_small) > 1.0e-2,
            "production Re is no longer the N=128 sinc sum of L");
    require(std::abs(production_small - cold_small_q) > 1.0e-4 &&
                std::abs(production_small - cold_small_q) < 2.0e-3,
            "production thermal shift at tau=0.05, q=0.02 is about 1.04e-3");
    require(std::abs(legacy_small - manuscript_re_small) > 1.0,
            "legacy Re is not the independent (πτ)/(4q) Delta H[L]");
    require(std::abs(sinc_re_resolved + manuscript_re_small) < 5.0e-3,
            "h=0.002 sinc rebuild equals minus the independent PV");
    require(std::abs(h_lorentz - lorentz_minus) < 1.0e-8,
            "manuscript-kernel calibrator equals -x/(1+x^2) at x=1");
    require(std::abs(sinc_lorentz - lorentz_plus) < 1.0e-6,
            "sinc_hilbert of 1/(1+s^2) at x=1 equals +1/2");

    // γ ≠ 1, ω=0, q→0 of the cold closed form.
    for (double gamma : {0.25, 0.5, 1.5, 2.0}) {
        const double at_1 = cold_re(1.0, 0.0, gamma);
        const double at_small = cold_re(1.0e-4, 0.0, gamma);
        std::cout << "gamma=" << gamma << " cold Re(q=1) = " << at_1
                  << "  cold Re(q=1e-4) = " << at_small << '\n';
        require(std::isfinite(at_small), "gamma != 1 static sample is finite");
        require(std::abs(at_small + std::sqrt(gamma)) < 1.0e-6,
                "cold q->0 static value is -sqrt(gamma)");
    }
    require(std::abs(cold_re(1.0e-4, 0.0, 1.0) + 1.0) < 1.0e-6,
            "gamma=1, q=1e-4 cold Re is -1");

    // GV real part versus cold and warm production real parts. |Re|<10 is not this check.
    SincQuadrature<> gv;
    const auto gv_at = [&](double q, double omega, double tau, double gamma) {
        return gv.evaluate_gv_real_lindhard(GvLindhardSincArgs<>{
            WaveVector<>{q},
            Frequency<>{omega},
            ReducedTemperature<>{tau},
            ReducedChemicalPotential<>{gamma},
        });
    };
    const double gv_warm = gv_at(1.0, 0.5, 0.05, 1.0);
    const double kk_warm = real_lindhard_kk(
        WaveVector<>{1.0}, Frequency<>{0.5}, ReducedTemperature<>{0.05},
        ReducedChemicalPotential<>{1.0});
    const double gv_cold = gv_at(1.0, 0.5, 1.0e-4, 1.0);
    const double kk_cold = real_lindhard_kk(
        WaveVector<>{1.0}, Frequency<>{0.5}, ReducedTemperature<>{1.0e-4},
        ReducedChemicalPotential<>{1.0});
    std::cout << "GV Re tau=0.05 w=0.5 = " << gv_warm
              << "  production KK = " << kk_warm
              << "  delta = " << (gv_warm - kk_warm) << '\n';
    std::cout << "GV Re tau=1e-4 w=0.5 = " << gv_cold
              << "  cold KK = " << kk_cold
              << "  delta = " << (gv_cold - kk_cold) << '\n';
    require(std::isfinite(gv_warm) && std::isfinite(kk_warm),
            "GV and production KK are finite at tau=0.05");
    require(std::abs(gv_warm - kk_warm) > 1.0e-3,
            "GV Re and production KK differ by more than 1e-3 at the reference point");
    require(std::abs(gv_warm) < 10.0 && gv_warm < 0.0 && kk_warm < 0.0,
            "both negative and |GV|<10 does not imply equality");

    std::cout << "Stage 0 card numerical gates passed.\n";
    return 0;
}
