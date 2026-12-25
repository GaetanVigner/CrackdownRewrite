// Bit-exactness test for guest function 0x825BB3B8 (Crackdown, base game): runs the recompiled body (the oracle,
// native_825BB3B8_oracle_body.cpp + native_825BB3B8_oracle_helpers.cpp around the bodies extracted from
// generated/default by tests/cmake/native_825BB3B8.cmake) and the native rewrite (src/native_825BB3B8.cpp) on the same
// random guest states and compares:
//   - every guest byte outside the stack window [r1 - 1024, r1) (all committed memory: device, lists, records,
//     vertex buffers, constants...),
//   - the log of the calls that stay guest calls (BeginVertices sub_826B91E0, RtlEnter/LeaveCriticalSection): order,
//     r3-r6 (r3 only for the critical section, which takes only r3), r1, lr, the tracked flush mode and MXCSR control bits at the call, and the device words the function
//     writes (+10420, +16, +48) as the callee sees them,
//   - the callee-saved registers (r1, r2, r13-r31, f14-f31, v14-v31, v64-v127, cr2-cr4, lr) against entry, for
//     both runs,
//   - ctx.fpscr.csr and the real MXCSR on exit (sticky exception bits 0-5 masked: guest-invisible, and
//     setcsr(csr) rewrites them from a stale copy).
// Volatile registers are not compared (callers cannot rely on them).
// The native's replay entry runs too: with a BeginVertices that forwards to the stub it is compared with the oracle
// like the native; stopped at its first or second BeginVertices it must leave the critical section balanced and r1
// and lr as on entry.
// Usage: native_825BB3B8_tests [--seeds N] [--start S] [--snan] [--bench] [--nobench]
#include "crackdown_pch.h"

#include <windows.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "native_825BB3B8.h"

REX_EXTERN(__imp__sub_825BB3B8);
REX_EXTERN(sub_821865F0);
REX_EXTERN(sub_82186B40);
REX_EXTERN(sub_8213BAB0);
REX_EXTERN(sub_8213BB18);
void native_825BB3B8_cov(PPCContext& ctx, uint8_t* base);
extern uint64_t g_native_825BB3B8_cov[64];
extern uint32_t g_native_825BB3B8_trace;

namespace {

// ------------------------------------------------------------------------------------------------ random numbers
struct Rng {
  uint64_t s;
  uint64_t next() {
    uint64_t z = (s += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
  }
  uint32_t u32() { return uint32_t(next() >> 32); }
  uint32_t below(uint32_t n) { return uint32_t((uint64_t(u32()) * n) >> 32); }
  double unit() { return double(next() >> 11) * (1.0 / 9007199254740992.0); }
  bool chance(double p) { return unit() < p; }
};

// ------------------------------------------------------------------------------------------------ guest memory
constexpr uint64_t kSpan = 0x100000000ull + 0x20000;
constexpr uint64_t kPage = 0x1000;

uint64_t HostOff(uint32_t g) { return uint64_t(g) + (g >= 0xE0000000u ? 0x1000u : 0u); }

struct Mem {
  const char* name = "";
  uint8_t* base = nullptr;
  std::vector<uint64_t> pages;  // committed host page offsets
  std::vector<uint8_t> committed;
  void Init(const char* n) {
    name = n;
    base = (uint8_t*)VirtualAlloc(nullptr, kSpan, MEM_RESERVE, PAGE_NOACCESS);
    if (!base) {
      std::printf("VirtualAlloc reserve failed\n");
      std::exit(2);
    }
    committed.assign(kSpan / kPage, 0);
  }
  bool CommitPage(uint64_t page) {
    if (committed[page / kPage]) return false;
    if (!VirtualAlloc(base + page, kPage, MEM_COMMIT, PAGE_READWRITE)) {
      std::printf("commit failed at %llx\n", (unsigned long long)page);
      std::exit(2);
    }
    committed[page / kPage] = 1;
    pages.push_back(page);
    return true;
  }
  void Reset() {
    for (uint64_t p : pages) {
      VirtualFree(base + p, kPage, MEM_DECOMMIT);
      committed[p / kPage] = 0;
    }
    pages.clear();
  }
  uint8_t* H(uint32_t g) { return base + HostOff(g); }
};

Mem g_mem[5];  // 0 oracle, 1 native, 2 native coverage build (chunk 1), 3 replay entry, 4 replay entry stopped
uint64_t g_cur_seed = 0;
const char* g_cur_run = "build";

LONG CALLBACK Veh(EXCEPTION_POINTERS* e) {
  if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
    const uintptr_t a = e->ExceptionRecord->ExceptionInformation[1];
    for (Mem& m : g_mem) {
      if (m.base && a >= uintptr_t(m.base) && a < uintptr_t(m.base) + kSpan) {
        uint64_t off = a - uintptr_t(m.base);
        uint64_t g = off >= 0xE0001000ull ? off - 0x1000 : off;
        std::printf("FAULT: seed %llu run %s touched uncommitted guest 0x%08llX (%s memory)\n",
                    (unsigned long long)g_cur_seed, g_cur_run, (unsigned long long)g, m.name);
        std::fflush(stdout);
        _exit(3);
      }
    }
  }
  return EXCEPTION_CONTINUE_SEARCH;
}

// ------------------------------------------------------------------------------------------------ plan and stubs
struct Plan {
  uint64_t seed = 0;
  uint32_t r20 = 0, r23 = 0, matrix = 0, vb1 = 0, vb2 = 0, r1 = 0;
  uint32_t cap1 = 0, cap2 = 0, n1 = 0, n2 = 0;
  int bv1_new = -1, enter_new2 = -1, bv2_new2 = -1;
  bool trash = true, flush_in = false, vb_high = false, mis_rec = false, mis_mat = false, mis_r4 = false,
       r1_mis = false, snan = false, rounding = false, enter_dev = false;
  int special_class = 0;
  double special_p = 0;
  uint64_t stub_seed = 0;
};

Plan g_plan;
bool g_bench = false;
bool g_snan_mode = false;

struct Call {
  uint32_t kind;
  uint64_t r3, r4, r5, r6, r1, lr;
  uint32_t csr_flush, mx_ctl, d10420, d48;
  uint64_t d16;
  bool operator==(const Call&) const = default;
};
std::vector<Call>* g_log = nullptr;
Rng g_stub_rng{0};
int g_bv_calls = 0;
uint64_t g_helper_calls[4];
uint64_t g_perturb_applied[4];

uint32_t GetU32(uint8_t* base, uint32_t g) {
  uint32_t v;
  std::memcpy(&v, base + HostOff(g), 4);
  return __builtin_bswap32(v);
}
uint64_t GetU64(uint8_t* base, uint32_t g) {
  uint64_t v;
  std::memcpy(&v, base + HostOff(g), 8);
  return __builtin_bswap64(v);
}
void PutU32(uint8_t* base, uint32_t g, uint32_t v) {
  v = __builtin_bswap32(v);
  std::memcpy(base + HostOff(g), &v, 4);
}

void LogCall(PPCContext& ctx, uint8_t* base, uint32_t kind) {
  if (!g_log) return;
  Call c{};
  c.kind = kind;
  c.r3 = ctx.r3.u64, c.r1 = ctx.r1.u64, c.lr = ctx.lr;
  if (kind == 1) c.r4 = ctx.r4.u64, c.r5 = ctx.r5.u64, c.r6 = ctx.r6.u64;  // RtlEnter/Leave take only r3
  c.csr_flush = ctx.fpscr.csr & 0x8040;
  c.mx_ctl = simde_mm_getcsr() & ~0x3Fu;
  const uint32_t d = g_plan.r23;
  c.d10420 = GetU32(base, d + 10420);
  c.d48 = GetU32(base, d + 48);
  c.d16 = GetU64(base, d + 16);
  g_log->push_back(c);
}

// What a real callee may do to the caller-visible state: change any volatile register and leave either flush mode.
void CalleeTail(PPCContext& ctx, bool keep_r3) {
  if (g_bench) return;
  Rng& r = g_stub_rng;
  if (g_plan.trash) {
    ctx.r0.u64 = r.next();
    if (!keep_r3) ctx.r3.u64 = r.next();
    for (PPCRegister* p = &ctx.r4; p <= &ctx.r12; ++p) p->u64 = r.next();
    for (PPCRegister* p = &ctx.f0; p <= &ctx.f13; ++p) p->u64 = r.next();
    for (PPCVRegister* v = &ctx.v0; v <= &ctx.v13; ++v) v->u64[0] = r.next(), v->u64[1] = r.next();
    for (PPCVRegister* v = &ctx.v32; v <= &ctx.v63; ++v) v->u64[0] = r.next(), v->u64[1] = r.next();
    for (PPCCRRegister* c : {&ctx.cr0, &ctx.cr1, &ctx.cr5, &ctx.cr6, &ctx.cr7}) c->set_raw(r.below(16));
    ctx.ctr.u64 = r.next();
    ctx.xer.ca = r.below(2), ctx.xer.ov = r.below(2), ctx.xer.so = r.below(2);
  }
  switch (r.below(3)) {
    case 0: ctx.fpscr.enableFlushModeUnconditional(); break;
    case 1: ctx.fpscr.disableFlushModeUnconditional(); break;
    default: break;
  }
}

}  // namespace

