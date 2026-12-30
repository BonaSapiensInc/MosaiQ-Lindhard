/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — execution-policy tags
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Mirrors MosaiQ-Keldysh src/concurrency/ExecutionPolicy.hpp.
 * Public headers carry no Kokkos or MPI symbols.
 * ========================================================================== */

#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace mosaiq::lindhard::concurrency {

/// Serial reference order.
struct SerialPolicy {};

/// Kokkos host backend on one process.
struct KokkosHostPolicy {};

/// MPI ranks, each running its owned rows on the Kokkos host backend.
struct MpiKokkosPolicy {};

/// Half-open index interval `[begin, end)`.
struct IndexRange {
    std::size_t begin{0};
    std::size_t end{0};

    [[nodiscard]] constexpr std::size_t size() const noexcept
    {
        return end >= begin ? end - begin : 0;
    }
};

enum class ReductionOrderTag : std::uint8_t {
    SerialReference,
    StrictBitwise,
};

[[nodiscard]] constexpr std::string_view policy_name(SerialPolicy) noexcept
{
    return "Serial";
}

[[nodiscard]] constexpr std::string_view policy_name(KokkosHostPolicy) noexcept
{
    return "KokkosHost";
}

[[nodiscard]] constexpr std::string_view policy_name(MpiKokkosPolicy) noexcept
{
    return "MpiKokkos";
}

}  // namespace mosaiq::lindhard::concurrency
