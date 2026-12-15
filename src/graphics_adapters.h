#pragma once

#include <charconv>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace crackdown {

// A DXGI adapter that can create a Direct3D 12 device. `index` is the one ReXGlue's d3d12_adapter takes.
struct GraphicsAdapter {
  int index;
  std::string name;
};

// Windows: the hardware adapters in the order ReXGlue counts them for d3d12_adapter. Empty elsewhere.
std::vector<GraphicsAdapter> ListGraphicsAdapters();

// The adapter index a crackdown_graphics_adapter value names; empty for anything that is not an index, such as the
// retired "auto".
inline std::optional<int> ParseGraphicsAdapter(std::string_view setting) {
  int index = 0;
  const char* end = setting.data() + setting.size();
  const auto [stop, error] = std::from_chars(setting.data(), end, index);
  if (setting.empty() || error != std::errc() || stop != end || index < 0) {
    return std::nullopt;
  }
  return index;
}

// The adapter the setting names if it is present, else the first adapter. Empty only when there are no adapters.
inline std::optional<int> ResolveGraphicsAdapter(std::string_view setting, const std::vector<GraphicsAdapter>& adapters) {
  if (adapters.empty()) {
    return std::nullopt;
  }
  const std::optional<int> index = ParseGraphicsAdapter(setting);
  for (const GraphicsAdapter& adapter : adapters) {
    if (index && adapter.index == *index) {
      return adapter.index;
    }
  }
  return adapters.front().index;
}

}  // namespace crackdown
