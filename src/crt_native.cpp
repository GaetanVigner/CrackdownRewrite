// The title's memory functions as host routines: the C runtime's memcpy, its plain forward copy, memmove and
// memset, and the XDK's vector copy. All are Any360's native functions, shared by every title (any360::xdk: unit
// tests, a benchmark and the any360_xdk_verify / any360_xdk_bench settings, Any360's docs/NATIVE_FUNCTIONS.md);
// each hands the calls it does not take to the function's own code.

#include <cstdint>

#include <rex/cvar.h>

#include "any360/host/xdk_natives.h"
#include "guest_hooks.h"
#include "guest_layout.h"

// memcpy: r3 destination, r4 source, r5 size; returns the destination, which it also leaves at r1 - 8.
void crackdown::hooks::CrtMemcpy(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtMemcpy(ctx, base, original);
}

// The plain forward copy memcpy and the vector copy use for short ranges: r3 destination, r4 source, r5 size.
void crackdown::hooks::CrtCopyForward(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtCopyForward(ctx, base, original);
}

// memmove: r3 destination, r4 source, r5 size; returns the destination. Below the source (signed compare) it is
// memcpy, which leaves the destination at r1 - 8; otherwise it copies backward.
void crackdown::hooks::CrtMemmove(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtMemmove(ctx, base, original);
}

// memset: r3 destination, r4 fill byte, r5 size; returns the destination.
void crackdown::hooks::CrtMemset(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtMemset(ctx, base, original);
}

// The XDK's vector copy (16-byte vectors, cache lines zeroed ahead): r3 destination, r4 source, r5 size; returns the
// destination. Below 16 bytes its byte loop subtracts a global from the count, 1 in this guest: the layout says
// where it is.
void crackdown::hooks::XdkVectorCopy(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XMemCpy(ctx, base, original, crackdown::Layout().vector_copy_byte_step);
}

// The XDK's vector fill (XMemSet): r3 destination, r4 the byte, r5 size; returns the destination. Its vectors outside
// the cache lines step by a global, 16 in this guest: the layout says where it is.
void crackdown::hooks::XdkVectorFill(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XMemSet(ctx, base, original, crackdown::Layout().vector_fill_step);
}

// The C runtime's sin, cos and asin (base guest): where its build keeps their coefficients (the lis / addi and lis /
// lfd pairs of the functions).
namespace {
constexpr any360::xdk::CrtTrigBuild kTrigBuild{0x82BA3AF0, 0x820ED510, 0x82BA4308};
constexpr any360::xdk::CrtAsinBuild kAsinBuild{0x82BA3C20};
// atan2's table; pow's (the 2^(-i/16) table at 0x82063B38) and the constants it loads from the runtime's pool.
constexpr any360::xdk::CrtAtan2Build kAtan2Build{0x82BA3B68};
constexpr any360::xdk::CrtPowBuild kPowBuild{0x82063B38, 0x820ED4C0, 0x820ED510, 0x820EDA50, 0x820ED868, 0x820EE230,
                                             0x820ED708, 0x820ED4F0, 0x82BA3AE8, 0x82BA4300, 0x82BA4308};
}  // namespace
void crackdown::hooks::MathSin(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtSin(ctx, base, original, kTrigBuild);
}
void crackdown::hooks::MathCos(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtCos(ctx, base, original, kTrigBuild);
}
void crackdown::hooks::MathAsin(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtAsin(ctx, base, original, kAsinBuild);
}
void crackdown::hooks::MathAtan2(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtAtan2(ctx, base, original, kAtan2Build);
}
void crackdown::hooks::MathPow(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtPow(ctx, base, original, kPowBuild);
}

// XAudio's I3DL2 reverb: one frame of the effect (Any360's leaf is made from this build's code).
void crackdown::hooks::XAudioReverb(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XAudioReverb(ctx, base, original);
}

