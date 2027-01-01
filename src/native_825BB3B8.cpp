// Native host version of Crackdown's guest function 0x825BB3B8 (see native_825BB3B8.h).
//
// What the guest code does: sets device state, then for two sprite lists (the second under a critical section)
// asks the device for vertex space (sub_826B91E0, "BeginVertices": r3 device, r4 13, r5 count * 4, r6 24) and
// writes one camera-facing quad per sprite: 4 vertices of {x, y, z, ARGB, u, v}, big-endian.
//
// Exactness: bit-exact with the recompiled original, except that a NaN result may differ in sign or payload (two
// clang builds of the same source already differ there).
// - Vector maths (VMX) runs with MXCSR FTZ/DAZ on, scalar maths (FPU) with it off, as in the recompiled body. The
//   work is batched by chunks of sprites into phases that only need one of the two modes (scalar phase, vector
//   phase), which keeps every operation in the mode the recompiled body runs it in while switching MXCSR twice per
//   chunk instead of about eight times per sprite. Modes change only through ctx.fpscr so its tracked word stays in
//   step with MXCSR.
// - Scalar single-precision forms are written as the recompiled body writes them: double(float(a op b)) with the
//   operands in the same order, std::fma for fmadds, the same fctidz expression.
// - Vector forms use the pch's own rex::ppc::simde_mm_vmaddfp / vnmsubfp / vmsum3fp / vrsqrtefp.
// - The vector helpers 821865F0 (negate), 82186B40 (normalize), 8213BAB0 (dot3) and 8213BB18 (scale) are inlined.
//   Their float loads and stores (lfs / stfs pairs, run with flush mode off) are exact copies for every value that
//   is not a signalling NaN, so they are kept as bit copies.
// - BeginVertices and the critical section stay guest calls, with the recompiled body's registers (r3-r6, lr, r1)
//   and flush mode at each call; nothing is assumed about MXCSR after a call. BeginVertices goes through the Run
//   template's callable: sub_826B91E0 directly in native_825BB3B8, the caller's function in the replay entry.
// - Like the recompiled body, it writes the vertices at the address BeginVertices returns without testing it for 0.
// Assumptions (as the guest code makes them in practice): r1 is 16-byte aligned (else the recompiled body runs),
// and the vertex buffers do not overlap the lists, records, textures, matrices or constants that are read.
// In the port this file is a source of the base guest's recompiled code target, which force-includes
// crackdown_guest_pch.h: the guest names below are the base guest's.
#include "crackdown_pch.h"

#include "guest_layout.h"
#include "native_825BB3B8.h"

#include <bit>
#include <climits>
#include <cmath>
#include <cstring>

#ifndef NATIVE_825BB3B8_CHUNK
#define NATIVE_825BB3B8_CHUNK 64
#endif

REX_EXTERN(sub_826B91E0);
REX_EXTERN(__imp__RtlEnterCriticalSection);
REX_EXTERN(__imp__RtlLeaveCriticalSection);
REX_EXTERN(NATIVE_825BB3B8_JOIN(__imp__, sub_825BB3B8));

#ifdef NATIVE_825BB3B8_COVERAGE
#include <cstdio>
uint64_t g_native_825BB3B8_cov[64];
uint32_t g_native_825BB3B8_trace = ~0u;  // list 1 sprite to print (test --dump)
#define COV(i) (++g_native_825BB3B8_cov[i])
#else
#define COV(i) ((void)0)
#endif

