/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase1KkQuadratureSensitivity
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * 1. ion_fe 1 K -> 0 K: separates the fixed-gamma continuum change from sinc-grid
 *    error, from the tau=0.02 path switch, and from the 40 tau cut.
 * 2. Electron samples whose thermal residual nodes survive the cut, compared with
 *    a grid-independent reference. Survival is not treated as accuracy.
 * Audit only. Q-mu stays on HOLD.
 * ========================================================================== */

#include "engine/Lindhard.hpp"
#include "engine/StructureFactor.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/KkLadderAudit.hpp"
#include "mosaiq/lindhard/phase1/KkQuadratureSensitivity.hpp"
#include "physics/Constants.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace {

using namespace mosaiq::lindhard::phase1;

void require(bool cond, const char* label)
{
    if (!cond) {
        std::cerr << "FAIL " << label << '\n';
        std::exit(1);
    }
    std::cout << "pass " << label << '\n';
}

[[nodiscard]] double production_re(const KkSample& s)
{
    return mosaiq::evaluate_lindhard(mosaiq::WaveVector<double>{s.q_bar},
                                     mosaiq::Frequency<double>{s.omega_bar},
                                     mosaiq::ReducedTemperature<double>{s.tau},
                                     mosaiq::ReducedChemicalPotential<double>{s.gamma})
        .real();
}

/// The former production value: the frozen legacy Fp64 rung.
[[nodiscard]] double legacy_re(const KkSample& s)
{
    return evaluate_kk_on_rung(PrecisionRung::Fp64, s.q_bar, s.omega_bar, s.tau, s.gamma).re;
}

[[nodiscard]] double tau_at(KkSpecies species, double kelvin)
{
    const double n = mosaiq::number_density_from_rs(hodge_bcc_fe_rs_seed);
    return mosaiq::constants::temperature_kelvin_to_hartree(kelvin) /
           species_fermi_energy_hartree(species, n, kk_q_mu_zeta_default);
}

