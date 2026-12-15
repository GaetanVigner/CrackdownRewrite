#include "process_scheduling.h"

#include <chrono>
#include <thread>

#include <fmt/format.h>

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

namespace crackdown {
namespace {

// Mean wall time of a 1 ms sleep, in ms, over a few samples.
double TimeShortSleep() {
  constexpr int kSamples = 8;
  const auto begin = std::chrono::steady_clock::now();
  for (int i = 0; i < kSamples; ++i) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  const std::chrono::duration<double, std::milli> spent = std::chrono::steady_clock::now() - begin;
  return spent.count() / kSamples;
}

#if defined(_WIN32)
// Older SDK headers lack this flag (Windows 11).
#ifndef PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION
#define PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION 0x4
#endif

bool OptOutOfPowerThrottling() {
  PROCESS_POWER_THROTTLING_STATE state = {};
  state.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
  // Each bit set in the control mask with its bit clear in the state mask means "never throttle this".
  state.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED | PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;
  state.StateMask = 0;
  return SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof(state)) != FALSE;
}
#endif

}  // namespace

std::string TuneProcessScheduling() {
  const double before = TimeShortSleep();
#if defined(_WIN32)
  const bool timer = timeBeginPeriod(1) == TIMERR_NOERROR;  // never ended: it lasts until the process exits
  const bool throttling_off = OptOutOfPowerThrottling();
  return fmt::format("1 ms sleep: {:.1f} ms before, {:.1f} ms after (1 ms timer: {}, power throttling off: {})",
                     before, TimeShortSleep(), timer ? "yes" : "no", throttling_off ? "yes" : "no");
#else
  return fmt::format("1 ms sleep: {:.1f} ms", before);
#endif
}

}  // namespace crackdown
