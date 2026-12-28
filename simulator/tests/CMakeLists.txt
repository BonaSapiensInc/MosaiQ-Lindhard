add_executable(test_sinc_quadrature test_sinc_quadrature.cpp)

target_link_libraries(test_sinc_quadrature PRIVATE mosaiq::mosaiq)

target_compile_options(test_sinc_quadrature PRIVATE -UNDEBUG)

add_test(NAME SincQuadratureTest COMMAND test_sinc_quadrature)

add_executable(test_fermi_dirac test_fermi_dirac.cpp)

target_link_libraries(test_fermi_dirac PRIVATE mosaiq::mosaiq)

target_compile_options(test_fermi_dirac PRIVATE -UNDEBUG)

add_test(NAME FermiDiracTest COMMAND test_fermi_dirac)

add_executable(test_lindhard test_lindhard.cpp)

target_link_libraries(test_lindhard PRIVATE mosaiq::mosaiq)

target_compile_options(test_lindhard PRIVATE -UNDEBUG)

add_test(NAME LindhardTest COMMAND test_lindhard)

# NUM-R0-XI-DIFF-001 regression. The source includes engine/Lindhard.cpp to reach its internals.
add_executable(test_xi_diff_regression test_xi_diff_regression.cpp)

target_link_libraries(test_xi_diff_regression PRIVATE mosaiq::mosaiq)

target_compile_options(test_xi_diff_regression PRIVATE -UNDEBUG)

add_test(NAME LindhardXiDiffRegressionTest COMMAND test_xi_diff_regression)

add_executable(test_rpa test_rpa.cpp)

target_link_libraries(test_rpa PRIVATE mosaiq::mosaiq)

target_compile_options(test_rpa PRIVATE -UNDEBUG)

add_test(NAME RPATest COMMAND test_rpa)

add_executable(test_riemann_zeta_borwein test_riemann_zeta_borwein.cpp)

target_link_libraries(test_riemann_zeta_borwein PRIVATE mosaiq::mosaiq)

target_compile_options(test_riemann_zeta_borwein PRIVATE -UNDEBUG)

add_test(NAME RiemannZetaBorweinTest COMMAND test_riemann_zeta_borwein)

add_executable(test_complex_polylogarithm test_complex_polylogarithm.cpp)

target_link_libraries(test_complex_polylogarithm PRIVATE mosaiq::mosaiq)

target_compile_options(test_complex_polylogarithm PRIVATE -UNDEBUG)

add_test(NAME ComplexPolylogarithmTest COMMAND test_complex_polylogarithm)

add_executable(test_polylog_precision test_polylog_precision.cpp)

target_link_libraries(test_polylog_precision PRIVATE mosaiq::mosaiq)

target_compile_options(test_polylog_precision PRIVATE -UNDEBUG)

add_test(NAME PolyLogPrecisionTest COMMAND test_polylog_precision)

add_executable(test_zeta_rpa test_zeta_rpa.cpp)

target_link_libraries(test_zeta_rpa PRIVATE mosaiq::mosaiq)

target_compile_options(test_zeta_rpa PRIVATE -UNDEBUG)

add_test(NAME ZetaRPATest COMMAND test_zeta_rpa)

add_executable(test_polylog_rpa test_polylog_rpa.cpp)

target_link_libraries(test_polylog_rpa PRIVATE mosaiq::mosaiq)

target_compile_options(test_polylog_rpa PRIVATE -UNDEBUG)

add_test(NAME PolyLogRPATest COMMAND test_polylog_rpa)

add_executable(test_cli_dispersion_polylog test_cli_dispersion_polylog.cpp)

target_link_libraries(test_cli_dispersion_polylog PRIVATE mosaiq::mosaiq)
add_dependencies(test_cli_dispersion_polylog mosaiq_simulator)

target_compile_options(test_cli_dispersion_polylog PRIVATE -UNDEBUG)

add_test(
    NAME CliDispersionPolyLogContract
    COMMAND test_cli_dispersion_polylog $<TARGET_FILE:mosaiq_simulator>
)
set_tests_properties(CliDispersionPolyLogContract PROPERTIES TIMEOUT 900)

add_executable(test_cli_gamma_sweep_contract test_cli_gamma_sweep_contract.cpp)

target_link_libraries(test_cli_gamma_sweep_contract PRIVATE mosaiq::mosaiq)
add_dependencies(test_cli_gamma_sweep_contract mosaiq_simulator)

target_compile_options(test_cli_gamma_sweep_contract PRIVATE -UNDEBUG)

add_test(
    NAME CliGammaSweepContract
    COMMAND test_cli_gamma_sweep_contract $<TARGET_FILE:mosaiq_simulator>
)
set_tests_properties(CliGammaSweepContract PROPERTIES TIMEOUT 900)

add_executable(verify_zeta_rpa_scalar verify_zeta_rpa_scalar.cpp)

target_link_libraries(verify_zeta_rpa_scalar PRIVATE mosaiq::mosaiq)

target_compile_options(verify_zeta_rpa_scalar PRIVATE -UNDEBUG)

add_test(
    NAME ZetaRPAScalarStrongCouplingVerify
    COMMAND verify_zeta_rpa_scalar
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/..
)

add_executable(test_plasmon_pole_extractor test_plasmon_pole_extractor.cpp)

target_link_libraries(test_plasmon_pole_extractor PRIVATE mosaiq::mosaiq)

target_compile_options(test_plasmon_pole_extractor PRIVATE -UNDEBUG)

add_test(NAME PlasmonPoleExtractorTest COMMAND test_plasmon_pole_extractor)

