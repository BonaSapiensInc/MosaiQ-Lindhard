/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Kokkos backend (concurrency/detail only)
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/concurrency/ExecutionPolicy.hpp"

#include <cstddef>
#include <functional>
#include <string_view>

#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
#include <Kokkos_Core.hpp>
#endif

namespace mosaiq::lindhard::concurrency::detail {

inline void start_kokkos()
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    if (!Kokkos::is_initialized()) {
        Kokkos::initialize(Kokkos::InitializationSettings{});
    }
#endif
}

inline void stop_kokkos()
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    if (Kokkos::is_initialized() && !Kokkos::is_finalized()) {
        Kokkos::finalize();
    }
#endif
}

inline bool kokkos_running() noexcept
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    return Kokkos::is_initialized() && !Kokkos::is_finalized();
#else
    return false;
#endif
}

inline int kokkos_threads() noexcept
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    if (kokkos_running()) {
        return Kokkos::DefaultHostExecutionSpace{}.concurrency();
    }
#endif
    return 1;
}

inline std::string_view kokkos_backend_name() noexcept
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    if (kokkos_running()) {
        return Kokkos::DefaultHostExecutionSpace::name();
    }
#endif
    return "Serial";
}

inline void map_rows_serial(IndexRange range,
                            std::size_t width,
                            double* data,
                            const std::function<void(std::size_t, double*)>& kernel)
{
    for (std::size_t i = range.begin; i < range.end; ++i) {
        kernel(i, data + i * width);
    }
}

inline void map_rows_kokkos_host(IndexRange range,
                                 std::size_t rows,
                                 std::size_t width,
                                 double* data,
                                 const std::function<void(std::size_t, double*)>& kernel)
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    using HostView = Kokkos::View<double**,
                                  Kokkos::LayoutRight,
                                  Kokkos::HostSpace,
                                  Kokkos::MemoryTraits<Kokkos::Unmanaged>>;
    const HostView view(data, rows, width);
    Kokkos::parallel_for(
        "mosaiq::lindhard::concurrency::map_rows",
        Kokkos::RangePolicy<Kokkos::DefaultHostExecutionSpace,
                            Kokkos::IndexType<std::size_t>>(range.begin, range.end),
        [&](const std::size_t i) { kernel(i, &view(i, 0)); });
    Kokkos::fence();
#else
    (void)rows;
    map_rows_serial(range, width, data, kernel);
#endif
}

inline void map_kw_serial(IndexRange range,
                          std::size_t n_w,
                          std::size_t width,
                          double* data,
                          const std::function<void(std::size_t, std::size_t, double*)>& kernel)
{
    for (std::size_t f = range.begin; f < range.end; ++f) {
        kernel(f / n_w, f % n_w, data + f * width);
    }
}

inline void map_kw_kokkos_host(
    IndexRange range,
    std::size_t n_k,
    std::size_t n_w,
    std::size_t width,
    double* data,
    const std::function<void(std::size_t, std::size_t, double*)>& kernel)
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    if (range.size() == 0) {
        return;
    }
    using HostView = Kokkos::View<double***,
                                  Kokkos::LayoutRight,
                                  Kokkos::HostSpace,
                                  Kokkos::MemoryTraits<Kokkos::Unmanaged>>;
    using Policy = Kokkos::MDRangePolicy<Kokkos::DefaultHostExecutionSpace,
                                         Kokkos::Rank<2, Kokkos::Iterate::Left,
                                                      Kokkos::Iterate::Left>,
                                         Kokkos::IndexType<std::size_t>>;
    const HostView view(data, n_k, n_w, width);
    const std::size_t k0 = range.begin / n_w;
    const std::size_t k1 = (range.end + n_w - 1) / n_w;
    Kokkos::parallel_for(
        "mosaiq::lindhard::concurrency::map_kw",
        Policy(Kokkos::Array<std::size_t, 2>{k0, 0},
               Kokkos::Array<std::size_t, 2>{k1, n_w}),
        [&](const std::size_t ik, const std::size_t iw) {
            const std::size_t f = ik * n_w + iw;
            if (f >= range.begin && f < range.end) {
                kernel(ik, iw, &view(ik, iw, 0));
            }
        });
    Kokkos::fence();
#else
    (void)n_k;
    map_kw_serial(range, n_w, width, data, kernel);
#endif
}

}  // namespace mosaiq::lindhard::concurrency::detail
