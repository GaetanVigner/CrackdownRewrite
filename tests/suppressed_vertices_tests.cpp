#include <cstdint>
#include <vector>

#include "check.h"
#include "suppressed_vertices.h"

using namespace crackdown::suppressed_vertices;

namespace {

struct Heap {
  uint32_t next = 0x40000000;
  std::vector<uint32_t> sizes;
  bool full = false;
  uint32_t operator()(uint32_t bytes) {
    sizes.push_back(bytes);
    if (full) return 0;
    const uint32_t at = next;
    next += bytes;
    return at;
  }
};

void TestSpritesGetMemory() {
  Space space;
  Heap heap;
  const uint32_t first = space.For(kSpritesReturnList1, 400, 24, [&](uint32_t b) { return heap(b); });
  CHECK(first != 0);
  CHECK(heap.sizes.size() == 1 && heap.sizes[0] >= 400u * 24u);
  const uint32_t second = space.For(kSpritesReturnList2, 300, 24, [&](uint32_t b) { return heap(b); });
  CHECK(second == first);
  CHECK(heap.sizes.size() == 1);
  const uint32_t grown = space.For(kSpritesReturnList2, 20000, 24, [&](uint32_t b) { return heap(b); });
  CHECK(grown != 0 && grown != first);
  CHECK(heap.sizes.size() == 2 && heap.sizes[1] >= 20000u * 24u);
  CHECK(space.For(kSpritesReturnList1, 1, 24, [&](uint32_t b) { return heap(b); }) == grown);
}

void TestOtherCallersGetZero() {
  Space space;
  Heap heap;
  CHECK(space.For(0x826C1234, 400, 24, [&](uint32_t b) { return heap(b); }) == 0);
  CHECK(space.For(kSpritesReturnList1 + 4, 400, 24, [&](uint32_t b) { return heap(b); }) == 0);
  CHECK(heap.sizes.empty());
}

void TestLimits() {
  Space space;
  Heap heap;
  CHECK(space.For(kSpritesReturnList1, 0x4000000 / 24 + 1, 24, [&](uint32_t b) { return heap(b); }) == 0);
  CHECK(heap.sizes.empty());
  heap.full = true;
  CHECK(space.For(kSpritesReturnList1, 4, 24, [&](uint32_t b) { return heap(b); }) == 0);
  heap.full = false;
  CHECK(space.For(kSpritesReturnList1, 4, 24, [&](uint32_t b) { return heap(b); }) != 0);
}

}  // namespace

int main() {
  TestSpritesGetMemory();
  TestOtherCallersGetZero();
  TestLimits();
  return check::Finish("suppressed_vertices_tests");
}
