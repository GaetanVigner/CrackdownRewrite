#include "platform.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <sstream>
#include <string>
#include <string_view>

#if defined(_WIN32)
#include <windows.h>
#include <shellscalingapi.h>
#else
#include <unistd.h>

#include <SDL3/SDL.h>
#endif

#include <fmt/format.h>
#include <imgui.h>

#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/logging.h>

#include "active_log.h"
#include "crash_report.h"
#include "dpi.h"
#include "session_log.h"

#if defined(_WIN32)
// The NVIDIA Optimus and AMD switchable graphics drivers run programs exporting these on the discrete GPU.
extern "C" {
__declspec(dllexport) DWORD NvOptimusEnablement = 1;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

namespace crackdown {
namespace {

#if defined(_WIN32)
constexpr char kGraphicsUnavailableText[] =
    "The graphics system could not start. Crackdown needs a graphics driver with Direct3D 12. Update the driver and "
    "start the game again. The log folder next to the program has the details.";
#else
constexpr char kGraphicsUnavailableText[] =
    "The graphics system could not start. Crackdown needs a working Vulkan graphics driver, such as Mesa (AMD and "
    "Intel) or the NVIDIA driver. Install or update it and start the game again. The log folder next to the "
    "AppImage has the details.";
#endif

#if defined(_WIN32)

BOOL CALLBACK AddMonitor(HMONITOR monitor, HDC, LPRECT, LPARAM user) {
  MONITORINFO info{};
  info.cbSize = sizeof(info);
  if (!GetMonitorInfoW(monitor, &info)) {
    return TRUE;
  }
  MonitorInfo found;
  found.left = info.rcMonitor.left;
  found.top = info.rcMonitor.top;
  found.width = info.rcMonitor.right - info.rcMonitor.left;
  found.height = info.rcMonitor.bottom - info.rcMonitor.top;
  found.work_width = info.rcWork.right - info.rcWork.left;
  found.work_height = info.rcWork.bottom - info.rcWork.top;
  found.primary = (info.dwFlags & MONITORINFOF_PRIMARY) != 0;
  UINT dpi_x = 0;
  UINT dpi_y = 0;
  if (SUCCEEDED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi_x, &dpi_y))) {
    found.scale = DpiScaleFromDpi(dpi_x);
  }
  reinterpret_cast<std::vector<MonitorInfo>*>(user)->push_back(found);
  return TRUE;
}

#else

constexpr char kApplicationId[] = "io.github.saulob.crackdown";
constexpr char kIconName[] = "crackdown.png";

struct FontFamily {
  const char* regular;
  const char* semibold;
  const char* bold;
};
// The first family whose regular face exists wins.
constexpr FontFamily kFontFamilies[] = {
    {"/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf", "/usr/share/fonts/truetype/noto/NotoSans-SemiBold.ttf",
     "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf"},
    {"/usr/share/fonts/noto/NotoSans-Regular.ttf", "/usr/share/fonts/noto/NotoSans-SemiBold.ttf",
     "/usr/share/fonts/noto/NotoSans-Bold.ttf"},
    {"/usr/share/fonts/google-noto/NotoSans-Regular.ttf", "/usr/share/fonts/google-noto/NotoSans-SemiBold.ttf",
     "/usr/share/fonts/google-noto/NotoSans-Bold.ttf"},
    {"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", nullptr, "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"},
    {"/usr/share/fonts/TTF/DejaVuSans.ttf", nullptr, "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf"},
    {"/usr/share/fonts/dejavu/DejaVuSans.ttf", nullptr, "/usr/share/fonts/dejavu/DejaVuSans-Bold.ttf"},
    {"/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf", nullptr,
     "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"},
    {"/usr/share/fonts/liberation/LiberationSans-Regular.ttf", nullptr,
     "/usr/share/fonts/liberation/LiberationSans-Bold.ttf"},
};

// ReXGlue's native window handle is empty here, and the game's window is the only one.
SDL_Window* MainWindow() {
  int count = 0;
  SDL_Window** windows = SDL_GetWindows(&count);
  SDL_Window* window = windows && count > 0 ? windows[0] : nullptr;
  SDL_free(windows);
  return window;
}

std::filesystem::path IconFile() {
  return rex::filesystem::GetExecutableFolder() / ".." / "share" / "icons" / "hicolor" / "256x256" / "apps" /
         kIconName;
}

#endif

}  // namespace

