/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — Phase 1 convergence label firewall
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Three labels only:
 *   HEDIN_SK_BASELINE   alpha=0.35, Mix residual
 *   SMOKE_OUTER_PARQUET alpha=1.0, algebraic r_schur only
 *   PHYSICS_SC          always false, no setter
 * r_schur is never merged with Mix / SC residuals.
 * ========================================================================== */

#pragma once

#include "mosaiq/lindhard/phase1/Phase1Guards.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace mosaiq::lindhard::phase1 {

enum class ConvergenceLabel {
    HedinSkBaseline,
    SmokeOuterParquet,
    PhysicsSc,
};

inline constexpr double hedin_sk_baseline_alpha = 0.35;
inline constexpr double smoke_outer_parquet_alpha = 1.0;

[[nodiscard]] inline constexpr std::string_view label_name(
    ConvergenceLabel label) noexcept
{
    switch (label) {
    case ConvergenceLabel::HedinSkBaseline:
        return "HEDIN_SK_BASELINE";
    case ConvergenceLabel::SmokeOuterParquet:
        return "SMOKE_OUTER_PARQUET";
    case ConvergenceLabel::PhysicsSc:
        return "PHYSICS_SC";
    }
    return "PHYSICS_SC";
}

/// Label firewall. physics_sc_claimed has no setter and is always false.
class ConvergenceStamp {
public:
    [[nodiscard]] static ConvergenceStamp make_hedin_sk_baseline(
        double r_mix_G,
        double r_mix_D) noexcept
    {
        ConvergenceStamp stamp;
        stamp.label_ = ConvergenceLabel::HedinSkBaseline;
        stamp.alpha_ = hedin_sk_baseline_alpha;
        stamp.r_mix_G_ = r_mix_G;
        stamp.r_mix_D_ = r_mix_D;
        stamp.r_schur_recorded_ = false;
        stamp.r_schur_ = 0.0;
        return stamp;
    }

    [[nodiscard]] static ConvergenceStamp make_smoke_outer_parquet(
        double r_schur) noexcept
    {
        ConvergenceStamp stamp;
        stamp.label_ = ConvergenceLabel::SmokeOuterParquet;
        stamp.alpha_ = smoke_outer_parquet_alpha;
        stamp.r_mix_G_ = 0.0;
        stamp.r_mix_D_ = 0.0;
        stamp.r_schur_recorded_ = true;
        stamp.r_schur_ = r_schur;
        return stamp;
    }

    /// PHYSICS_SC is a permanent non-claim. Construction does not promote.
    [[nodiscard]] static ConvergenceStamp make_physics_sc_nonclaim() noexcept
    {
        ConvergenceStamp stamp;
        stamp.label_ = ConvergenceLabel::PhysicsSc;
        stamp.alpha_ = 0.0;
        stamp.r_mix_G_ = 0.0;
        stamp.r_mix_D_ = 0.0;
        stamp.r_schur_recorded_ = false;
        stamp.r_schur_ = 0.0;
        return stamp;
    }

    [[nodiscard]] ConvergenceLabel label() const noexcept { return label_; }
    [[nodiscard]] double alpha() const noexcept { return alpha_; }
    [[nodiscard]] double r_mix_G() const noexcept { return r_mix_G_; }
    [[nodiscard]] double r_mix_D() const noexcept { return r_mix_D_; }
    [[nodiscard]] bool r_schur_recorded() const noexcept
    {
        return r_schur_recorded_;
    }
    [[nodiscard]] double r_schur() const noexcept { return r_schur_; }

    [[nodiscard]] static constexpr bool physics_sc_claimed() noexcept
    {
        return false;
    }
    [[nodiscard]] static constexpr bool parquet_sc_claimed() noexcept
    {
        return false;
    }
    [[nodiscard]] static constexpr bool a5_sc_complete() noexcept
    {
        return false;
    }

    /// Algebraic smoke residual is not an SC residual.
    [[nodiscard]] bool algebraic_ok(double gate = 1.0e-8) const noexcept
    {
        return label_ == ConvergenceLabel::SmokeOuterParquet &&
               r_schur_recorded_ && r_schur_ < gate;
    }

    void require_firewall() const
    {
        if (physics_sc_claimed() || parquet_sc_claimed() || a5_sc_complete()) {
            throw std::logic_error("Phase 1 label firewall breached");
        }
        if (label_ == ConvergenceLabel::SmokeOuterParquet &&
            physics_sc_claimed()) {
            throw std::logic_error(
                "SMOKE_OUTER_PARQUET cannot raise physics_sc_claimed");
        }
        if (label_ == ConvergenceLabel::HedinSkBaseline && r_schur_recorded_) {
            throw std::logic_error(
                "HEDIN_SK_BASELINE must not record r_schur as its Mix residual");
        }
    }

private:
    ConvergenceStamp() = default;

    ConvergenceLabel label_{ConvergenceLabel::PhysicsSc};
    double alpha_{0.0};
    double r_mix_G_{0.0};
    double r_mix_D_{0.0};
    bool r_schur_recorded_{false};
    double r_schur_{0.0};
};

[[nodiscard]] inline bool smoke_log_contains_physics_pass(
    std::string_view log) noexcept
{
    return log.find("PHYSICS PASS") != std::string_view::npos;
}

inline void require_smoke_log_firewall(std::string_view log)
{
    if (smoke_log_contains_physics_pass(log)) {
        throw std::logic_error(
            "Phase 1 smoke log must not contain PHYSICS PASS");
    }
    if (physics_sc_claimed) {
        throw std::logic_error("physics_sc_claimed must stay false");
    }
}

[[nodiscard]] inline std::string format_convergence_log(
    const ConvergenceStamp& stamp)
{
    stamp.require_firewall();
    std::ostringstream out;
    out << "track=" << label_name(stamp.label())
        << " alpha=" << stamp.alpha();
    if (stamp.label() == ConvergenceLabel::HedinSkBaseline) {
        out << " r_mix_G=" << stamp.r_mix_G()
            << " r_mix_D=" << stamp.r_mix_D()
            << " r_schur=n/a";
    } else if (stamp.label() == ConvergenceLabel::SmokeOuterParquet) {
        out << " r_schur=" << stamp.r_schur()
            << " r_mix_G=n/a";
    } else {
        out << " r_mix_G=n/a r_schur=n/a";
    }
    out << " physics_sc_claimed=0";
    const std::string line = out.str();
    require_smoke_log_firewall(line);
    return line;
}

static_assert(ConvergenceStamp::physics_sc_claimed() == false);
static_assert(physics_sc_claimed == false);

}  // namespace mosaiq::lindhard::phase1
