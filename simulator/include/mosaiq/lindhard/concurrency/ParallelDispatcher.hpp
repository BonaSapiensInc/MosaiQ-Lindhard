/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — physics-facing dispatcher
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Mirrors MosaiQ-Keldysh ParallelDispatcher. The k-point decomposition
 * follows the DistributedKPointMesh design in Keldysh docs/08 §6.2.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/concurrency/ExecutionPolicy.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>

namespace mosaiq::lindhard::concurrency {

/// Deterministic contiguous block decomposition of [0, count).
class DistributedKPointMesh {
public:
    DistributedKPointMesh(std::size_t count, int ranks);

    [[nodiscard]] IndexRange local_range(int rank) const;
    [[nodiscard]] int owner(std::size_t k) const;
    [[nodiscard]] std::size_t count() const noexcept { return count_; }
    [[nodiscard]] int ranks() const noexcept { return ranks_; }

private:
    std::size_t count_{0};
    int ranks_{1};
};

/// Outer (k, omega) index space split over ranks. Ranks take contiguous
/// k blocks; when there are more ranks than k points, or to even out the
/// load, the flattened (k-major, omega-minor) range is split instead, so a
/// k row may be shared along omega.
class DistributedKOmegaMesh {
public:
    DistributedKOmegaMesh(std::size_t n_k, std::size_t n_w, int ranks);

    /// Owned half-open range in flattened (ik * n_w + iw) order.
    [[nodiscard]] IndexRange local_range(int rank) const;
    [[nodiscard]] bool splits_frequency() const noexcept { return split_w_; }

private:
    std::size_t n_k_{0};
    std::size_t n_w_{0};
    int ranks_{1};
    bool split_w_{false};
};

class ParallelDispatcher {
public:
    using RowKernel = std::function<void(std::size_t, double*)>;
    using CellKernel = std::function<void(std::size_t, std::size_t, double*)>;

    ParallelDispatcher() noexcept = default;
    explicit ParallelDispatcher(SerialPolicy) noexcept {}
    explicit ParallelDispatcher(KokkosHostPolicy) noexcept
        : backend_{Backend::KokkosHost}
    {
    }
    explicit ParallelDispatcher(MpiKokkosPolicy) noexcept
        : backend_{Backend::MpiKokkos}
    {
    }

    /// Independent updates of a row-major [rows x width] buffer. Every rank
    /// holds the complete buffer on return.
    void map_rows(std::size_t rows,
                  std::size_t width,
                  std::span<double> out,
                  const RowKernel& kernel) const;

    /// Independent updates of a [n_k x n_w x width] buffer.
    void map_kw(std::size_t n_k,
                std::size_t n_w,
                std::size_t width,
                std::span<double> out,
                const CellKernel& kernel) const;

    [[nodiscard]] int ranks() const noexcept;
    [[nodiscard]] bool uses_kokkos() const noexcept;
    [[nodiscard]] static constexpr ReductionOrderTag reduction_order() noexcept
    {
        return ReductionOrderTag::StrictBitwise;
    }

    [[nodiscard]] static bool kokkos_runtime_available() noexcept;
    [[nodiscard]] static bool mpi_runtime_available() noexcept;

private:
    enum class Backend : std::uint8_t {
        Serial,
        KokkosHost,
        MpiKokkos,
    };

    Backend backend_{Backend::Serial};
};

}  // namespace mosaiq::lindhard::concurrency
