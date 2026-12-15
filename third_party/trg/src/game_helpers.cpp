// From TRG Launcher 1.1.0 (MIT, TekRantGaming), src/game_helpers.cpp: only the scheduling helper is kept.
#include "trg/game_helpers.h"

#include <chrono>
#include <cstdio>
#include <thread>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <timeapi.h>
#endif

namespace trg {
namespace {

// Average real length of a 1 ms sleep, in milliseconds.
double MeasureSleep1() {
  using Clock = std::chrono::steady_clock;
  const auto start = Clock::now();
  for (int i = 0; i < 10; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(1));
  return std::chrono::duration<double, std::milli>(Clock::now() - start).count() / 10;
}

}  // namespace

std::string TuneProcessScheduling() {
#if defined(_WIN32)
  const double before = MeasureSleep1();
  const bool timer = timeBeginPeriod(1) == TIMERR_NOERROR;  // held until exit
  PROCESS_POWER_THROTTLING_STATE throttling{};
  throttling.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
  throttling.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED | PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;
  throttling.StateMask = 0;  // opt out of both
  const bool power = SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &throttling, sizeof(throttling));
  char line[160];
  std::snprintf(line, sizeof(line), "1 ms sleep took %.1f ms, now %.1f ms (timer %s, power throttling off %s)", before,
                MeasureSleep1(), timer ? "1 ms" : "unchanged", power ? "yes" : "no");
  return line;
#else
  char line[64];
  std::snprintf(line, sizeof(line), "1 ms sleep takes %.1f ms", MeasureSleep1());
  return line;
#endif
}

}  // namespace trg