// BeginVertices: returns the plan's vertex buffer; may move a list end and change device +13076.
REX_EXTERN(sub_826B91E0) {
  LogCall(ctx, base, 1);
  const int call = g_bv_calls++;
  const Plan& p = g_plan;
  if (!g_bench) {
    if (call == 0 && p.bv1_new >= 0) {
      PutU32(base, p.r20 + 320, p.r20 + 336 + 4 * uint32_t(p.bv1_new));
      ++g_perturb_applied[0];
    }
    if (call == 1 && p.bv2_new2 >= 0) {
      PutU32(base, p.r20 + 15184, p.r20 + 15200 + 4 * uint32_t(p.bv2_new2));
      ++g_perturb_applied[2];
    }
    PutU32(base, p.r23 + 13076, g_stub_rng.u32());
  }
  ctx.r3.u64 = call == 0 ? p.vb1 : p.vb2;
  CalleeTail(ctx, true);
}

// The critical section: Enter may move list 2's end (another thread adding sprites) and touch device +10420.
REX_EXTERN(__imp__RtlEnterCriticalSection) {
  LogCall(ctx, base, 2);
  const Plan& p = g_plan;
  if (!g_bench) {
    if (p.enter_new2 >= 0) {
      PutU32(base, p.r20 + 15184, p.r20 + 15200 + 4 * uint32_t(p.enter_new2));
      ++g_perturb_applied[1];
    }
    if (p.enter_dev) {
      PutU32(base, p.r23 + 10420, GetU32(base, p.r23 + 10420) ^ g_stub_rng.u32());
      ++g_perturb_applied[3];
    }
  }
  CalleeTail(ctx, false);
}

REX_EXTERN(__imp__RtlLeaveCriticalSection) {
  LogCall(ctx, base, 3);
  CalleeTail(ctx, false);
}

// The register save and restore routines, as the real ones behave for the caller (kept off the guest stack).
namespace {
struct GprFrame {
  uint64_t r[15];
  uint64_t lr;
};
std::vector<GprFrame> g_gpr;
std::vector<std::array<uint64_t, 14>> g_fpr;
}  // namespace

REX_EXTERN(__savegprlr_17) {
  GprFrame f;
  const PPCRegister* r = &ctx.r17;
  for (int i = 0; i < 15; ++i) f.r[i] = r[i].u64;
  f.lr = ctx.r12.u64;
  g_gpr.push_back(f);
}
REX_EXTERN(__restgprlr_17) {
  const GprFrame f = g_gpr.back();
  g_gpr.pop_back();
  PPCRegister* r = &ctx.r17;
  for (int i = 0; i < 15; ++i) r[i].u64 = f.r[i];
  ctx.lr = f.lr;
}
REX_EXTERN(__savefpr_18) {
  std::array<uint64_t, 14> f;
  const PPCRegister* r = &ctx.f18;
  for (int i = 0; i < 14; ++i) f[i] = r[i].u64;
  g_fpr.push_back(f);
}
REX_EXTERN(__restfpr_18) {
  const auto f = g_fpr.back();
  g_fpr.pop_back();
  PPCRegister* r = &ctx.f18;
  for (int i = 0; i < 14; ++i) r[i].u64 = f[i];
}

// The oracle's calls to the vector helpers (counted; the native inlines them).
REX_EXTERN(harness_call_821865F0) {
  ++g_helper_calls[0];
  sub_821865F0(ctx, base);
}
REX_EXTERN(harness_call_82186B40) {
  ++g_helper_calls[1];
  sub_82186B40(ctx, base);
}
REX_EXTERN(harness_call_8213BAB0) {
  ++g_helper_calls[2];
  sub_8213BAB0(ctx, base);
}
REX_EXTERN(harness_call_8213BB18) {
  ++g_helper_calls[3];
  sub_8213BB18(ctx, base);
}

namespace {

// ------------------------------------------------------------------------------------------------ input builder
constexpr uint32_t kDevicePtr = 0x82D07F9C, kStatePtr = 0x82DE4044, kOne = 0x820722CC, kF18 = 0x820722DC,
                   kF19 = 0x820ED464, kMatIndex = 0x82BA9060, kDefaultMatrix = 0x82C3E430,
                   kSizeDefault = 0x82C63FE0;

struct Builder {
  Mem& m;
  Rng& r;
  Plan& p;
  uint32_t heap = 0x40000000;

