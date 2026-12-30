/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 SK Hedin baseline loop
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Short alpha=0.35 Mix loop on spin-polarized Fe jellium.
 * CS is tree_level_stub. WT projection is diagnostic only. Migdal K_ep=0.
 * Mix residual is recorded. r_schur stays n/a. physics_sc_claimed=false.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/ConvergenceStamp.hpp"
#include "mosaiq/lindhard/phase1/CsRgDressing.hpp"
#include "mosaiq/lindhard/phase1/FeJelliumState.hpp"
#include "mosaiq/lindhard/phase1/ParquetContinuum.hpp"
#include "mosaiq/lindhard/phase1/ParquetVertexKernel.hpp"
#include "mosaiq/lindhard/phase1/InteractionSmoke.hpp"
#include "mosaiq/lindhard/phase1/PrecisionRung.hpp"
#include "mosaiq/lindhard/phase1/VertexEquation.hpp"
#include "mosaiq/lindhard/phase1/VertexIntegralEquation.hpp"
#include "mosaiq/lindhard/phase1/VertexDynamicKernel.hpp"
#include "mosaiq/lindhard/phase1/PairFunctional.hpp"
#include "mosaiq/lindhard/phase1/OctagonFeedback.hpp"
#include "mosaiq/lindhard/phase1/CsOuterFlow.hpp"
#include "mosaiq/lindhard/phase1/VertexParquetKernel.hpp"
#include "mosaiq/lindhard/phase1/VertexTransferKernel.hpp"
#include "mosaiq/lindhard/phase1/WtiGridResidual.hpp"

#include <complex>
#include <string>
#include <vector>

