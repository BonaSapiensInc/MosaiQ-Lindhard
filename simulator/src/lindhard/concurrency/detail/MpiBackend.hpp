/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — MPI backend (concurrency/detail only)
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/concurrency/MpiEnvironment.hpp"

#include <cstddef>
#include <cstdlib>
#include <stdexcept>
#include <vector>

#ifdef MOSAIQ_LINDHARD_HAS_MPI
#include <mpi.h>
#endif

namespace mosaiq::lindhard::concurrency::detail {

inline bool start_mpi(int& argc, char**& argv)
{
#ifdef MOSAIQ_LINDHARD_HAS_MPI
    int initialized = 0;
    MPI_Initialized(&initialized);
    if (initialized == 0) {
        int provided = 0;
        // Only the master thread of each rank calls MPI.
        MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
        return true;
    }
#else
    (void)argc;
    (void)argv;
#endif
    return false;
}

inline void stop_mpi()
{
#ifdef MOSAIQ_LINDHARD_HAS_MPI
    int finalized = 0;
    MPI_Finalized(&finalized);
    if (finalized == 0) {
        MPI_Finalize();
    }
#endif
}

[[noreturn]] inline void abort_mpi(int code)
{
#ifdef MOSAIQ_LINDHARD_HAS_MPI
    MPI_Abort(MPI_COMM_WORLD, code);
#endif
    std::_Exit(code);
}

class WorldCommunicator final : public IMpiCommunicator {
public:
    [[nodiscard]] int rank() const noexcept override
    {
        int value = 0;
#ifdef MOSAIQ_LINDHARD_HAS_MPI
        MPI_Comm_rank(MPI_COMM_WORLD, &value);
#endif
        return value;
    }

    [[nodiscard]] int size() const noexcept override
    {
        int value = 1;
#ifdef MOSAIQ_LINDHARD_HAS_MPI
        MPI_Comm_size(MPI_COMM_WORLD, &value);
#endif
        return value;
    }
};

/// In-place gather of contiguous owned blocks. offsets has ranks + 1 entries
/// counted in doubles.
inline void allgather_blocks(double* data, const std::vector<std::size_t>& offsets)
{
#ifdef MOSAIQ_LINDHARD_HAS_MPI
    const std::size_t ranks = offsets.size() - 1;
    std::vector<int> counts(ranks);
    std::vector<int> displs(ranks);
    for (std::size_t r = 0; r < ranks; ++r) {
        counts[r] = static_cast<int>(offsets[r + 1] - offsets[r]);
        displs[r] = static_cast<int>(offsets[r]);
    }
    if (MPI_Allgatherv(MPI_IN_PLACE, 0, MPI_DATATYPE_NULL, data, counts.data(),
                       displs.data(), MPI_DOUBLE, MPI_COMM_WORLD) != MPI_SUCCESS) {
        throw std::runtime_error("concurrency: allgather failed");
    }
#else
    (void)data;
    (void)offsets;
#endif
}

}  // namespace mosaiq::lindhard::concurrency::detail
