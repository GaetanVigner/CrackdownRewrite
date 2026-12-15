#pragma once

#include <algorithm>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

inline constexpr char kWindowTitle[] = "Crackdown Recompiled";

namespace crackdown {

// ImGui and the settings file take UTF-8 paths.
std::string Utf8(const std::filesystem::path& path);
std::filesystem::path PathFromUtf8(const std::string& utf8);

// The folder the player sees the program in: the executable's, or the AppImage's.
std::filesystem::path PortFolder();

// The next free <name>_NNN.log in `folder`, which is created. Empty when it cannot be created.
std::filesystem::path NextLogFile(const std::filesystem::path& folder, std::string_view name);

// Windows: caches the current run's log file and installs the unhandled exception filter that appends
// a CRASH REPORT block to it. A no-op on Linux.
void InstallCrashReports();

// The architecture this build runs as ("x86-64", "arm64", ...), for the startup log line.
const char* ArchitectureName();

// The graphics backend the xenos GPU plugin uses here.
const char* GraphicsBackendName();

struct UiFontFiles {
  std::filesystem::path regular, semibold, bold;
};
UiFontFiles FindUiFonts();

// Names the application to the Linux desktop; SDL uses it as the Wayland app_id and the X11 WM_CLASS class, so it
// has to be set before the window is created. A no-op on Windows.
void SetApplicationId();

// Gives the window the application icon. Windows takes it from the executable's resources; on Linux SDL does not.
void ApplyWindowIcon();

// Shows a message that needs no GPU. Windows uses a message box; Linux draws on an SDL surface because SDL's own
// message box runs zenity first, which can stall before any window appears.
void ShowFatalMessage(const std::string& text);

// False when no window can be created because the session has no usable display; logs why and flushes the log.
bool GraphicalSessionAvailable();

struct GraphicsFallbackInfo {
  std::string game_dir;
  std::string game_files_status;
  bool game_files_ready = false;
};

// Tells the player that graphics could not start. Windows shows a message box. Linux opens a window drawn on an SDL
// surface with no GPU: it shows the game files and graphics status, and Play explains the failure. Returns when the
// player closes it.
void ShowGraphicsError(const GraphicsFallbackInfo& info);

struct MonitorInfo {
  int left = 0, top = 0;                // physical pixels
  int width = 0, height = 0;
  int work_width = 0, work_height = 0;  // without the taskbar
  float scale = 1.0f;                   // display scaling
  bool primary = false;
};

// In the order ReXGlue's `monitor` setting numbers them: the primary display, then the system's order.
std::vector<MonitorInfo> ListMonitors();

// The display a `monitor` setting names. 0 (Default) and 1 are the primary display.
MonitorInfo MonitorForSetting(int monitor);

// Logs when the window did not open on the display the monitor setting names.
void CheckWindowDisplay(void* native_window, int monitor);

}  // namespace crackdown
