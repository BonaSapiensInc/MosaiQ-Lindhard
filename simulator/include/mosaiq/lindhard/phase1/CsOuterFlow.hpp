/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — stage-3 outer Callan-Symanzik flow step
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 *   d_ell Gamma_c = beta_c,  c in {ee, e-ph, ph-ph}
 * Same beta functions and Euler update as apply_cs_rg_one_step, with a
 * selectable step. The electron window advances by d_ell_e and the
 * ion/phonon window by d_ell_e * dual_omega. Cross-feedback stays off.
 * claim: plausibility_only.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/CsRgDressing.hpp"

#include <cmath>
#include <complex>
#include <stdexcept>

namespace mosaiq::lindhard::phase1::csflow {

struct FlowVertices {
    double ee{0.0};
    double ep{0.0};
    double phph{0.0};
};

/// Drivers taken from the closed octagon at the current ell.
struct FlowDrivers {
    double W{0.0};
    double D{0.0};
    double Pi{0.0};
    double GG{0.0};  ///< integrated dressed pair in units of the DOS
};

struct FlowStep {
    FlowVertices before{}, beta{}, after{};
    FlowDrivers drivers{};
    double d_ell_e{0.0};
    double d_ell_ph{0.0};
    double q{0.0};  ///< absolute (q, W) slice on which the drivers were taken
    double W{0.0};
};

[[nodiscard]] inline CsRgLocalDrivers to_local(const FlowVertices& v, const FlowDrivers& d)
{
    CsRgLocalDrivers l;
    l.W = d.W;
    l.D = d.D;
    l.Pi = d.Pi;
    // The local betas read the product G_k G_k_plus_q.
    l.G_k = d.GG;
    l.G_k_plus_q = 1.0;
    l.Gamma_ee = v.ee;
    l.Gamma_ep = v.ep;
    l.Gamma_phph = v.phph;
    return l;
}

[[nodiscard]] inline FlowStep advance(const FlowVertices& v, const FlowDrivers& d,
                                      double d_ell_e, double ion_mass)
{
    if (!(d_ell_e > 0.0) || !std::isfinite(d_ell_e)) {
        throw std::invalid_argument("CS flow: step must be positive");
    }
    const CsRgLocalDrivers l = to_local(v, d);
    FlowStep s;
    s.before = v;
    s.drivers = d;
    s.d_ell_e = d_ell_e;
    s.d_ell_ph = d_ell_e * cs_dual_omega_from_fe_mass(ion_mass);
    s.beta = {cs_beta_ee(l).real(), cs_beta_eph(l).real(), cs_beta_phph(l).real()};
    s.after = {v.ee + s.d_ell_e * s.beta.ee, v.ep + s.d_ell_ph * s.beta.ep,
               v.phph + s.d_ell_ph * s.beta.phph};
    for (const double x : {s.after.ee, s.after.ep, s.after.phph}) {
        if (!(x > 0.0) || !std::isfinite(x)) {
            throw std::runtime_error("CS flow: vertex left the positive finite range");
        }
    }
    return s;
}

/// Same Euler step on a fixed (q, W) slice. The drivers are the real parts
/// of W_el, D_full, Pi and GG closed at that slice.
[[nodiscard]] inline FlowStep advance_on_slice(const FlowVertices& v, const FlowDrivers& d,
                                               double d_ell_e, double ion_mass, double q,
                                               double W)
{
    if (!(q > 0.0) || !(W >= 0.0) || !std::isfinite(q) || !std::isfinite(W)) {
        throw std::invalid_argument("CS flow: invalid (q, W) slice");
    }
    for (const double x : {d.W, d.D, d.Pi, d.GG}) {
        if (!std::isfinite(x)) {
            throw std::runtime_error("CS flow: non-finite driver");
        }
    }
    FlowStep s = advance(v, d, d_ell_e, ion_mass);
    s.q = q;
    s.W = W;
    return s;
}

}  // namespace mosaiq::lindhard::phase1::csflow
