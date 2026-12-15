// From TRG Launcher 1.1.0 (MIT, TekRantGaming), trg/game_helpers.h: only the scheduling helper is kept.
#pragma once

#include <string>

namespace trg {

// Asks the OS for game-friendly scheduling. On Windows: 1 ms timer resolution
// (since Windows 10 2004 a process's short sleeps last ~15.6 ms unless it asks
// itself) and no power throttling (Windows 11 may otherwise run the game on
// efficiency cores and drop the timer request while the window is covered).
// Returns a line for the log with the measured length of a 1 ms sleep.
std::string TuneProcessScheduling();

}  // namespace trg
