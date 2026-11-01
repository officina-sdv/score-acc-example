// SPDX-License-Identifier: Apache-2.0
// SPDX-FileCopyrightText: 2026 The Officina SDV Authors
#include "src/cruise_step.h"

#include <algorithm>
#include <cmath>

namespace cruise
{

double CruiseStep(const double set_speed_mps, const double current_speed_mps, const CruiseConfig& config)
{
    if (!std::isfinite(set_speed_mps) || !std::isfinite(current_speed_mps) || !std::isfinite(config.gain_per_s))
    {
        return 0.0;
    }
    const double request = config.gain_per_s * (set_speed_mps - current_speed_mps);
    return std::clamp(request, kMaxDecelerationMps2, kMaxAccelerationMps2);
}

}  // namespace cruise
