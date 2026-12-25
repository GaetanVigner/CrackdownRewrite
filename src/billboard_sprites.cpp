// The billboard sprite batches (guest function 0x825BB3B8, base game): see billboard_sprites.h.
//
// Verify, per call: the recompiled function runs for real with this thread's BeginVertices calls recorded
// (t_begin_vertices_log, read by D3dBeginVertices). Afterwards its vertex bytes (r5 vertices of r6 bytes from each
// returned r3) and the device words it writes (+10420, +16, +48, and +13076 that BeginVertices sets) are saved, the
// device words go back to their values on entry, and the native runs from the entry registers in replay mode: each of
// its BeginVertices calls must have the registers of the recorded call, finds the device words as the recorded call
// found them (else a device difference), gets the recorded r3 and leaves the device words as the recorded call left
// them; the critical section is taken for real. The native's vertex bytes and final device words are then compared
// with the recompiled function's, and the recompiled function's bytes, device words, registers and MXCSR are put
// back. A call is declined (not compared) when r1 is not 16-byte aligned, when the device or a list end changed while
// it ran, when BeginVertices calls are not one per list with a vertex buffer, r4 13 and r6 24, or when the native's
// BeginVertices calls do not match the recorded ones.

#include "billboard_sprites.h"

#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstring>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#include <fmt/format.h>
#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc.h>

#include "guest_hooks.h"
#include "guest_memory.h"
#include "native_825BB3B8.h"

REXCVAR_DEFINE_BOOL(crackdown_native_825BB3B8, false, "Crackdown",
                    "Experimental: the billboard sprite batches (guest function 825BB3B8, base game) run as native host "
                    "code (src/native_825BB3B8.cpp) instead of the recompiled code");
REXCVAR_DEFINE_BOOL(crackdown_native_825BB3B8_verify, false, "Crackdown",
                    "Runs the recompiled 825BB3B8, then its native on the same inputs and BeginVertices results, "
                    "compares vertices and device words, keeps the recompiled results and logs a summary every 10 "
                    "seconds (or 1000 calls); takes precedence over crackdown_native_825BB3B8");