// The C runtime's string functions (wcslen, strchr, strrchr, strncmp and tolower only read and leave their value in
// r3; strncpy, strncat, wcscpy and wcsncpy write). toupper (sub_82AB6A08) has the same replacement in Any360 and is
// not bound: no run of the game has called it with both sides compared.
void crackdown::hooks::CrtWcslen(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtWcslen(ctx, base, original);
}
void crackdown::hooks::CrtStrchr(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtStrchr(ctx, base, original);
}
void crackdown::hooks::CrtStrrchr(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtStrrchr(ctx, base, original);
}
void crackdown::hooks::CrtStrncmp(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtStrncmp(ctx, base, original);
}
void crackdown::hooks::CrtStrncpy(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtStrncpy(ctx, base, original);
}
void crackdown::hooks::CrtStrncat(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtStrncat(ctx, base, original);
}
void crackdown::hooks::CrtWcscpy(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtWcscpy(ctx, base, original);
}
void crackdown::hooks::CrtWcsncpy(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtWcsncpy(ctx, base, original);
}
void crackdown::hooks::CrtTolower(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtTolower(ctx, base, original);
}
void crackdown::hooks::CrtStricmp(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtStricmp(ctx, base, original);
}
void crackdown::hooks::CrtStrstr(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtStrstr(ctx, base, original);
}
// The C runtime's helpers on a double's bits: _isnan, _get_exp, _set_exp. _finite (sub_82AB9C18), _sptype
// (sub_82AC44A8) and _add_exp (sub_82AC4470, the copy in decomp/leaf_batch4.cpp) are not bound: no run of the game
// has called them, the city route of 2026-11-27 included.
void crackdown::hooks::CrtIsnan(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtIsnan(ctx, base, original);
}
void crackdown::hooks::CrtToupper(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtToupper(ctx, base, original);
}
void crackdown::hooks::CrtGetExp(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtGetExp(ctx, base, original);
}
void crackdown::hooks::CrtSetExp(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtSetExp(ctx, base, original);
}
void crackdown::hooks::CrtWcscmp(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtWcscmp(ctx, base, original);
}
void crackdown::hooks::CrtMbtowc(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::CrtMbtowc(ctx, base, original);
}
// The strlen and strcmp built as loops of bytes (sub_8294DFF8, sub_8294DFC8) are Havok's own, at the head of its
// code: middleware stays as it is, they are not bound.
// XAPI's GetLastError (sub_82746048) and SetLastError (sub_82745FF8) have their replacements in Any360, checked here
// with both sides compared (73,195 and 70,297 calls, none different), and are not bound: five instructions each,
// they gain nothing as host routines (--any360_xdk_bench: 1.1x and 1.0x).

// XAudio's mix with a volume ramp (r3 destination, r4 source, r5 and r6 the gains and their step, r7 samples):
// the audio threads' hottest function, as a host routine with the fused multiply-add the recompiled code uses.
void crackdown::hooks::XAudioMixRamp(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XAudioMixRamp(ctx, base, original);
}

// The D3D runtime's upload of the shader constants a mask marks as changed into the command buffer (r3 device, r4
// mask, r5 index, r6 constants); this runtime keeps the buffer's write pointer at device + 48.
// IDirect3DQuery9::GetData (r3 the query, r4 the data, r5 its size, r6 the flags): Any360's native with
// crackdown_d3d_query_get_data, the runtime's own code otherwise.
REXCVAR_DEFINE_BOOL(crackdown_d3d_query_get_data, false, "Crackdown",
                    "IDirect3DQuery9::GetData through Any360's native (any360::xdk D3dQueryGetData); read at the first call");
void crackdown::hooks::D3dQueryGetData(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  static const bool native = REXCVAR_GET(crackdown_d3d_query_get_data);
  if (native) {
    any360::host::rexglue::xdk::D3dState<any360::host::rexglue::xdk::d3d_state::QueryGetData>(ctx, base, original);
  } else {
    original(ctx, base);
  }
}

void crackdown::hooks::D3dDirtyConstants(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::D3dDirtyConstants(ctx, base, original, 48);
}

// The same upload for the constants of 4 bytes a bit (r3 device, r4 mask, r5 index, r6 words).
void crackdown::hooks::D3dDirtyWords(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::D3dDirtyWords(ctx, base, original, 48);
}

// The D3D runtime's copy of the title's shader constants into the device (r3 device, r4 first register, r5
// constants, r6 count, r7 dirty bits).
void crackdown::hooks::D3dSetShaderConstants(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::D3dSetShaderConstants(ctx, base, original);
}

// XAudio's fill of a block's buffer with its value, in its five sizes (floats).
void crackdown::hooks::XAudioFill256(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XAudioFill(ctx, base, original, 256);
}
void crackdown::hooks::XAudioFill512(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XAudioFill(ctx, base, original, 512);
}
void crackdown::hooks::XAudioFill1024(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XAudioFill(ctx, base, original, 1024);
}
void crackdown::hooks::XAudioFill2048(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XAudioFill(ctx, base, original, 2048);
}
void crackdown::hooks::XAudioFill4096(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::XAudioFill(ctx, base, original, 4096);
}

// zlib 1.1.4's inflate_fast (the PNG loader's copy; D3DX's is not bound: no run has called it).
void crackdown::hooks::ZlibInflateFast(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::ZlibInflateFast(ctx, base, original);
}

// libpng 1.0.5's png_read_filter_row (the PNG loader's copy; D3DX's, 0x8280F5C8, is not bound).
void crackdown::hooks::PngReadFilterRow(PPCContext& ctx, uint8_t* base, GuestFunction original) {
  any360::host::rexglue::xdk::PngReadFilterRow(ctx, base, original);
}
