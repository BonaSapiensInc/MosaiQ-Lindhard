cmake_minimum_required(VERSION 3.20)

project(MosaiQ_Lindhard
    VERSION 2.0.0
    DESCRIPTION "C++20 deterministic physics sandbox for finite-temperature Lindhard / RPA"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MOSAIQ_LINDHARD_AS_SUBPROJECT
    "Build MosaiQ-Lindhard for parent CMake consumption (skip CLI/GTest; isolate public headers)"
    OFF)
option(MOSAIQ_LINDHARD_BUILD_TESTS
    "Build MosaiQ-Lindhard CTest / GTest suite"
    ON)
option(MOSAIQ_LINDHARD_BUILD_PHASE1
    "Build the Design-Only lindhard/phase1 port skeleton (headers; default OFF)"
    OFF)
option(MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF
    "Compile a GNU Phase 1 build with -ffp-contract=off (default OFF; GNU and BUILD_PHASE1 only)"
    OFF)
option(MOSAIQ_LINDHARD_BUILD_FP256
    "Build the opt-in MPFR FP256 polylogarithm library (default OFF; FP64 stays the default)"
    OFF)

# --- strict warnings (build contract from docs/simulator_architecture.md) ---
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# --- release / debug defaults (top-level only; parents own their build type) ---
if(NOT MOSAIQ_LINDHARD_AS_SUBPROJECT)
    if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
        set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
        set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
    endif()
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options($<$<CONFIG:Release>:-O3>)
    add_compile_options($<$<CONFIG:Debug>:-O0>)
    add_compile_options($<$<CONFIG:Debug>:-g>)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        add_compile_options($<$<CONFIG:Release>:-march=native>)
    endif()
endif()

# The Phase 1 Im chi drift guard compares mosaiq_lindhard with mosaiq_lindhard_phase1 bit for
# bit, so contraction is disabled for the whole build tree rather than for one target.
if(MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF)
    if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        message(FATAL_ERROR
            "MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF requires the GNU C++ compiler")
    endif()
    if(NOT MOSAIQ_LINDHARD_BUILD_PHASE1)
        message(FATAL_ERROR
            "MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF requires MOSAIQ_LINDHARD_BUILD_PHASE1=ON")
    endif()
    add_compile_options(-ffp-contract=off)
    message(STATUS "MosaiQ-Lindhard: GCC_PHASE1_CONTRACT_OFF=ON — -ffp-contract=off")
endif()

# --- mosaiq_lindhard static library ---
add_library(mosaiq_lindhard STATIC
    src/core/SincQuadrature.cpp
    src/core/FermiDirac.cpp
    src/core/RiemannZetaBorwein.cpp
    src/core/ComplexPolylogarithm.cpp
    src/engine/Lindhard.cpp
    src/engine/RPA.cpp
    src/engine/ZetaRPA.cpp
    src/engine/PolyLogRPA.cpp
    src/engine/PlasmonPoleExtractor.cpp
    src/engine/StructureFactor.cpp
    src/mosaiq_lindhard/CausalPrimitives.cpp
)
add_library(mosaiq::lindhard ALIAS mosaiq_lindhard)
add_library(mosaiq::mosaiq ALIAS mosaiq_lindhard)
# Standalone / legacy bare target name (top-level only to avoid parent collisions).
if(NOT MOSAIQ_LINDHARD_AS_SUBPROJECT AND NOT TARGET mosaiq)
    add_library(mosaiq ALIAS mosaiq_lindhard)
endif()

target_compile_features(mosaiq_lindhard PUBLIC cxx_std_20)

# Always need src/ privately for implementation TUs + CausalPrimitives.cpp.
target_include_directories(mosaiq_lindhard
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MOSAIQ_LINDHARD_AS_SUBPROJECT)
    # HARD ODR isolation: export ONLY <mosaiq_lindhard/...> to parents.
    target_include_directories(mosaiq_lindhard PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    )
    message(STATUS
        "MosaiQ-Lindhard: AS_SUBPROJECT=ON — public includes isolated to simulator/include")
else()
    # Standalone: keep legacy PUBLIC src/ for in-tree tests + public bridge.
    target_include_directories(mosaiq_lindhard PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    )
endif()

if(NOT MOSAIQ_LINDHARD_AS_SUBPROJECT)
    add_executable(mosaiq_simulator src/main.cpp)
    target_link_libraries(mosaiq_simulator PRIVATE mosaiq::lindhard)
endif()

# --- Phase 1 port skeleton (default OFF; never exported to AS_SUBPROJECT) ---
if(MOSAIQ_LINDHARD_BUILD_PHASE1)
    if(MOSAIQ_LINDHARD_AS_SUBPROJECT)
        message(FATAL_ERROR
            "MOSAIQ_LINDHARD_BUILD_PHASE1 cannot be enabled with AS_SUBPROJECT")
    endif()
    add_library(mosaiq_lindhard_phase1 STATIC
        src/lindhard/phase1/phase1_header_smoke.cpp
        src/lindhard/phase1/SpinChannelMap.cpp
        src/lindhard/phase1/InteractionSmoke.cpp
        src/lindhard/phase1/KkPrecision.cpp
        src/lindhard/phase1/KkLadderAudit.cpp
        src/lindhard/phase1/KkFloorDiagnostic.cpp
        src/lindhard/phase1/KkQuadratureSensitivity.cpp
        src/lindhard/phase1/HedinLoop.cpp
        src/lindhard/phase1/ParquetContinuum.cpp
        src/lindhard/phase1/HedinParquetSmoke.cpp
    )
    add_library(mosaiq::lindhard_phase1 ALIAS mosaiq_lindhard_phase1)
    target_compile_features(mosaiq_lindhard_phase1 PUBLIC cxx_std_20)
    target_include_directories(mosaiq_lindhard_phase1
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/include
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/src
    )
    target_link_libraries(mosaiq_lindhard_phase1 PUBLIC mosaiq::lindhard)
    target_compile_options(mosaiq_lindhard_phase1 PRIVATE -UNDEBUG)
    message(STATUS
        "MosaiQ-Lindhard: BUILD_PHASE1=ON — phase1 skeleton enabled; physics_sc_claimed=false")
endif()

# --- opt-in FP256 polylogarithm (default OFF; not linked into mosaiq_lindhard) ---
if(MOSAIQ_LINDHARD_BUILD_FP256)
    if(MOSAIQ_LINDHARD_AS_SUBPROJECT)
        message(FATAL_ERROR
            "MOSAIQ_LINDHARD_BUILD_FP256 cannot be enabled with AS_SUBPROJECT")
    endif()
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
    find_package(MosaiqMpfr REQUIRED MODULE)
    add_library(mosaiq_lindhard_fp256 STATIC src/fp256/PolylogFp256.cpp)
    add_library(mosaiq::lindhard_fp256 ALIAS mosaiq_lindhard_fp256)
    target_compile_features(mosaiq_lindhard_fp256 PUBLIC cxx_std_20)
    target_include_directories(mosaiq_lindhard_fp256 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(mosaiq_lindhard_fp256 PRIVATE mosaiq::mpfr)
    message(STATUS
        "MosaiQ-Lindhard: BUILD_FP256=ON — MPFR ${MOSAIQ_MPFR_VERSION}, GMP ${MOSAIQ_GMP_VERSION}")
endif()

# --- tests (skipped entirely as subproject; never force GTest on parents) ---
if(MOSAIQ_LINDHARD_BUILD_TESTS
   AND NOT MOSAIQ_LINDHARD_AS_SUBPROJECT
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory(tests)
endif()