std::string Utf8(const std::filesystem::path& path) {
  const std::u8string s = path.u8string();
  return std::string(s.begin(), s.end());
}

std::filesystem::path PathFromUtf8(const std::string& utf8) {
  return std::filesystem::path(std::u8string(utf8.begin(), utf8.end()));
}

std::filesystem::path PortFolder() {
#if !defined(_WIN32)
  // An AppImage runs from a read-only mount that is gone once it exits.
  if (const char* appimage = std::getenv("APPIMAGE"); appimage && *appimage) {
    return std::filesystem::path(appimage).parent_path();
  }
#endif
  return rex::filesystem::GetExecutableFolder();
}

std::filesystem::path NextLogFile(const std::filesystem::path& folder, std::string_view name) {
  std::error_code ec;
  std::filesystem::create_directories(folder, ec);
  if (!std::filesystem::is_directory(folder, ec)) {
    return {};
  }
  const std::string prefix = std::string(name) + "_";
  int last = 0;
  for (const auto& entry : std::filesystem::directory_iterator(folder, ec)) {
    const std::string file = entry.path().filename().string();
    if (file.starts_with(prefix) && file.ends_with(".log")) {
      last = std::max(last, std::atoi(file.c_str() + prefix.size()));
    }
  }
  return folder / fmt::format("{}{:03d}.log", prefix, last + 1);
}

const char* ArchitectureName() {
#if defined(_M_ARM64)
  return "arm64";
#elif defined(_M_X64) || defined(__x86_64__)
  return "x86-64";
#elif defined(_M_IX86) || defined(__i386__)
  return "x86";
#else
  return "unknown";
#endif
}

const char* GraphicsBackendName() {
#if defined(_WIN32)
  // The plugin carries both backends here (patch 0114); gpu_backend = "vulkan" picks Vulkan.
  return rex::cvar::GetFlagByName("gpu_backend") == "vulkan" ? "Vulkan" : "Direct3D 12";
#else
  return "Vulkan";
#endif
}

void InstallCrashReports() {
#if defined(_WIN32)
  const std::filesystem::path file = ActiveLogFile();
  if (file.empty()) {
    REXLOG_WARN("Windows crash reporting disabled: the current log file could not be resolved");
    return;
  }
  std::error_code ec;
  const std::filesystem::path absolute = std::filesystem::absolute(file, ec);
  InstallCrashReporting(Utf8(ec ? file : absolute).c_str());
  REXLOG_INFO("Windows crash reporting enabled for current log.");
#endif
}

UiFontFiles FindUiFonts() {
#if defined(_WIN32)
  wchar_t windows[MAX_PATH];
  const UINT length = GetWindowsDirectoryW(windows, MAX_PATH);
  const std::filesystem::path fonts =
      std::filesystem::path(length ? std::wstring(windows, length) : std::wstring(L"C:\\Windows")) / L"Fonts";
  return {fonts / "segoeui.ttf", fonts / "seguisb.ttf", fonts / "segoeuib.ttf"};
#else
  for (const FontFamily& family : kFontFamilies) {
    std::error_code ec;
    if (std::filesystem::exists(family.regular, ec)) {
      return {family.regular, family.semibold ? family.semibold : family.bold, family.bold};
    }
  }
  return {};
#endif
}

#if defined(_WIN32)

// SDL builds its display list the same way: the primary display, then EnumDisplayMonitors order.
std::vector<MonitorInfo> ListMonitors() {
  std::vector<MonitorInfo> monitors;
  EnumDisplayMonitors(nullptr, nullptr, AddMonitor, reinterpret_cast<LPARAM>(&monitors));
  std::stable_partition(monitors.begin(), monitors.end(), [](const MonitorInfo& m) { return m.primary; });
  return monitors;
}

#else

