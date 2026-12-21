/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1ChannelIsolation
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "engine/StructureFactor.hpp"
#include "engine/TransverseSpin.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/KbeBoundary.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"
#include "mosaiq/lindhard/phase1/SpinChannelMap.hpp"
#include "physics/Constants.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {

using mosaiq::lindhard::phase1::FeJelliumState;
using mosaiq::lindhard::phase1::KbeBoundaryKind;
using mosaiq::lindhard::phase1::evaluate_phase1_transverse_channel;
using mosaiq::lindhard::phase1::hodge_bcc_fe_rs_seed;
using mosaiq::lindhard::phase1::invoke_kbe_stepper;
using mosaiq::lindhard::phase1::make_fe_jellium_state;
using mosaiq::lindhard::phase1::make_phase1_field;
using mosaiq::lindhard::phase1::make_twotime_contour_marker;
using mosaiq::lindhard::phase1::transverse_path_invokes_charge_rpa;
using mosaiq::evaluate_transverse_bare_static;
using mosaiq::make_transverse_spin_state;
using mosaiq::number_density_from_rs;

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
    bool norb8_rejected = false;
    try {
        (void)make_phase1_field(8);
    } catch (const std::invalid_argument&) {
        norb8_rejected = true;
    }
    require(norb8_rejected, "norb==8 field construction rejected");

    const auto ok_field = make_phase1_field(1);
    require(ok_field.norb == 1, "norb=1 field accepted");

    bool twotime_rejected = false;
    try {
        invoke_kbe_stepper(make_twotime_contour_marker());
    } catch (const std::invalid_argument&) {
        twotime_rejected = true;
    }
    require(twotime_rejected, "TwoTimeContour stepper rejected");
    require(make_twotime_contour_marker().kind == KbeBoundaryKind::TwoTimeContour,
            "TwoTimeContour remains a type-only marker");

    require(!transverse_path_invokes_charge_rpa(),
            "transverse path does not invoke charge RPA helpers");

    const double n = number_density_from_rs(hodge_bcc_fe_rs_seed);
    const FeJelliumState fe = make_fe_jellium_state(n, 0.05, 0.0);
    const double k_from_rs =
        mosaiq::constants::fermi_wavevector_from_rs(hodge_bcc_fe_rs_seed);
    require(std::abs(fe.k_f_majority() -
                     FeJelliumState::fermi_wavevector_from_spin_density(
                         fe.n_majority())) < 1.0e-14,
            "k_F majority comes from spin density");
    require(std::abs(fe.k_f_minority() -
                     FeJelliumState::fermi_wavevector_from_spin_density(
                         fe.n_minority())) < 1.0e-14,
            "k_F minority comes from spin density");
    require(std::abs(fe.k_f_majority() - fe.k_f_minority()) > 1.0e-8,
            "polarized k_F majority and minority stay split");
    require(std::abs(fe.k_f_majority() - k_from_rs) > 1.0e-8,
            "fermi_wavevector_from_rs is not used as k_F majority");
    require(std::abs(fe.k_f_minority() - k_from_rs) > 1.0e-8,
            "fermi_wavevector_from_rs is not used as k_F minority");
    constexpr double Delta = 0.10;
    constexpr double q_abs = 0.20;
    const auto phase1_chi =
        evaluate_phase1_transverse_channel(fe, q_abs, Delta);
    const auto stage3 = make_transverse_spin_state(
        fe.n_majority(), fe.n_minority(), Delta, 0.0);
    const auto expected = evaluate_transverse_bare_static(stage3, q_abs);
    require(std::abs(phase1_chi.real() - expected.real()) < 1.0e-14,
            "transverse channel matches Stage 3 bubble");
    require(std::abs(phase1_chi.imag() - expected.imag()) < 1.0e-14,
            "transverse channel imaginary part");

    std::cout << "Phase1ChannelIsolation PASS physics_sc_claimed=0\n";
    return 0;
}