namespace {

enum Cov {
  kCalls, kFlagR25, kL1Sprites, kL1ColorTex, kL1MatNull, kL1MatFlag0, kL1MatArray, kL1TableHit, kL1Custom,
  kL1MinRec120, kL1AlphaNeg, kL1AlphaBig, kL1AlphaNaN, kL2Calls, kL2Sprites, kL2Branch, kL2Negate, kL2Fade,
  kL2F30, kL2F27, kL2DotAboveF18, kL2DotAboveF24, kL2DotElse, kL2No104, kL2TableHit, kL2MinRec120, kL2ColorTex,
  kL2MatNull, kL2MatFlag0, kL2MatArray, kL2AlphaNeg, kL2AlphaBig, kL2AlphaNaN, kL2ZeroLen, kL1Empty, kL2EmptyAfter,
};

constexpr uint32_t kDevicePtr = 0x82D07F9C;   // lis -32048 / addi 32664, +4
constexpr uint32_t kStatePtr = 0x82DE4044;    // lis -32034, +16452
constexpr uint32_t kOne = 0x820722CC;         // lis -32249, +8924 - 16 (and the helpers' +8908)
constexpr uint32_t kF18 = crackdown::kLayoutBase.orb_unset_pan;  // lis +8924: shared float literal, base only
constexpr uint32_t kF19 = 0x820ED464;         // lis -32241, -11164
constexpr uint32_t kMatIndex = 0x82BA9060;    // lis -32069, -28576
constexpr uint32_t kDefaultMatrix = 0x82C3E430;  // lis -32060, -7120 (r18)
constexpr uint32_t kSizeDefault = 0x82C63FE0;    // lis -32058, +16336, +16 (r17 + 16)

inline uint8_t* Host(uint8_t* base, uint32_t a) { return base + a + REX_PHYS_HOST_OFFSET(a); }
inline uint8_t Ld8(uint8_t* base, uint32_t a) { return *Host(base, a); }
inline uint16_t Ld16(uint8_t* base, uint32_t a) {
  uint16_t v;
  std::memcpy(&v, Host(base, a), 2);
  return __builtin_bswap16(v);
}
inline uint32_t Ld32(uint8_t* base, uint32_t a) {
  uint32_t v;
  std::memcpy(&v, Host(base, a), 4);
  return __builtin_bswap32(v);
}
inline uint64_t Ld64(uint8_t* base, uint32_t a) {
  uint64_t v;
  std::memcpy(&v, Host(base, a), 8);
  return __builtin_bswap64(v);
}
inline void St32(uint8_t* base, uint32_t a, uint32_t v) {
  v = __builtin_bswap32(v);
  std::memcpy(Host(base, a), &v, 4);
}
inline void St64(uint8_t* base, uint32_t a, uint64_t v) {
  v = __builtin_bswap64(v);
  std::memcpy(Host(base, a), &v, 8);
}
inline float Bf(uint32_t u) { return std::bit_cast<float>(u); }
inline uint32_t Fb(float f) { return std::bit_cast<uint32_t>(f); }
// lfs: the float at a guest address, as the double the FPU holds (converted under the current MXCSR mode).
inline double Lfs(uint8_t* base, uint32_t a) { return double(Bf(Ld32(base, a))); }

inline simde__m128i Mask() { return simde_mm_load_si128((const simde__m128i*)VectorMaskL); }
// lvx: 16 bytes at a & ~15, guest element i in host lane 3 - i.
inline simde__m128 Lvx(uint8_t* base, uint32_t a) {
  a &= ~0xFu;
  return simde_mm_castsi128_ps(
      simde_mm_shuffle_epi8(simde_mm_loadu_si128((const simde__m128i*)Host(base, a)), Mask()));
}
// A guest vector from element bits.
inline simde__m128 Vec(uint32_t x, uint32_t y, uint32_t z, uint32_t w) {
  return simde_mm_castsi128_ps(simde_mm_set_epi32(int(x), int(y), int(z), int(w)));
}
inline simde__m128 Splat(uint32_t bits) { return simde_mm_castsi128_ps(simde_mm_set1_epi32(int(bits))); }
inline simde__m128 SplatX(simde__m128 v) {
  return simde_mm_castsi128_ps(simde_mm_shuffle_epi32(simde_mm_castps_si128(v), 0xFF));
}
inline simde__m128 SplatY(simde__m128 v) {
  return simde_mm_castsi128_ps(simde_mm_shuffle_epi32(simde_mm_castps_si128(v), 0xAA));
}
inline simde__m128 SplatZ(simde__m128 v) {
  return simde_mm_castsi128_ps(simde_mm_shuffle_epi32(simde_mm_castps_si128(v), 0x55));
}
inline uint32_t ElemX(simde__m128 v) { return uint32_t(simde_mm_extract_epi32(simde_mm_castps_si128(v), 3)); }
inline uint32_t ElemY(simde__m128 v) { return uint32_t(simde_mm_extract_epi32(simde_mm_castps_si128(v), 2)); }
inline uint32_t ElemZ(simde__m128 v) { return uint32_t(simde_mm_extract_epi32(simde_mm_castps_si128(v), 1)); }

// fctidz as the recompiled body writes it.
inline int64_t Fctidz(double x) {
  return std::isnan(x) ? int64_t(0x8000000000000000ULL)
         : (x > double(LLONG_MAX)) ? LLONG_MAX
                                   : simde_mm_cvttsd_si64(simde_mm_load_sd(&x));
}

// One vertex: x, y, z from the guest vector v, then colour, u, v (big-endian).
inline void PutVertex(uint8_t* base, uint32_t a, simde__m128 v, uint32_t color, uint32_t u, uint32_t vv) {
  uint8_t* p = Host(base, a);
  simde_mm_storeu_si128((simde__m128i*)p, simde_mm_shuffle_epi8(simde_mm_castps_si128(v), Mask()));
  const uint32_t tail[3] = {__builtin_bswap32(color), __builtin_bswap32(u), __builtin_bswap32(vv)};
  std::memcpy(p + 12, tail, 12);
}

// The four vertices of a quad. c0..c3 are the corners in vertex order; ua = u of vertices 0 and 3, ub = u of 1 and
// 2, va = v of 0 and 1, vb = v of 2 and 3.
inline void PutQuad(uint8_t* base, uint32_t vb, simde__m128 c0, simde__m128 c1, simde__m128 c2, simde__m128 c3,
                    uint32_t color, uint32_t ua, uint32_t ub, uint32_t va, uint32_t vbv) {
  PutVertex(base, vb + 0, c0, color, ua, va);
  PutVertex(base, vb + 24, c1, color, ub, va);
  PutVertex(base, vb + 48, c2, color, ub, vbv);
  PutVertex(base, vb + 72, c3, color, ua, vbv);
}

// The matrix a sprite record uses: the record's matrix set (record + 28) entry r28 (832 bytes each) when its
// byte 817 is set, else the default matrix (r18).
inline uint32_t SpriteMatrix(uint8_t* base, uint32_t rec, uint32_t index, int cov_null, int cov_flag0,
                             int cov_array) {
  (void)cov_null, (void)cov_flag0, (void)cov_array;
  const uint32_t field = rec + 28;
  if (field != 0) {
    const uint32_t set = Ld32(base, field);
    if (set != 0) {
      const uint32_t off = index * 832u;
      if (Ld8(base, off + set + 817) != 0) {
        const uint32_t m = off + set + 16;
        if (m != 0) {
          COV(cov_array);
          return m;
        }
      }
      COV(cov_flag0);
      return kDefaultMatrix;
    }
  }
  COV(cov_null);
  return kDefaultMatrix;
}

// 82186B40: normalizes {x, y, z, w} (length of x, y, z; a zero length gives the length vector).
inline simde__m128 Normalize(simde__m128 v12) {
  const simde__m128 v11 = Splat(0x3F000000);  // vcfsx(1, 1) = 0.5
  simde__m128 v0 = rex::ppc::simde_mm_vmsum3fp(v12, v12);
  const simde__m128 v13 = rex::ppc::simde_mm_vrsqrtefp(v0);
  const simde__m128 v9 = v0;
  const simde__m128 v8 = simde_mm_mul_ps(v0, v11);
  const simde__m128 v10 = simde_mm_cmpeq_ps(v0, simde_mm_castsi128_ps(simde_mm_set1_epi32(0)));
  v0 = simde_mm_mul_ps(v13, v13);
  v0 = rex::ppc::simde_mm_vnmsubfp(v8, v0, v11);
  v0 = rex::ppc::simde_mm_vmaddfp(v13, v0, v13);
  v0 = simde_mm_mul_ps(v12, v0);
  return simde_mm_castsi128_ps(
      simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_castps_si128(v10), simde_mm_castps_si128(v0)),
                        simde_mm_and_si128(simde_mm_castps_si128(v10), simde_mm_castps_si128(v9))));
}