  void Region(uint32_t g, uint32_t size) {
    const uint64_t lo = HostOff(g) & ~(kPage - 1), hi = HostOff(g + size - 1) & ~(kPage - 1);
    for (uint64_t pg = lo; pg <= hi; pg += kPage) {
      if (m.CommitPage(pg)) {
        uint64_t* q = (uint64_t*)(m.base + pg);
        for (uint64_t i = 0; i < kPage / 8; ++i) q[i] = r.next();
      }
    }
  }
  uint32_t Alloc(uint32_t size, uint32_t align, uint32_t misalign) {
    heap = (heap + align - 1) & ~(align - 1);
    heap += misalign;
    const uint32_t a = heap;
    Region(a, size + 16);
    heap += size + 16 * r.below(5);
    return a;
  }
  void W8(uint32_t g, uint8_t v) { *m.H(g) = v; }
  void W16(uint32_t g, uint16_t v) {
    v = __builtin_bswap16(v);
    std::memcpy(m.H(g), &v, 2);
  }
  void W32(uint32_t g, uint32_t v) {
    v = __builtin_bswap32(v);
    std::memcpy(m.H(g), &v, 4);
  }
  void WF(uint32_t g, float f) { W32(g, std::bit_cast<uint32_t>(f)); }

  // A float: mostly uniform in [-mag, mag] (or [lo, lo + mag] for the ranged form), sometimes a special value.
  float Special() {
    const uint32_t k = r.below(p.snan ? 9 : 8);
    uint32_t b = 0;
    switch (k) {
      case 0: b = 0; break;
      case 1: b = 0x80000000u; break;
      case 2: b = 0x7FC00000u | (r.u32() & 0x803FFFFFu); break;  // quiet NaN, random sign and payload
      case 3: b = 0x7F800000u; break;
      case 4: b = 0xFF800000u; break;
      case 5: b = (r.u32() & 0x807FFFFFu) | 1u; break;  // denormal
      case 6: b = (r.u32() & 0x80FFFFFFu) | 0x00800000u; break;  // tiny normal (exponent 1 or 2)
      case 7: b = (r.u32() & 0x807FFFFFu) | ((250u + r.below(5)) << 23); break;  // huge
      default: b = 0x7F800000u | (r.u32() & 0x803FFFFFu) | 1u; break;  // signalling NaN
    }
    return std::bit_cast<float>(b);
  }
  float F(float mag) {
    if (p.special_p > 0 && r.chance(p.special_p)) return Special();
    return float((r.unit() * 2 - 1) * mag);
  }
  float Fr(float lo, float span) {
    if (p.special_p > 0 && r.chance(p.special_p)) return Special();
    return float(lo + r.unit() * span);
  }
  uint8_t Flag(double zero) { return r.chance(zero) ? 0 : (r.chance(0.8) ? 1 : uint8_t(1 + r.below(255))); }
};

uint32_t PickCount(Rng& r) {
  const uint32_t k = r.below(100);
  if (k < 12) return 0;
  if (k < 24) return 1;
  if (k < 54) return 2 + r.below(7);
  if (k < 84) return 9 + r.below(56);
  return 65 + r.below(236);
}

struct BenchShape {
  bool on = false;
  uint32_t n1 = 0, n2 = 0;
};

// Builds one random guest state in m and the entry context.
void Build(uint64_t seed, Mem& m, Plan& p, PPCContext& ctx, BenchShape bench = {}) {
  Rng r{seed * 0x9E3779B97F4A7C15ull + 0x1234567ull};
  p = Plan{};
  p.seed = seed;
  const uint32_t sc = r.below(10);
  p.special_class = bench.on ? 0 : (sc < 5 ? 0 : sc < 8 ? 1 : 2);
  p.special_p = p.special_class == 0 ? 0 : p.special_class == 1 ? 0.02 : 0.15;
  p.snan = g_snan_mode && p.special_class != 0;
  if (bench.on) {
    p.n1 = p.cap1 = bench.n1;
    p.n2 = p.cap2 = bench.n2;
  } else {
    p.n1 = r.chance(0.04) ? 1000 + r.below(2500) : PickCount(r);
    p.n2 = std::min(PickCount(r), 512u);
    p.cap1 = p.n1 + r.below(9);
    p.cap2 = std::min(p.n2 + r.below(9), 512u);
    if (r.chance(0.10)) p.bv1_new = int(r.below(p.cap1 + 1));
    if (r.chance(0.10)) p.enter_new2 = int(r.below(p.cap2 + 1));
    if (r.chance(0.06)) p.bv2_new2 = int(r.below(p.cap2 + 1));
    p.enter_dev = r.chance(0.2);
    p.trash = !r.chance(0.1);
    p.flush_in = r.chance(0.5);
    p.vb_high = r.chance(0.1);
    p.mis_rec = r.chance(0.15);
    p.mis_mat = r.chance(0.15);
    p.mis_r4 = r.chance(0.15);
    p.r1_mis = (seed % 251) == 7;
    p.rounding = r.chance(0.08);
  }
  Builder b{m, r, p};

  // Image constants.
  for (uint32_t g : {kDevicePtr, kStatePtr, kOne, kF18, kF19, kMatIndex, kDefaultMatrix, kSizeDefault})
    b.Region(g & ~0xFFFu, 0x1000);
  b.WF(kOne, r.chance(0.7) || bench.on ? 1.0f : b.F(2));
  {
    const uint32_t k = r.below(5);
    b.WF(kF18, bench.on ? 1.0f : k == 0 ? 1.0f : k == 1 ? 0.0f : k == 2 ? 0.5f : k == 3 ? 0.9f : b.F(1.5f));
  }
  b.WF(kF19, r.chance(0.7) || bench.on ? 255.0f : b.F(400));
  b.WF(kSizeDefault, r.chance(0.7) || bench.on ? 1.0f : b.F(2));
  b.W32(kMatIndex, r.below(4));
  for (int i = 0; i < 16; ++i) b.WF(kDefaultMatrix + 4 * i, b.F(i >= 12 ? 10.0f : 1.0f));

  // Device and the state object.
  p.r23 = b.Alloc(13200, 16, 0);
  b.W32(kDevicePtr, p.r23);
  const uint32_t st = b.Alloc(128, 16, 0);
  b.W32(kStatePtr, st);
  b.WF(st + 72, b.F(10));
  b.WF(st + 84, b.F(10));
  b.WF(st + 88, b.F(10));
  if (r.chance(0.5)) {  // 84 < 72 < 88: flag r25 clear
    const float lo = b.F(10);
    b.WF(st + 84, lo);
    b.WF(st + 72, lo + float(r.unit() * 5));
    b.WF(st + 88, lo + 5 + float(r.unit() * 5));
  }

  // The sprite batch object (r3 = r20).
  p.r20 = b.Alloc(24000, 16, 0);
  const uint32_t r20 = p.r20;
  for (uint32_t i = 0; i < 512; ++i) {
    b.WF(r20 + 17252 + 12 * i, r.chance(0.5) ? b.Fr(0, 1.5f) : b.F(3));
    b.W8(r20 + 17258 + 12 * i, b.Flag(0.5));
  }

  // Texture records and their table (indexed by a signed byte).
  const uint32_t ntex = 1 + r.below(6);
  std::vector<uint32_t> tex(ntex);
  for (uint32_t& t : tex) {
    t = b.Alloc(128, 16, 0);
    b.WF(t + 56, b.F(4));
    b.WF(t + 60, b.F(4));
    b.WF(t + 64, b.Fr(-0.5f, 2.5f));
    b.WF(t + 68, b.Fr(-0.5f, 2.5f));
    b.WF(t + 72, b.Fr(-0.5f, 2.5f));
    b.WF(t + 76, b.Fr(-0.5f, 2.5f));
    b.WF(t + 80, b.F(1));
    b.WF(t + 84, b.Fr(0, 80));
    for (uint32_t o : {88u, 92u, 96u, 100u}) b.WF(t + o, b.Fr(0, 1));
    b.W8(t + 52, b.Flag(0.4));
    b.W8(t + 53, b.Flag(0.3));
    b.W8(t + 104, b.Flag(0.4));
    b.W8(t + 105, b.Flag(0.5));
    b.W8(t + 106, b.Flag(0.5));
  }
  const uint32_t table = b.Alloc(1024, 16, 0);
  for (uint32_t i = 0; i < 256; ++i) b.W32(table + 4 * i, tex[r.below(ntex)]);
  b.W32(r20 + 304, table + 512);

  // Matrix sets (832-byte entries: matrix at +16, flag at +817).
  uint32_t sets[3];
  for (uint32_t& s : sets) {
    s = b.Alloc(5 * 832 + 64, 16, p.mis_mat ? 4 * (1 + r.below(3)) : 0);
    for (uint32_t e = 0; e < 5; ++e) {
      for (int i = 0; i < 16; ++i) b.WF(s + 832 * e + 16 + 4 * i, b.F(i >= 12 ? 10.0f : 1.0f));
      b.W8(s + 832 * e + 817, b.Flag(0.25));
    }
  }

  // Sprite records and both lists.
  auto record = [&]() {
    const uint32_t rec = b.Alloc(144, 16, p.mis_rec && r.chance(0.5) ? 4 * (1 + r.below(3)) : 0);
    for (uint32_t o = 32; o < 116; o += 4) b.WF(rec + o, b.F(o >= 96 ? 10.0f : o >= 64 ? 1.0f : 10.0f));
    if (r.chance(0.04)) {  // zero direction: the normalize's zero-length (vsel) path
      for (uint32_t o = 64; o < 80; o += 4) b.W32(rec + o, r.chance(0.5) ? 0 : 0x80000000u);
    }
    b.W32(rec + 28, r.chance(0.15) ? 0 : sets[r.below(3)]);
    b.WF(rec + 116, b.F(3));
    b.WF(rec + 120, b.Fr(0, 2));
    b.W8(rec + 124, uint8_t(r.u32()));
    b.W8(rec + 125, b.Flag(0.4));
    const uint32_t k = r.below(100);
    b.W16(rec + 126, uint16_t(k < 60 ? r.below(512) : k < 80 ? -int32_t(1 + r.below(1000)) : 512 + r.below(30000)));
    b.W32(rec + 128, r.u32());
    return rec;
  };
  for (uint32_t i = 0; i < p.cap1; ++i) b.W32(r20 + 336 + 4 * i, record());
  for (uint32_t i = 0; i < p.cap2; ++i) b.W32(r20 + 15200 + 4 * i, record());
  b.W32(r20 + 320, r20 + 336 + 4 * p.n1);
  b.W32(r20 + 15184, r20 + 15200 + 4 * p.n2);

  // The view matrix argument (r4): right, up, forward, camera position.
  p.matrix = b.Alloc(64, 16, p.mis_r4 ? 8 : 0);
  for (int i = 0; i < 16; ++i) b.WF(p.matrix + 4 * i, b.F(i >= 12 ? 10.0f : 1.0f));

  // Vertex buffers.
  const uint32_t vbase = p.vb_high ? 0xE1000000u : 0x50000000u;
  const uint32_t mis = r.chance(0.1) ? 4 : 0;
  p.vb1 = vbase + 0x100 * r.below(16) + mis;
  p.vb2 = ((p.vb1 + p.cap1 * 96 + 0x1FFF) & ~0xFFFu) + 0x40 * r.below(16) + mis;
  b.Region(p.vb1, p.cap1 * 96 + 64);
  b.Region(p.vb2, p.cap2 * 96 + 64);

  // Stack (random contents).
  b.Region(0x70000000, 0x10000);
  p.r1 = 0x7000C000 - 16 * r.below(64) + (p.r1_mis ? 8 : 0);

  // Entry context: everything random, then the arguments.
  ctx = PPCContext{};
  for (PPCRegister* q = &ctx.r3; q <= &ctx.r31; ++q) q->u64 = r.next();
  for (PPCRegister* q = &ctx.f0; q <= &ctx.f31; ++q) q->u64 = r.next();
  for (PPCVRegister* v = &ctx.v0; v <= &ctx.v127; ++v) v->u64[0] = r.next(), v->u64[1] = r.next();
  for (PPCCRRegister* c = &ctx.cr0; c <= &ctx.cr7; ++c) c->set_raw(r.below(16));
  ctx.ctr.u64 = r.next();
  ctx.r1.u64 = p.r1;
  ctx.r3.u64 = r20;
  ctx.r4.u64 = p.matrix;
  ctx.lr = 0x82100000u + 4 * r.below(0x100000);
  uint32_t csr = 0x1F80;
  if (p.flush_in) csr |= 0x8040;
  if (p.rounding) csr |= (1 + r.below(3)) << 13;
  ctx.fpscr.csr = csr;
  p.stub_seed = r.next();
}

// ------------------------------------------------------------------------------------------------ running
struct Result {
  PPCContext ctx;
  uint32_t mxcsr = 0;
  std::vector<Call> log;
};

void Run(PPCFunc* fn, Mem& m, const PPCContext& in, Result& out, const char* name) {
  g_cur_run = name;
  out.log.clear();
  g_log = &out.log;
  g_stub_rng.s = g_plan.stub_seed;
  g_bv_calls = 0;
  g_gpr.clear();
  g_fpr.clear();
  out.ctx = in;
  simde_mm_setcsr(in.fpscr.csr);
  fn(out.ctx, m.base);
  out.mxcsr = simde_mm_getcsr();
  simde_mm_setcsr(0x1F80);
  g_log = nullptr;
  if (!g_gpr.empty() || !g_fpr.empty()) {
    std::printf("harness: unbalanced save/restore in %s\n", name);
    std::exit(2);
  }
}

// The replay entry with a BeginVertices that forwards to the stub; or stopped at BeginVertices g_replay_stop.
int g_replay_stop = -1;
bool g_replay_result = false;
bool ReplayBeginVertices(void*, PPCContext& ctx, uint8_t* base, int call) {
  if (call == g_replay_stop) return false;
  sub_826B91E0(ctx, base);
  return true;
}
void NativeViaReplay(PPCContext& ctx, uint8_t* base) {
  g_replay_result = native_825BB3B8_replay(ctx, base, ReplayBeginVertices, nullptr);
  if (!g_replay_result && g_replay_stop < 0) __imp__sub_825BB3B8(ctx, base);
}

void Clone(Mem& from, Mem& to) {
  for (uint64_t pg : from.pages) {
    to.CommitPage(pg);
    std::memcpy(to.base + pg, from.base + pg, kPage);
  }
}

std::string Describe(uint32_t g) {
  char buf[160];
  const Plan& p = g_plan;
  if (g >= p.vb1 && g < p.vb1 + p.cap1 * 96 + 64) {
    const uint32_t o = g - p.vb1;
    std::snprintf(buf, sizeof buf, "list 1 vertex buffer: sprite %u vertex %u byte %u", o / 96, o % 96 / 24, o % 24);
  } else if (g >= p.vb2 && g < p.vb2 + p.cap2 * 96 + 64) {
    const uint32_t o = g - p.vb2;
    std::snprintf(buf, sizeof buf, "list 2 vertex buffer: sprite %u vertex %u byte %u", o / 96, o % 96 / 24, o % 24);
  } else if (g >= p.r23 && g < p.r23 + 13200) {
    std::snprintf(buf, sizeof buf, "device +%u", g - p.r23);
  } else if (g >= p.r20 && g < p.r20 + 24000) {
    std::snprintf(buf, sizeof buf, "sprite batch object +%u", g - p.r20);
  } else if (g >= 0x70000000 && g < 0x70010000) {
    std::snprintf(buf, sizeof buf, "stack r1%+d", int(g) - int(p.r1));
  } else {
    std::snprintf(buf, sizeof buf, "other");
  }
  return buf;
}

std::vector<uint8_t> g_snapshot;  // initial bytes of every committed page of memory 0, in pages order

bool InStackWindow(uint32_t g) { return g >= g_plan.r1 - 1024 && g < g_plan.r1; }

bool CompareCtxSaved(const PPCContext& in, const PPCContext& out, std::string& why) {
  char buf[200];
  auto gpr = [&](const PPCRegister& a, const PPCRegister& b, const char* n) {
    if (a.u64 != b.u64) {
      std::snprintf(buf, sizeof buf, "%s %016llX on entry, %016llX on exit", n, (unsigned long long)a.u64,
                    (unsigned long long)b.u64);
      why = buf;
      return false;
    }
    return true;
  };
  if (!gpr(in.r1, out.r1, "r1") || !gpr(in.r2, out.r2, "r2") || !gpr(in.r13, out.r13, "r13")) return false;
  for (int i = 14; i <= 31; ++i) {
    char n[8];
    std::snprintf(n, sizeof n, "r%d", i);
    if (!gpr((&in.r14)[i - 14], (&out.r14)[i - 14], n)) return false;
  }
  for (int i = 14; i <= 31; ++i) {
    char n[8];
    std::snprintf(n, sizeof n, "f%d", i);
    if (!gpr((&in.f14)[i - 14], (&out.f14)[i - 14], n)) return false;
  }
  for (int i = 14; i < 128; ++i) {
    if (i >= 32 && i < 64) continue;
    const PPCVRegister& a = (&in.v0)[i];
    const PPCVRegister& b = (&out.v0)[i];
    if (std::memcmp(&a, &b, 16) != 0) {
      std::snprintf(buf, sizeof buf, "v%d changed", i);
      why = buf;
      return false;
    }
  }
  if (in.cr2.raw() != out.cr2.raw() || in.cr3.raw() != out.cr3.raw() || in.cr4.raw() != out.cr4.raw()) {
    why = "cr2-cr4 changed";
    return false;
  }
  if (in.lr != out.lr) {
    std::snprintf(buf, sizeof buf, "lr %llX on entry, %llX on exit", (unsigned long long)in.lr,
                  (unsigned long long)out.lr);
    why = buf;
    return false;
  }
  return true;
}

uint64_t g_bytes_compared = 0, g_bytes_written = 0;
// Words where oracle and native hold different NaNs (sign/payload). x86 returns the first source operand's NaN when
// two meet; clang may commute addps/mulps/addsd/mulsd differently in each TU, so this is codegen, not semantics.
uint64_t g_nan_words = 0;
uint64_t g_nan_field[2][6];  // [list][x, y, z, colour, u, v]

// Compares run b (memory mb) with the oracle (memory 0, run a). Returns an empty string when they agree.
std::string Compare(const PPCContext& in, const Result& a, const Result& b, Mem& mb) {
  char buf[400];
  // Calls kept as guest calls.
  if (a.log.size() != b.log.size()) {
    std::snprintf(buf, sizeof buf, "call count: oracle %zu, native %zu", a.log.size(), b.log.size());
    return buf;
  }
  static const char* kKind[] = {"?", "BeginVertices", "RtlEnterCriticalSection", "RtlLeaveCriticalSection"};
  for (size_t i = 0; i < a.log.size(); ++i) {
    const Call &x = a.log[i], &y = b.log[i];
    if (!(x == y)) {
      std::snprintf(buf, sizeof buf,
                    "call %zu (%s / %s): oracle r3=%llX r4=%llX r5=%llX r6=%llX r1=%llX lr=%llX flush=%X mx=%X "
                    "d10420=%X d16=%llX d48=%X | native r3=%llX r4=%llX r5=%llX r6=%llX r1=%llX lr=%llX flush=%X "
                    "mx=%X d10420=%X d16=%llX d48=%X",
                    i, kKind[x.kind], kKind[y.kind], (unsigned long long)x.r3, (unsigned long long)x.r4,
                    (unsigned long long)x.r5, (unsigned long long)x.r6, (unsigned long long)x.r1,
                    (unsigned long long)x.lr, x.csr_flush, x.mx_ctl, x.d10420, (unsigned long long)x.d16, x.d48,
                    (unsigned long long)y.r3, (unsigned long long)y.r4, (unsigned long long)y.r5,
                    (unsigned long long)y.r6, (unsigned long long)y.r1, (unsigned long long)y.lr, y.csr_flush,
                    y.mx_ctl, y.d10420, (unsigned long long)y.d16, y.d48);
      return buf;
    }
  }
  // Memory.
  Mem& ma = g_mem[0];
  if (ma.pages.size() != mb.pages.size()) return "committed page sets differ";
  for (size_t pi = 0; pi < ma.pages.size(); ++pi) {
    const uint64_t pg = ma.pages[pi];
    const uint8_t* pa = ma.base + pg;
    const uint8_t* pb = mb.base + pg;
    if (std::memcmp(pa, pb, kPage) == 0) continue;
    for (uint64_t i = 0; i < kPage; ++i) {
      if (pa[i] == pb[i]) continue;
      const uint64_t off = pg + i;
      const uint32_t g = uint32_t(off >= 0xE0001000ull ? off - 0x1000 : off);
      if (InStackWindow(g)) continue;
      const uint32_t g4 = g & ~3u;
      const uint64_t o4 = HostOff(g4);
      auto word = [&](const uint8_t* base) {
        uint32_t v;
        std::memcpy(&v, base + o4, 4);
        return __builtin_bswap32(v);
      };
      // Both NaN (any sign or payload): counted apart, see g_nan_words.
      auto isnan32 = [](uint32_t w) { return (w & 0x7F800000u) == 0x7F800000u && (w & 0x007FFFFFu) != 0; };
      // Only the vertex float fields (x, y, z, u, v; not the colour word) are allowed this.
      int list = -1;
      uint32_t vo = 0;
      if (g4 >= g_plan.vb1 && g4 < g_plan.vb1 + g_plan.cap1 * 96) list = 0, vo = (g4 - g_plan.vb1) % 24;
      else if (g4 >= g_plan.vb2 && g4 < g_plan.vb2 + g_plan.cap2 * 96) list = 1, vo = (g4 - g_plan.vb2) % 24;
      if (list >= 0 && vo != 12 && isnan32(word(ma.base)) && isnan32(word(mb.base))) {
        ++g_nan_words;
        ++g_nan_field[list][vo / 4];
        i = (o4 - pg) + 3;  // next word
        continue;
      }
      uint32_t init = 0;
      const size_t pidx = pi;
      std::memcpy(&init, g_snapshot.data() + pidx * kPage + (o4 - pg), 4);
      init = __builtin_bswap32(init);
      std::snprintf(buf, sizeof buf, "memory at guest %08X (%s): oracle %08X, native %08X, before %08X", g4,
                    Describe(g4).c_str(), word(ma.base), word(mb.base), init);
      return buf;
    }
  }
  // Registers.
  // With r1 misaligned (a state the title never makes) the recompiled body's own vector save slots overlap and it
  // returns with v126 changed; the native runs the recompiled body then, so it is held to the oracle's exit state.
  std::string why;
  if (!CompareCtxSaved(g_plan.r1_mis ? a.ctx : in, b.ctx, why)) return "native callee-saved state: " + why;
  if ((a.ctx.fpscr.csr & ~0x3Fu) != (b.ctx.fpscr.csr & ~0x3Fu)) {
    std::snprintf(buf, sizeof buf, "fpscr.csr: oracle %08X, native %08X", a.ctx.fpscr.csr, b.ctx.fpscr.csr);
    return buf;
  }
  if ((a.mxcsr & ~0x3Fu) != (b.mxcsr & ~0x3Fu)) {
    std::snprintf(buf, sizeof buf, "MXCSR: oracle %08X, native %08X", a.mxcsr, b.mxcsr);
    return buf;
  }
  return {};
}

// ------------------------------------------------------------------------------------------------ benchmark
double TimeCalls(PPCFunc* fn, Mem& m, const PPCContext& in, int calls) {
  PPCContext ctx = in;
  simde_mm_setcsr(in.fpscr.csr);
  LARGE_INTEGER f, t0, t1;
  QueryPerformanceFrequency(&f);
  auto once = [&] {
    ctx.r1 = in.r1, ctx.r3 = in.r3, ctx.r4 = in.r4, ctx.lr = in.lr;
    g_bv_calls = 0;
    fn(ctx, m.base);
  };
  for (int i = 0; i < 20; ++i) once();
  std::vector<double> trials;
  for (int t = 0; t < 31; ++t) {
    QueryPerformanceCounter(&t0);
    for (int i = 0; i < calls; ++i) once();
    QueryPerformanceCounter(&t1);
    trials.push_back(double(t1.QuadPart - t0.QuadPart) * 1e9 / double(f.QuadPart) / calls);
  }
  simde_mm_setcsr(0x1F80);
  std::sort(trials.begin(), trials.end());
  return trials[trials.size() / 2];
}

void Bench() {
  std::printf("\nbenchmark (median of 31 trials, ns per call, stubs do nothing):\n");
  std::printf("  %-11s %12s %12s %9s\n", "list1+list2", "oracle ns", "native ns", "speed-up");
  const uint32_t shapes[][2] = {{64, 64}, {512, 512}, {2048, 64}};
  for (const auto& sh : shapes) {
    PPCContext in;
    g_bench = true;
    Build(1000000 + sh[0] * 7 + sh[1], g_mem[0], g_plan, in, BenchShape{true, sh[0], sh[1]});
    const int calls = sh[0] + sh[1] <= 128 ? 400 : 60;
    const double o = TimeCalls(__imp__sub_825BB3B8, g_mem[0], in, calls);
    const double nat = TimeCalls(native_825BB3B8, g_mem[0], in, calls);
    std::printf("  %4u + %-4u  %12.0f %12.0f %8.1fx\n", sh[0], sh[1], o, nat, o / nat);
    g_mem[0].Reset();
    g_bench = false;
  }
}

}  // namespace

