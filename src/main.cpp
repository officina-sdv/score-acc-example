// SPDX-License-Identifier: Apache-2.0
// SPDX-FileCopyrightText: 2026 The Officina SDV Authors
//
// score_acc_example: runs the cruise control step at 10 Hz against a simulated
// speed signal and logs through S-CORE mw::log. Runs until SIGINT or SIGTERM.

#include "src/cruise_step.h"

#include "score/mw/log/logging.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <thread>

namespace
{

constexpr const char* kVersion{"0.1.0"};
constexpr std::chrono::milliseconds kPeriod{100};  // 10 Hz
constexpr int kCyclesPerSecond{10};
constexpr double kDtS{0.1};
constexpr double kPi{3.14159265358979323846};
constexpr double kMpsPerKph{1.0 / 3.6};

std::atomic<bool> g_running{true};

extern "C" void OnSignal(int /*signal*/)
{
    g_running.store(false);
}

/// Simulated vehicle: the speed follows the acceleration request, disturbed by a
/// slowly changing road grade.
class SimulatedVehicle
{
  public:
    explicit SimulatedVehicle(const double speed_mps) : speed_mps_{speed_mps} {}

    double speed_mps() const { return speed_mps_; }

    void Advance(const double acceleration_mps2, const double time_s)
    {
        const double grade_mps2 = -0.4 * std::sin(2.0 * kPi * time_s / 20.0);
        speed_mps_ = std::max(0.0, speed_mps_ + (acceleration_mps2 + grade_mps2) * kDtS);
    }

  private:
    double speed_mps_;
};

/// Set speed profile: 100 km/h, then 80 km/h, alternating every 30 s.
double SetSpeedMps(const double time_s)
{
    const bool high = static_cast<long>(time_s / 30.0) % 2 == 0;
    return (high ? 100.0 : 80.0) * kMpsPerKph;
}

template <typename... Args>
std::string Format(const char* format, const Args... args)
{
    char buffer[160];
    (void)std::snprintf(buffer, sizeof(buffer), format, args...);
    return std::string{buffer};
}

}  // namespace

int main()
{
    struct sigaction action{};
    action.sa_handler = OnSignal;
    sigemptyset(&action.sa_mask);
    (void)sigaction(SIGINT, &action, nullptr);
    (void)sigaction(SIGTERM, &action, nullptr);

    const cruise::CruiseConfig config{};
    score::mw::log::LogInfo() << Format("score-acc-example %s starting", kVersion);
    score::mw::log::LogInfo() << Format("cruise step: gain %.2f 1/s, acceleration limits [%+.1f, %+.1f] m/s^2",
                                        config.gain_per_s,
                                        cruise::kMaxDecelerationMps2,
                                        cruise::kMaxAccelerationMps2);
    score::mw::log::LogInfo() << "control loop at 10 Hz on a simulated speed signal; set speed 100 km/h and 80 km/h, "
                                 "alternating every 30 s";
    score::mw::log::LogInfo() << "running; stop with Ctrl+C (SIGINT) or SIGTERM";

    SimulatedVehicle vehicle{80.0 * kMpsPerKph};
    long cycle{0};
    auto next = std::chrono::steady_clock::now();
    while (g_running.load())
    {
        const double time_s = static_cast<double>(cycle) * kDtS;
        const double set_speed_mps = SetSpeedMps(time_s);
        const double acceleration_mps2 = cruise::CruiseStep(set_speed_mps, vehicle.speed_mps(), config);
        if (cycle % kCyclesPerSecond == 0)
        {
            score::mw::log::LogInfo() << Format("t=%4.0f s  set %5.1f km/h  speed %5.1f km/h  request %+5.2f m/s^2",
                                                time_s,
                                                set_speed_mps / kMpsPerKph,
                                                vehicle.speed_mps() / kMpsPerKph,
                                                acceleration_mps2);
        }
        vehicle.Advance(acceleration_mps2, time_s);
        ++cycle;
        next += kPeriod;
        std::this_thread::sleep_until(next);
    }

    score::mw::log::LogInfo() << Format("stopping after %ld cycles", cycle);
    return EXIT_SUCCESS;
}
