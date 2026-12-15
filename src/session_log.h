#pragma once

#include <filesystem>
#include <optional>

namespace crackdown {

// Registers the clean-exit finalizer once. With Detailed logging off, a normal process exit then
// discards this run's log; with it on, the log is kept. Call after logging is initialized.
void InstallSessionLogCleanup();

// Discards this run's log when Detailed logging is off. Idempotent and never deletes a log that
// already contains a CRASH REPORT. Call before a controlled hard exit, and at normal exit through
// atexit.
void FinalizeSessionLog();

// A process that starts its replacement hands it the active log: Begin sets the inherited path,
// Cancel clears it when the replacement could not be started, and the child
// takes it once the previous process has exited. `same_process`: the next image runs in this very process (exec).
void BeginSessionLogHandoff(bool same_process = false);
void CancelSessionLogHandoff();
std::optional<std::filesystem::path> TakeInheritedSessionLog();

}  // namespace crackdown