// Sizes are SDL window coordinates, the units ReXGlue sizes its window in (logical size times the scale).
std::vector<MonitorInfo> ListMonitors() {
  std::vector<MonitorInfo> monitors;
  int count = 0;
  SDL_DisplayID* displays = SDL_GetDisplays(&count);
  const SDL_DisplayID primary = SDL_GetPrimaryDisplay();
  for (int i = 0; displays && i < count; ++i) {
    MonitorInfo found;
    SDL_Rect bounds{};
    if (SDL_GetDisplayBounds(displays[i], &bounds)) {
      found.left = bounds.x;
      found.top = bounds.y;
      found.width = found.work_width = bounds.w;
      found.height = found.work_height = bounds.h;
    }
    SDL_Rect usable{};
    if (SDL_GetDisplayUsableBounds(displays[i], &usable) && usable.w > 0 && usable.h > 0) {
      found.work_width = usable.w;
      found.work_height = usable.h;
    }
    if (const float scale = SDL_GetDisplayContentScale(displays[i]); scale > 0.0f) {
      found.scale = scale;
    }
    found.primary = displays[i] == primary;
    monitors.push_back(found);
  }
  SDL_free(displays);
  return monitors;
}

#endif

MonitorInfo MonitorForSetting(int monitor) {
  const std::vector<MonitorInfo> monitors = ListMonitors();
  if (monitors.empty()) {
    return {};
  }
  if (monitor >= 1 && monitor <= int(monitors.size())) {
    return monitors[size_t(monitor - 1)];
  }
  const auto primary = std::find_if(monitors.begin(), monitors.end(), [](const MonitorInfo& m) { return m.primary; });
  return primary != monitors.end() ? *primary : monitors.front();
}

#if defined(_WIN32)

void ApplyWindowIcon() {}

void SetApplicationId() {}

void ShowFatalMessage(const std::string& text) {
  MessageBoxA(nullptr, text.c_str(), kWindowTitle, MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
}

void ShowGraphicsError(const GraphicsFallbackInfo&) {
  ShowFatalMessage(kGraphicsUnavailableText);
}

bool GraphicalSessionAvailable() {
  return true;
}

void CheckWindowDisplay(void* native_window, int monitor) {
  const HWND hwnd = static_cast<HWND>(native_window);
  const MonitorInfo expected = MonitorForSetting(monitor);
  if (!hwnd || expected.width == 0) {
    return;
  }
  MONITORINFO actual{};
  actual.cbSize = sizeof(actual);
  if (!GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &actual)) {
    return;
  }
  if (actual.rcMonitor.left != expected.left || actual.rcMonitor.top != expected.top) {
    REXLOG_WARN("Window opened on the display at ({}, {}), but monitor setting {} names ({}, {})",
                actual.rcMonitor.left, actual.rcMonitor.top, monitor, expected.left, expected.top);
  }
}

#else

void SetApplicationId() {
  SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_IDENTIFIER_STRING, kApplicationId);
}

namespace {

struct Color {
  int r, g, b;
};

constexpr Color kPanel{0x2b, 0x2b, 0x2b};
constexpr Color kText{0xf0, 0xf0, 0xf0};
constexpr int kMessageWidth = 560;
constexpr int kMessageMargin = 16;
constexpr int kMessageLineStep = 20;
constexpr int kMessageColumns = 64;

class SoftwareText {
 public:
  SoftwareText() {
    ImFont* font = atlas_.AddFontDefault();
    baked_ = font->GetFontBaked(font->LegacySize);
    // Loading a glyph rewrites the atlas pixels, so every glyph is loaded before they are read.
    for (ImWchar c = kFirstGlyph; c <= kLastGlyph; ++c) {
      baked_->FindGlyph(c);
    }
    atlas_.GetTexDataAsAlpha8(&pixels_, &width_, &height_);
  }

  int Width(std::string_view text, int scale) const {
    float width = 0.0f;
    for (const char c : text) {
      width += baked_->FindGlyph(Printable(c))->AdvanceX;
    }
    return int(width) * scale;
  }

  int Height(int scale) const { return int(baked_->Size) * scale; }

  void Draw(SDL_Surface* surface, std::string_view text, int x, int y, int scale, Color color) const {
    float pen_x = float(x);
    for (const char c : text) {
      const ImFontGlyph* glyph = baked_->FindGlyph(Printable(c));
      DrawGlyph(surface, *glyph, int(pen_x), y, scale, color);
      pen_x += glyph->AdvanceX * float(scale);
    }
  }

 private:
  static constexpr ImWchar kFirstGlyph = 0x20;
  static constexpr ImWchar kLastGlyph = 0x7e;

  static ImWchar Printable(char c) {
    const auto code = static_cast<unsigned char>(c);
    return code >= kFirstGlyph && code <= kLastGlyph ? ImWchar(code) : ImWchar('?');
  }