static Result ra_dump, rb_dump;
int main(int argc, char** argv) {
  uint64_t seeds = 3000, start = 1;
  bool bench = true;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "--seeds" && i + 1 < argc) seeds = std::strtoull(argv[++i], nullptr, 10);
    else if (a == "--start" && i + 1 < argc) start = std::strtoull(argv[++i], nullptr, 10);
    else if (a == "--snan") g_snan_mode = true;
    else if (a == "--nobench") bench = false;
    else if (a == "--bench") seeds = 0;
    else if (a == "--dump" && i + 2 < argc) {
      // --dump SEED SPRITE: list 1 cut after SPRITE; prints the oracle's last-sprite stack values and the native trace.
      const uint64_t seed = std::strtoull(argv[++i], nullptr, 10);
      const uint32_t k = uint32_t(std::strtoul(argv[++i], nullptr, 10));
      simde_mm_setcsr(0x1F80);
      AddVectoredExceptionHandler(1, Veh);
      g_mem[0].Init("oracle"), g_mem[1].Init("native"), g_mem[2].Init("native-coverage");
      g_mem[3].Init("native-replay"), g_mem[4].Init("native-replay-stopped");
      PPCContext in;
      Build(seed, g_mem[0], g_plan, in);
      g_plan.bv1_new = -1;
      PutU32(g_mem[0].base, g_plan.r20 + 320, g_plan.r20 + 336 + 4 * (k + 1));
      Clone(g_mem[0], g_mem[2]);
      Run(__imp__sub_825BB3B8, g_mem[0], in, ra_dump, "oracle");
      const uint32_t f = g_plan.r1 - 800;
      auto w = [&](uint32_t o) { return GetU32(g_mem[0].base, f + o); };
      std::printf("seed %llu list 1 sprite %u (flush_in %d)\n", (unsigned long long)seed, k, g_plan.flush_in);
      std::printf("  oracle sx %08X sy %08X\n", w(160), w(164));
      for (uint32_t o : {448u, 176u, 208u, 96u, 112u, 80u, 128u})
        std::printf("  oracle @%-3u %08X %08X %08X %08X\n", o, w(o), w(o + 4), w(o + 8), w(o + 12));
      g_native_825BB3B8_trace = k;
      Run(native_825BB3B8_cov, g_mem[2], in, rb_dump, "native-chunk1");
      const uint32_t vb = g_plan.vb1 + 96 * k;
      for (uint32_t v = 0; v < 4; ++v) {
        std::printf("  vertex %u oracle", v);
        for (uint32_t q = 0; q < 6; ++q) std::printf(" %08X", GetU32(g_mem[0].base, vb + 24 * v + 4 * q));
        std::printf("\n  vertex %u native", v);
        for (uint32_t q = 0; q < 6; ++q) std::printf(" %08X", GetU32(g_mem[2].base, vb + 24 * v + 4 * q));
        std::printf("\n");
      }
      return 0;
    }
  }
  simde_mm_setcsr(0x1F80);
  AddVectoredExceptionHandler(1, Veh);
  g_mem[0].Init("oracle");
  g_mem[1].Init("native");
  g_mem[2].Init("native-coverage");
  g_mem[3].Init("native-replay");
  g_mem[4].Init("native-replay-stopped");

  uint64_t failures = 0, fail_cov = 0, printed = 0;
  uint64_t hist1[6] = {}, hist2[6] = {}, flush_in[2] = {}, specials[3] = {}, vb_high = 0, mis_rec = 0, mis_mat = 0,
           mis_r4 = 0, r1_mis = 0, no_trash = 0, rounding = 0, calls_logged = 0,
           exit_flush_on = 0, oracle_saved_bad = 0, nan_seeds = 0, nan_seeds_cov = 0, nan_words_main = 0,
           nan_without_specials = 0;
  auto bucket = [](uint32_t n) { return n == 0 ? 0 : n == 1 ? 1 : n <= 8 ? 2 : n <= 64 ? 3 : n <= 512 ? 4 : 5; };
  std::memset(g_native_825BB3B8_cov, 0, sizeof g_native_825BB3B8_cov);
  uint64_t fail_replay = 0, stop_runs[2] = {}, stop_bad = 0, nan_words_replay = 0;
  static Result ra, rb, rc, rd, re;
  for (uint64_t s = start; s < start + seeds; ++s) {
    g_cur_seed = s;
    g_cur_run = "build";
    PPCContext in;
    Build(s, g_mem[0], g_plan, in);
    Clone(g_mem[0], g_mem[1]);
    Clone(g_mem[0], g_mem[2]);
    Clone(g_mem[0], g_mem[3]);
    Clone(g_mem[0], g_mem[4]);
    g_snapshot.resize(g_mem[0].pages.size() * kPage);
    for (size_t i = 0; i < g_mem[0].pages.size(); ++i)
      std::memcpy(g_snapshot.data() + i * kPage, g_mem[0].base + g_mem[0].pages[i], kPage);

    Run(__imp__sub_825BB3B8, g_mem[0], in, ra, "oracle");
    Run(native_825BB3B8, g_mem[1], in, rb, "native");
    Run(native_825BB3B8_cov, g_mem[2], in, rc, "native-chunk1");
    g_replay_stop = -1;
    Run(NativeViaReplay, g_mem[3], in, rd, "native-replay");
    g_replay_stop = int(s & 1);
    Run(NativeViaReplay, g_mem[4], in, re, "native-replay-stopped");
    const bool replay_stopped = !g_replay_result;
    g_replay_stop = -1;

    std::string why;
    if (!g_plan.r1_mis && !CompareCtxSaved(in, ra.ctx, why)) {
      ++oracle_saved_bad;
      if (printed < 5) std::printf("seed %llu: harness: oracle callee-saved state: %s\n", (unsigned long long)s, why.c_str());
    }
    const uint64_t nan0 = g_nan_words;
    const std::string d1 = Compare(in, ra, rb, g_mem[1]);
    const uint64_t nan1 = g_nan_words;
    const std::string d2 = Compare(in, ra, rc, g_mem[2]);
    const uint64_t nan2 = g_nan_words;
    uint64_t nan_field[2][6];
    std::memcpy(nan_field, g_nan_field, sizeof nan_field);
    const std::string d3 = Compare(in, ra, rd, g_mem[3]);
    nan_words_replay += g_nan_words - nan2;
    g_nan_words = nan2;
    std::memcpy(g_nan_field, nan_field, sizeof nan_field);
    if (!d3.empty()) {
      ++fail_replay;
      if (printed++ < 5) std::printf("seed %llu MISMATCH (native replay entry): %s\n", (unsigned long long)s, d3.c_str());
    }
    if (!g_plan.r1_mis && replay_stopped) {
      ++stop_runs[s & 1];
      int enters = 0, leaves = 0;
      for (const Call& c : re.log) enters += c.kind == 2, leaves += c.kind == 3;
      // Stopped at the first call: no guest call made; at the second: list 1's BeginVertices, Enter, Leave.
      const bool calls_ok = (s & 1) ? re.log.size() == 3 && re.log[0].kind == 1 && re.log[1].kind == 2 &&
                                          re.log[2].kind == 3
                                    : re.log.empty();
      const bool ok = calls_ok && enters == leaves && re.ctx.r1.u64 == in.r1.u64 && re.ctx.lr == in.lr;
      if (!ok) {
        ++stop_bad;
        if (printed++ < 5)
          std::printf("seed %llu replay stopped at BeginVertices %llu: %d enter(s), %d leave(s), r1 %llX lr %llX\n",
                      (unsigned long long)s, (unsigned long long)(s & 1), enters, leaves,
                      (unsigned long long)re.ctx.r1.u64, (unsigned long long)re.ctx.lr);
      }
    }
    nan_seeds += nan1 != nan0, nan_seeds_cov += g_nan_words != nan1;
    nan_words_main += nan1 - nan0;
    if (nan1 != nan0 && g_plan.special_class == 0) ++nan_without_specials;
    if (!d1.empty()) {
      ++failures;
      if (printed++ < 5) std::printf("seed %llu MISMATCH (native): %s\n", (unsigned long long)s, d1.c_str());
    }
    if (!d2.empty()) {
      ++fail_cov;
      if (printed++ < 5) std::printf("seed %llu MISMATCH (native chunk 1): %s\n", (unsigned long long)s, d2.c_str());
    }

    // Statistics.
    ++hist1[bucket(g_plan.n1)], ++hist2[bucket(g_plan.n2)];
    ++flush_in[g_plan.flush_in], ++specials[g_plan.special_class];
    vb_high += g_plan.vb_high, mis_rec += g_plan.mis_rec, mis_mat += g_plan.mis_mat, mis_r4 += g_plan.mis_r4;
    r1_mis += g_plan.r1_mis, no_trash += !g_plan.trash, rounding += g_plan.rounding;
    calls_logged += ra.log.size();
    exit_flush_on += (ra.ctx.fpscr.csr & 0x8040) != 0;
    {
      Mem& ma = g_mem[0];
      for (size_t i = 0; i < ma.pages.size(); ++i) {
        const uint8_t* now = ma.base + ma.pages[i];
        const uint8_t* was = g_snapshot.data() + i * kPage;
        for (uint64_t k = 0; k < kPage; ++k) {
          const uint64_t off = ma.pages[i] + k;
          const uint32_t g = uint32_t(off >= 0xE0001000ull ? off - 0x1000 : off);
          if (InStackWindow(g)) continue;
          ++g_bytes_compared;
          g_bytes_written += now[k] != was[k];
        }
      }
    }
    for (Mem& m : g_mem) m.Reset();
    if (s % 500 == 0) {
      std::printf("  ... seed %llu, %llu mismatches so far\n", (unsigned long long)s,
                  (unsigned long long)(failures + fail_cov + fail_replay + stop_bad));
      std::fflush(stdout);
    }
  }


  if (seeds) {
    const uint64_t* c = g_native_825BB3B8_cov;
    std::printf("\nseeds %llu..%llu (%llu)%s\n", (unsigned long long)start, (unsigned long long)(start + seeds - 1),
                (unsigned long long)seeds, g_snan_mode ? " [signalling NaNs among the special values]" : "");
    std::printf("list 1 initial count: 0:%llu 1:%llu 2-8:%llu 9-64:%llu 65-300:%llu 1000-3500:%llu\n", hist1[0],
                hist1[1], hist1[2], hist1[3], hist1[4], hist1[5]);
    std::printf("list 2 initial count: 0:%llu 1:%llu 2-8:%llu 9-64:%llu 65-512:%llu\n", hist2[0], hist2[1], hist2[2],
                hist2[3], hist2[4]);
    std::printf("callee perturbations applied (oracle, 2 native and 2 replay-entry runs): BV1 moves list 1 end %llu, Enter moves list 2 end "
                "%llu, BV2 moves list 2 end %llu, Enter changes device +10420 %llu\n",
                g_perturb_applied[0], g_perturb_applied[1], g_perturb_applied[2], g_perturb_applied[3]);
    std::printf("entry flush off/on: %llu/%llu; non-nearest rounding %llu; special-value rate 0/2%%/15%%: "
                "%llu/%llu/%llu; vertex buffers >= 0xE0000000: %llu\n",
                flush_in[0], flush_in[1], rounding, specials[0], specials[1], specials[2], vb_high);
    std::printf("misaligned records %llu, matrix sets %llu, r4 matrix %llu; r1 misaligned (native falls back to the "
                "recompiled body) %llu; callees leave volatile registers untouched %llu\n",
                mis_rec, mis_mat, mis_r4, r1_mis, no_trash);
    std::printf("oracle: guest calls kept %llu; exit with flush on (left by RtlLeave stub) %llu; helper calls "
                "821865F0 %llu, 82186B40 %llu, 8213BAB0 %llu, 8213BB18 %llu\n",
                calls_logged, exit_flush_on, g_helper_calls[0], g_helper_calls[1], g_helper_calls[2],
                g_helper_calls[3]);
    std::printf("bytes compared outside the stack window %llu, of which the oracle changed %llu\n",
                (unsigned long long)g_bytes_compared, (unsigned long long)g_bytes_written);
    std::printf("coverage (native chunk-1 build, per sprite unless said):\n");
    std::printf("  calls %llu, r25 set %llu; list 1 empty after BV %llu, list 2 BV called %llu, empty after BV2 %llu\n",
                c[0] / 1, c[1], c[34], c[13], c[35]);
    std::printf("  list 1: sprites %llu, colour from texture %llu, matrix: no set %llu / flag 0 %llu / set %llu, table "
                "hit %llu, custom size %llu, min from rec+120 %llu, alpha <0 %llu >=256 %llu NaN %llu\n",
                c[2], c[3], c[4], c[5], c[6], c[7], c[8], c[9], c[10], c[11], c[12]);
    std::printf("  list 2: sprites %llu, faded branch %llu (negated dir %llu, zero length %llu), fade d2<r2 %llu, "
                "f30>f31 %llu, f27>f25 %llu, +104: dot>f18 %llu dot>f24 %llu else %llu, +104 clear %llu\n",
                c[14], c[15], c[16], c[33], c[17], c[18], c[19], c[20], c[21], c[22], c[23]);
    std::printf("          table hit %llu, min from rec+120 %llu, colour from texture %llu, matrix: no set %llu / "
                "flag 0 %llu / set %llu, alpha <0 %llu >=256 %llu NaN %llu\n",
                c[24], c[25], c[26], c[27], c[28], c[29], c[30], c[31], c[32]);
    std::printf("harness check (oracle restores callee-saved state): %s\n",
                oracle_saved_bad ? "FAILED" : "ok");
    std::printf("native (chunk %d) mismatching seeds: %llu; native (chunk 1) mismatching seeds: %llu\n", 64,
                (unsigned long long)failures, (unsigned long long)fail_cov);
    std::printf("NaN-only differences (both words NaN, payload/sign differ): seeds %llu (chunk 64), %llu (chunk 1); "
                "words %llu (chunk 64); in seeds without special inputs: %llu\n",
                nan_seeds, nan_seeds_cov, nan_words_main, nan_without_specials);
    std::printf("  NaN-only words by field (both builds), list 1 x/y/z/u/v: %llu/%llu/%llu/%llu/%llu, list 2: "
                "%llu/%llu/%llu/%llu/%llu\n",
                g_nan_field[0][0], g_nan_field[0][1], g_nan_field[0][2], g_nan_field[0][4], g_nan_field[0][5],
                g_nan_field[1][0], g_nan_field[1][1], g_nan_field[1][2], g_nan_field[1][4], g_nan_field[1][5]);
    std::printf("native replay entry (BeginVertices forwarded) mismatching seeds: %llu; replay stopped at BeginVertices "
                "0/1: %llu/%llu runs, %llu with the critical section, r1 or lr not as on entry; NaN-only words (replay entry) "
                "%llu\n",
                (unsigned long long)fail_replay, (unsigned long long)stop_runs[0], (unsigned long long)stop_runs[1],
                (unsigned long long)stop_bad, (unsigned long long)nan_words_replay);
    if (failures == 0 && fail_cov == 0 && fail_replay == 0 && stop_bad == 0 && oracle_saved_bad == 0)
      std::printf("all checks passed%s\n", nan_seeds + nan_seeds_cov ? " (exact up to NaN payloads, counted above)" : "");
  }
  if (bench) Bench();
  return (failures || fail_cov || fail_replay || stop_bad || oracle_saved_bad) ? 1 : 0;
}
