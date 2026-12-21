/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 Hedin kernel view
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Read-only P / W / Gamma / Sigma view over TriadSpan, plus lambda in [0,1].
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/TriadSpan.hpp"

#include <stdexcept>

namespace mosaiq::lindhard::phase1 {

enum class SpinChannel {
    Majority,
    Minority,
    TransversePlus,
    ChargeSum,
};

enum class HedinSlot {
    P,
    W,
    Gamma,
    Sigma,
};

/// Read-only stage-machine view. Does not own triad buffers.
template<typename T>
struct HedinKernelView {
    TriadSpan<const T> P{};
    TriadSpan<const T> W{};
    TriadSpan<const T> Gamma{};
    TriadSpan<const T> Sigma{};
    SpinChannel channel{SpinChannel::ChargeSum};
    double lambda{0.0};

    void require_lambda() const
    {
        if (!(lambda >= 0.0 && lambda <= 1.0)) {
            throw std::invalid_argument(
                "HedinKernelView: lambda must lie in [0,1]");
        }
    }

    void require_extents() const
    {
        require_lambda();
        P.require_extents();
        W.require_extents();
        Gamma.require_extents();
        Sigma.require_extents();
    }

    [[nodiscard]] const TriadSpan<const T>& slot(HedinSlot which) const
    {
        require_extents();
        switch (which) {
        case HedinSlot::P:
            return P;
        case HedinSlot::W:
            return W;
        case HedinSlot::Gamma:
            return Gamma;
        case HedinSlot::Sigma:
            return Sigma;
        }
        throw std::invalid_argument("HedinKernelView: unknown Hedin slot");
    }
};

template<typename T>
[[nodiscard]] HedinKernelView<T> make_hedin_kernel_view(
    TriadSpan<const T> P,
    TriadSpan<const T> W,
    TriadSpan<const T> Gamma,
    TriadSpan<const T> Sigma,
    SpinChannel channel,
    double lambda)
{
    HedinKernelView<T> view{P, W, Gamma, Sigma, channel, lambda};
    view.require_extents();
    return view;
}

/// Charge and spin continuation axes stay separate: v -> lambda v, I -> lambda I.
[[nodiscard]] inline constexpr double continuation_scale(double lambda,
                                                         double coupling) noexcept
{
    return lambda * coupling;
}

}  // namespace mosaiq::lindhard::phase1
