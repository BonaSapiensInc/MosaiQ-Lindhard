# Optional MPI / Kokkos for the phase-1 transfer kernel.
# Same graceful-degrade setup as MosaiQ-Keldysh CMakeLists.txt (Phase 8-EX).

option(MOSAIQ_LINDHARD_ENABLE_MPI "Enable MPI k-row decomposition" OFF)
option(MOSAIQ_LINDHARD_ENABLE_KOKKOS "Enable Kokkos host parallelism" OFF)

add_library(mosaiq_lindhard_concurrency STATIC src/lindhard/concurrency/Concurrency.cpp)
add_library(mosaiq::lindhard_concurrency ALIAS mosaiq_lindhard_concurrency)
target_compile_features(mosaiq_lindhard_concurrency PUBLIC cxx_std_20)
target_include_directories(mosaiq_lindhard_concurrency
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

if(MOSAIQ_LINDHARD_ENABLE_MPI)
    find_package(MPI COMPONENTS CXX)
    if(MPI_CXX_FOUND)
        target_link_libraries(mosaiq_lindhard_concurrency PRIVATE MPI::MPI_CXX)
        target_compile_definitions(mosaiq_lindhard_concurrency PRIVATE MOSAIQ_LINDHARD_HAS_MPI=1)
    else()
        message(WARNING "MOSAIQ_LINDHARD_ENABLE_MPI=ON but MPI was not found")
    endif()
endif()

if(MOSAIQ_LINDHARD_ENABLE_KOKKOS)
    if(APPLE AND NOT OpenMP_ROOT)
        foreach(_prefix IN ITEMS /usr/local/opt/libomp /opt/homebrew/opt/libomp)
            if(EXISTS "${_prefix}")
                set(OpenMP_ROOT "${_prefix}")
                break()
            endif()
        endforeach()
    endif()
    if(APPLE AND OpenMP_ROOT AND NOT OpenMP_CXX_FOUND)
        set(OpenMP_CXX_FLAGS "-Xpreprocessor -fopenmp -I${OpenMP_ROOT}/include" CACHE STRING "" FORCE)
        set(OpenMP_CXX_LIB_NAMES "omp" CACHE STRING "" FORCE)
        set(OpenMP_omp_LIBRARY "${OpenMP_ROOT}/lib/libomp.dylib" CACHE FILEPATH "" FORCE)
    endif()
    find_package(OpenMP COMPONENTS CXX)
    find_package(Kokkos CONFIG QUIET)
    if(NOT Kokkos_FOUND)
        if(OpenMP_CXX_FOUND)
            set(Kokkos_ENABLE_OPENMP ON CACHE BOOL "" FORCE)
            set(Kokkos_ENABLE_THREADS OFF CACHE BOOL "" FORCE)
        else()
            set(Kokkos_ENABLE_OPENMP OFF CACHE BOOL "" FORCE)
            set(Kokkos_ENABLE_THREADS ON CACHE BOOL "" FORCE)
        endif()
        set(Kokkos_ENABLE_SERIAL ON CACHE BOOL "" FORCE)
        set(Kokkos_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
        set(Kokkos_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
        include(FetchContent)
        FetchContent_Declare(kokkos
            GIT_REPOSITORY https://github.com/kokkos/kokkos.git
            GIT_TAG 4.3.01
            GIT_SHALLOW TRUE)
        get_directory_property(_saved_opts COMPILE_OPTIONS)
        set_directory_properties(PROPERTIES COMPILE_OPTIONS "")
        FetchContent_MakeAvailable(kokkos)
        set_directory_properties(PROPERTIES COMPILE_OPTIONS "${_saved_opts}")
    endif()
    if(TARGET Kokkos::kokkos)
        target_link_libraries(mosaiq_lindhard_concurrency PRIVATE Kokkos::kokkos)
        target_compile_definitions(mosaiq_lindhard_concurrency PRIVATE MOSAIQ_LINDHARD_HAS_KOKKOS=1)
        if(OpenMP_CXX_FOUND)
            target_link_libraries(mosaiq_lindhard_concurrency PRIVATE OpenMP::OpenMP_CXX)
        endif()
    else()
        message(WARNING "MOSAIQ_LINDHARD_ENABLE_KOKKOS=ON but Kokkos could not be configured")
    endif()
endif()

# Default stage-1 kernel; --kernel= overrides it at run time.
set(MOSAIQ_LINDHARD_STAGE1_KERNEL "parquet" CACHE STRING
    "Default stage-1 vertex kernel (parquet, transfer, separable, all)")
set_property(CACHE MOSAIQ_LINDHARD_STAGE1_KERNEL PROPERTY STRINGS parquet transfer separable all)
if(NOT MOSAIQ_LINDHARD_STAGE1_KERNEL MATCHES "^(parquet|transfer|separable|all)$")
    message(FATAL_ERROR "MOSAIQ_LINDHARD_STAGE1_KERNEL must be parquet, transfer, separable, or all")
endif()
add_executable(stage1_kernel_select_check tests/phase1/stage1_kernel_select_check.cpp)
target_include_directories(stage1_kernel_select_check PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(stage1_kernel_select_check PRIVATE
    MOSAIQ_LINDHARD_STAGE1_KERNEL="${MOSAIQ_LINDHARD_STAGE1_KERNEL}")
target_link_libraries(stage1_kernel_select_check PRIVATE
    mosaiq::lindhard_phase1 mosaiq::lindhard_concurrency)

# Default momentum-frequency dependence; --kernel= overrides it at run time.
set(MOSAIQ_LINDHARD_DYNAMIC_KERNEL "full" CACHE STRING
    "Default dynamic vertex kernel dependence")
set_property(CACHE MOSAIQ_LINDHARD_DYNAMIC_KERNEL PROPERTY STRINGS
    full k_indep_omega_transfer k_transfer_omega_indep both_transfer all)
if(NOT MOSAIQ_LINDHARD_DYNAMIC_KERNEL MATCHES
   "^(full|k_indep_omega_transfer|k_transfer_omega_indep|both_transfer|all)$")
    message(FATAL_ERROR "invalid MOSAIQ_LINDHARD_DYNAMIC_KERNEL")
endif()
add_executable(stage1_dynamic_kernel_check tests/phase1/stage1_dynamic_kernel_check.cpp)
target_include_directories(stage1_dynamic_kernel_check PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(stage1_dynamic_kernel_check PRIVATE
    MOSAIQ_LINDHARD_DYNAMIC_KERNEL="${MOSAIQ_LINDHARD_DYNAMIC_KERNEL}")
target_link_libraries(stage1_dynamic_kernel_check PRIVATE
    mosaiq::lindhard_phase1 mosaiq::lindhard_concurrency)

add_executable(stage2_octagon_check tests/phase1/stage2_octagon_check.cpp)
target_include_directories(stage2_octagon_check PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(stage2_octagon_check PRIVATE
    mosaiq::lindhard_phase1 mosaiq::lindhard_concurrency)

add_executable(stage3_cs_flow_check tests/phase1/stage3_cs_flow_check.cpp)
target_include_directories(stage3_cs_flow_check PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(stage3_cs_flow_check PRIVATE
    mosaiq::lindhard_phase1 mosaiq::lindhard_concurrency)