  void DrawGlyph(SDL_Surface* surface, const ImFontGlyph& glyph, int x, int y, int scale, Color color) const {
    if (!glyph.Visible) {
      return;
    }
    const int source_x = int(glyph.U0 * float(width_) + 0.5f);
    const int source_y = int(glyph.V0 * float(height_) + 0.5f);
    const int width = int(glyph.X1 - glyph.X0 + 0.5f);
    const int height = int(glyph.Y1 - glyph.Y0 + 0.5f);
    const int left = x + int(glyph.X0 * float(scale) + 0.5f);
    const int top = y + int(glyph.Y0 * float(scale) + 0.5f);
    for (int row = 0; row < height; ++row) {
      for (int column = 0; column < width; ++column) {
        const int alpha = pixels_[(source_y + row) * width_ + source_x + column];
        if (alpha == 0) {
          continue;
        }
        for (int dy = 0; dy < scale; ++dy) {
          for (int dx = 0; dx < scale; ++dx) {
            Blend(surface, left + column * scale + dx, top + row * scale + dy, color, alpha);
          }
        }
      }
    }
  }

  static void Blend(SDL_Surface* surface, int x, int y, Color color, int alpha) {
    Uint8 r, g, b, a;
    if (x < 0 || y < 0 || x >= surface->w || y >= surface->h ||
        !SDL_ReadSurfacePixel(surface, x, y, &r, &g, &b, &a)) {
      return;
    }
    SDL_WriteSurfacePixel(surface, x, y, Uint8(r + (color.r - r) * alpha / 255),
                          Uint8(g + (color.g - g) * alpha / 255), Uint8(b + (color.b - b) * alpha / 255), 0xff);
  }

