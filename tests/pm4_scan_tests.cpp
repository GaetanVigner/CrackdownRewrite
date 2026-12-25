#include <bit>
#include <cstdint>
#include <cstring>
#include <random>
#include <unordered_set>
#include <utility>
#include <vector>

#include "check.h"
#include "pm4_scan.h"

using namespace crackdown::pm4;

namespace {

constexpr uint32_t kMemory = 1u << 20;
constexpr uint32_t kRecordOpcode = 0x7E;
constexpr uint32_t kRecordIndirect = 10;

void Put(std::vector<uint8_t>& memory, uint32_t physical, uint32_t value) {
  value = std::byteswap(value);
  std::memcpy(memory.data() + (physical & (kMemory - 1)), &value, sizeof(value));
}

uint32_t Get(const std::vector<uint8_t>& memory, uint32_t physical) {
  uint32_t value;
  std::memcpy(&value, memory.data() + (physical & (kMemory - 1)), sizeof(value));
  return std::byteswap(value);
}

uint32_t Type3(uint32_t opcode, uint32_t words) { return (3u << 30) | ((words - 1) << 16) | (opcode << 8); }

// A PM4 stream of `dwords` at `at`: scissor writes of every form around the window scissor register, literal loads,
// indirect buffers and records into the other segments, and plain noise.
void WriteStream(std::vector<uint8_t>& memory, std::mt19937& rng, uint32_t at, uint32_t dwords,
                 const std::vector<uint32_t>& segments, uint32_t literals) {
  auto pick = [&](uint32_t n) { return uint32_t(rng() % n); };
  auto scissor_value = [&] { return pick(3) ? kTileZeroScissorBr : uint32_t(rng()); };
  uint32_t i = 0;
  while (i < dwords) {
    const uint32_t p = at + 4 * i;
    switch (pick(9)) {
      case 0: {  // type 0, consecutive registers
        const uint32_t count = 1 + pick(6);
        const uint32_t first = kWindowScissorBr - pick(8) + 2;
        Put(memory, p, ((count - 1) << 16) | first);
        for (uint32_t m = 0; m < count; ++m) Put(memory, p + 4 * (1 + m), scissor_value());
        i += 1 + count;
        break;
      }
      case 1: {  // type 0, one register
        const uint32_t count = 1 + pick(4);
        const uint32_t first = pick(2) ? kWindowScissorBr : kWindowScissorBr + 1;
        Put(memory, p, ((count - 1) << 16) | (1u << 15) | first);
        for (uint32_t m = 0; m < count; ++m) Put(memory, p + 4 * (1 + m), scissor_value());
        i += 1 + count;
        break;
      }
      case 2: {  // SET_CONSTANT registers
        const uint32_t count = 1 + pick(6);
        const uint32_t first = kWindowScissorBr - pick(7) + 1;
        Put(memory, p, Type3(0x2D, count));
        Put(memory, p + 4, (4u << 16) | ((first - 0x2000) & 0x7FF));
        for (uint32_t k = 0; k + 1 < count; ++k) Put(memory, p + 4 * (2 + k), scissor_value());
        i += 1 + count;
        break;
      }
      case 3: {  // LOAD_ALU_CONSTANT
        Put(memory, p, Type3(0x2F, 3));
        Put(memory, p + 4, literals + 4 * pick(64));
        Put(memory, p + 8, pick(4) ? 0 : (1u << 16));
        Put(memory, p + 12, pick(32));
        i += 4;
        break;
      }
      case 4: {  // INDIRECT_BUFFER(_PFD)
        const uint32_t target = segments[pick(uint32_t(segments.size()))];
        Put(memory, p, Type3(pick(2) ? 0x3F : 0x37, 2));
        Put(memory, p + 4, target);
        Put(memory, p + 8, 64 + pick(64));
        i += 3;
        break;
      }
      case 5: {  // Any360's indirect record
        const uint32_t target = segments[pick(uint32_t(segments.size()))];
        Put(memory, p, Type3(kRecordOpcode, 3));
        Put(memory, p + 4, std::byteswap(pick(3) ? kRecordIndirect : 3u));
        Put(memory, p + 8, std::byteswap(target));
        Put(memory, p + 12, std::byteswap(64 + pick(64)));
        i += 4;
        break;
      }
      case 6:
        Put(memory, p, (1u << 30) | pick(1 << 20));
        i += 3;
        break;
      case 7:
        Put(memory, p, 2u << 30);
        i += 1;
        break;
      default:
        Put(memory, p, uint32_t(rng()));
        i += 1;
        break;
    }
  }
}

void FillLiterals(std::vector<uint8_t>& memory, std::mt19937& rng, uint32_t at, uint32_t dwords) {
  const uint32_t centre = std::bit_cast<uint32_t>(1.0f / 484.0f);
  for (uint32_t k = 0; k < dwords; ++k) {
    const uint32_t near = centre + uint32_t(int32_t(rng() % 60000) - 30000);
    Put(memory, at + 4 * k, rng() % 2 ? near : uint32_t(rng()));
  }
}

void TestTexelSizeBits() {
  const BitRange range = TileTexelSizeBits();
  CHECK(range.first <= std::bit_cast<uint32_t>(1.0f / 484.0f));
  CHECK(range.last >= std::bit_cast<uint32_t>(1.0f / 484.0f));
  uint64_t mismatches = 0;
  for (uint64_t bits = 0; bits <= 0xFFFFFFFFull; bits += 1) {
    if (IsTileTexelSize(uint32_t(bits)) != IsTileTexelSizeFast(uint32_t(bits))) ++mismatches;
  }
  CHECK(mismatches == 0);
}

void TestFastMatchesReference() {
  for (uint32_t seed = 1; seed <= 400; ++seed) {
    std::mt19937 rng(seed);
    std::vector<uint8_t> memory(kMemory);
    const std::vector<uint32_t> segments = {0x20000, 0x30000, 0x40000, 0x50000, 0x50004, 0xFFFF0, 0x60002};
    for (uint32_t s : segments) WriteStream(memory, rng, s & ~3u, 128, segments, 0x80000);
    WriteStream(memory, rng, 0x10000, 2048, segments, 0x80000);
    FillLiterals(memory, rng, 0x80000, 128);

    std::vector<uint8_t> reference_memory = memory, fast_memory = memory;
    std::unordered_set<uint32_t> reference_scanned, fast_scanned;
    Counters reference_counts, fast_counts;
    const uint32_t dwords = 1 + rng() % 2048;
    Scanner<false>(reference_memory.data(), kMemory, reference_scanned, reference_counts, kRecordOpcode,
                   kRecordIndirect)
        .Scan(0x10000, dwords, 0);
    Scanner<true>(fast_memory.data(), kMemory, fast_scanned, fast_counts, kRecordOpcode, kRecordIndirect)
        .Scan(0x10000, dwords, 0);
    CHECK(reference_memory == fast_memory);
    CHECK(reference_scanned == fast_scanned);
    CHECK(reference_counts.scissors == fast_counts.scissors);
    CHECK(reference_counts.literals == fast_counts.literals);
  }
}

// Record mode (the in-game verify's fast scan): memory untouched, and its writes applied give the reference's memory.
void TestRecordMatchesReference() {
  uint32_t recorded = 0;
  for (uint32_t seed = 1; seed <= 400; ++seed) {
    std::mt19937 rng(seed);
    std::vector<uint8_t> memory(kMemory);
    const std::vector<uint32_t> segments = {0x20000, 0x30000, 0x40000, 0x50000, 0x50004, 0xFFFF0, 0x60002};
    for (uint32_t s : segments) WriteStream(memory, rng, s & ~3u, 128, segments, 0x80000);
    WriteStream(memory, rng, 0x10000, 2048, segments, 0x80000);
    FillLiterals(memory, rng, 0x80000, 128);

    std::vector<uint8_t> reference_memory = memory, fast_memory = memory;
    std::unordered_set<uint32_t> reference_scanned, fast_scanned;
    Counters reference_counts, fast_counts;
    const uint32_t dwords = 1 + rng() % 2048;
    Scanner<false>(reference_memory.data(), kMemory, reference_scanned, reference_counts, kRecordOpcode,
                   kRecordIndirect)
        .Scan(0x10000, dwords, 0);
    std::vector<std::pair<uint32_t, uint32_t>> writes;
    Scanner<true> fast(fast_memory.data(), kMemory, fast_scanned, fast_counts, kRecordOpcode, kRecordIndirect);
    fast.Record(&writes);
    fast.Scan(0x10000, dwords, 0);
    CHECK(fast_memory == memory);
    CHECK(writes.size() == reference_counts.scissors + reference_counts.literals);
    for (const auto& [at, value] : writes) Put(fast_memory, at, value);
    CHECK(fast_memory == reference_memory);
    CHECK(reference_scanned == fast_scanned);
    CHECK(reference_counts.scissors == fast_counts.scissors);
    CHECK(reference_counts.literals == fast_counts.literals);
    recorded += uint32_t(writes.size());
  }
  CHECK(recorded > 0);
}

void TestPatches() {
  std::vector<uint8_t> memory(kMemory);
  // type 0 from 0x2080, three registers: the third is the window scissor.
  Put(memory, 0x100, (2u << 16) | 0x2080);
  Put(memory, 0x104, kTileZeroScissorBr);
  Put(memory, 0x108, kTileZeroScissorBr);
  Put(memory, 0x10C, kTileZeroScissorBr);
  // LOAD_ALU_CONSTANT of two literals: 1/484 and 0.5.
  Put(memory, 0x110, Type3(0x2F, 3));
  Put(memory, 0x114, 0x2000);
  Put(memory, 0x118, 0);
  Put(memory, 0x11C, 2);
  Put(memory, 0x2000, std::bit_cast<uint32_t>(1.0f / 484.0f));
  Put(memory, 0x2004, std::bit_cast<uint32_t>(0.5f));
  std::unordered_set<uint32_t> scanned;
  Counters counts;
  Scanner<true>(memory.data(), kMemory, scanned, counts, kRecordOpcode, kRecordIndirect).Scan(0x100, 8, 0);
  CHECK(Get(memory, 0x104) == kTileZeroScissorBr);
  CHECK(Get(memory, 0x108) == kTileZeroScissorBr);
  CHECK(Get(memory, 0x10C) == kSceneScissorBr);
  CHECK(Get(memory, 0x2000) == std::bit_cast<uint32_t>(1.0f / 720.0f));
  CHECK(Get(memory, 0x2004) == std::bit_cast<uint32_t>(0.5f));
  CHECK(counts.scissors == 1);
  CHECK(counts.literals == 1);
}

}  // namespace

int main() {
  TestPatches();
  TestFastMatchesReference();
  TestRecordMatchesReference();
  TestTexelSizeBits();
  return check::Finish("pm4_scan_tests");
}
