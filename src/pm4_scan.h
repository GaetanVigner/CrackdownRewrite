#pragma once

// The single-tile scene's PM4 scan (src/single_tile_scene.cpp): in `dwords` of guest PM4 at a physical address, the
// tile-0 window scissor writes (type-0 or SET_CONSTANT) of 1280x484 become 1280x720 and the 1/484 literals a
// LOAD_ALU_CONSTANT reads become 1/720, following INDIRECT_BUFFERs (and Any360's indirect records) into segments not
// scanned yet. `Fast` false is the scan as first written; true reads the same packets but tests only the one scissor
// register a packet's range can hold and the literal by its bit range, with the same results.

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace crackdown::pm4 {

constexpr uint32_t kWindowScissorBr = 0x2082;
constexpr uint32_t kTileZeroScissorBr = 0x01E40500;  // y 484, x 1280
constexpr uint32_t kSceneScissorBr = 0x02D00500;     // y 720, x 1280
constexpr uint32_t kMaxIndirectDepth = 4;

// A float within 0.3% of 1/484 (the two-tile scene height).
inline bool IsTileTexelSize(uint32_t bits) {
  const float value = std::bit_cast<float>(bits);
  return std::fabs(value * 484.0f - 1.0f) < 0.003f;
}

// The bits IsTileTexelSize accepts: one run of positive floats around 1/484 (value * 484 grows with the bits).
struct BitRange {
  uint32_t first;
  uint32_t last;
};

inline BitRange TileTexelSizeBits() {
  const uint32_t centre = std::bit_cast<uint32_t>(1.0f / 484.0f);
  uint32_t first = centre;
  while (IsTileTexelSize(first - 1)) --first;
  uint32_t last = centre;
  while (IsTileTexelSize(last + 1)) ++last;
  return {first, last};
}

inline bool IsTileTexelSizeFast(uint32_t bits) {
  static const BitRange range = TileTexelSizeBits();
  return bits - range.first <= range.last - range.first;
}

struct Counters {
  uint32_t scissors = 0;
  uint32_t literals = 0;
};

// `memory`: the guest's physical memory, `size` bytes (a power of two); addresses wrap at it as the title's do.
template <bool Fast>
class Scanner {
 public:
  using ScissorNote = void (*)(uint32_t total, size_t segments);
  using LiteralNote = void (*)(uint32_t physical, uint32_t total);

  Scanner(uint8_t* memory, uint32_t size, std::unordered_set<uint32_t>& scanned, Counters& counters,
          uint32_t record_opcode, uint32_t record_indirect, ScissorNote on_scissor = nullptr,
          LiteralNote on_literal = nullptr)
      : memory_(memory),
        size_(size),
        scanned_(scanned),
        counters_(counters),
        record_opcode_(record_opcode),
        record_indirect_(record_indirect),
        on_scissor_(on_scissor),
        on_literal_(on_literal) {}

  // With a list, the scan leaves memory as it is and appends each write it would make (physical address, value); its
  // own reads then see those writes.
  void Record(std::vector<std::pair<uint32_t, uint32_t>>* writes) { writes_ = writes; }

  void Scan(uint32_t physical, uint32_t dwords, uint32_t depth) {
    if (!Plausible(physical, dwords)) {
      return;
    }
    uint32_t i = 0;
    while (i < dwords) {
      const uint32_t at = physical + 4 * i;
      const uint32_t header = Read(at);
      const uint32_t type = header >> 30;
      if (type == 0) {
        const uint32_t count = ((header >> 16) & 0x3FFF) + 1;
        const uint32_t first = header & 0x7FFF;
        const bool one_register = (header >> 15) & 1;
        if constexpr (Fast) {
          if (one_register) {
            if (first == kWindowScissorBr) {
              for (uint32_t m = 0; m < count && i + 1 + m < dwords; ++m) Scissor(at + 4 * (1 + m));
            }
          } else if (kWindowScissorBr >= first && kWindowScissorBr - first < count) {
            const uint32_t m = kWindowScissorBr - first;
            if (i + 1 + m < dwords) Scissor(at + 4 * (1 + m));
          }
        } else {
          for (uint32_t m = 0; m < count && i + 1 + m < dwords; ++m) {
            ScissorAt(at + 4 * (1 + m), one_register ? first : first + m);
          }
        }
        i += 1 + count;
        continue;
      }
      if (type == 1) {
        i += 3;
        continue;
      }
      if (type == 2) {
        i += 1;
        continue;
      }
      const uint32_t count = ((header >> 16) & 0x3FFF) + 1;
      const uint32_t opcode = (header >> 8) & 0x7F;
      if (opcode == 0x2D) {  // SET_CONSTANT
        const uint32_t offset_type = Read(at + 4);
        if (((offset_type >> 16) & 0xFF) == 4) {  // registers
          const uint32_t first = 0x2000 + (offset_type & 0x7FF);
          if constexpr (Fast) {
            if (kWindowScissorBr >= first && kWindowScissorBr - first + 1 < count) {
              const uint32_t k = kWindowScissorBr - first;
              if (i + 2 + k < dwords) Scissor(at + 4 * (2 + k));
            }
          } else {
            for (uint32_t k = 0; k + 1 < count && i + 2 + k < dwords; ++k) ScissorAt(at + 4 * (2 + k), first + k);
          }
        }
      } else if (opcode == 0x2F && i + 3 < dwords) {  // LOAD_ALU_CONSTANT: address, offset/type, size
        if (((Read(at + 8) >> 16) & 0xFF) == 0) Literals(Read(at + 4) & 0x3FFFFFFF, Read(at + 12) & 0xFFF);
      } else if ((opcode == 0x3F || opcode == 0x37) && depth < kMaxIndirectDepth) {  // INDIRECT_BUFFER(_PFD)
        const uint32_t target = Read(at + 4) & 0x1FFFFFFF;
        if (scanned_.insert(target).second) Scan(target, Read(at + 8) & 0xFFFFF, depth + 1);
      } else if (opcode == record_opcode_ && depth < kMaxIndirectDepth && i + 3 < dwords &&
                 (std::byteswap(Read(at + 4)) & 0xFF) == record_indirect_) {
        // Any360's indirect record (its words in the host's order): the same buffer.
        const uint32_t target = std::byteswap(Read(at + 8)) & 0x1FFFFFFF;
        if (scanned_.insert(target).second) Scan(target, std::byteswap(Read(at + 12)) & 0xFFFFF, depth + 1);
      }
      i += 1 + count;
    }
  }

 private:
  uint8_t* Host(uint32_t physical) const { return memory_ + (physical & (size_ - 1)); }

  uint32_t Read(uint32_t physical) const {
    if (writes_) {
      if (const auto written = overlay_.find(physical); written != overlay_.end()) return written->second;
    }
    uint32_t value;
    std::memcpy(&value, Host(physical), sizeof(value));
    return std::byteswap(value);
  }

  void Write(uint32_t physical, uint32_t value) {
    if (writes_) {
      writes_->emplace_back(physical, value);
      overlay_[physical] = value;
      return;
    }
    value = std::byteswap(value);
    std::memcpy(Host(physical), &value, sizeof(value));
  }

  // Physical memory is `size_` bytes: a misparsed packet can name an unaligned address whose dword crosses its end.
  bool Plausible(uint32_t physical, uint32_t dwords) const {
    return (physical & 3) == 0 && physical < size_ && dwords <= (size_ - physical) / 4;
  }

  void ScissorAt(uint32_t physical, uint32_t reg) {
    if (reg == kWindowScissorBr) Scissor(physical);
  }

  void Scissor(uint32_t physical) {
    if (Read(physical) != kTileZeroScissorBr) {
      return;
    }
    Write(physical, kSceneScissorBr);
    ++counters_.scissors;
    if (on_scissor_) on_scissor_(counters_.scissors, scanned_.size());
  }

  void Literals(uint32_t physical, uint32_t size) {
    if (!Plausible(physical, size)) {
      return;
    }
    for (uint32_t k = 0; k < size; ++k) {
      const uint32_t bits = Read(physical + 4 * k);
      if (!(Fast ? IsTileTexelSizeFast(bits) : IsTileTexelSize(bits))) continue;
      Write(physical + 4 * k, std::bit_cast<uint32_t>(1.0f / 720.0f));
      ++counters_.literals;
      if (on_literal_) on_literal_(physical + 4 * k, counters_.literals);
    }
  }

  uint8_t* memory_;
  uint32_t size_;
  std::unordered_set<uint32_t>& scanned_;
  Counters& counters_;
  uint32_t record_opcode_;
  uint32_t record_indirect_;
  ScissorNote on_scissor_;
  LiteralNote on_literal_;
  std::vector<std::pair<uint32_t, uint32_t>>* writes_ = nullptr;
  std::unordered_map<uint32_t, uint32_t> overlay_;
};

}  // namespace crackdown::pm4
