/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1InteractionOnSmoke
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/InteractionSmoke.hpp"
#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <type_traits>

namespace {

using mosaiq::lindhard::phase1::fe_ion_mass_ratio;
using mosaiq::lindhard::phase1::lindhard_jellium_dual_used;
using mosaiq::lindhard::phase1::physics_sc_claimed;
using mosaiq::lindhard::phase1::production_ion_mass_ratio;
using mosaiq::lindhard::phase1::require_smoke_log_firewall;
using mosaiq::lindhard::phase1::run_interaction_on_smoke;
using mosaiq::lindhard::phase1::smoke_charge_coupling;
using mosaiq::lindhard::phase1::smoke_spin_coupling;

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

    // evaluate_lindhard keeps its four-argument signature.
    using LindhardFn = mosaiq::LindhardResult<double> (*)(
        mosaiq::WaveVector<double>,
        mosaiq::Frequency<double>,
        mosaiq::ReducedTemperature<double>,
        mosaiq::ReducedChemicalPotential<double>);
    static_assert(std::is_same_v<decltype(static_cast<LindhardFn>(
                                    mosaiq::evaluate_lindhard<double>)),
                                LindhardFn>);

    require(mosaiq::ion_mass_ratio == 1836.15267343, "production mass untouched");
    require(production_ion_mass_ratio == 1836.15267343, "Phase 1 records production mass");
    require(std::abs(fe_ion_mass_ratio - 1.0253994604769835e5) < 1.0e-6,
            "Phase 1 Fe mass ratio");
    require(fe_ion_mass_ratio > 1.025e5 && fe_ion_mass_ratio < 1.026e5,
            "M_Fe/m_e ≈ 1.0254e5");

    const auto off0 = run_interaction_on_smoke(0.0, 0.0);
    const auto off_pol = run_interaction_on_smoke(0.05, 0.0);
    std::cout << off0.log_line << '\n' << off_pol.log_line << '\n';
    require_smoke_log_firewall(off0.log_line);
    require_smoke_log_firewall(off_pol.log_line);

    require(off0.W_norm == 0.0, "lambda=0 W=0");
    require(off0.Sigma_norm == 0.0, "lambda=0 Sigma=0");
    require(off0.G_minus_G0_norm == 0.0, "lambda=0 G=G0");
    require(off_pol.W_norm == 0.0, "polarized lambda=0 W=0");
    require(off_pol.Sigma_norm == 0.0, "polarized lambda=0 Sigma=0");
    require(off_pol.G_minus_G0_norm == 0.0, "polarized lambda=0 G=G0");
    require(std::abs(off0.fe.k_f_majority() - off0.fe.k_f_minority()) < 1.0e-14,
            "zeta=0 Fermi surfaces coincide");
    require(off_pol.fe.k_f_majority() > off_pol.fe.k_f_minority(),
            "zeta=0.05 splits majority/minority k_F");
    require(off0.fe.ion_mass_ratio_fe == fe_ion_mass_ratio, "D_pp uses Fe mass");
    require(off0.fe.ion_mass_ratio_fe != mosaiq::ion_mass_ratio,
            "Fe mass is not hydrogen 1836");
    require(lindhard_jellium_dual_used == 0, "dual_used=0");
    require(physics_sc_claimed == false, "physics_sc_claimed=false at lambda=0");
    require(off0.stamp.physics_sc_claimed() == false, "stamp physics_sc_claimed false");

    const auto on_quarter = run_interaction_on_smoke(0.0, 0.25);
    const auto on_full = run_interaction_on_smoke(0.05, 1.0);
    std::cout << on_quarter.log_line << '\n' << on_full.log_line << '\n';
    require_smoke_log_firewall(on_quarter.log_line);
    require_smoke_log_firewall(on_full.log_line);

    require(on_quarter.W_norm > off0.W_norm, "lambda>0 increases ||W||");
    require(on_full.W_norm > on_quarter.W_norm, "lambda=1 ||W|| above lambda=0.25");
    require(std::abs(on_quarter.charge_scale - 0.25 * smoke_charge_coupling) < 1.0e-15,
            "charge scale is lambda * v");
    require(std::abs(on_quarter.spin_scale - 0.25 * smoke_spin_coupling) < 1.0e-15,
            "spin scale is lambda * I");
    require(std::abs(smoke_charge_coupling - smoke_spin_coupling) > 0.0,
            "charge and spin couplings stay separate");
    require(on_quarter.stamp.alpha() == 0.35, "SK baseline alpha=0.35");
    require(on_full.stamp.physics_sc_claimed() == false, "lambda>0 physics_sc_claimed false");
    require(on_full.log_line.find("PHYSICS PASS") == std::string::npos,
            "interaction log has no PHYSICS PASS");

    bool saw_P = false;
    bool saw_W = false;
    bool saw_Mix = false;
    for (const auto& stage : on_full.stage_ledger) {
        saw_P = saw_P || stage == "P";
        saw_W = saw_W || stage == "W";
        saw_Mix = saw_Mix || stage == "Mix";
    }
    require(saw_P && saw_W && saw_Mix, "stage ledger records P, W, Mix");

    std::cout << "Phase1InteractionOnSmoke PASS physics_sc_claimed=0\n";
    return 0;
}
