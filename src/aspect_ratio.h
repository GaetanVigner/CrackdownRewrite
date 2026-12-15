#pragma once

#include <optional>
#include <string_view>

namespace crackdown {

enum class AspectRatio { k16x9, k16x10, k21x9, k32x9, k4x3, k5x4 };

// The game draws 720 lines at every format; only the width follows the format.
inline constexpr int kCanvasHeight = 720;
// Canvas widths are rounded to this, the alignment the render targets and resolves need.
inline constexpr int kCanvasWidthStep = 16;

struct WindowSize {
  int width = 0;
  int height = 0;
};

struct AspectRatioInfo {
  AspectRatio aspect;
  const char* key;
  int ratio_x;
  int ratio_y;
};

inline constexpr AspectRatioInfo kAspectRatios[] = {
    {AspectRatio::k16x9, "16:9", 16, 9},
    {AspectRatio::k16x10, "16:10", 16, 10},
    {AspectRatio::k21x9, "21:9", 21, 9},
    {AspectRatio::k32x9, "32:9", 32, 9},
    {AspectRatio::k4x3, "4:3", 4, 3},
    {AspectRatio::k5x4, "5:4", 5, 4},
};

constexpr const AspectRatioInfo& InfoFor(AspectRatio aspect) {
  for (const AspectRatioInfo& info : kAspectRatios) {
    if (info.aspect == aspect) {
      return info;
    }
  }
  return kAspectRatios[0];
}

// A missing or unknown value is the original 16:9 picture.
constexpr AspectRatio ParseAspectRatio(std::string_view key) {
  for (const AspectRatioInfo& info : kAspectRatios) {
    if (key == info.key) {
      return info.aspect;
    }
  }
  return AspectRatio::k16x9;
}

constexpr int CanvasWidth(AspectRatio aspect) {
  const AspectRatioInfo& info = InfoFor(aspect);
  const int half_step = kCanvasWidthStep / 2;
  return (kCanvasHeight * info.ratio_x + half_step * info.ratio_y) / (kCanvasWidthStep * info.ratio_y) *
         kCanvasWidthStep;
}

// The render resolution at 1x for a format. Render resolution multiplies it, and Internal render resolution scales that.
constexpr WindowSize RenderPicture(AspectRatio aspect) {
  return {CanvasWidth(aspect), kCanvasHeight};
}

// The guest video mode a format pins. 16:9 Original pins none, so the title keeps the window-sized mode it always had.
constexpr std::optional<WindowSize> PinnedVideoMode(AspectRatio aspect) {
  if (aspect == AspectRatio::k16x9) {
    return std::nullopt;
  }
  return RenderPicture(aspect);
}

// The camera aspect of the format's canvas, or nullopt for 16:9 Original.
constexpr std::optional<double> CameraAspectOverride(AspectRatio aspect) {
  if (aspect == AspectRatio::k16x9) {
    return std::nullopt;
  }
  return double(CanvasWidth(aspect)) / kCanvasHeight;
}

}  // namespace crackdown