inline uint32_t AlphaColor(uint32_t color, double a, int cov_neg, int cov_big, int cov_nan) {
  (void)cov_neg, (void)cov_big, (void)cov_nan;
#ifdef NATIVE_825BB3B8_COVERAGE
  if (std::isnan(a)) COV(cov_nan);
  else if (a < 0) COV(cov_neg);
  else if (a >= 256) COV(cov_big);
#endif
  const int64_t i = Fctidz(a);
  return (color & 0x00FFFFFFu) | (uint32_t(uint64_t(i) & 0xFF) << 24);
}

// Per-sprite state of list 1 between the scalar and vector phases.
struct Sprite1 {
  uint32_t rec, matrix, color, sx, sy, ua, ub, va, vb;
};

// Per-sprite state of list 2 between its phases.
struct Sprite2 {
  uint32_t rec, tex, matrix, dsq, dot;
  bool branch;
  simde__m128 pos;
  uint32_t color, sx, sy, ua, ub, va, vb;
};

// The function body for a 16-byte aligned r1. `begin_vertices(ctx, base, call)` makes BeginVertices call `call`
// and returns false to stop; Run then returns false.
template <class BeginVertices>
bool Run(PPCContext& __restrict ctx, uint8_t* base, BeginVertices&& begin_vertices) {
  const uint32_t r1 = ctx.r1.u32;
  COV(kCalls);
  const uint64_t r1_in = ctx.r1.u64;
  const uint64_t lr_in = ctx.lr;
  const uint64_t r3_in = ctx.r3.u64;
  const uint32_t r20 = ctx.r3.u32;
  const uint32_t r4 = ctx.r4.u32;
  constexpr int K = NATIVE_825BB3B8_CHUNK;

  // The 64-byte view matrix (copied to the stack first): row 0 = right, row 1 = up, row 3 = camera position.
  uint32_t m[16];
  for (int k = 0; k < 16; ++k) m[k] = Ld32(base, r4 + 4 * k);

  ctx.fpscr.disableFlushMode();
  const uint32_t r23 = Ld32(base, kDevicePtr);
  const uint32_t one = Ld32(base, kOne);
  const simde__m128 right = Vec(m[0], m[1], m[2], one);  // v8, also the 176(r1) vector of 8213BB18
  const simde__m128 up = Vec(m[4], m[5], m[6], one);     // v7, also 208(r1)
  const simde__m128 cam = Vec(m[12], m[13], m[14], m[15]);  // v126 (272(r1))

  // r25: the state object's value at +72 is not strictly between +84 and +88.
  uint32_t r25;
  {
    const uint32_t s = Ld32(base, kStatePtr);
    const double f13 = Lfs(base, s + 72), f12 = Lfs(base, s + 84);
    bool inside = false;
    if (f13 > f12) inside = f13 < Lfs(base, s + 88);
    r25 = inside ? 0 : 1;
    if (r25) COV(kFlagR25);
  }

  St32(base, r23 + 10420, (Ld32(base, r23 + 10420) & 0xFFFFFF8Fu) | 0x40u);
  St64(base, r23 + 16, Ld64(base, r23 + 16) | 0x800u | 0x20000u);

  // stwu r1,-800(r1): the frame's back chain, and r1 as callees see it.
  const uint32_t frame = r1 - 800;
  St32(base, frame, r1);
  ctx.r1.u32 = frame;

  // ---- List 1 ----
  const uint32_t l1 = r20 + 320;
  auto count1 = [&] { return int32_t(Ld32(base, l1) - l1 - 16) >> 2; };
  ctx.r3.u64 = r23;
  ctx.r4.s64 = 13;
  ctx.r5.u64 = uint32_t(count1()) << 2;
  ctx.r6.s64 = 24;
  ctx.lr = 0x825BB4DC;
  if (!begin_vertices(ctx, base, 0)) [[unlikely]] {
    ctx.r1.u64 = r1_in;
    ctx.lr = lr_in;
    return false;
  }
  const uint32_t vb1 = ctx.r3.u32;

  ctx.fpscr.disableFlushMode();
  const double f19 = Lfs(base, kF19);
  const uint32_t n1 = uint32_t(count1());
  if (n1 == 0) COV(kL1Empty);
  if (n1 != 0) {
    const uint32_t r28 = Ld32(base, kMatIndex);
    const uint32_t texTable = Ld32(base, r20 + 304);
    const double size0 = Lfs(base, kSizeDefault);
    Sprite1 s[K];
    for (uint32_t first = 0; first < n1; first += K) {
      const uint32_t cnt = (n1 - first < uint32_t(K)) ? n1 - first : uint32_t(K);
      // Scalar phase (flush mode off).
      ctx.fpscr.disableFlushMode();
      for (uint32_t j = 0; j < cnt; ++j) {
        COV(kL1Sprites);
        Sprite1& e = s[j];
        const uint32_t rec = Ld32(base, r20 + 336 + 4 * (first + j));
        e.rec = rec;
        const uint32_t tex = Ld32(base, uint32_t(int32_t(int8_t(Ld8(base, rec + 124))) * 4) + texTable);
        const double f9 = Lfs(base, tex + 56), f8 = Lfs(base, tex + 60), f4 = Lfs(base, tex + 76);
        const uint8_t r29 = Ld8(base, tex + 53), r30 = Ld8(base, tex + 52);
        const double f11 = Lfs(base, tex + 88), f10 = Lfs(base, tex + 92), f7 = Lfs(base, tex + 96),
                     f6 = Lfs(base, tex + 100);
        double f12 = Lfs(base, tex + 68);
        uint32_t color;
        if (Ld8(base, tex + 106) != 0) {
          COV(kL1ColorTex);
          color = Ld32(base, tex + 108);
        } else {
          color = Ld32(base, rec + 128);
        }
        e.matrix = SpriteMatrix(base, rec, r28, kL1MatNull, kL1MatFlag0, kL1MatArray);
        const double f5 = Lfs(base, rec + 120);
        if (!(f12 < f5)) {
          COV(kL1MinRec120);
          f12 = f5;
        }
        double f13 = size0, f0 = size0;
        const int32_t idx = int16_t(Ld16(base, rec + 126));
        const bool hit = idx >= 0 && idx < 512 && Ld8(base, uint32_t(idx * 12) + r20 + 17258) != 0;
        if (hit) COV(kL1TableHit);
        if (!hit && Ld8(base, rec + 125) != 0 && r29 != 0 && (r25 != 0 || r30 != 0)) {
          COV(kL1Custom);
          f13 = f4;
          f0 = f12;
        }
        const double a = double(float(f0 * f19));
        const double w = double(float(Lfs(base, rec + 116) * f13));
        e.color = AlphaColor(color, a, kL1AlphaNeg, kL1AlphaBig, kL1AlphaNaN);
        e.sy = Fb(float(double(float(w * f8))));
        e.sx = Fb(float(double(float(w * f9))));
        e.va = Fb(float(double(float(f6 + f10))));
        e.ub = Fb(float(double(float(f7 + f11))));
        e.ua = Ld32(base, tex + 88);
        e.vb = Ld32(base, tex + 92);
      }
      // Vector phase (flush mode on): position through the sprite's matrix, then the corners.
      ctx.fpscr.enableFlushMode();
      for (uint32_t j = 0; j < cnt; ++j) {
        const Sprite1& e = s[j];
        const uint32_t mt = e.matrix;
        const simde__m128 m0 = Lvx(base, mt), m3 = Lvx(base, mt + 48), m1 = Lvx(base, mt + 16),
                          m2 = Lvx(base, mt + 32);
        const simde__m128 p = Lvx(base, e.rec + 96);
        simde__m128 v13 = rex::ppc::simde_mm_vmaddfp(SplatX(p), m0, m3);
        v13 = rex::ppc::simde_mm_vmaddfp(SplatY(p), m1, v13);
        const simde__m128 pos = rex::ppc::simde_mm_vmaddfp(SplatZ(p), m2, v13);
        const simde__m128 r = simde_mm_mul_ps(right, Splat(e.sx));
        const simde__m128 a96 = simde_mm_sub_ps(pos, r);
        const simde__m128 a112 = simde_mm_add_ps(pos, r);
        const simde__m128 u = simde_mm_mul_ps(up, Splat(e.sy));
        const simde__m128 c96 = simde_mm_sub_ps(a96, u);
        const simde__m128 c112 = simde_mm_sub_ps(a112, u);
        const simde__m128 c128 = simde_mm_add_ps(a96, u);
        const simde__m128 c80 = simde_mm_add_ps(a112, u);
#ifdef NATIVE_825BB3B8_COVERAGE
        if (first + j == g_native_825BB3B8_trace) {
          auto pv = [](const char* n, simde__m128 v) {
            std::printf("  native %-5s %08X %08X %08X %08X\n", n, ElemX(v), ElemY(v), ElemZ(v),
                        uint32_t(simde_mm_extract_epi32(simde_mm_castps_si128(v), 0)));
          };
          std::printf("  native sx %08X sy %08X matrix %08X\n", e.sx, e.sy, mt);
          pv("p", p), pv("m0", m0), pv("m1", m1), pv("m2", m2), pv("m3", m3), pv("pos", pos), pv("r", r), pv("u", u);
          pv("right", right), pv("up", up), pv("c96", c96), pv("c112", c112), pv("c80", c80), pv("c128", c128);
        }
#endif
        PutQuad(base, vb1 + 96 * (first + j), c96, c112, c80, c128, e.color, e.ua, e.ub, e.va, e.vb);
      }
    }
    ctx.fpscr.disableFlushMode();
  }

  St32(base, r23 + 48, Ld32(base, r23 + 13076));
  const uint64_t r19 = r3_in + 260;
  ctx.r3.u64 = r19;
  ctx.lr = 0x825BB8AC;
  __imp__RtlEnterCriticalSection(ctx, base);

  // ---- List 2 (under the critical section) ----
  St32(base, r23 + 10420, Ld32(base, r23 + 10420) | 0x70u);
  St64(base, r23 + 16, Ld64(base, r23 + 16) | 0x800u | 0x20000u);
  const uint32_t l2 = r20 + 15184;
  auto count2 = [&] { return int32_t(Ld32(base, l2) - l2 - 16) >> 2; };
  if (count2() != 0) {
    COV(kL2Calls);
    ctx.r3.u64 = r23;
    ctx.r4.s64 = 13;
    ctx.r5.u64 = uint32_t(count2()) << 2;
    ctx.r6.s64 = 24;
    ctx.lr = 0x825BB908;
    if (!begin_vertices(ctx, base, 1)) [[unlikely]] {
      ctx.r3.u64 = r19;
      ctx.lr = 0x825BBE44;
      __imp__RtlLeaveCriticalSection(ctx, base);
      ctx.r1.u64 = r1_in;
      ctx.lr = lr_in;
      return false;
    }
    const uint32_t vb2 = ctx.r3.u32;
    const uint32_t n2 = uint32_t(count2());
    if (n2 == 0) COV(kL2EmptyAfter);
    if (n2 != 0) {
      ctx.fpscr.disableFlushMode();
      const uint32_t r24 = Ld32(base, kMatIndex);
      const double f18 = Lfs(base, kF18);
      const uint32_t texTable = Ld32(base, r20 + 304);
      const uint32_t r22 = r25;
      const double size0 = Lfs(base, kSizeDefault);
      Sprite2 s[K];
      for (uint32_t first = 0; first < n2; first += K) {
        const uint32_t cnt = (n2 - first < uint32_t(K)) ? n2 - first : uint32_t(K);
        // Vector phase 1 (flush mode on): direction and position through the sprite's matrix; for the faded
        // sprites, the camera-to-sprite vector, both normalized, their dot product and the squared distance.
        ctx.fpscr.enableFlushMode();
        for (uint32_t j = 0; j < cnt; ++j) {
          Sprite2& e = s[j];
          const uint32_t rec = Ld32(base, r20 + 15200 + 4 * (first + j));
          e.rec = rec;
          const uint32_t tex = Ld32(base, uint32_t(int32_t(int8_t(Ld8(base, rec + 124))) * 4) + texTable);
          e.tex = tex;
          const uint32_t mt = SpriteMatrix(base, rec, r24, kL2MatNull, kL2MatFlag0, kL2MatArray);
          e.matrix = mt;
          const simde__m128 m0 = Lvx(base, mt), m3 = Lvx(base, mt + 48), m1 = Lvx(base, mt + 16),
                            m2 = Lvx(base, mt + 32);
          const simde__m128 d = Lvx(base, rec + 64), p = Lvx(base, rec + 96);
          simde__m128 v9 = rex::ppc::simde_mm_vmaddfp(SplatX(d), m0, simde_mm_castsi128_ps(simde_mm_set1_epi8(0)));
          simde__m128 v12 = rex::ppc::simde_mm_vmaddfp(SplatX(p), m0, m3);
          v9 = rex::ppc::simde_mm_vmaddfp(SplatY(d), m1, v9);
          v12 = rex::ppc::simde_mm_vmaddfp(SplatY(p), m1, v12);
          const simde__m128 dir = rex::ppc::simde_mm_vmaddfp(SplatZ(d), m2, v9);
          const simde__m128 pos = rex::ppc::simde_mm_vmaddfp(SplatZ(p), m2, v12);
          e.pos = pos;
          e.branch = Ld8(base, tex + 53) != 0 && (r22 != 0 || Ld8(base, tex + 52) != 0);
          if (e.branch) {
            const simde__m128 delta = simde_mm_sub_ps(pos, cam);  // v127
            uint32_t dx = ElemX(dir), dy = ElemY(dir), dz = ElemZ(dir);
            if (Ld8(base, tex + 105) != 0) {  // 821865F0: fneg of each
              COV(kL2Negate);
              dx ^= 0x80000000u, dy ^= 0x80000000u, dz ^= 0x80000000u;
            }
            const simde__m128 nd = Normalize(Vec(dx, dy, dz, one));
            const simde__m128 nv = Normalize(Vec(ElemX(delta), ElemY(delta), ElemZ(delta), one));
#ifdef NATIVE_825BB3B8_COVERAGE
            if (ElemX(rex::ppc::simde_mm_vmsum3fp(delta, delta)) == 0 ||
                (ElemX(nd) == 0 && ElemY(nd) == 0 && ElemZ(nd) == 0))
              COV(kL2ZeroLen);
#endif
            // 8213BAB0(nv, nd): vmsum3fp of {nv.xyz, 1} and {nd.xyz, 1}.
            e.dot = ElemX(rex::ppc::simde_mm_vmsum3fp(Vec(ElemX(nv), ElemY(nv), ElemZ(nv), one),
                                                      Vec(ElemX(nd), ElemY(nd), ElemZ(nd), one)));
            e.dsq = ElemX(rex::ppc::simde_mm_vmsum3fp(delta, delta));
          }
        }
        // Scalar phase (flush mode off): size and fade, alpha, colour, texture coordinates.
        ctx.fpscr.disableFlushMode();
        for (uint32_t j = 0; j < cnt; ++j) {
          COV(kL2Sprites);
          Sprite2& e = s[j];
          const uint32_t rec = e.rec, tex = e.tex;
          const double f0t = Lfs(base, tex + 84);
          const double f23 = Lfs(base, tex + 56), f22 = Lfs(base, tex + 60), f24 = Lfs(base, tex + 80);
          double f27 = Lfs(base, tex + 72);
          const double f25 = Lfs(base, tex + 76);
          double f30 = Lfs(base, tex + 64);
          const double f26 = double(float(f0t * f0t));
          const double f29 = Lfs(base, tex + 88), f28 = Lfs(base, tex + 92), f21 = Lfs(base, tex + 96),
                       f20 = Lfs(base, tex + 100);
          uint32_t r30;
          if (Ld8(base, tex + 106) != 0) {
            COV(kL2ColorTex);
            r30 = Ld32(base, tex + 108);
          } else {
            r30 = Ld32(base, rec + 128);
          }
          double f31 = f18;
          const int32_t idx = int16_t(Ld16(base, rec + 126));
          if (idx >= 0 && idx < 512) {
            const uint32_t t = uint32_t(idx * 12) + r20;
            if (Ld8(base, t + 17258) != 0 && Ld8(base, rec + 125) != 0) {
              COV(kL2TableHit);
              f31 = Lfs(base, t + 17252);
            }
          }
          const double f13r = Lfs(base, rec + 120);
          if (!(f31 < f13r)) {
            COV(kL2MinRec120);
            f31 = f13r;
          }
          double f0, f12;
          if (e.branch) {
            COV(kL2Branch);
            f0 = double(Bf(e.dsq));
            double f13;
            if (f0 < f26) {
              COV(kL2Fade);
              f0 = double(float(f0 / f26));
              if (f30 > f31) {
                COV(kL2F30);
                f30 = f31;
              }
              if (f27 > f25) {
                COV(kL2F27);
                f27 = f25;
              }
              f13 = double(float(f25 - f27));
              f12 = double(float(f31 - f30));
              f13 = double(float(f13 * f0));
              f12 = double(float(f12 * f0));
              f13 = double(float(std::fma(f13, f0, f27)));
              f12 = double(float(std::fma(f12, f0, f30)));
            } else {
              f13 = f25;
              f12 = f31;
            }
            if (Ld8(base, tex + 104) != 0) {
              const double f1 = double(Bf(e.dot));
              if (f1 > f18) {
                COV(kL2DotAboveF18);
                f0 = f18;
              } else if (f1 > f24) {
                COV(kL2DotAboveF24);
                const double q = double(float(f1 / f24));
                f13 = double(float(f13 * q));
                f0 = double(float(f13 * q));
              } else {
                COV(kL2DotElse);
                f0 = f13;
              }
            } else {
              COV(kL2No104);
              f0 = f13;
            }
          } else {
            f12 = size0;
            f0 = size0;
          }
          double a = double(float(f31 * f19));
          const double f11 = Lfs(base, rec + 116);
          f0 = double(float(f11 * f0));
          a = double(float(a * f12));
          e.sx = Fb(float(double(float(f0 * f23))));
          e.sy = Fb(float(double(float(f0 * f22))));
          e.color = AlphaColor(r30, a, kL2AlphaNeg, kL2AlphaBig, kL2AlphaNaN);
          e.va = Fb(float(double(float(f20 + f28))));
          e.ub = Fb(float(double(float(f21 + f29))));
          e.ua = Ld32(base, tex + 88);
          e.vb = Ld32(base, tex + 92);
        }
        // Vector phase 2 (flush mode on): 8213BB18 (right * sx, up * sy) and the corners.
        ctx.fpscr.enableFlushMode();
        for (uint32_t j = 0; j < cnt; ++j) {
          const Sprite2& e = s[j];
          const simde__m128 rs = simde_mm_mul_ps(right, Splat(e.sx));
          const simde__m128 us = simde_mm_mul_ps(up, Splat(e.sy));
          const simde__m128 pr0 = simde_mm_sub_ps(e.pos, rs);
          const simde__m128 pr1 = simde_mm_add_ps(e.pos, rs);
          const simde__m128 c0 = simde_mm_sub_ps(pr0, us);
          const simde__m128 c1 = simde_mm_sub_ps(pr1, us);
          const simde__m128 c3 = simde_mm_add_ps(pr0, us);
          const simde__m128 c2 = simde_mm_add_ps(pr1, us);
          PutQuad(base, vb2 + 96 * (first + j), c0, c1, c2, c3, e.color, e.ua, e.ub, e.va, e.vb);
        }
      }
      ctx.fpscr.disableFlushMode();
    }
    St32(base, r23 + 48, Ld32(base, r23 + 13076));
  }

  ctx.r3.u64 = r19;
  ctx.lr = 0x825BBE44;
  __imp__RtlLeaveCriticalSection(ctx, base);
  ctx.r1.u64 = r1_in;
  ctx.lr = lr_in;
  return true;
}

}  // namespace

void NATIVE_825BB3B8_NAME(PPCContext& __restrict ctx, uint8_t* base) {
  if (ctx.r1.u32 & 0xF) [[unlikely]] {
    NATIVE_825BB3B8_JOIN(__imp__, sub_825BB3B8)(ctx, base);
    return;
  }
  Run(ctx, base, [](PPCContext& c, uint8_t* b, int) {
    sub_826B91E0(c, b);
    return true;
  });
}

bool NATIVE_825BB3B8_REPLAY_NAME(PPCContext& __restrict ctx, uint8_t* base,
                                 NativeBeginVertices825BB3B8 begin_vertices, void* user) {
  if (ctx.r1.u32 & 0xF) return false;
  return Run(ctx, base, [=](PPCContext& c, uint8_t* b, int call) { return begin_vertices(user, c, b, call); });
}