namespace crackdown::billboard_sprites {
namespace {

constexpr uint32_t kDevicePtr = 0x82D07F9C;
constexpr uint32_t kList1 = 320;
constexpr uint32_t kList2 = 15184;
constexpr uint64_t kMaxVertexBytes = 16u << 20;
constexpr int kMaxDetails = 8;

uint64_t Load64(uint8_t* base, uint32_t addr) {
  uint64_t value;
  std::memcpy(&value, rex::memory::GuestPtr<const uint8_t*>(base, addr), sizeof(value));
  return std::byteswap(value);
}

void Store64(uint8_t* base, uint32_t addr, uint64_t value) {
  value = std::byteswap(value);
  std::memcpy(rex::memory::GuestPtr<uint8_t*>(base, addr), &value, sizeof(value));
}

// The device words 825BB3B8 and its BeginVertices calls write.
struct DeviceWords {
  uint32_t w10420 = 0, w48 = 0, w13076 = 0;
  uint64_t w16 = 0;
};

DeviceWords ReadDevice(uint8_t* base, uint32_t device) {
  return {guest::Load32(base, device + 10420), guest::Load32(base, device + 48), guest::Load32(base, device + 13076),
          Load64(base, device + 16)};
}

void WriteDevice(uint8_t* base, uint32_t device, const DeviceWords& words) {
  guest::Store32(base, device + 10420, words.w10420);
  guest::Store32(base, device + 48, words.w48);
  guest::Store32(base, device + 13076, words.w13076);
  Store64(base, device + 16, words.w16);
}

// The sprite count of the list at `list` (its end pointer first, entries from +16), as 825BB3B8 computes it.
int32_t ListCount(uint8_t* base, uint32_t list) { return int32_t(guest::Load32(base, list) - list - 16) >> 2; }

enum Decline { kStack, kListMoved, kCalls, kNoVertices, kTooLarge, kReplayCall, kDeclineCount };
constexpr std::array<const char*, kDeclineCount> kDeclineNames = {
    "stack not 16-byte aligned", "list moved", "BeginVertices calls", "no vertex buffer", "vertex buffer too large",
    "native BeginVertices call differs"};

struct Stats {
  uint64_t calls = 0, compared = 0, different = 0, different_nan_only = 0, words = 0, nan_words = 0, device = 0;
  uint64_t sprites[2] = {};
  std::array<uint64_t, kDeclineCount> declined = {};
  uint64_t calls_at_summary = 0;
  std::chrono::steady_clock::time_point summary_time = std::chrono::steady_clock::now();
  int details = 0;
};

std::mutex g_mutex;
Stats g_stats;

void LogSummary(const Stats& s) {
  std::string declined;
  for (int i = 0; i < kDeclineCount; ++i) {
    if (s.declined[size_t(i)] == 0) continue;
    if (!declined.empty()) declined += ", ";
    declined += fmt::format("{} {}", kDeclineNames[size_t(i)], s.declined[size_t(i)]);
  }
  uint64_t declined_total = 0;
  for (uint64_t n : s.declined) declined_total += n;
  REXLOG_INFO(
      "[NATIVE_825BB3B8] verify: {} calls, {} compared, {} declined ({}), {} different ({} NaN-only; {} differing "
      "words, {} NaN-only words; {} device word differences); sprites compared {} + {}",
      s.calls, s.compared, declined_total, declined.empty() ? "none" : declined, s.different, s.different_nan_only,
      s.words, s.nan_words, s.device, s.sprites[0], s.sprites[1]);
}

// Counts the call's outcome; logs the summary every 10 seconds or 1000 calls.
void Finish(const Stats& call) {
  std::lock_guard lock(g_mutex);
  Stats& s = g_stats;
  s.calls += call.calls;
  s.compared += call.compared;
  s.different += call.different;
  s.different_nan_only += call.different_nan_only;
  s.words += call.words;
  s.nan_words += call.nan_words;
  s.device += call.device;
  s.sprites[0] += call.sprites[0];
  s.sprites[1] += call.sprites[1];
  for (size_t i = 0; i < s.declined.size(); ++i) s.declined[i] += call.declined[i];
  const auto now = std::chrono::steady_clock::now();
  if (s.calls - s.calls_at_summary >= 1000 || now - s.summary_time >= std::chrono::seconds(10)) {
    s.calls_at_summary = s.calls;
    s.summary_time = now;
    LogSummary(s);
  }
}

// Logs one difference while fewer than kMaxDetails have been logged.
template <class... Args>
void Detail(fmt::format_string<Args...> format, Args&&... args) {
  {
    std::lock_guard lock(g_mutex);
    if (g_stats.details >= kMaxDetails) return;
    ++g_stats.details;
  }
  REXLOG_WARN("[NATIVE_825BB3B8] verify: {}", fmt::format(format, std::forward<Args>(args)...));
}

bool IsNan(uint32_t word) { return (word & 0x7F800000u) == 0x7F800000u && (word & 0x007FFFFFu) != 0; }

// The native's BeginVertices in replay mode.
struct Replay {
  const BeginVerticesLog* log = nullptr;
  uint32_t device = 0;
  uint64_t index = 0;
  int next = 0;
  bool mismatch = false;
  uint64_t device_differences = 0;
};

bool ReplayBeginVertices(void* user, PPCContext& ctx, uint8_t* base, int call) {
  Replay& r = *static_cast<Replay*>(user);
  if (call != r.next || call >= r.log->count || call >= BeginVerticesLog::kCapacity) {
    r.mismatch = true;
    return false;
  }
  const BeginVerticesCall& c = r.log->calls[call];
  if (ctx.r3.u64 != c.device || ctx.r4.u64 != c.r4 || ctx.r5.u64 != c.r5 || ctx.r6.u64 != c.r6) {
    r.mismatch = true;
    return false;
  }
  ++r.next;
  const DeviceWords now = ReadDevice(base, r.device);
  const std::array<std::pair<uint64_t, uint64_t>, 3> words = {
      std::pair<uint64_t, uint64_t>{c.entry_10420, now.w10420}, {c.entry_16, now.w16}, {c.entry_48, now.w48}};
  constexpr std::array<int, 3> kOffsets = {10420, 16, 48};
  for (size_t i = 0; i < words.size(); ++i) {
    if (words[i].first == words[i].second) continue;
    ++r.device_differences;
    Detail("call {}: device +{} at BeginVertices {} (list {}): recompiled {:X}, native {:X}", r.index, kOffsets[i],
           call, call + 1, words[i].first, words[i].second);
  }
  WriteDevice(base, r.device, {c.exit_10420, c.exit_48, c.exit_13076, c.exit_16});
  ctx.r3.u64 = c.r3;
  return true;
}

constexpr std::array<const char*, 6> kFieldNames = {"x", "y", "z", "colour", "u", "v"};

void Verify(PPCContext& ctx, uint8_t* base, hooks::GuestFunction original, uint64_t index) {
  Stats result;
  result.calls = 1;
  if (ctx.r1.u32 & 0xF) {
    original(ctx, base);
    result.declined[kStack] = 1;
    Finish(result);
    return;
  }
  const uint32_t r20 = ctx.r3.u32;
  const uint32_t device = guest::Load32(base, kDevicePtr);
  const uint32_t end1 = guest::Load32(base, r20 + kList1);
  const uint32_t end2 = guest::Load32(base, r20 + kList2);
  const PPCContext in = ctx;
  const uint32_t csr_in = ctx.fpscr.getcsr();
  const DeviceWords before = ReadDevice(base, device);

  BeginVerticesLog recorded;
  BeginVerticesLog* const outer = t_begin_vertices_log;
  t_begin_vertices_log = &recorded;
  original(ctx, base);
  t_begin_vertices_log = outer;

  const PPCContext out = ctx;
  const uint32_t csr_out = ctx.fpscr.getcsr();
  const DeviceWords after = ReadDevice(base, device);
  auto lists_moved = [&] {
    return guest::Load32(base, kDevicePtr) != device || guest::Load32(base, r20 + kList1) != end1 ||
           guest::Load32(base, r20 + kList2) != end2;
  };
  auto decline = [&](Decline reason) {
    result.declined[reason] = 1;
    Finish(result);
  };
  if (lists_moved()) return decline(kListMoved);
  const int expected = ListCount(base, r20 + kList2) != 0 ? 2 : 1;
  if (recorded.count != expected) return decline(kCalls);
  for (int i = 0; i < recorded.count; ++i) {
    const BeginVerticesCall& c = recorded.calls[i];
    if (c.device != device || c.r4 != 13 || c.r6 != 24) return decline(kCalls);
    if (c.r3 == 0) return decline(kNoVertices);
    if (c.r5 * c.r6 > kMaxVertexBytes) return decline(kTooLarge);
  }

  thread_local std::array<std::vector<uint8_t>, BeginVerticesLog::kCapacity> saved;
  for (int i = 0; i < recorded.count; ++i) {
    const BeginVerticesCall& c = recorded.calls[i];
    std::vector<uint8_t>& bytes = saved[size_t(i)];
    bytes.resize(size_t(c.r5 * c.r6));
    std::memcpy(bytes.data(), rex::memory::GuestPtr<const uint8_t*>(base, uint32_t(c.r3)), bytes.size());
  }

  WriteDevice(base, device, {before.w10420, before.w48, after.w13076, before.w16});
  ctx = in;
  ctx.fpscr.setcsr(csr_in);
  Replay replay;
  replay.log = &recorded;
  replay.device = device;
  replay.index = index;
  const bool ran = native_825BB3B8_replay(ctx, base, ReplayBeginVertices, &replay);
  const DeviceWords native_end = ReadDevice(base, device);

  if (lists_moved()) {
    result.declined[kListMoved] = 1;
  } else if (!ran || replay.mismatch || replay.next != recorded.count) {
    result.declined[kReplayCall] = 1;
  } else {
    result.compared = 1;
    result.device = replay.device_differences;
    const std::array<std::pair<uint64_t, uint64_t>, 3> words = {
        std::pair<uint64_t, uint64_t>{after.w10420, native_end.w10420}, {after.w16, native_end.w16},
        {after.w48, native_end.w48}};
    constexpr std::array<int, 3> kOffsets = {10420, 16, 48};
    for (size_t i = 0; i < words.size(); ++i) {
      if (words[i].first == words[i].second) continue;
      ++result.device;
      Detail("call {}: device +{} on return: recompiled {:X}, native {:X}", index, kOffsets[i], words[i].first,
             words[i].second);
    }
    for (int i = 0; i < recorded.count; ++i) {
      const BeginVerticesCall& c = recorded.calls[i];
      const std::vector<uint8_t>& bytes = saved[size_t(i)];
      const uint8_t* native = rex::memory::GuestPtr<const uint8_t*>(base, uint32_t(c.r3));
      result.sprites[i] += c.r5 / 4;
      if (std::memcmp(bytes.data(), native, bytes.size()) == 0) continue;
      for (size_t o = 0; o + 4 <= bytes.size(); o += 4) {
        uint32_t a, b;
        std::memcpy(&a, bytes.data() + o, 4);
        std::memcpy(&b, native + o, 4);
        if (a == b) continue;
        a = std::byteswap(a);
        b = std::byteswap(b);
        const size_t field = o % 24 / 4;
        const bool nan_only = field != 3 && IsNan(a) && IsNan(b);
        ++result.words;
        result.nan_words += nan_only;
        Detail("call {}: list {} sprite {} vertex {} {} (vertex byte {}): recompiled {:08X}, native {:08X}{}", index,
               i + 1, o / 96, o % 96 / 24, kFieldNames[field], o % 24, a, b, nan_only ? " (both NaN)" : "");
      }
    }
    if (result.words != 0 || result.device != 0) {
      result.different = 1;
      result.different_nan_only = result.device == 0 && result.words == result.nan_words;
    }
  }

  for (int i = 0; i < recorded.count; ++i) {
    const std::vector<uint8_t>& bytes = saved[size_t(i)];
    std::memcpy(rex::memory::GuestPtr<uint8_t*>(base, uint32_t(recorded.calls[i].r3)), bytes.data(), bytes.size());
  }
  WriteDevice(base, device, after);
  ctx = out;
  ctx.fpscr.setcsr(csr_out);
  Finish(result);
}

std::atomic<uint64_t> g_verify_index{0};

}  // namespace

int BeginVerticesLog::Before(const PPCContext& ctx, uint8_t* base) {
  const int slot = count < kCapacity ? count : -1;
  if (count <= kCapacity) ++count;
  if (slot < 0) return slot;
  BeginVerticesCall& c = calls[slot];
  c.device = ctx.r3.u64;
  c.r4 = ctx.r4.u64;
  c.r5 = ctx.r5.u64;
  c.r6 = ctx.r6.u64;
  const DeviceWords words = ReadDevice(base, ctx.r3.u32);
  c.entry_10420 = words.w10420;
  c.entry_16 = words.w16;
  c.entry_48 = words.w48;
  return slot;
}

void BeginVerticesLog::After(int slot, const PPCContext& ctx, uint8_t* base) {
  if (slot < 0) return;
  BeginVerticesCall& c = calls[slot];
  c.r3 = ctx.r3.u64;
  const DeviceWords words = ReadDevice(base, uint32_t(c.device));
  c.exit_10420 = words.w10420;
  c.exit_16 = words.w16;
  c.exit_48 = words.w48;
  c.exit_13076 = words.w13076;
}

}  // namespace crackdown::billboard_sprites

// 825BB3B8: r3 the sprite batch object, r4 the view matrix.
void crackdown::hooks::BillboardSprites(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  if (REXCVAR_GET(crackdown_native_825BB3B8_verify)) [[unlikely]] {
    billboard_sprites::Verify(ctx, base, original, ++billboard_sprites::g_verify_index);
    return;
  }
  if (REXCVAR_GET(crackdown_native_825BB3B8)) {
    native_825BB3B8(ctx, base);
    return;
  }
  original(ctx, base);
}
