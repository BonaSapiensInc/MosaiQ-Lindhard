/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 non-owning R/A/K triad view
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * norb-agnostic. Does not copy Keldysh headers. Does not own buffers.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <cstddef>
#include <span>
#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

enum class KeldyshRail {
    R,
    A,
    K,
};

/// Non-owning row-major view of one Keldysh triad.
template<typename T>
struct TriadSpan {
    std::size_t rows{0};
    std::size_t cols{0};
    std::span<T> R{};
    std::span<T> A{};
    std::span<T> K{};

    [[nodiscard]] constexpr bool empty() const noexcept
    {
        return rows == 0 || cols == 0;
    }

    [[nodiscard]] constexpr std::size_t size() const noexcept
    {
        return rows * cols;
    }

    [[nodiscard]] constexpr bool extents_match() const noexcept
    {
        const std::size_t n = rows * cols;
        return R.size() == n && A.size() == n && K.size() == n;
    }

    void require_extents() const
    {
        if (!extents_match()) {
            throw std::invalid_argument(
                "TriadSpan: R/A/K size must equal rows*cols");
        }
    }

    [[nodiscard]] std::span<T> rail(KeldyshRail which)
    {
        require_extents();
        switch (which) {
        case KeldyshRail::R:
            return R;
        case KeldyshRail::A:
            return A;
        case KeldyshRail::K:
            return K;
        }
        throw std::invalid_argument("TriadSpan: unknown Keldysh rail");
    }

    [[nodiscard]] std::span<const T> rail(KeldyshRail which) const
    {
        require_extents();
        switch (which) {
        case KeldyshRail::R:
            return R;
        case KeldyshRail::A:
            return A;
        case KeldyshRail::K:
            return K;
        }
        throw std::invalid_argument("TriadSpan: unknown Keldysh rail");
    }
};

template<typename T>
[[nodiscard]] TriadSpan<T> make_triad_span(std::span<T> R,
                                           std::span<T> A,
                                           std::span<T> K,
                                           std::size_t rows,
                                           std::size_t cols)
{
    TriadSpan<T> view{rows, cols, R, A, K};
    view.require_extents();
    return view;
}

/// Optional norb check at construction sites. Views themselves stay norb-agnostic.
inline void require_triad_norb(std::size_t norb)
{
    require_phase1_norb(norb);
}

}  // namespace mosaiq::lindhard::phase1
