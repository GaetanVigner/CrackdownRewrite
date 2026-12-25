#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>
#include <mutex>

namespace crackdown::suppressed_vertices {

inline constexpr uint32_t kSpritesReturnList1 = 0x825BB4DC;
inline constexpr uint32_t kSpritesReturnList2 = 0x825BB908;
inline constexpr uint64_t kMinBytes = 0x10000;
inline constexpr uint64_t kMaxBytes = 0x4000000;

// Guest memory for the vertices of a BeginVertices the single-tile scene suppresses: the billboard sprites (825BB3B8)
// write their vertices without testing r3, so their two calls get a block at least r5 * r6 bytes long; every other
// caller gets 0. `allocate(bytes)` returns a guest address or 0. The block grows to the next power of two of the
// largest request; an outgrown block stays allocated.
class Space {
 public:
  template <typename Allocate>
  uint32_t For(uint32_t lr, uint32_t vertices, uint32_t stride, Allocate&& allocate) {
    if (lr != kSpritesReturnList1 && lr != kSpritesReturnList2) return 0;
    const uint64_t bytes = uint64_t(vertices) * stride;
    std::lock_guard lock(mutex_);
    if (bytes > capacity_) {
      const uint64_t size = std::max<uint64_t>(std::bit_ceil(bytes), kMinBytes);
      if (size > kMaxBytes) return 0;
      const uint32_t grown = allocate(uint32_t(size));
      if (!grown) return 0;
      address_ = grown;
      capacity_ = size;
    }
    return address_;
  }

 private:
  std::mutex mutex_;
  uint32_t address_ = 0;
  uint64_t capacity_ = 0;
};

}  // namespace crackdown::suppressed_vertices
