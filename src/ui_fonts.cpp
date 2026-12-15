#include "ui_fonts.h"

#include <cmath>
#include <filesystem>
#include <system_error>

#include <imgui.h>

#include <rex/ui/imgui_drawer.h>
#include <rex/ui/immediate_drawer.h>

#include "dpi.h"
#include "platform.h"

namespace crackdown {
namespace {

constexpr float kFontSize = 18.0f;

ImFont* g_font = nullptr;
float g_font_density = 1.0f;

}  // namespace

void LoadUiFonts(ImFontAtlas* atlas, float density) {
  // Latin-1 plus General Punctuation.
  static const ImWchar kRanges[] = {0x0020, 0x00FF, 0x2010, 0x205E, 0};
  density = ValidDpiScale(density);
  g_font_density = density;
  const std::filesystem::path path = FindUiFonts().regular;
  std::error_code ec;
  if (path.empty() || !std::filesystem::exists(path, ec)) {
    return;
  }
  ImFontConfig config;
  config.RasterizerDensity = density;
  g_font = atlas->AddFontFromFileTTF(Utf8(path).c_str(), kFontSize, &config, kRanges);
}

void UpdateUiFonts(rex::ui::ImGuiDrawer* drawer, rex::ui::ImmediateDrawer* immediate_drawer, float density) {
  if (!drawer || !immediate_drawer || !g_font) {
    return;
  }
  density = ValidDpiScale(density);
  if (std::abs(density - g_font_density) < 0.001f) {
    return;
  }

  ImGuiIO& io = drawer->GetIO();
  const ImWchar fallback = g_font->FallbackChar;
  const ImWchar ellipsis = g_font->EllipsisChar;
  g_font->ClearOutputData();
  g_font->FallbackChar = fallback;
  g_font->EllipsisChar = ellipsis;
  g_font->CurrentRasterizerDensity = density;
  for (ImFontConfig* source : g_font->Sources) {
    source->RasterizerDensity = density;
  }
  io.Fonts->TexIsBuilt = false;
  // The drawer holds the uploaded atlas until the immediate drawer is replaced.
  drawer->SetImmediateDrawer(nullptr);
  drawer->SetImmediateDrawer(immediate_drawer);
  g_font_density = density;
}

}  // namespace crackdown
