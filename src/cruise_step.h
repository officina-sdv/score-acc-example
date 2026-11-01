// SPDX-License-Identifier: Apache-2.0
// SPDX-FileCopyrightText: 2026 The Officina SDV Authors
//
// One step of a minimal cruise controller: set speed and current speed in,
// acceleration request out.

#ifndef SCORE_ACC_EXAMPLE_CRUISE_STEP_H
#define SCORE_ACC_EXAMPLE_CRUISE_STEP_H

namespace cruise
{

/// Largest acceleration request, in m/s^2.
inline constexpr double kMaxAccelerationMps2{2.0};
/// Largest deceleration request (negative), in m/s^2.
inline constexpr double kMaxDecelerationMps2{-3.0};

struct CruiseConfig
{
    /// Proportional gain from speed error (m/s) to acceleration (m/s^2), in 1/s.
    double gain_per_s{0.5};
};

/// Returns the acceleration request in m/s^2 for one control step, clamped to
/// [kMaxDecelerationMps2, kMaxAccelerationMps2]. Speeds are in m/s.
/// Returns 0 (no request) when an input is not a finite number.
double CruiseStep(double set_speed_mps, double current_speed_mps, const CruiseConfig& config = CruiseConfig{});

}  // namespace cruise

#endif  // SCORE_ACC_EXAMPLE_CRUISE_STEP_H
