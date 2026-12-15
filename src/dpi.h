#pragma once

#include <cmath>
#include <cstdint>

namespace crackdown {

inline constexpr int kBaseDpi = 96;

inline float DpiScaleFromDpi(std::uint32_t dpi) {
  return dpi ? float(dpi) / float(kBaseDpi) : 1.0f;
}

inline float ValidDpiScale(float scale) {
  return scale > 0.0f ? scale : 1.0f;
}

}  // namespace crackdown
