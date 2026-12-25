#pragma once

#include <algorithm>
#include <filesystem>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>

#include <cstdint>

#include <rex/cvar.h>

#include <functional>

REXCVAR_DECLARE(bool, crackdown_skip_intro);
REXCVAR_DECLARE(int32_t, crackdown_frame_rate);
REXCVAR_DECLARE(std::string, crackdown_window_tag);
REXCVAR_DECLARE(bool, crackdown_show_render_resolution);
REXCVAR_DECLARE(int32_t, crackdown_frame_log_seconds);
REXCVAR_DECLARE(int32_t, crackdown_slow_frame_ms);
REXCVAR_DECLARE(bool, crackdown_msaa_compatibility);
REXCVAR_DECLARE(bool, crackdown_detailed_logging);
REXCVAR_DECLARE(std::string, crackdown_graphics_adapter);
REXCVAR_DECLARE(std::string, crackdown_aspect_ratio);
REXCVAR_DECLARE(std::string, crackdown_language);
REXCVAR_DECLARE(bool, cheat_infinite_health);
REXCVAR_DECLARE(int32_t, cheat_movement_speed);
REXCVAR_DECLARE(int32_t, cheat_jump_height);
REXCVAR_DECLARE(bool, cheat_no_fall_damage);
REXCVAR_DECLARE(bool, cheat_infinite_ammo);
REXCVAR_DECLARE(bool, cheat_infinite_vehicle_health);
REXCVAR_DECLARE(int32_t, cheat_vehicle_speed);
REXCVAR_DECLARE(int32_t, cheat_agility_orbs_on_map);
REXCVAR_DECLARE(int32_t, cheat_hidden_orbs_on_map);

namespace crackdown {

inline constexpr char kFullscreenKey[] = "fullscreen";

// The player's settings file, loaded over the shipped crackdown.toml.
inline std::filesystem::path PlayerSettingsPath(const std::filesystem::path& user_data_root) {
  return user_data_root / "settings.toml";
}

// The cheats saved in the player settings become the values the game starts with.
void SyncSavedCheats();

// Makes the file loadable (ReXGlue discards a whole file for one invalid line), then loads it.
void LoadPlayerSettings(const std::filesystem::path& path);

// Sets the Xenos native_2x_msaa cvar from the player.s Multisampling setting. Call once the GPU plugin has
// registered its cvars and before emulation starts.
void ApplyMultisampling();

// Sets the guest video mode to the Aspect Ratio's canvas, whatever the window size. 16:9 Original sets none. Call once
// the window exists and before emulation starts.
void ApplyAspectRatio();

// Windows: makes the D3D12 render target path the host one when Internal render resolution is below 100%. Call once
// the player settings are applied and before the command processor is created.
void ApplyInternalRenderPath();

// Vulkan backend: converts float24 depth in the pixel shader, which the host render target path needs to draw the
// game's depth-tested markers right. Call with ApplyMultisampling: once the GPU plugin is loaded (it defines the flag)
// and before the command processor is created.
void ApplyVulkanDepth();

// Sets d3d12_adapter from the player.s Graphics card setting, which becomes the first adapter when it names none that
// is present. Call once the player settings are loaded and before the graphics device is created.
void ApplyGraphicsAdapter();

// Caps the requested window size to the display the `monitor` setting names. Call before the window exists.
void FitWindowToDisplay();

}  // namespace crackdown
