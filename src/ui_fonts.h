#pragma once

struct ImFontAtlas;

namespace rex::ui {
class ImGuiDrawer;
class ImmediateDrawer;
}  // namespace rex::ui

namespace crackdown {

// The overlays' font (achievements, cheat menu, frame counter): the system UI font, added first so it is ImGui's
// default. `density` is the window's display scale, so text is rasterized for its real pixel size.
void LoadUiFonts(ImFontAtlas* atlas, float density);

// Re-rasterizes the font in place when the window moves to a display with another scale.
void UpdateUiFonts(rex::ui::ImGuiDrawer* drawer, rex::ui::ImmediateDrawer* immediate_drawer, float density);

}  // namespace crackdown