void ion_step()
{
    KkSample one;
    one.tau = tau_at(KkSpecies::IonFe, 1.0);
    KkSample zero = one;
    zero.tau = 0.0;
    const KkGrid grid = kk_production_grid();

    require(std::abs(kk_re_fd_only(one, grid) - legacy_re(one)) < 1.0e-14,
            "diagnostic fd_only sum reproduces the frozen legacy rung at ion 1 K");
    require(kk_re_excised(zero, grid) == production_re(zero),
            "diagnostic pole_only value reproduces production at 0 K");

    const double ref_one = kk_re_reference(one);
    const double ref_zero = kk_re_reference(zero);
    require(std::abs(ref_one - kk_re_reference(one, 3)) < 1.0e-13,
            "reference is self-converged at ion 1 K");
    require(std::abs(ref_zero - production_re(zero)) < 1.0e-12,
            "reference matches the analytic T=0 value");

    require(std::abs(production_re(one) - ref_one) < 1.0e-12,
            "production matches the reference at ion 1 K");

    // Step refinement at fixed extent, then extent changes at fixed step.
    std::cout << "ion_1K_error_vs_reference";
    double refined_error = 0.0;
    for (const long factor : {1L, 2L, 4L, 8L}) {
        refined_error = kk_re_fd_only(one, kk_refined_grid(factor)) - ref_one;
        std::cout << " h/" << factor << '=' << refined_error;
    }
    std::cout << '\n';
    require(std::abs(refined_error) < 1.0e-13,
            "refined sinc sum converges onto the independent reference");
    KkGrid half = grid;
    half.half_nodes /= 2;
    KkGrid twice = grid;
    twice.half_nodes *= 2;
    require(std::abs(kk_re_fd_only(one, half) - kk_re_fd_only(one, grid)) < 1.0e-14 &&
                std::abs(kk_re_fd_only(one, twice) - kk_re_fd_only(one, grid)) < 1.0e-14,
            "grid extent does not move the ion 1 K value");

    // The legacy fd_only Re path has no 40 tau cut. Vary it on the excised path.
    std::cout << "ion_1K_cut_shift_on_excised_path";
    const double excised = kk_re_excised(one, grid);
    double cut_shift_max = 0.0;
    for (const double cut : {20.0, 80.0, 1.0e6}) {
        KkGrid g = grid;
        g.cut_multiplier = cut;
        const double shift = kk_re_excised(one, g) - excised;
        cut_shift_max = std::max(cut_shift_max, std::abs(shift));
        std::cout << " cut" << cut << '=' << shift;
    }
    std::cout << '\n';
    require(cut_shift_max < 1.0e-9, "cut multiplier does not drive the ion step");

    const double step_legacy = legacy_re(zero) - legacy_re(one);
    const double step_production = production_re(zero) - production_re(one);
    const double step_reference = ref_zero - ref_one;
    std::cout << "ion_1K_to_0K step_production=" << step_production
              << " step_legacy=" << step_legacy << " step_reference=" << step_reference
              << " production_error=" << step_production - step_reference
              << " legacy_grid_error=" << step_legacy - step_reference << '\n';
    require(step_production < 0.0 && step_legacy < 0.0 && step_reference < 0.0,
            "reference shows the same downward step");
    require(std::abs(step_legacy - step_reference) < 1.0e-3 * std::abs(step_reference),
            "legacy grid error is below 0.1 percent of the ion step");
    require(std::abs(step_production - step_reference) < 1.0e-12,
            "production reproduces the reference ion step");

    KkSample four = one;
    four.tau = tau_at(KkSpecies::IonFe, 4.0);
    const double ref_rise = ref_one - kk_re_reference(four);
    require(ref_rise > 0.0 && step_reference < 0.0,
            "mono_hold reversal is present in the grid-independent reference");

    // The legacy path switch is a separate effect between the ladder's 1 K and 0 K rows.
    KkSample at = one;
    at.tau = kk_path_tau_threshold;
    const double fd = kk_re_fd_only(at, grid);
    const double ex = kk_re_excised(at, grid);
    const double ref = kk_re_reference(at);
    require(std::abs(fd - legacy_re(at)) < 1.0e-14, "tau=0.02 legacy rung is fd_only");
    KkSample below = at;
    below.tau = std::nextafter(kk_path_tau_threshold, 0.0);
    require(std::abs(ex - legacy_re(below)) < 1.0e-14,
            "just below tau=0.02 the legacy rung is the excised path");
    require(std::abs(production_re(at) - ref) < 1.0e-12 &&
                std::abs(production_re(below) - production_re(at)) < 1.0e-12,
            "production has no jump at tau=0.02");
    std::cout << "path_switch_tau0.02 T_ion_K="
              << kk_path_tau_threshold / tau_at(KkSpecies::IonFe, 1.0)
              << " jump_excised_minus_fd_only=" << ex - fd << " fd_only_error=" << fd - ref
              << " excised_error=" << ex - ref << '\n';
    require(std::abs(kk_re_reference(below) - ref) < 1.0e-13,
            "reference is continuous across the path switch");
    require(ex - fd > 8.0e-3 && ex - fd < 9.0e-3,
            "legacy path switch has the recorded discretization jump");
    const double fine_fd = kk_re_fd_only(at, kk_refined_grid(32)) - ref;
    const double fine_ex = kk_re_excised(at, kk_refined_grid(32)) - ref;
    std::cout << "path_switch_h/32 fd_only_error=" << fine_fd << " excised_error=" << fine_ex
              << '\n';
    require(std::abs(fine_ex - fine_fd) < 0.05 * (ex - fd),
            "step refinement removes the path-switch jump");

    // Off-ladder scan: the largest legacy and production errors between 1 K and 0 K.
    std::cout << "ion_offladder_scan";
    double worst = 0.0;
    double worst_production = 0.0;
    for (const double kelvin : {0.7, 0.5, 0.3, 0.2, 0.1, 0.05, 0.02}) {
        KkSample s = one;
        s.tau = tau_at(KkSpecies::IonFe, kelvin);
        const double reference = kk_re_reference(s);
        const double error = legacy_re(s) - reference;
        worst_production = std::max(worst_production, std::abs(production_re(s) - reference));
        worst = std::max(worst, std::abs(error));
        std::cout << " T" << kelvin << "K=" << error;
    }
    std::cout << " worst_production=" << worst_production << '\n';
    require(worst > 1.0e-3, "off-ladder legacy ion grid error is recorded, not hidden");
    require(worst_production < 1.0e-12, "production matches the reference off the ladder");
    std::cout << "ion_1K_to_0K classification=continuum_fixed_gamma"
                 " path_switch_classification=discretization\n";
}

