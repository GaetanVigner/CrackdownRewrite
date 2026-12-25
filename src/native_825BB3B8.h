#pragma once

// Native host version of Crackdown's guest function 0x825BB3B8 (base game): the billboard sprite batches, two lists
// of camera-facing quads written as 4 x 24-byte vertices through the device's BeginVertices (sub_826B91E0).
// Its outputs (vertex bytes, device words, guest calls and their registers, callee-saved registers, flush mode on
// exit) are bit-exact with the recompiled original, except that a NaN result may differ in sign or payload (two
// clang builds of the same source already differ there). tests/native_825BB3B8_tests.cpp compares it with the
// recompiled body on random guest states.
// Compiled with the base guest's recompiled code (cmake/crackdown_guests.cmake): its pch, flags and symbol names.

#include <cstdint>

struct PPCContext;

#define NATIVE_825BB3B8_JOIN_(a, b) a##b
#define NATIVE_825BB3B8_JOIN(a, b) NATIVE_825BB3B8_JOIN_(a, b)

#ifndef NATIVE_825BB3B8_NAME
#define NATIVE_825BB3B8_NAME native_825BB3B8
#endif
#define NATIVE_825BB3B8_REPLAY_NAME NATIVE_825BB3B8_JOIN(NATIVE_825BB3B8_NAME, _replay)

// The same signature as a recompiled function: r3 the sprite batch object, r4 the view matrix. With r1 not 16-byte
// aligned it runs the recompiled body.
void NATIVE_825BB3B8_NAME(PPCContext& ctx, uint8_t* base);

// The native with its two BeginVertices calls (call 0: list 1, call 1: list 2) made through `begin_vertices`
// instead of sub_826B91E0. `begin_vertices` gets the registers the native passes (r3 device, r4 13, r5 vertex count,
// r6 24) and sets r3; returning false stops the native, which then leaves the critical section if it holds it,
// restores r1 and lr and returns false. Returns false without running when r1 is not 16-byte aligned.
using NativeBeginVertices825BB3B8 = bool (*)(void* user, PPCContext& ctx, uint8_t* base, int call);
bool NATIVE_825BB3B8_REPLAY_NAME(PPCContext& ctx, uint8_t* base, NativeBeginVertices825BB3B8 begin_vertices,
                                 void* user);

#ifdef NATIVE_825BB3B8_COVERAGE
// Branch counters, only in the coverage build of the test (indices in native_825BB3B8.cpp, enum Cov).
extern uint64_t g_native_825BB3B8_cov[64];
#endif
