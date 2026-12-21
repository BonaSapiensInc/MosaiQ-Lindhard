/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 header smoke translation unit
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Compiled only when MOSAIQ_LINDHARD_BUILD_PHASE1=ON.
 * Instantiates the M1 header contracts. Does not claim PHYSICS / SC.
 * Not registered as a CTest; the production suite remains the existing 25.
 * ========================================================================== */

#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/DxEqC.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/HedinKernelView.hpp"
#include "mosaiq/lindhard/phase1/HedinLoop.hpp"
#include "mosaiq/lindhard/phase1/HedinParquetSmoke.hpp"
#include "mosaiq/lindhard/phase1/KbeBoundary.hpp"
#include "mosaiq/lindhard/phase1/ParquetContinuum.hpp"
#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "mosaiq/lindhard/phase1/KkPrecision.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"
#include "mosaiq/lindhard/phase1/TriadSpan.hpp"

#include <array>
#include <complex>
#include <cstddef>
#include <span>

namespace mosaiq::lindhard::phase1 {

int phase1_header_smoke()
{
    require_phase1_norb(phase1_default_norb);
    require_phase1_boundary(phase1_production_boundary);
    require_twotime_stepper_disallowed(KbeBoundaryKind::SteadyQOmega);

    const KbeBoundary steady = make_steady_qomega_boundary();
    require_steady_qomega(steady);

    const auto stamp = ConvergenceStamp::make_hedin_sk_baseline(0.0, 0.0);
    stamp.require_firewall();
    const auto smoke = ConvergenceStamp::make_smoke_outer_parquet(0.0);
    smoke.require_firewall();
    const auto nonclaim = ConvergenceStamp::make_physics_sc_nonclaim();
    nonclaim.require_firewall();

    std::array<std::complex<double>, 1> r{};
    std::array<std::complex<double>, 1> a{};
    std::array<std::complex<double>, 1> k{};
    const auto triad = make_triad_span<const std::complex<double>>(
        std::span<const std::complex<double>>{r},
        std::span<const std::complex<double>>{a},
        std::span<const std::complex<double>>{k},
        1,
        1);
    const auto kernel = make_hedin_kernel_view(
        triad, triad, triad, triad, SpinChannel::Majority, 0.0);
    (void)kernel.slot(HedinSlot::P);
    HedinLoopOptions hedin_opts{};
    ParquetContinuumOptions parquet_opts{};
    (void)hedin_opts.alpha;
    (void)parquet_opts.lambda;

    const FeJelliumState fe = make_fe_jellium_state(0.1, 0.0, 0.0);
    (void)fe.k_f_majority();

    PrecisionRequest request{};
    require_no_auto_promote(request);
    UnpackedFP256 unpacked{};
    unpacked.limbs[0] = 1;  // LSB limb
    const DowncastAudit audit =
        audit_downcast_fp256_to_fp64(unpacked, 0.0);
    (void)audit;

    const std::array<std::complex<double>, 1> D{
        std::complex<double>{2.0, 0.0}};
    const std::array<std::complex<double>, 1> C{
        std::complex<double>{4.0, 0.0}};
    std::array<std::complex<double>, 1> X{};
    const DxEqCSolveResult solved = solve_dx_eq_c<std::complex<double>>(
        D, 1, C, 1, X, 0.0, DxEqCRail::Plain);
    (void)solved.residual.r_dx;

    return (physics_sc_claimed || lindhard_jellium_dual_used != 0) ? 1 : 0;
}

}  // namespace mosaiq::lindhard::phase1