  ImFontAtlas atlas_;
  ImFontBaked* baked_ = nullptr;
  unsigned char* pixels_ = nullptr;
  int width_ = 0;
  int height_ = 0;
};

void FillRect(SDL_Surface* surface, const SDL_Rect& rect, Color color) {
  SDL_FillSurfaceRect(surface, &rect, SDL_MapSurfaceRGB(surface, Uint8(color.r), Uint8(color.g), Uint8(color.b)));
}

std::vector<std::string> WrapLines(const std::string& text) {
  std::vector<std::string> lines;
  std::istringstream paragraphs(text);
  for (std::string paragraph; std::getline(paragraphs, paragraph);) {
    std::istringstream words(paragraph);
    std::string line;
    for (std::string word; words >> word;) {
      if (!line.empty() && line.size() + 1 + word.size() > size_t(kMessageColumns)) {
        lines.push_back(line);
        line.clear();
      }
      line += (line.empty() ? "" : " ") + word;
    }
    lines.push_back(line);
  }
  return lines;
}

void DrawMessage(SDL_Window* window, const SoftwareText& text, const std::vector<std::string>& lines) {
  SDL_Surface* surface = SDL_GetWindowSurface(window);
  if (!surface) {
    return;
  }
  FillRect(surface, {0, 0, surface->w, surface->h}, kPanel);
  int y = kMessageMargin;
  for (const std::string& line : lines) {
    text.Draw(surface, line, kMessageMargin, y, 1, kText);
    y += kMessageLineStep;
  }
  SDL_UpdateWindowSurface(window);
}

constexpr int kFallbackWidth = 640;
constexpr int kFallbackHeight = 400;
constexpr int kFallbackMargin = 24;
constexpr int kFallbackHeaderHeight = 96;
constexpr int kFallbackIconSize = 72;
constexpr int kFallbackLargeScale = 2;
constexpr int kFallbackRowStep = 34;
constexpr int kFallbackLabelWidth = 120;
constexpr Color kFallbackBackground{0x12, 0x16, 0x1e};
constexpr Color kFallbackHeader{0x0e, 0x1a, 0x2c};
constexpr Color kAccent{0x40, 0xa6, 0xf2};
constexpr Color kAccentHover{0x70, 0xbe, 0xf6};
constexpr Color kButton{0x2c, 0x34, 0x44};
constexpr Color kButtonHover{0x3c, 0x48, 0x5c};
constexpr Color kDimText{0x9a, 0xa4, 0xb4};
constexpr Color kReadyText{0x5c, 0xc9, 0x6b};
constexpr Color kWarningText{0xf2, 0xb1, 0x3a};
constexpr Color kDarkText{0x0c, 0x12, 0x1c};

enum class FallbackButton { kNone, kPlay, kQuit };

constexpr SDL_Rect kPlayButton{kFallbackMargin, kFallbackHeight - 76, 200, 48};
constexpr SDL_Rect kQuitButton{kFallbackMargin + 216, kFallbackHeight - 76, 140, 48};

FallbackButton ButtonAt(float x, float y) {
  const SDL_Point point{int(x), int(y)};
  if (SDL_PointInRect(&point, &kPlayButton)) {
    return FallbackButton::kPlay;
  }
  return SDL_PointInRect(&point, &kQuitButton) ? FallbackButton::kQuit : FallbackButton::kNone;
}

std::string FitToWidth(const SoftwareText& text, std::string value, int max_width) {
  if (text.Width(value, 1) <= max_width) {
    return value;
  }
  while (value.size() > 1 && text.Width("..." + value, 1) > max_width) {
    value.erase(0, 1);
  }
  return "..." + value;
}

void DrawButton(SDL_Surface* surface, const SoftwareText& text, const SDL_Rect& rect, const char* label, bool primary,
                bool hovered) {
  const Color fill = primary ? (hovered ? kAccentHover : kAccent) : (hovered ? kButtonHover : kButton);
  FillRect(surface, rect, fill);
  const int width = text.Width(label, kFallbackLargeScale);
  text.Draw(surface, label, rect.x + (rect.w - width) / 2, rect.y + (rect.h - text.Height(kFallbackLargeScale)) / 2,
            kFallbackLargeScale, primary ? kDarkText : kText);
}

void DrawStatusRow(SDL_Surface* surface, const SoftwareText& text, int y, const char* label, const std::string& value,
                   Color value_color) {
  text.Draw(surface, label, kFallbackMargin, y, 1, kDimText);
  text.Draw(surface, value, kFallbackMargin + kFallbackLabelWidth, y, 1, value_color);
}

void DrawGraphicsError(SDL_Window* window, const SoftwareText& text, SDL_Surface* icon,
                                 const GraphicsFallbackInfo& info, FallbackButton hovered) {
  SDL_Surface* surface = SDL_GetWindowSurface(window);
  if (!surface) {
    return;
  }
  FillRect(surface, {0, 0, surface->w, surface->h}, kFallbackBackground);
  FillRect(surface, {0, 0, surface->w, kFallbackHeaderHeight}, kFallbackHeader);
  FillRect(surface, {0, kFallbackHeaderHeight, surface->w, 3}, kAccent);
  int title_x = kFallbackMargin;
  if (icon) {
    SDL_Rect target{kFallbackMargin, (kFallbackHeaderHeight - kFallbackIconSize) / 2, kFallbackIconSize,
                    kFallbackIconSize};
    SDL_BlitSurfaceScaled(icon, nullptr, surface, &target, SDL_SCALEMODE_LINEAR);
    title_x += kFallbackIconSize + kFallbackMargin;
  }
  text.Draw(surface, "CRACKDOWN", title_x, 24, kFallbackLargeScale, kText);
  text.Draw(surface, "RECOMPILED", title_x, 32 + text.Height(kFallbackLargeScale), kFallbackLargeScale, kAccent);

  const int max_value_width = surface->w - 2 * kFallbackMargin - kFallbackLabelWidth;
  int row_y = kFallbackHeaderHeight + 32;
  DrawStatusRow(surface, text, row_y, "Game files", info.game_files_status,
                info.game_files_ready ? kReadyText : kWarningText);
  row_y += kFallbackRowStep;
  DrawStatusRow(surface, text, row_y, "Folder", FitToWidth(text, info.game_dir, max_value_width), kDimText);
  row_y += kFallbackRowStep;
  DrawStatusRow(surface, text, row_y, "Graphics", "Vulkan setup required", kWarningText);

  DrawButton(surface, text, kPlayButton, "PLAY", true, hovered == FallbackButton::kPlay);
  DrawButton(surface, text, kQuitButton, "QUIT", false, hovered == FallbackButton::kQuit);
  SDL_UpdateWindowSurface(window);
}

}  // namespace

