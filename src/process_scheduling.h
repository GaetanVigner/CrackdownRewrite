#pragma once

#include <string>

namespace crackdown {

// Windows: asks for a 1 ms system timer for the rest of the run and opts the process out of power throttling
// (EcoQoS), so the game's short sleeps keep their length. Returns a line for the log: how long a 1 ms sleep took
// before and after. Elsewhere it only measures.
std::string TuneProcessScheduling();

}  // namespace crackdown
