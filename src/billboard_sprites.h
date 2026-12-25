#pragma once

// The billboard sprite batches, guest function 0x825BB3B8 of the base game (crackdown::hooks::BillboardSprites):
// two sprite lists of an object written as camera-facing quads through BeginVertices. crackdown_native_825BB3B8 runs
// its native (src/native_825BB3B8.cpp) instead of the recompiled code. crackdown_native_825BB3B8_verify runs the
// recompiled code, then the native on the same inputs with the vertex buffers BeginVertices gave the recompiled code,
// compares the two and leaves the recompiled code's results in place.

#include <cstdint>

#include <rex/ppc.h>

namespace crackdown::billboard_sprites {

// A BeginVertices call made by the recompiled 825BB3B8 while verify records it: the registers it got (r3 device,
// r4, r5 vertex count, r6 stride), the r3 it returned (the vertex buffer) and the device words 825BB3B8 writes, as
// the call found them and left them.
struct BeginVerticesCall {
  uint64_t device = 0, r4 = 0, r5 = 0, r6 = 0, r3 = 0;
  uint32_t entry_10420 = 0, entry_48 = 0, exit_10420 = 0, exit_48 = 0, exit_13076 = 0;
  uint64_t entry_16 = 0, exit_16 = 0;
};

struct BeginVerticesLog {
  static constexpr int kCapacity = 2;
  BeginVerticesCall calls[kCapacity];
  int count = 0;  // calls made, kCapacity + 1 at most

  // Around one BeginVertices call: Before returns the call's slot (-1 past the capacity), After fills its results.
  int Before(const PPCContext& ctx, uint8_t* base);
  void After(int slot, const PPCContext& ctx, uint8_t* base);
};

// The log this thread's BeginVertices calls go to (set only while verify runs the recompiled 825BB3B8), or null.
inline thread_local BeginVerticesLog* t_begin_vertices_log = nullptr;

}  // namespace crackdown::billboard_sprites