void ShowFatalMessage(const std::string& message) {
  std::vector<std::string> lines = WrapLines(message);
  lines.emplace_back();
  lines.emplace_back("Press a key or click to close.");
  const SoftwareText text;
  const int height = kMessageMargin * 2 + kMessageLineStep * int(lines.size());
  SDL_Window* window = SDL_CreateWindow(kWindowTitle, kMessageWidth, height, 0);
  if (!window || !SDL_GetWindowSurface(window)) {
    REXLOG_ERROR("Could not show the message window: {}", SDL_GetError());
    SDL_DestroyWindow(window);
    return;
  }
  DrawMessage(window, text, lines);
  for (bool open = true; open;) {
    SDL_Event event;
    if (!SDL_WaitEvent(&event)) {
      break;
    }
    switch (event.type) {
      case SDL_EVENT_QUIT:
      case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
      case SDL_EVENT_KEY_DOWN:
      case SDL_EVENT_MOUSE_BUTTON_DOWN:
        open = false;
        break;
      case SDL_EVENT_WINDOW_EXPOSED:
        DrawMessage(window, text, lines);
        break;
      default:
        break;
    }
  }
  SDL_DestroyWindow(window);
}

bool GraphicalSessionAvailable() {
  SDL_Window* probe = SDL_CreateWindow(kWindowTitle, 64, 64, SDL_WINDOW_HIDDEN);
  if (probe) {
    SDL_DestroyWindow(probe);
    return true;
  }
  REXLOG_ERROR("No graphical display is available ({}). Run the game from a graphical session. DISPLAY is used for "
               "X11 and WAYLAND_DISPLAY for Wayland.",
               SDL_GetError());
  std::fputs("No graphical display is available.\n"
             "Run the game from a graphical session.\n"
             "DISPLAY is used for X11 and WAYLAND_DISPLAY for Wayland.\n",
             stderr);
  rex::FlushLogging();
  return false;
}

void ShowGraphicsError(const GraphicsFallbackInfo& info) {
  const SoftwareText text;
  SDL_Window* window = SDL_CreateWindow(kWindowTitle, kFallbackWidth, kFallbackHeight, 0);
  if (!window || !SDL_GetWindowSurface(window)) {
    REXLOG_ERROR("Could not open the graphics error window: {}", SDL_GetError());
    SDL_DestroyWindow(window);
    ShowFatalMessage(kGraphicsUnavailableText);
    return;
  }
  SDL_Surface* icon = SDL_LoadPNG(Utf8(IconFile()).c_str());
  if (icon) {
    SDL_SetWindowIcon(window, icon);
  }
  FallbackButton hovered = FallbackButton::kNone;
  DrawGraphicsError(window, text, icon, info, hovered);
  for (bool open = true; open;) {
    SDL_Event event;
    if (!SDL_WaitEvent(&event)) {
      break;
    }
    FallbackButton pressed = FallbackButton::kNone;
    switch (event.type) {
      case SDL_EVENT_QUIT:
      case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        open = false;
        break;
      case SDL_EVENT_KEY_DOWN:
        if (event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER) {
          pressed = FallbackButton::kPlay;
        }
        break;
      case SDL_EVENT_MOUSE_BUTTON_DOWN:
        pressed = ButtonAt(event.button.x, event.button.y);
        break;
      case SDL_EVENT_MOUSE_MOTION:
        if (const FallbackButton over = ButtonAt(event.motion.x, event.motion.y); over != hovered) {
          hovered = over;
          DrawGraphicsError(window, text, icon, info, hovered);
        }
        break;
      case SDL_EVENT_WINDOW_EXPOSED:
        DrawGraphicsError(window, text, icon, info, hovered);
        break;
      default:
        break;
    }
    if (pressed == FallbackButton::kQuit) {
      open = false;
    } else if (pressed == FallbackButton::kPlay) {
      ShowFatalMessage(kGraphicsUnavailableText);
      DrawGraphicsError(window, text, icon, info, hovered);
    }
  }
  SDL_DestroySurface(icon);
  SDL_DestroyWindow(window);
}

void ApplyWindowIcon() {
  SDL_Window* window = MainWindow();
  if (!window) {
    return;
  }
  if (SDL_Surface* icon = SDL_LoadPNG(Utf8(IconFile()).c_str())) {
    SDL_SetWindowIcon(window, icon);
    SDL_DestroySurface(icon);
  }
}

// ListMonitors is SDL's own display order here, so the monitor setting always names the right display.
void CheckWindowDisplay(void*, int) {}

#endif

}  // namespace crackdown
