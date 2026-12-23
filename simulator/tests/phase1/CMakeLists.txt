# Phase 1 CTest gates. Included only when MOSAIQ_LINDHARD_BUILD_PHASE1=ON.

function(mosaiq_lindhard_add_phase1_test target source test_name)
    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE mosaiq::lindhard_phase1 mosaiq::lindhard)
    target_compile_options(${target} PRIVATE -UNDEBUG)
    add_test(NAME ${test_name} COMMAND ${target})
endfunction()

mosaiq_lindhard_add_phase1_test(
    test_phase1_label_firewall
    test_phase1_label_firewall.cpp
    Phase1LabelFirewall)
mosaiq_lindhard_add_phase1_test(
    test_phase1_channel_isolation
    test_phase1_channel_isolation.cpp
    Phase1ChannelIsolation)
mosaiq_lindhard_add_phase1_test(
    test_phase1_dx_eq_c_fallback
    test_phase1_dx_eq_c_fallback.cpp
    Phase1DxEqCFallback)
mosaiq_lindhard_add_phase1_test(
    test_phase1_interaction_on
    test_phase1_interaction_on.cpp
    Phase1InteractionOnSmoke)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_precision_ladder
    test_phase1_kk_precision_ladder.cpp
    Phase1KkPrecisionLadder)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_quadrature_sensitivity
    test_phase1_kk_quadrature_sensitivity.cpp
    Phase1KkQuadratureSensitivity)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_shift_gamma_audit
    test_phase1_kk_shift_gamma_audit.cpp
    Phase1KkShiftGammaAudit)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_fixed_density_gamma
    test_phase1_kk_fixed_density_gamma.cpp
    Phase1KkFixedDensityGamma)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_variable_grid_rungs
    test_phase1_kk_variable_grid_rungs.cpp
    Phase1KkVariableGridRungs)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_row_gates
    test_phase1_kk_row_gates.cpp
    Phase1KkRowGates)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_trend_gate
    test_phase1_kk_trend_gate.cpp
    Phase1KkTrendGate)
mosaiq_lindhard_add_phase1_test(
    test_phase1_kk_floor_diagnostic
    test_phase1_kk_floor_diagnostic.cpp
    Phase1KkFloorDiagnostic)
mosaiq_lindhard_add_phase1_test(
    test_phase1_hedin_parquet_smoke
    test_phase1_hedin_parquet_smoke.cpp
    Phase1HedinParquetSmoke)