namespace mosaiq::lindhard::phase1 {

inline constexpr int hedin_sk_default_max_iter = 3;
inline constexpr double hedin_eta_e_default = 0.0;
inline constexpr double hedin_eta_i_default = 0.0;

struct HedinLoopOptions {
    double zeta_seed{0.05};
    double lambda{1.0};
    double temperature_kelvin{0.0};
    int max_iter{hedin_sk_default_max_iter};
    double alpha{hedin_sk_baseline_alpha};
    bool cs_tree_level_stub{true};
    bool wt_projection{false};
    double K_ep{0.0};
    double eta_e{hedin_eta_e_default};
    double eta_i{hedin_eta_i_default};
};

struct HedinLoopResult {
    FeJelliumState fe{};
    HedinLoopOptions options{};
    std::complex<double> P_majority{};
    std::complex<double> P_minority{};
    std::complex<double> P_ion{};
    std::complex<double> W{};
    std::complex<double> Gamma{1.0, 0.0};
    std::complex<double> Gamma0{1.0, 0.0};
    WtiComplexMomentum Gamma_vec{};
    WtiComplexMomentum Gamma_vec_bse{};
    WtiComplexMomentum Gamma_vec_constructive{};
    WtiMomentum gamma_bare_vec{};
    double wti_residual_bse{0.0};
    double wti_residual_constructive{0.0};
    std::complex<double> K_majority{};
    std::complex<double> G_k{};
    std::complex<double> G_k_plus_q{};
    std::complex<double> vertex_kernel_product{};
    double vertex_equation_residual{0.0};
    bool gamma0_from_loop{false};
    bool gamma_vec_from_loop{false};
    bool vertex_inputs_ready{false};
    std::complex<double> Sigma{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> G0{1.0, 0.0};
    std::complex<double> G{1.0, 0.0};
    std::complex<double> D0{1.0, 0.0};
    std::complex<double> D{1.0, 0.0};
    double W_norm{0.0};
    double Sigma_norm{0.0};
    double G_minus_G0_norm{0.0};
    double r_mix_G{0.0};
    double r_mix_D{0.0};
    double wt_residual_before{0.0};
    double wt_residual_after{0.0};
    int iterations{0};
    bool lambda0_restored{false};
    bool cs_stub_held{false};
    bool wt_projection_off{false};
    bool migdal_held{false};
    bool precision_hold{false};
    ConvergenceStamp stamp{ConvergenceStamp::make_physics_sc_nonclaim()};
    std::vector<std::string> stage_ledger{};
    std::string log_line{};
};

[[nodiscard]] HedinLoopResult run_hedin_sk_baseline(const HedinLoopOptions& options);

/// Bare electron-phonon vertex held at the Migdal value g. No CS flow.
inline constexpr std::complex<double> hedin_bare_gamma_ep{1.0, 0.0};

/// Phonon-inclusive Hedin octagon on the same minimal WTI nodes.
/// Nodes: P_e, Pi=P_ion, W, D, G, Sigma, Gamma, Gamma_ep=g.
/// Sigma and K include the phonon term lambda * D * Gamma_ep.
/// CS RG stays tree_level_stub. Parquet s/t/u stay off. Schur W is unused.
/// Default M3 K_ep=0 path is unchanged. Not a Q-EP1 close.
struct HedinPhononOctagonResult {
    HedinLoopResult loop{};
    std::complex<double> Pi{};
    std::complex<double> D_kernel{};
    std::complex<double> Gamma_ep{hedin_bare_gamma_ep};
    std::complex<double> K_electron{};
    std::complex<double> K_phonon{};
    std::complex<double> Sigma_ee{};
    std::complex<double> Sigma_ph{};
    bool gamma_ep_frozen{false};
    bool phonon_channel_in_sigma{false};
    bool phonon_channel_in_kernel{false};
    bool cs_rg_off{false};
    bool parquet_off{false};
    bool schur_w_unused{false};
    bool m3_default_kep_zero{false};
};

[[nodiscard]] HedinPhononOctagonResult run_hedin_phonon_octagon(
    const HedinLoopOptions& options);

/// CS-dressed phonon octagon. Starts from the phonon-octagon state, advances
/// Gamma_ee, Gamma_ep, and Gamma_phph on separate windows, rebuilds D, Sigma,
/// and K, then solves the vertex equation. Parquet s/t/u stay off.
struct HedinCsPhononOctagonResult {
    HedinPhononOctagonResult octagon{};
    CsRgStepResult cs{};
    std::complex<double> D_cs{};
    std::complex<double> Gamma_ee_cs{};
    std::complex<double> Gamma_ep_cs{};
    std::complex<double> Gamma_phph_cs{cs_bare_gamma_phph};
    bool cs_rg_on{false};
    bool parquet_off{false};
    bool sigma_and_gamma_same_step{false};
    bool independent_gamma_from_vertex_equation{false};
};

[[nodiscard]] HedinCsPhononOctagonResult run_hedin_cs_phonon_octagon(
    const HedinLoopOptions& options);

/// Parquet vertex on the CS-dressed phonon octagon.
/// Opens coupled s/t/u, feeds I_t into the vertex-equation kernel, and keeps
/// the phonon channel and CS dressing. Not Q-N1 close. Not Parquet SC.
struct HedinCsParquetPhononResult {
    HedinCsPhononOctagonResult cs_octagon{};
    ParquetContinuumResult parquet_smoke{};
    ParquetOnePointResult parquet{};
    std::complex<double> Lambda{};
    std::complex<double> K_parquet{};
    bool parquet_on{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool independent_gamma_from_vertex_equation{false};
};

[[nodiscard]] HedinCsParquetPhononResult run_hedin_cs_parquet_phonon(
    const HedinLoopOptions& options);

/// Higher-order vertex on the same Parquet+CS+phonon octagon.
/// Raises parquet iteration order and inserts the next same-pair kernel term
/// K^{(2)} = K + K G G K. No grid expansion and no new channel.
struct HedinHigherOrderVertexResult {
    HedinCsParquetPhononResult baseline{};
    ParquetOnePointResult parquet{};
    std::complex<double> K_first{};
    std::complex<double> K_higher{};
    int parquet_outer_order{0};
    int parquet_max_iter{0};
    int vertex_passes{0};
    bool grid_unchanged{false};
    bool channels_unchanged{false};
    bool independent_gamma_from_vertex_equation{false};
};

[[nodiscard]] HedinHigherOrderVertexResult run_hedin_higher_order_vertex(
    const HedinLoopOptions& options);

struct HedinExpandedGridPointResult {
    WtiGridPoint grid{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> G_k{};
    std::complex<double> G_k_plus_q{};
    std::complex<double> K_higher{};
    std::complex<double> Gamma0_local{};
    std::complex<double> Gamma0_coupled{};
    WtiComplexMomentum Gamma_vec_local{};
    WtiComplexMomentum Gamma_vec_coupled{};
    WtiComplexMomentum Gamma_vec_constructive{};
    double abs_R_local{0.0};
    double abs_R_coupled{0.0};
    double abs_R_constructive{0.0};
    double vertex_equation_residual{0.0};
};

/// Small-grid vertex solve on the higher-order Parquet+CS+phonon state.
/// Independent Gamma is the coupled vertex-equation solution on that grid.
struct HedinExpandedGridVertexResult {
    HedinHigherOrderVertexResult higher{};
    std::vector<HedinExpandedGridPointResult> points{};
    double max_abs_R_independent{0.0};
    double max_abs_R_local{0.0};
    double max_abs_R_constructive{0.0};
    double original_point_abs_R_local{0.0};
    int k_count{0};
    int q_count{0};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool higher_order_kept{false};
    bool new_channel{false};
    bool independent_gamma_from_vertex_equation{false};
    bool fp256_used{false};
};

[[nodiscard]] HedinExpandedGridVertexResult run_hedin_expanded_grid_vertex(
    const HedinLoopOptions& options);

struct HedinIntegralVertexPointResult {
    WtiGridPoint grid{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    WtiComplexMomentum Gamma_vec_constructive{};
    double abs_R_independent{0.0};
    double abs_R_constructive{0.0};
};

/// Integral-form vertex equation on the higher-order Parquet+CS+phonon state.
/// Single-point contraction is recorded only as the previous limit.
struct HedinIntegralVertexResult {
    HedinHigherOrderVertexResult higher{};
    VertexIntegralSolveResult solve{};
    std::vector<HedinIntegralVertexPointResult> points{};
    std::complex<double> K_first{};
    std::complex<double> K_higher{};
    std::complex<double> pair_integral{};
    double contraction_limit_abs_R{0.0};
    double original_point_abs_R{0.0};
    double max_abs_R_independent{0.0};
    double max_abs_R_constructive{0.0};
    double coarse_max_abs_R_independent{0.0};
    double finer_max_abs_R_independent{0.0};
    double wider_max_abs_R_independent{0.0};
    double quadrature_delta{0.0};
    double cutoff_delta{0.0};
    int n_k{0};
    int n_mu{0};
    int passes{0};
    double k_cut_bar{0.0};
    bool contraction_recorded_as_limit{false};
    bool integral_from_start{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool higher_order_kept{false};
    bool new_channel{false};
    bool independent_gamma_from_integral_equation{false};
    bool fp256_used{false};
};

[[nodiscard]] HedinIntegralVertexResult run_hedin_integral_vertex(
    const HedinLoopOptions& options);

/// Same integral vertex equation, with the momentum integral on the existing
/// sinc map. Gauss-Legendre remains the recorded baseline.
struct HedinSincIntegralVertexResult {
    HedinHigherOrderVertexResult higher{};
    VertexIntegralSolveResult solve{};
    HedinIntegralVertexPointResult original_point{};
    std::complex<double> K_first{};
    std::complex<double> K_higher{};
    std::complex<double> pair_integral{};
    double gauss_original_point_abs_R{0.0};
    double gauss_max_abs_R_independent{0.0};
    double original_point_abs_R{0.0};
    double max_abs_R_independent{0.0};
    double max_abs_R_sample{0.0};
    double max_abs_R_constructive{0.0};
    double coarse_original_point_abs_R{0.0};
    double coarse_max_abs_R_independent{0.0};
    double map_relative_error{0.0};
    double sinc_step{0.0};
    std::size_t half_nodes{0};
    int passes{0};
    bool integral_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool new_channel{false};
    bool independent_gamma_from_integral_equation{false};
    bool fp256_used{false};
};

[[nodiscard]] HedinSincIntegralVertexResult run_hedin_sinc_integral_vertex(
    const HedinLoopOptions& options);

struct HedinKernelSplitCase {
    const char* name{"unset"};
    std::complex<double> K{};
    std::complex<double> pair_integral{};
    std::complex<double> kernel_times_pair{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> residual{};
    std::complex<double> bare_residual{};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_Gamma0_minus_bare{0.0};
    double abs_Gamma_vec_minus_bare{0.0};
    double abs_R_constructive{0.0};
    double delta_abs_R_vs_bare_vertex{0.0};
};

struct HedinSincKernelSplitResult {
    HedinSincIntegralVertexResult sinc{};
    std::complex<double> Lambda{};
    std::complex<double> I_t{};
    std::complex<double> K_phonon{};
    std::complex<double> K_sum{};
    HedinKernelSplitCase electron_I_t{};
    HedinKernelSplitCase electron_Lambda{};
    HedinKernelSplitCase phonon{};
    HedinKernelSplitCase sum{};
    HedinKernelSplitCase higher_order{};
    HedinKernelSplitCase frozen_electron_I_t{};
    HedinKernelSplitCase frozen_phonon{};
    HedinKernelSplitCase frozen_sum{};
    HedinKernelSplitCase frozen_higher_order{};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool new_channel{false};
};

[[nodiscard]] HedinSincKernelSplitResult run_hedin_sinc_kernel_split(
    const HedinLoopOptions& options);

struct HedinFrequencySliceResult {
    double omega{0.0};
    double omega_bar{0.0};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> residual{};
    std::complex<double> residual_bare_vertex{};
    std::complex<double> residual_gamma0_only{};
    std::complex<double> residual_gammavec_only{};
    std::complex<double> delta_from_gamma0{};
    std::complex<double> delta_from_gammavec{};
    std::complex<double> pair_integral{};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_gamma0_only{0.0};
    double abs_R_gammavec_only{0.0};
    double abs_delta_from_gamma0{0.0};
    double abs_delta_from_gammavec{0.0};
    double abs_Gamma0_minus_bare{0.0};
    double abs_Gamma_vec_minus_bare{0.0};
    double abs_R_constructive{0.0};
};

struct HedinSincFrequencyScanResult {
    HedinSincKernelSplitResult split{};
    std::vector<HedinFrequencySliceResult> slices{};
    std::complex<double> K{};
    double omega_p{0.0};
    double omega_p_bar{0.0};
    double omega0_abs_R{0.0};
    bool omega0_preserved{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool new_channel{false};
};

[[nodiscard]] HedinSincFrequencyScanResult run_hedin_sinc_frequency_scan(
    const HedinLoopOptions& options);

/// Gamma^0 at one frequency for one existing kernel. Dressing and the
/// vertex-equation kernel stay on the frozen omega=0 parquet+CS+phonon pieces.
struct HedinGamma0KernelPoint {
    const char* name{"unset"};
    std::complex<double> dress_K{};
    std::complex<double> vertex_K{};
    std::complex<double> pair_integral{};
    std::complex<double> kernel_times_pair{};
    std::complex<double> Gamma0{};
    std::complex<double> Gamma0_minus_bare{};
    std::complex<double> omega_Gamma0_minus_1{};
    std::complex<double> residual{};
    double abs_Gamma0_minus_bare{0.0};
    double abs_omega_Gamma0_minus_1{0.0};
    double abs_R{0.0};
    double abs_R_constructive{0.0};
};

struct HedinGamma0FrequencySlice {
    double omega{0.0};
    double omega_bar{0.0};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> Gamma0_minus_bare{};
    std::complex<double> omega_Gamma0_minus_1{};
    std::complex<double> residual{};
    std::complex<double> delta_from_gamma0{};
    std::complex<double> pair_integral{};
    double abs_Gamma0_minus_bare{0.0};
    double abs_omega_Gamma0_minus_1{0.0};
    double abs_delta_from_gamma0{0.0};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_constructive{0.0};
    HedinGamma0KernelPoint frozen_I_t{};
    HedinGamma0KernelPoint frozen_phonon{};
    HedinGamma0KernelPoint frozen_sum{};
    HedinGamma0KernelPoint self_I_t{};
    HedinGamma0KernelPoint self_phonon{};
    HedinGamma0KernelPoint self_sum{};
};

struct HedinSincGamma0FrequencyResult {
    HedinSincFrequencyScanResult scan{};
    std::vector<HedinGamma0FrequencySlice> slices{};
    std::complex<double> I_t{};
    std::complex<double> K_phonon{};
    std::complex<double> K_sum{};
    std::complex<double> omega0_Gamma0{};
    double omega0_abs_R{0.0};
    double omega_p{0.0};
    double omega_p_bar{0.0};
    bool previous_scan_preserved{false};
    bool omega0_preserved{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool kernel_frozen_from_omega0{false};
    bool new_channel{false};
};

[[nodiscard]] HedinSincGamma0FrequencyResult run_hedin_sinc_gamma0_frequency(
    const HedinLoopOptions& options);

/// One frequency point after the integral vertex is closed with a chosen
/// dependence of Sigma and K on Gamma^0. Existing parquet, CS, and phonon
/// pieces are reused. No new channel is added.
struct HedinSelfConsistentVertexPoint {
    const char* name{"unset"};
    std::complex<double> I_t{};
    std::complex<double> K_phonon{};
    std::complex<double> K{};
    std::complex<double> Lambda{};
    std::complex<double> Gamma_ep{};
    std::complex<double> pair_integral{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> residual{};
    std::complex<double> residual_bare_vertex{};
    std::complex<double> omega_Gamma0_minus_1{};
    double abs_Gamma0_minus_bare{0.0};
    double abs_Gamma_vec_minus_bare{0.0};
    double abs_omega_Gamma0_minus_1{0.0};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_constructive{0.0};
    int iterations{0};
    double closure_residual{0.0};
    bool converged{false};
};

struct HedinSelfConsistentFrequencySlice {
    double omega{0.0};
    double omega_bar{0.0};
    HedinSelfConsistentVertexPoint non_sc{};
    HedinSelfConsistentVertexPoint sc_electron{};
    HedinSelfConsistentVertexPoint sc_phonon{};
    HedinSelfConsistentVertexPoint sc_full{};
};

struct HedinSincSelfConsistentVertexResult {
    HedinSincGamma0FrequencyResult gamma0{};
    std::vector<HedinSelfConsistentFrequencySlice> slices{};
    std::complex<double> Lambda0{};
    std::complex<double> Gamma0_ref{};
    std::complex<double> I_t0{};
    std::complex<double> K_phonon0{};
    std::complex<double> W{};
    double omega0_non_sc_abs_R{0.0};
    double omega0_sc_full_abs_R{0.0};
    bool previous_records_preserved{false};
    bool omega0_preserved{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool higher_order_parquet_reproduced{false};
    bool new_channel{false};
};

[[nodiscard]] HedinSincSelfConsistentVertexResult run_hedin_sinc_self_consistent_vertex(
    const HedinLoopOptions& options);

/// Term-by-term split of
/// R_WTI = omega * Gamma^0 - q · Gamma_vec - [G^{-1}(k+q) - G^{-1}(k)].
struct HedinWtiTermSplit {
    const char* name{"unset"};
    std::complex<double> omega_Gamma0{};
    std::complex<double> q_dot_Gamma_vec{};
    std::complex<double> delta_ginv{};
    std::complex<double> delta_xi{};
    std::complex<double> delta_Sigma{};
    std::complex<double> omega_Gamma0_minus_1{};
    std::complex<double> q_dot_delta_Gamma_vec{};
    std::complex<double> residual{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    double abs_omega_Gamma0{0.0};
    double abs_q_dot_Gamma_vec{0.0};
    double abs_delta_ginv{0.0};
    double abs_delta_Sigma{0.0};
    double abs_omega_Gamma0_minus_1{0.0};
    double abs_q_dot_delta_Gamma_vec{0.0};
    double abs_R{0.0};
    double abs_R_constructive{0.0};
};

struct HedinWtiTermFrequencySlice {
    double omega{0.0};
    double omega_bar{0.0};
    HedinWtiTermSplit bare{};
    HedinWtiTermSplit integral{};
    HedinWtiTermSplit frozen_I_t{};
    HedinWtiTermSplit frozen_phonon{};
    HedinWtiTermSplit self_consistent{};
};

struct HedinSincWtiTermSplitResult {
    HedinSincSelfConsistentVertexResult sc{};
    std::vector<HedinWtiTermFrequencySlice> slices{};
    double omega0_integral_abs_R{0.0};
    bool previous_records_preserved{false};
    bool omega0_preserved{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool new_channel{false};
};

[[nodiscard]] HedinSincWtiTermSplitResult run_hedin_sinc_wti_term_split(
    const HedinLoopOptions& options);

/// Original-point self-energy from the implemented local one-transfer
/// closure. Sigma depends on the dressing coupling, not on the residual
/// vertex used in the WTI check. Channel pieces reuse I_t and K_phonon.
struct HedinSelfEnergyPoint {
    const char* name{"unset"};
    std::complex<double> coupling{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> delta_Sigma{};
    double abs_Sigma_k{0.0};
    double abs_Sigma_k_plus_q{0.0};
    double abs_delta_Sigma{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_constructive{0.0};
};

struct HedinSelfEnergyFrequencySlice {
    double omega{0.0};
    double omega_bar{0.0};
    HedinSelfEnergyPoint implemented_full{};
    HedinSelfEnergyPoint electron_I_t{};
    HedinSelfEnergyPoint phonon{};
    HedinSelfEnergyPoint sum{};
    HedinSelfEnergyPoint sc_electron{};
    HedinSelfEnergyPoint sc_phonon{};
    HedinSelfEnergyPoint sc_full{};
    std::complex<double> delta_Sigma_bare_vertex{};
    std::complex<double> delta_Sigma_integral_vertex{};
    std::complex<double> delta_Sigma_sum_minus_parts{};
    double abs_delta_Sigma_integral_minus_bare{0.0};
    double abs_delta_Sigma_sum_minus_parts{0.0};
    double abs_delta_Sigma_sc_full_minus_implemented{0.0};
};

struct HedinSincSelfEnergyResult {
    HedinSincWtiTermSplitResult terms{};
    std::vector<HedinSelfEnergyFrequencySlice> slices{};
    std::complex<double> I_t{};
    std::complex<double> K_phonon{};
    std::complex<double> K_sum{};
    double omega0_abs_delta_Sigma{0.0};
    double omega0_integral_abs_R{0.0};
    bool previous_records_preserved{false};
    bool omega0_preserved{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool sigma_from_local_one_transfer{false};
    bool new_channel{false};
};

[[nodiscard]] HedinSincSelfEnergyResult run_hedin_sinc_self_energy(
    const HedinLoopOptions& options);

/// Stage-1 no-mix fixed point: integral Gamma <-> parquet I_t.
/// P, Pi, W, D, K_phonon, and chi stay frozen. Mixing stays off.
/// computeBerezinian is not called. claim: plausibility_only.
struct HedinStage1ParquetVertexIteration {
    int iteration{0};
    std::complex<double> Lambda{};
    std::complex<double> I_t{};
    std::complex<double> K{};
    std::complex<double> K_phonon{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> pair_integral{};
    std::complex<double> residual{};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_constructive{0.0};
    double abs_delta_Gamma0{0.0};
    double abs_delta_I_t{0.0};
    double abs_delta_K{0.0};
    double abs_delta_Sigma_k{0.0};
    double abs_delta_Sigma_kq{0.0};
    double fixed_point_residual{0.0};
};

struct HedinStage1ParquetVertexResult {
    std::vector<HedinStage1ParquetVertexIteration> iterations{};
    std::complex<double> Lambda0{};
    std::complex<double> Gamma0_ref{};
    std::complex<double> I_t0{};
    std::complex<double> K_phonon{};
    std::complex<double> W{};
    std::complex<double> D_cs{};
    std::complex<double> Gamma_ep_cs{};
    std::complex<double> chi_s{};
    std::complex<double> chi_t{};
    std::complex<double> chi_u{};
    std::complex<double> P_majority{};
    std::complex<double> Pi{};
    std::complex<double> Lambda{};
    std::complex<double> I_t{};
    std::complex<double> K{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    double omega0_non_sc_abs_R{0.0};
    double final_abs_R{0.0};
    double final_fixed_point_residual{0.0};
    int iteration_count{0};
    std::size_t half_nodes{0};
    bool converged{false};
    bool mixing_off{true};
    bool frozen_P{true};
    bool frozen_Pi{true};
    bool frozen_W{true};
    bool frozen_D{true};
    bool frozen_K_phonon{true};
    bool frozen_chi{true};
    bool compute_berezinian_called{false};
    bool previous_records_preserved{false};
    bool omega0_baseline_preserved{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool new_channel{false};
};

[[nodiscard]] HedinStage1ParquetVertexResult run_hedin_stage1_parquet_vertex_sc(
    const HedinLoopOptions& options);

/// Stage-1 continuation: the same no-mix feedback, with a momentum-dependent
/// kernel K(k,k') = I_t phi(k) phi(k') + K_phonon. P, Pi, W, D, and K_phonon
/// stay frozen. computeBerezinian is not called. claim: plausibility_only.
struct HedinStage1MomentumKernelIteration {
    int iteration{0};
    std::complex<double> Lambda{};
    std::complex<double> I_t{};
    std::complex<double> K_diag{};
    std::complex<double> K_phonon{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> pair_integral{};
    std::complex<double> kernel_pair{};
    std::complex<double> residual{};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_constructive{0.0};
    double abs_K_pair{0.0};
    double abs_Gamma0_minus_bare{0.0};
    double abs_Gamma_vec_minus_bare{0.0};
    double abs_delta_Gamma0{0.0};
    double abs_delta_I_t{0.0};
    double abs_delta_K{0.0};
    double abs_delta_Sigma_k{0.0};
    double abs_delta_Sigma_kq{0.0};
    double fixed_point_residual{0.0};
    double r_dx{0.0};
};

struct HedinStage1MomentumKernelResult {
    std::vector<HedinStage1MomentumKernelIteration> iterations{};
    std::complex<double> Lambda0{};
    std::complex<double> Gamma0_ref{};
    std::complex<double> I_t0{};
    std::complex<double> K_phonon{};
    std::complex<double> W{};
    std::complex<double> D_cs{};
    std::complex<double> chi_s{};
    std::complex<double> chi_static_ref{};
    std::complex<double> phi_wti{};
    std::complex<double> P_majority{};
    std::complex<double> Pi{};
    std::complex<double> Lambda{};
    std::complex<double> I_t{};
    std::complex<double> K_diag{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> kernel_pair{};
    double stage1_fixed_point_abs_R{0.0};
    double scalar_limit_abs_R{0.0};
    double final_abs_R{0.0};
    double final_abs_K_pair{0.0};
    double final_abs_Gamma0_minus_bare{0.0};
    double final_abs_Gamma_vec_minus_bare{0.0};
    double final_fixed_point_residual{0.0};
    int iteration_count{0};
    std::size_t half_nodes{0};
    bool converged{false};
    bool mixing_off{true};
    bool frozen_P{true};
    bool frozen_Pi{true};
    bool frozen_W{true};
    bool frozen_D{true};
    bool frozen_K_phonon{true};
    bool frozen_chi{true};
    bool compute_berezinian_called{false};
    bool scalar_limit_recovered{false};
    bool stage1_baseline_preserved{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool new_channel{false};
};

[[nodiscard]] HedinStage1MomentumKernelResult run_hedin_stage1_momentum_kernel_sc(
    const HedinLoopOptions& options);

/// Stronger stage-1 kernel: K(k,k';q) = I_t(|k-k'|) + K_phonon, with I_t(Q)
/// from the parquet s/t/u solve at that transfer. P, Pi, W, D, and K_phonon
/// stay frozen. Mixing stays off. computeBerezinian is not called.
struct HedinStage1TransferKernelIteration {
    int iteration{0};
    std::complex<double> Lambda{};
    std::complex<double> I_t_smoke{};
    std::complex<double> I_t_zero{};
    std::complex<double> K_local{};
    std::complex<double> K_phonon{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> pair_integral{};
    std::complex<double> kernel_pair{};
    std::complex<double> residual{};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_constructive{0.0};
    double abs_K_pair{0.0};
    double abs_Gamma0_minus_bare{0.0};
    double abs_Gamma_vec_minus_bare{0.0};
    double abs_delta_Gamma0{0.0};
    double abs_delta_I_t{0.0};
    double abs_delta_K{0.0};
    double abs_delta_Sigma_k{0.0};
    double abs_delta_Sigma_kq{0.0};
    double fixed_point_residual{0.0};
    double equation_residual{0.0};
    double r_dx{0.0};
};

struct HedinStage1TransferKernelResult {
    std::vector<HedinStage1TransferKernelIteration> iterations{};
    std::complex<double> Lambda0{};
    std::complex<double> Gamma0_ref{};
    std::complex<double> I_t0{};
    std::complex<double> K_phonon{};
    std::complex<double> W{};
    std::complex<double> D_cs{};
    std::complex<double> chi_s{};
    std::complex<double> chi_t_smoke{};
    std::complex<double> chi_u{};
    std::complex<double> P_majority{};
    std::complex<double> Pi{};
    std::complex<double> Lambda{};
    std::complex<double> I_t_smoke{};
    std::complex<double> K_local{};
    std::complex<double> Gamma0{};
    WtiComplexMomentum Gamma_vec{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> kernel_pair{};
    double momentum_baseline_abs_R{0.0};
    double final_abs_R{0.0};
    double final_abs_K_pair{0.0};
    double final_abs_Gamma0_minus_bare{0.0};
    double final_abs_Gamma_vec_minus_bare{0.0};
    double final_fixed_point_residual{0.0};
    double final_equation_residual{0.0};
    double I_t_smoke_recovery_error{0.0};
    int iteration_count{0};
    int landmarks{0};
    int phi_count{0};
    std::size_t half_nodes{0};
    bool converged{false};
    bool mixing_off{true};
    bool frozen_P{true};
    bool frozen_Pi{true};
    bool frozen_W{true};
    bool frozen_D{true};
    bool frozen_K_phonon{true};
    bool frozen_chi_s{true};
    bool frozen_chi_u{true};
    bool compute_berezinian_called{false};
    bool smoke_I_t_recovered{false};
    bool integral_kept{false};
    bool sinc_kept{false};
    bool phonon_octagon_kept{false};
    bool cs_dressing_kept{false};
    bool parquet_kept{false};
    bool new_channel{false};
};

[[nodiscard]] HedinStage1TransferKernelResult run_hedin_stage1_transfer_kernel_sc(
    const HedinLoopOptions& options);

/// Stage-1 loop with a selectable momentum kernel. Transfer runs the
/// existing loop unchanged. Separable uses the same sinc grid as Transfer.
struct HedinStage1KernelChannelRow {
    std::complex<double> I_t_pair{};      ///< int I_t G G dk' at the WTI point
    std::complex<double> Phi_s_pair{};
    std::complex<double> Phi_u_pair{};
    std::complex<double> Lambda_pair{};
    std::complex<double> Phi_s_avg{};
    std::complex<double> Phi_t{};
    std::complex<double> Phi_u_avg{};
    std::complex<double> K_local_kq{};
    double parquet_residual{0.0};
    double parquet_identity_error{0.0};
    int parquet_iterations{0};
    int picard_iterations{0};
};

struct HedinStage1KernelResult {
    Stage1KernelKind kind{Stage1KernelKind::ParquetFormal};
    /// I_t_smoke holds the reference I_t of the selected kernel;
    /// I_t_zero holds I_t(k,k;q) at the WTI point.
    HedinStage1TransferKernelResult loop{};
    std::vector<HedinStage1KernelChannelRow> channels{};
    std::complex<double> chi_t_q{};
    double transfer_baseline_abs_R{0.0};
};

[[nodiscard]] HedinStage1KernelResult run_hedin_stage1_kernel_sc(
    const HedinLoopOptions& options,
    Stage1KernelKind kind);

/// Stage-1 loop with a momentum- and frequency-dependent parquet kernel on
/// the imaginary axis. The frozen couplings enter through their real parts.
struct HedinStage1DynamicOptions {
    dyn::KernelDependence dependence{dyn::KernelDependence::Full};
    dyn::DynamicGridSpec grid{};
    double omega_bar{0.0};  ///< external imaginary frequency / E_F
    double q_bar{0.0};      ///< |q| / k_F; 0 keeps the default 1e-4
    int max_iter{60};
    double tol{1.0e-10};
    const dyn::KOmegaExecutor* executor{nullptr};
    /// Frozen keeps chi_s fixed; the other modes derive Sigma_s and K_s from
    /// one pair functional of the dressed G (full kernel only).
    dyn::PairChannel s_channel{dyn::PairChannel::Frozen};
    dyn::PairFunctionalSpec pair{};
    bool decompose{false};  ///< split R_WTI by kernel term after the loop
};

struct HedinStage1DynamicIteration {
    int iteration{0};
    dyn::DynamicParquet parquet{};
    std::complex<double> K_avg{};
    std::complex<double> Sigma_k{};
    std::complex<double> Sigma_k_plus_q{};
    std::complex<double> Gamma0{};
    std::complex<double> Gamma_x{};
    std::complex<double> pair_integral{};
    std::complex<double> kernel_pair{};
    std::complex<double> I_t_pair{};
    std::complex<double> residual{};
    double abs_R{0.0};
    double abs_R_bare_vertex{0.0};
    double abs_R_constructive{0.0};
    double abs_delta_Sigma{0.0};
    double abs_K_pair{0.0};
    double abs_Gamma0_minus_bare{0.0};
    double abs_Gamma_vec_minus_bare{0.0};
    double fixed_point_residual{0.0};
    double equation_residual{0.0};
    double factor_error{0.0};
    std::size_t factor_rank{0};
    int picard_iterations{0};
    double seconds_kernel{0.0};
    double seconds_apply{0.0};
};

struct HedinStage1DynamicResult {
    dyn::KernelDependence dependence{dyn::KernelDependence::Full};
    std::vector<HedinStage1DynamicIteration> iterations{};
    std::complex<double> Lambda0_input{};
    std::complex<double> Gamma0_ref_input{};
    std::complex<double> K_phonon_input{};
    std::complex<double> chi_t{};
    std::complex<double> chi_s_ext{}, chi_u_ext{};  ///< chi_s, chi_u at (q, W)
    std::complex<double> chi_s_avg{}, chi_u_avg{};  ///< over the coupling ensemble
    double omega_p_bar{0.0};  ///< sqrt(4 pi n) / E_F
    bool finite_w{false};
    double k_f{0.0};
    double q{0.0};
    double W{0.0};
    double k_cut_bar{0.0};
    double w_min{0.0};
    double w_max{0.0};
    double bare_pair_over_dos{0.0};
    double baseline_abs_R{0.0};
    double seconds_setup{0.0};
    double seconds_total{0.0};
    int n_r{0};
    std::size_t n_k{0};
    std::size_t n_w{0};
    bool converged{false};
    bool mixing_off{true};
    bool frozen_inputs{true};
    bool compute_berezinian_called{false};
    dyn::PairChannel s_channel{dyn::PairChannel::Frozen};
    dyn::WtiDecomposition decomposition{};
};

[[nodiscard]] HedinStage1DynamicResult run_hedin_stage1_dynamic_kernel_sc(
    const HedinLoopOptions& options,
    const HedinStage1DynamicOptions& dynamic);

/// Stage-2 octagon core feedback around the stage-1 full dynamic kernel.
/// Each outer step recomputes P and Pi from the dressed GG Gamma, solves W
/// and D by DX=C, and recloses the stage-1 loop. By default W_tot is split:
/// W_el feeds Lambda0 and W_ion is K_phonon. Direct substitution only.
struct HedinStage2OctagonOptions {
    HedinStage1DynamicOptions inner{};
    bool use_schur{true};
    oct::SchurMode schur_mode{oct::SchurMode::SplitBoson};  ///< ignored if !use_schur
    int max_iter{40};
    double tol{1.0e-10};
};

struct HedinStage2OctagonIteration {
    int iteration{0};
    oct::Polarization P_majority{};
    oct::Polarization P_minority{};
    oct::Polarization Pi{};
    oct::SchurSolve schur{};
    oct::SplitSolve split{};
    std::complex<double> W_electron{};  ///< (1 - v P) W = v
    std::complex<double> W{};           ///< value substituted into the loop
    std::complex<double> D{};           ///< ion-dressed D before electron screening
    double Lambda0{0.0};
    double K_phonon{0.0};
    double r_dx_W{0.0};
    double r_dx_D{0.0};
    std::vector<HedinStage1DynamicIteration> inner{};
    bool inner_converged{false};
    double d_P{0.0}, d_P_minority{0.0}, d_Pi{0.0}, d_A_tilde{0.0}, d_W{0.0}, d_D{0.0};
    double d_Sigma{0.0}, d_Gamma{0.0}, d_I_t{0.0}, d_K_phonon{0.0};
    double fixed_point_residual{0.0};
    double seconds_outer{0.0};
    double seconds_inner{0.0};
};

struct HedinStage2OctagonResult {
    HedinStage1DynamicResult stage1{};
    std::vector<HedinStage2OctagonIteration> iterations{};
    std::complex<double> P0{}, P_minority0{}, Pi0{}, W0{}, D0{}, Gamma_ep{}, Gamma_phph{};
    std::complex<double> bare_P{}, bare_P_minority{}, bare_Pi{}, lindhard_P{};
    std::complex<double> lindhard_P_minority{}, lindhard_Pi{};
    double v{0.0}, lambda{0.0};
    double k_f_minority{0.0}, k_f_ion{0.0}, ion_mass{0.0};
    double baseline_abs_R{0.0};
    double final_abs_R{0.0};
    double final_fixed_point_residual{0.0};
    double seconds_total{0.0};
    bool use_schur{true};
    oct::SchurMode schur_mode{oct::SchurMode::SplitBoson};
    bool converged{false};
    bool chi_frozen{true};
    bool mixing_off{true};
    bool compute_berezinian_called{false};
    dyn::WtiDecomposition decomposition{};  ///< of the final state
};

[[nodiscard]] HedinStage2OctagonResult run_hedin_stage2_octagon_sc(
    const HedinLoopOptions& options,
    const HedinStage2OctagonOptions& stage2);

/// Stage-3 outer Callan-Symanzik flow around the split stage-2 octagon.
/// ell = 0 is the stage-2 fixed point. Gamma_ee scales Lambda0, Gamma_ep sets
/// g^2 and Gamma_phph enters D_b. Direct substitution only.
struct HedinStage3FlowOptions {
    HedinStage2OctagonOptions octagon{};
    int n_steps{5};
    double d_ell{cs_diagnostic_ell_e_step};
};

struct HedinStage3FlowPoint {
    int step{0};
    double ell_e{0.0};
    double ell_ph{0.0};
    csflow::FlowVertices vertices{};
    csflow::FlowStep flow{};  ///< step that led here (unused at step 0)
    std::complex<double> D_rebuilt{};
    std::complex<double> D_full_rebuilt{};
    double r_dx_rebuilt{0.0};
    std::vector<HedinStage2OctagonIteration> octagon{};
    bool converged{false};
    double abs_R{0.0};
    double fixed_point_residual{0.0};
    double delta_abs_R{0.0};             ///< |R(ell)| - |R(ell - d_ell)|
    std::complex<double> delta_R{};      ///< R(ell) - R(ell - d_ell)
    std::complex<double> dR_dell{};
    std::complex<double> delta_q_dGamma{};  ///< change of q.delta_Gamma
    std::complex<double> delta_dSigma{};    ///< change of Sigma_1 - Sigma_2
    double seconds{0.0};
};

struct HedinStage3FlowResult {
    HedinStage2OctagonResult stage2{};
    std::vector<HedinStage3FlowPoint> points{};
    double dual_omega{0.0};
    double baseline_abs_R{0.0};
    double euler_equivalence_error{0.0};
    double seconds_total{0.0};
    bool closed{false};
    bool windows_unmixed{true};
    bool cross_feedback_isolated{true};
    bool mixing_off{true};
    bool compute_berezinian_called{false};
};

[[nodiscard]] HedinStage3FlowResult run_hedin_stage3_cs_flow(
    const HedinLoopOptions& options,
    const HedinStage3FlowOptions& flow);

/// A KK fallback_flag=1 value is PRECISION_HOLD and is not mixed into G.
void feed_hedin_g_from_downcast(const DowncastAudit& audit,
                                std::complex<double> candidate,
                                std::complex<double>& G_out);

}  // namespace mosaiq::lindhard::phase1