add_executable(test_zeta_rpa_dielectric test_zeta_rpa_dielectric.cpp)

target_link_libraries(test_zeta_rpa_dielectric PRIVATE mosaiq::mosaiq)

target_compile_options(test_zeta_rpa_dielectric PRIVATE -UNDEBUG)

add_test(NAME ZetaRPADielectricTest COMMAND test_zeta_rpa_dielectric)

add_executable(test_sum_rules test_sum_rules.cpp)

target_link_libraries(test_sum_rules PRIVATE mosaiq::mosaiq)

target_compile_options(test_sum_rules PRIVATE -UNDEBUG)

add_test(NAME SumRulesTest COMMAND test_sum_rules)

add_executable(test_t0_limit test_t0_limit.cpp)

target_link_libraries(test_t0_limit PRIVATE mosaiq::mosaiq)

target_compile_options(test_t0_limit PRIVATE -UNDEBUG)

add_test(
    NAME T0LimitTest
    COMMAND test_t0_limit
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/..
)

add_executable(test_stage0_card test_stage0_card.cpp)

target_link_libraries(test_stage0_card PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage0_card PRIVATE -UNDEBUG)

add_test(NAME Stage0CardTest COMMAND test_stage0_card)

add_executable(test_stage1_gs test_stage1_gs.cpp)

target_link_libraries(test_stage1_gs PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage1_gs PRIVATE -UNDEBUG)

add_test(NAME Stage1GsTest COMMAND test_stage1_gs)

add_executable(test_stage2_longitudinal test_stage2_longitudinal.cpp)

target_link_libraries(test_stage2_longitudinal PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage2_longitudinal PRIVATE -UNDEBUG)

add_test(NAME Stage2LongitudinalTest COMMAND test_stage2_longitudinal)

add_executable(test_stage2_polarized test_stage2_polarized.cpp)

target_link_libraries(test_stage2_polarized PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage2_polarized PRIVATE -UNDEBUG)

add_test(NAME Stage2PolarizedTest COMMAND test_stage2_polarized)

add_executable(test_stage2_path_b test_stage2_path_b.cpp)

target_link_libraries(test_stage2_path_b PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage2_path_b PRIVATE -UNDEBUG)

add_test(NAME Stage2PathBTest COMMAND test_stage2_path_b)

add_executable(test_stage3_goldstone test_stage3_goldstone.cpp)

target_link_libraries(test_stage3_goldstone PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage3_goldstone PRIVATE -UNDEBUG)

add_test(NAME Stage3GoldstoneTest COMMAND test_stage3_goldstone)

add_executable(test_stage3_transverse_dynamic test_stage3_transverse_dynamic.cpp)

target_link_libraries(test_stage3_transverse_dynamic PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage3_transverse_dynamic PRIVATE -UNDEBUG)

add_test(NAME Stage3TransverseDynamicTest COMMAND test_stage3_transverse_dynamic)

add_executable(test_stage4_stoner test_stage4_stoner.cpp)

target_link_libraries(test_stage4_stoner PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage4_stoner PRIVATE -UNDEBUG)

add_test(NAME Stage4StonerTest COMMAND test_stage4_stoner)

add_executable(test_stage5_scr test_stage5_scr.cpp)

target_link_libraries(test_stage5_scr PRIVATE mosaiq::mosaiq)

target_compile_options(test_stage5_scr PRIVATE -UNDEBUG)

add_test(NAME Stage5ScrTest COMMAND test_stage5_scr)

add_executable(export_spin_polarization export_spin_polarization.cpp)

target_link_libraries(export_spin_polarization PRIVATE mosaiq::mosaiq)

target_compile_options(export_spin_polarization PRIVATE -UNDEBUG)

add_executable(test_omega_cut test_omega_cut.cpp)

target_link_libraries(test_omega_cut PRIVATE mosaiq::mosaiq)

target_compile_options(test_omega_cut PRIVATE -UNDEBUG)

add_test(NAME OmegaCutTest COMMAND test_omega_cut)

add_executable(sweep_lindhard_rs_t sweep_lindhard_rs_t.cpp)

target_link_libraries(sweep_lindhard_rs_t PRIVATE mosaiq::mosaiq)

target_compile_options(sweep_lindhard_rs_t PRIVATE -UNDEBUG)

add_test(
    NAME LindhardRsTSweep
    COMMAND sweep_lindhard_rs_t
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/..
)

# --- Phase 2 Berezinian (GoogleTest; prefer system / Homebrew install) ---
find_package(GTest REQUIRED)

add_executable(test_berezinian test_berezinian.cpp)

target_link_libraries(test_berezinian PRIVATE mosaiq::mosaiq GTest::gtest_main)

# Parent tree enables -Werror; AppleClang rejects a char8_t conversion inside gtest headers.
target_compile_options(test_berezinian PRIVATE
    -UNDEBUG
    $<$<CXX_COMPILER_ID:AppleClang,Clang>:-Wno-character-conversion>
    $<$<CXX_COMPILER_ID:AppleClang,Clang>:-Wno-error=character-conversion>
)

add_test(NAME BerezinianTest COMMAND test_berezinian)

# Phase 1 gates are opt-in. Default OFF leaves the CTest targets above.
if(MOSAIQ_LINDHARD_BUILD_PHASE1)
    add_subdirectory(phase1)
endif()

# FP256 gates are opt-in and registered only with MOSAIQ_LINDHARD_BUILD_FP256.
if(MOSAIQ_LINDHARD_BUILD_FP256)
    add_subdirectory(fp256)
endif()
