// SPDX-License-Identifier: Apache-2.0
// SPDX-FileCopyrightText: 2026 The Officina SDV Authors
#include "src/cruise_step.h"

#include <gtest/gtest.h>

#include <limits>

namespace cruise
{
namespace
{

TEST(CruiseStepTest, AtSetSpeedRequestsNoAcceleration)
{
    EXPECT_DOUBLE_EQ(CruiseStep(25.0, 25.0), 0.0);
}

TEST(CruiseStepTest, BelowSetSpeedAcceleratesInProportionToTheError)
{
    EXPECT_DOUBLE_EQ(CruiseStep(25.0, 24.0), 0.5);
}

TEST(CruiseStepTest, AboveSetSpeedDeceleratesInProportionToTheError)
{
    EXPECT_DOUBLE_EQ(CruiseStep(25.0, 27.0), -1.0);
}

TEST(CruiseStepTest, AccelerationIsClampedToTheUpperLimit)
{
    EXPECT_DOUBLE_EQ(CruiseStep(30.0, 0.0), kMaxAccelerationMps2);
    EXPECT_DOUBLE_EQ(kMaxAccelerationMps2, 2.0);
}

TEST(CruiseStepTest, DecelerationIsClampedToTheLowerLimit)
{
    EXPECT_DOUBLE_EQ(CruiseStep(0.0, 30.0), kMaxDecelerationMps2);
    EXPECT_DOUBLE_EQ(kMaxDecelerationMps2, -3.0);
}

TEST(CruiseStepTest, GainIsConfigurable)
{
    EXPECT_DOUBLE_EQ(CruiseStep(25.0, 24.0, CruiseConfig{1.5}), 1.5);
}

TEST(CruiseStepTest, InvalidInputRequestsNoAcceleration)
{
    constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
    constexpr double kInf = std::numeric_limits<double>::infinity();
    EXPECT_DOUBLE_EQ(CruiseStep(kNaN, 20.0), 0.0);
    EXPECT_DOUBLE_EQ(CruiseStep(25.0, kNaN), 0.0);
    EXPECT_DOUBLE_EQ(CruiseStep(kInf, 20.0), 0.0);
    EXPECT_DOUBLE_EQ(CruiseStep(25.0, 20.0, CruiseConfig{kNaN}), 0.0);
}

}  // namespace
}  // namespace cruise
