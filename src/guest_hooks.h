#pragma once

#include <cstdint>

#include <rex/ppc.h>

namespace crackdown::hooks {

using GuestFunction = void (*)(PPCContext&, uint8_t*);

// Replacements for guest functions. The host code behind them is the same in every recompiled guest; the bindings in
// guest_bindings_base.cpp and guest_bindings_tu6.cpp say which guest function each one replaces, and `original` is that
// function's own code.
void FilterPadState(PPCContext&, uint8_t*, GuestFunction original);
void CameraConstructed(PPCContext&, uint8_t*, GuestFunction original);
void AudioBarrier(PPCContext&, uint8_t*, GuestFunction original);
void AudioResetEvent(PPCContext&, uint8_t*);
void AudioMixerCallback(PPCContext&, uint8_t*, GuestFunction original);
void WaveInstanceSetup(PPCContext&, uint8_t*, GuestFunction original);
void AudioReleaseHandle(PPCContext&, uint8_t*, GuestFunction original);

void DamageEntry(PPCContext&, uint8_t*, GuestFunction original);
void FireWeaponTracked(PPCContext&, uint8_t*, GuestFunction original);
void VehicleDamage(PPCContext&, uint8_t*, GuestFunction original);
void EngineTorque(PPCContext&, uint8_t*, GuestFunction original);
void WalkVelocity(PPCContext&, uint8_t*, GuestFunction original);
void JumpLaunch(PPCContext&, uint8_t*, GuestFunction original);

void CrtMemcpy(PPCContext&, uint8_t*, GuestFunction original);
void CrtCopyForward(PPCContext&, uint8_t*, GuestFunction original);
void CrtMemmove(PPCContext&, uint8_t*, GuestFunction original);
void CrtMemset(PPCContext&, uint8_t*, GuestFunction original);
void XdkVectorCopy(PPCContext&, uint8_t*, GuestFunction original);
void XdkVectorFill(PPCContext&, uint8_t*, GuestFunction original);
void MathSin(PPCContext&, uint8_t*, GuestFunction original);
void MathCos(PPCContext&, uint8_t*, GuestFunction original);
void MathAsin(PPCContext&, uint8_t*, GuestFunction original);
void MathAtan2(PPCContext&, uint8_t*, GuestFunction original);
void MathPow(PPCContext&, uint8_t*, GuestFunction original);
void CrtWcslen(PPCContext&, uint8_t*, GuestFunction original);
void CrtStrchr(PPCContext&, uint8_t*, GuestFunction original);
void CrtStrrchr(PPCContext&, uint8_t*, GuestFunction original);
void CrtStrncmp(PPCContext&, uint8_t*, GuestFunction original);
void CrtStrncpy(PPCContext&, uint8_t*, GuestFunction original);
void CrtStrncat(PPCContext&, uint8_t*, GuestFunction original);
void CrtWcscpy(PPCContext&, uint8_t*, GuestFunction original);
void CrtWcsncpy(PPCContext&, uint8_t*, GuestFunction original);
void CrtTolower(PPCContext&, uint8_t*, GuestFunction original);
void CrtWcscmp(PPCContext&, uint8_t*, GuestFunction original);
void CrtIsnan(PPCContext&, uint8_t*, GuestFunction original);
void CrtToupper(PPCContext&, uint8_t*, GuestFunction original);
void CrtGetExp(PPCContext&, uint8_t*, GuestFunction original);
void CrtSetExp(PPCContext&, uint8_t*, GuestFunction original);
void CrtStricmp(PPCContext&, uint8_t*, GuestFunction original);
void CrtStrstr(PPCContext&, uint8_t*, GuestFunction original);
void CrtMbtowc(PPCContext&, uint8_t*, GuestFunction original);
void XAudioMixRamp(PPCContext&, uint8_t*, GuestFunction original);
void D3dDirtyConstants(PPCContext&, uint8_t*, GuestFunction original);
void D3dDirtyWords(PPCContext&, uint8_t*, GuestFunction original);
void D3dSetShaderConstants(PPCContext&, uint8_t*, GuestFunction original);
void XAudioFill256(PPCContext&, uint8_t*, GuestFunction original);
void XAudioFill512(PPCContext&, uint8_t*, GuestFunction original);
void XAudioFill1024(PPCContext&, uint8_t*, GuestFunction original);
void XAudioFill2048(PPCContext&, uint8_t*, GuestFunction original);
void XAudioFill4096(PPCContext&, uint8_t*, GuestFunction original);
void ZlibInflateFast(PPCContext&, uint8_t*, GuestFunction original);
void PngReadFilterRow(PPCContext&, uint8_t*, GuestFunction original);

void EntityDestroyed(PPCContext&, uint8_t*, GuestFunction original);

void FrameLoop(PPCContext&, uint8_t*, GuestFunction original);
void SimulationUpdate(PPCContext&, uint8_t*, GuestFunction original);
void FrameDelta(PPCContext&, uint8_t*);
void TimingUpdate(PPCContext&, uint8_t*, GuestFunction original);
void FrameTimer(PPCContext&, uint8_t*, GuestFunction original);
void PresentInterval(PPCContext&, uint8_t*, GuestFunction original);
void SwapPacket(PPCContext&, uint8_t*, GuestFunction original);
void SwapCallback(PPCContext&, uint8_t*, GuestFunction original);

void GpuFence(PPCContext&, uint8_t*, GuestFunction original);
void GpuPoll(PPCContext&, uint8_t*, GuestFunction original);

void MenuPopupOpen(PPCContext&, uint8_t*, GuestFunction original);
void MenuPopupYes(PPCContext&, uint8_t*, GuestFunction original);
void MenuPopupNo(PPCContext&, uint8_t*, GuestFunction original);
void MenuPopupDestroyed(PPCContext&, uint8_t*, GuestFunction original);
void MenuStringById(PPCContext&, uint8_t*, GuestFunction original);
void MenuBlockDestroyed(PPCContext&, uint8_t*, GuestFunction original);

void AimUpdate(PPCContext&, uint8_t*, GuestFunction original);
void CameraUpdate(PPCContext&, uint8_t*, GuestFunction original);

void EngineMovie(PPCContext&, uint8_t*, GuestFunction original);
void PlayVideo(PPCContext&, uint8_t*, GuestFunction original);
void SequenceFrame(PPCContext&, uint8_t*, GuestFunction original);

void ApplyLanguage(PPCContext&, uint8_t*, GuestFunction original);
void VehicleAction(PPCContext&, uint8_t*, GuestFunction original);

void OrbConstructed(PPCContext&, uint8_t*, GuestFunction original);
void OrbDestroyed(PPCContext&, uint8_t*, GuestFunction original);
void OrbMapViewConstructed(PPCContext&, uint8_t*, GuestFunction original);
void OrbMapViewDestroyed(PPCContext&, uint8_t*, GuestFunction original);
void OrbFrontendScreenConstructed(PPCContext&, uint8_t*, GuestFunction original);
void OrbFrontendScreenDestroyed(PPCContext&, uint8_t*, GuestFunction original);
void OrbListDescriptorShown(PPCContext&, uint8_t*, GuestFunction original);
void OrbListDescriptorPosition(PPCContext&, uint8_t*, GuestFunction original);
void OrbMinimapProjection(PPCContext&, uint8_t*, GuestFunction original);

// HLE renderer capture (src/hle_capture.cpp) and the single-tile scene (src/single_tile_scene.cpp): D3D library
// draw, clear, resolve, GPR allocation, command buffer, render target, tiling, predication and shader literal calls,
// and the title's scene targets, post-process object and entry point. Bound for the base guest only.
void D3dDrawIndexedVertices(PPCContext&, uint8_t*, GuestFunction original);
void D3dDrawVertices(PPCContext&, uint8_t*, GuestFunction original);
void D3dBeginVertices(PPCContext&, uint8_t*, GuestFunction original);
void D3dBeginIndexedVertices(PPCContext&, uint8_t*, GuestFunction original);
void D3dClear(PPCContext&, uint8_t*, GuestFunction original);
void D3dResolve(PPCContext&, uint8_t*, GuestFunction original);
void D3dSetShaderGprAllocation(PPCContext&, uint8_t*, GuestFunction original);
void D3dRunCommandBuffer(PPCContext&, uint8_t*, GuestFunction original);
void SceneTargetsCreate(PPCContext&, uint8_t*, GuestFunction original);
void PostProcessConstructed(PPCContext&, uint8_t*, GuestFunction original);
void D3dCreateRenderTarget(PPCContext&, uint8_t*, GuestFunction original);
void D3dBeginTiling(PPCContext&, uint8_t*, GuestFunction original);
void D3dEndTiling(PPCContext&, uint8_t*, GuestFunction original);
void D3dSetPredication(PPCContext&, uint8_t*, GuestFunction original);
void CommandBufferFixup(PPCContext&, uint8_t*, GuestFunction original);
void D3dBindShaderLiterals(PPCContext&, uint8_t*, GuestFunction original);
void D3dRingSegmentSwitch(PPCContext&, uint8_t*, GuestFunction original);
void D3dQueryGetData(PPCContext&, uint8_t*, GuestFunction original);

// HLE records: the scene's render passes (hle_records.h), one handler per pass function.
#define CRACKDOWN_RENDER_PASSES(X) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15) X(16) X(17) X(18) X(19) X(20) X(21) X(22) X(23) X(24) X(25)
#define CRACKDOWN_DECLARE_RENDER_PASS(n) void RenderPass##n(PPCContext&, uint8_t*, GuestFunction original);
CRACKDOWN_RENDER_PASSES(CRACKDOWN_DECLARE_RENDER_PASS)
#undef CRACKDOWN_DECLARE_RENDER_PASS
// Generic object drawing and the HUD, tagged only when no pass above is running.
void RenderObjects(PPCContext&, uint8_t*, GuestFunction original);
void RenderHud(PPCContext&, uint8_t*, GuestFunction original);
void TitleEntry(PPCContext&, uint8_t*, GuestFunction original);

// The billboard sprite batches (src/billboard_sprites.h): the recompiled code, its native, or both compared. Bound
// for the base guest only.
void BillboardSprites(PPCContext&, uint8_t*, GuestFunction original);

// Guest functions the hooks call that no hook replaces; each build's bindings supply their own (GuestImage::calls).
struct GuestCalls {
  GuestFunction movie_singleton;
  GuestFunction sequence_advance;
};

}  // namespace crackdown::hooks