void electron_survival()
{
    const KkGrid grid = kk_production_grid();
    const double tau80 = std::max(tau_at(KkSpecies::ElectronMajority, 80.0),
                                  tau_at(KkSpecies::ElectronMinority, 80.0));
    KkSample unit;
    unit.tau = tau80;
    double nearest = 1.0e300;
    for (long k = 0; k <= grid.half_nodes; ++k) {
        const double kh = static_cast<double>(k) * grid.step;
        nearest = std::min(nearest, std::abs(1.0 - kh * kh));
    }
    std::cout << "gamma1_nearest_node=" << nearest << " electron_40tau_max=" << 40.0 * tau80
              << '\n';
    require(kk_surviving_nodes(unit, grid) == 0,
            "gamma=1 has no surviving electron node at any ladder temperature");
    require(40.0 * tau80 < kk_omega_near_mu_halfwidth,
            "electron Im thermal terms lie inside the Q-mu blocked window");
    KkGrid uncut = grid;
    uncut.cut_multiplier = 1.0e300;
    require(kk_re_excised(unit, uncut) == legacy_re(unit),
            "removing the cut does not restore the gamma=1 thermal term");

    // Node positions depend on gamma only, so q and omega cannot create survivors.
    const double aligned = 4.0 * grid.step * grid.step;
    for (const double gamma : {aligned, 0.69}) {
        KkLadderConfig config;
        config.gamma = gamma;
        config.species = {KkSpecies::ElectronMajority, KkSpecies::ElectronMinority};
        const KkLadderAuditResult ladder = run_kk_precision_ladder(config);
        require(ladder.lines.size() == 42, "electron sample has 2x7x3 rows");
        bool cut_seen = false;
        for (const auto& line : ladder.lines) {
            std::cout << line.jsonl << '\n';
            require(kk_ladder_line_has_required_keys(line.jsonl), "electron row schema");
            require(line.allow_promote == 0 && line.physics_sc_claimed == 0 &&
                        line.rung == line.rung_request,
                    "electron row stays on its requested rung");
            require(!line.precision_hold.held, "electron row has no PRECISION_HOLD");
            if (line.T_kelvin == 0.0) {
                require(line.t0_delta == 0.0, "T=0 reference row");
                continue;
            }
            require(line.path_tag == PathTag::Mixed && line.residual_nodes_total == 514,
                    "electron row uses the residual path");
            KkSample s;
            s.gamma = gamma;
            s.tau = line.tau;
            require(line.residual_nodes_survived == 2 * kk_surviving_nodes(s, grid),
                    "logged survivors match the cut criterion on every rung");
            if (gamma == aligned) {
                require(line.residual_nodes_survived == 4 && line.t0_delta > 0.0,
                        "node-aligned electron row is not T=0-equivalent");
            }
            cut_seen = cut_seen || line.residual_nodes_survived == 0;
            if (line.rung != PrecisionRung::Fp64) {
                continue;
            }
            KkSample cold = s;
            cold.tau = 0.0;
            const double ref_shift = kk_re_reference(s) - kk_re_reference(cold);
            const double shift = legacy_re(s) - legacy_re(cold);
            const double production_shift = production_re(s) - production_re(cold);
            std::cout << "electron_thermal species=" << kk_species_name(line.species)
                      << " gamma=" << gamma << " T=" << line.T_kelvin
                      << " survived=" << line.residual_nodes_survived
                      << " legacy_shift=" << shift
                      << " production_shift=" << production_shift << " reference_shift=" << ref_shift
                      << " ratio=" << shift / ref_shift << '\n';
            if (line.T_kelvin == 80.0) {
                require(std::abs(ref_shift - (kk_re_reference(s, 3) -
                                              kk_re_reference(cold, 3))) <
                            1.0e-3 * std::abs(ref_shift),
                        "electron reference shift is converged at 80 K");
            }
            require(std::abs(production_shift - ref_shift) < 1.0e-12,
                    "production electron thermal shift matches the reference");
            if (gamma == aligned && line.T_kelvin >= 10.0) {
                require(shift > 100.0 * ref_shift,
                        "surviving legacy nodes overstate the thermal shift");
            }
        }
        require(gamma == aligned ? !cut_seen : cut_seen,
                "detuned sample crosses the cut as T falls; aligned sample does not");
    }

    // gamma=1: does refining the grid recover the 80 K majority shift?
    KkSample warm;
    warm.tau = tau_at(KkSpecies::ElectronMajority, 80.0);
    KkSample cold = warm;
    cold.tau = 0.0;
    const double reference = kk_re_reference(warm) - kk_re_reference(cold);
    std::cout << "electron_gamma1_80K reference_shift=" << reference;
    double fine_error = 0.0;
    for (const long factor : {1L, 16L, 256L, 4096L}) {
        const KkGrid g = kk_refined_grid(factor);
        const double shift = kk_re_excised(warm, g) - kk_re_excised(cold, g);
        fine_error = std::abs(shift - reference);
        std::cout << " h/" << factor << '=' << shift;
    }
    std::cout << '\n';
    require(fine_error < 0.05 * reference,
            "gamma=1 thermal shift is recovered only by grid refinement");
}

}  // namespace

int main()
{
    std::cout << std::scientific << std::setprecision(10);
    ion_step();
    electron_survival();
    std::cout << "Phase1KkQuadratureSensitivity RUNNER_OK q_mu_full_ladder=HOLD"
                 " allow_promote=0 physics_sc_claimed=0\n";
    return 0;
}
