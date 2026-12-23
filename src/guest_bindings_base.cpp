// Which guest function of the base guest (title update 0) each host replacement takes over.
#include "guest_binding.h"
#include "decomp/decomp_hooks.h"

CRACKDOWN_BIND(82743798, FilterPadState)
CRACKDOWN_BIND(822846A0, CameraConstructed)
CRACKDOWN_BIND(82A50000, AudioBarrier)
CRACKDOWN_BIND_REPLACEMENT(82A4FA70, AudioResetEvent)
CRACKDOWN_BIND(82A4BEF8, AudioMixerCallback)
CRACKDOWN_BIND(8225AB30, WaveInstanceSetup)
CRACKDOWN_BIND(82A49908, AudioReleaseHandle)
CRACKDOWN_BIND(822A38D0, DamageEntry)
CRACKDOWN_BIND(823597F8, FireWeaponTracked)
CRACKDOWN_BIND(8235D570, FireWeaponTracked)
CRACKDOWN_BIND(824C9E08, VehicleDamage)
CRACKDOWN_BIND(824BB950, VehicleDamage)
CRACKDOWN_BIND(824C1A10, VehicleDamage)
CRACKDOWN_BIND(824D51B8, VehicleDamage)
CRACKDOWN_BIND(8249E808, EngineTorque)
CRACKDOWN_BIND(824FC190, WalkVelocity)
CRACKDOWN_BIND(822ECED0, JumpLaunch)
CRACKDOWN_BIND(82ABDF90, CrtMemcpy)
CRACKDOWN_BIND(82ABE3B0, CrtCopyForward)
CRACKDOWN_BIND(82AB5F10, CrtMemmove)
CRACKDOWN_BIND(82ABDE40, CrtMemset)
CRACKDOWN_BIND(827427F0, XdkVectorCopy)
CRACKDOWN_BIND(82742E80, XdkVectorFill)
// The C runtime's sin, cos and asin.
CRACKDOWN_BIND(82AB6010, MathSin)
CRACKDOWN_BIND(82AB60E0, MathCos)
CRACKDOWN_BIND(82AB66E8, MathAsin)
// The C runtime's atan2 and pow.
CRACKDOWN_BIND(82AB64C0, MathAtan2)
CRACKDOWN_BIND(82AB57F8, MathPow)
// XAudio's I3DL2 reverb.
CRACKDOWN_BIND(82A4DCF0, XAudioReverb)
CRACKDOWN_BIND(82AB61B8, CrtWcslen)
CRACKDOWN_BIND(82AB9380, CrtStrchr)
CRACKDOWN_BIND(82ABA4F0, CrtStrrchr)
CRACKDOWN_BIND(82AB9440, CrtStrncmp)
CRACKDOWN_BIND(82AB6918, CrtStrncpy)
CRACKDOWN_BIND(82AB97F8, CrtStrncat)
CRACKDOWN_BIND(82ABBCE8, CrtWcscpy)
CRACKDOWN_BIND(82AB9DE0, CrtWcsncpy)
CRACKDOWN_BIND(82ABA9D8, CrtTolower)
CRACKDOWN_BIND(82AB9D98, CrtWcscmp)
CRACKDOWN_BIND(82AB9C38, CrtIsnan)
CRACKDOWN_BIND(82AB6A08, CrtToupper)
CRACKDOWN_BIND(82AC4458, CrtGetExp)
CRACKDOWN_BIND(82AC4430, CrtSetExp)
CRACKDOWN_BIND(82ABD120, CrtStricmp)
CRACKDOWN_BIND(82AB93C0, CrtStrstr)
CRACKDOWN_BIND(82AB5268, CrtMbtowc)
CRACKDOWN_BIND(82A4B6A0, XAudioMixRamp)
CRACKDOWN_BIND(826C5EA0, D3dDirtyConstants)
CRACKDOWN_BIND(826C5B00, D3dDirtyWords)
CRACKDOWN_BIND(826B2F68, D3dSetShaderConstants)

// D3D state setters (Any360's d3d_state.h, phase D1 of its docs/D3D.md), in the runtime's default layout.
#include "any360/host/xdk_natives.h"
namespace {
using any360::xdk::D3dBlendField;
namespace d3d_state = any360::host::rexglue::xdk::d3d_state;
}  // namespace
CRACKDOWN_BIND_ANY360(826AFA70, D3dState<d3d_state::BlendField<D3dBlendField::kColorSource>>)
CRACKDOWN_BIND_ANY360(826AF9E0, D3dState<d3d_state::BlendField<D3dBlendField::kColorOperation>>)
CRACKDOWN_BIND_ANY360(826AFB00, D3dState<d3d_state::BlendField<D3dBlendField::kColorDestination>>)
CRACKDOWN_BIND_ANY360(826AFC00, D3dState<d3d_state::BlendField<D3dBlendField::kAlphaSource>>)
CRACKDOWN_BIND_ANY360(826AFB90, D3dState<d3d_state::BlendField<D3dBlendField::kAlphaOperation>>)
CRACKDOWN_BIND_ANY360(826AFC70, D3dState<d3d_state::BlendField<D3dBlendField::kAlphaDestination>>)
CRACKDOWN_BIND_ANY360(826AF950, D3dState<d3d_state::BlendEnable>)
CRACKDOWN_BIND_ANY360(826AFCE0, D3dState<d3d_state::SeparateAlphaBlend>)
CRACKDOWN_BIND_ANY360(826B3178, D3dState<d3d_state::BoolConstants<false>>)
CRACKDOWN_BIND_ANY360(826B31D8, D3dState<d3d_state::BoolConstants<true>>)
CRACKDOWN_BIND_ANY360(826B3238, D3dState<d3d_state::IntConstants<false>>)
CRACKDOWN_BIND_ANY360(826B3290, D3dState<d3d_state::IntConstants<true>>)
CRACKDOWN_BIND_ANY360(826B3070, D3dState<d3d_state::PixelConstants>)
CRACKDOWN_BIND_ANY360(826AF038, D3dState<d3d_state::SetTexture>)
CRACKDOWN_BIND_ANY360(826B0AA0, D3dState<d3d_state::ViewportEnable>)
CRACKDOWN_BIND_ANY360(826B0488, D3dState<d3d_state::DepthBias>)
CRACKDOWN_BIND_ANY360(826B1EE0, D3dState<d3d_state::SetRenderTarget>)
CRACKDOWN_BIND_ANY360(826B2218, D3dState<d3d_state::SetDepthStencilSurface>)
CRACKDOWN_BIND_ANY360(826AF8B8, D3dState<d3d_state::CullMode>)
CRACKDOWN_BIND_ANY360(826AF918, D3dState<d3d_state::AlphaTestEnable>)
CRACKDOWN_BIND_ANY360(826AFDE0, D3dState<d3d_state::AlphaFunc>)
CRACKDOWN_BIND_ANY360(826AFE10, D3dState<d3d_state::BlendFactor>)
CRACKDOWN_BIND_ANY360(826AFFD8, D3dState<d3d_state::ZEnable>)
CRACKDOWN_BIND_ANY360(826B0018, D3dState<d3d_state::ZWriteEnable>)
CRACKDOWN_BIND_ANY360(826B0358, D3dState<d3d_state::ClipPlaneEnable>)
CRACKDOWN_BIND_ANY360(826B03C0, D3dState<d3d_state::SlopeScaleDepthBias>)
CRACKDOWN_BIND_ANY360(826B3A98, D3dState<d3d_state::SetIndices>)
CRACKDOWN_BIND_ANY360(826B2698, D3dState<d3d_state::SetClipPlane>)
CRACKDOWN_BIND_ANY360(826AF8D8, D3dState<d3d_state::GetRenderState<any360::xdk::D3dRenderStateRead::kCullMode>>)
CRACKDOWN_BIND_ANY360(826AF940, D3dState<d3d_state::GetRenderState<any360::xdk::D3dRenderStateRead::kAlphaTestEnable>>)
CRACKDOWN_BIND_ANY360(826AF9D0, D3dState<d3d_state::GetRenderState<any360::xdk::D3dRenderStateRead::kBlendEnable>>)
CRACKDOWN_BIND_ANY360(826AFAF0, D3dState<d3d_state::GetRenderState<any360::xdk::D3dRenderStateRead::kSrcBlend>>)
CRACKDOWN_BIND_ANY360(826AFB80, D3dState<d3d_state::GetRenderState<any360::xdk::D3dRenderStateRead::kDestBlend>>)
CRACKDOWN_BIND_ANY360(826AFE00, D3dState<d3d_state::GetRenderState<any360::xdk::D3dRenderStateRead::kAlphaFunc>>)
CRACKDOWN_BIND_ANY360(826B0038, D3dState<d3d_state::GetRenderState<any360::xdk::D3dRenderStateRead::kZWriteEnable>>)
CRACKDOWN_BIND_ANY360(826AFEB0, D3dState<d3d_state::GetBlendFactor>)
CRACKDOWN_BIND_ANY360(826B1580, D3dState<d3d_state::SamplerAnisotropy>)
CRACKDOWN_BIND_ANY360(826B1270, D3dState<d3d_state::SamplerLodFlag<1>>)
CRACKDOWN_BIND_ANY360(826B13F8, D3dState<d3d_state::SamplerLodFlag<0>>)
CRACKDOWN_BIND_ANY360(826B1D30, D3dState<d3d_state::SetStreamSource>)
CRACKDOWN_BIND_ANY360(826B1180, D3dState<d3d_state::SamplerFilter<false>>)
CRACKDOWN_BIND_ANY360(826B1308, D3dState<d3d_state::SamplerFilter<true>>)
CRACKDOWN_BIND_ANY360(826B1E50, D3dState<d3d_state::SetVertexDeclaration>)
CRACKDOWN_BIND_ANY360(826B3458, D3dState<d3d_state::SetShader<false>>)
CRACKDOWN_BIND_ANY360(826B3848, D3dState<d3d_state::SetShader<true>>)
CRACKDOWN_BIND_ANY360(826C4C70, D3dState<d3d_state::FlushCpuRange>)

// The runtime functions Any360's native draws call (d3d_draw.h), as the title's code calls them: the bound ones run
// their hooks and natives.
#include "any360/host/d3d_draw.h"
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BB408));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C5EA0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C5B00));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C6C48));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C6A50));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C6010));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C67A0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BA4C0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BB4F0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BAC90));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BAD58));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BB348));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BAAD0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BAEF8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BB5C8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BD300));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826B1038));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BE578));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826B1C60));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826B1B60));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826AF650));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C04A0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826AF1B0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826CE1C8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826CE360));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826CD7D8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826CD9F8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826CD950));
REX_EXTERN(__imp__KeLockL2);
REX_EXTERN(__imp__KeUnlockL2);
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BE110));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C5768));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C5D40));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C5BC0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BA938));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C05C8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BF8C0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826AF370));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826ADD50));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BE4A0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826BDFC8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826C3440));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826AC6C8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826AF2D8));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826B91E0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(82ABDF90));
namespace {
[[maybe_unused]] const bool crackdown_d3d_runtime = [] {
  any360::host::rexglue::d3d_draw::Runtime& rt = any360::host::rexglue::d3d_draw::g_runtime;
  rt.make_room = &CRACKDOWN_GUEST_FUNC(826BB408);
  rt.upload_constants = &CRACKDOWN_GUEST_FUNC(826C5EA0);
  rt.upload_words = &CRACKDOWN_GUEST_FUNC(826C5B00);
  rt.flush_shaders = &CRACKDOWN_GUEST_FUNC(826C6C48);
  rt.flush_state = &CRACKDOWN_GUEST_FUNC(826C5768);
  rt.flush_misc = &CRACKDOWN_GUEST_FUNC(826C5D40);
  rt.flush_waits = &CRACKDOWN_GUEST_FUNC(826C5BC0);
  rt.allocate = &CRACKDOWN_GUEST_FUNC(826BA938);
  rt.query_occlusion = &CRACKDOWN_GUEST_FUNC(826C05C8);
  rt.clear_target = &CRACKDOWN_GUEST_FUNC(826BF8C0);
  rt.restore_viewport = &CRACKDOWN_GUEST_FUNC(826AF370);
  rt.clear_vertex_shader = 0x8206BC58u;
  rt.clear_pixel_shader = 0x82066C1Cu;
  rt.clear_default_color = 0x820722DCu;
  rt.surface_level = &CRACKDOWN_GUEST_FUNC(826ADD50);
  rt.resolve_clear_color = &CRACKDOWN_GUEST_FUNC(826BE4A0);
  rt.resolve_clear_depth = &CRACKDOWN_GUEST_FUNC(826BDFC8);
  rt.release_block = &CRACKDOWN_GUEST_FUNC(826C3440);
  rt.destroy_resource = &CRACKDOWN_GUEST_FUNC(826AC6C8);
  rt.constant_list = &CRACKDOWN_GUEST_FUNC(826C6A50);
  rt.fetch_swizzles = 0x8206BC24u;
  rt.fetch_sizes = 0x820EA160u;
  rt.clear_color_pack = &CRACKDOWN_GUEST_FUNC(826BE110);
  rt.list_block = &CRACKDOWN_GUEST_FUNC(826BA4C0);
  rt.swap_word = 0x826BC3D0u;
  rt.device_slot = 0x82000798u;
  rt.block_on_fence = &CRACKDOWN_GUEST_FUNC(826BB4F0);
  rt.ring_space = &CRACKDOWN_GUEST_FUNC(826BAC90);
  rt.ring_submit = &CRACKDOWN_GUEST_FUNC(826BAD58);
  rt.segment_submit = &CRACKDOWN_GUEST_FUNC(826BB348);
  rt.segment_room = &CRACKDOWN_GUEST_FUNC(826BAAD0);
  rt.pending_segment = &CRACKDOWN_GUEST_FUNC(826BAEF8);
  rt.fence = &CRACKDOWN_GUEST_FUNC(826BB5C8);
  rt.tiled_callback = 0x826CE198u;
  rt.set_predication = &CRACKDOWN_GUEST_FUNC(826BD300);
  rt.tile_samples = &CRACKDOWN_GUEST_FUNC(826B1038);
  rt.resolve = &CRACKDOWN_GUEST_FUNC(826BE578);
  rt.viewport_of = &CRACKDOWN_GUEST_FUNC(826B1C60);
  any360::host::rexglue::xdk::d3d_state::g_surface_viewport = &CRACKDOWN_GUEST_FUNC(826AF2D8);
  any360::host::rexglue::xdk::d3d_state::g_scissor_packets = &CRACKDOWN_GUEST_FUNC(826AF370);
  any360::host::rexglue::xdk::d3d_state::g_make_room = &CRACKDOWN_GUEST_FUNC(826BB408);
  any360::host::rexglue::xdk::d3d_state::g_begin_vertices = &CRACKDOWN_GUEST_FUNC(826B91E0);
  any360::host::rexglue::xdk::d3d_state::g_vertex_copy = &CRACKDOWN_GUEST_FUNC(82ABDF90);
  rt.scissor_of = &CRACKDOWN_GUEST_FUNC(826B1B60);
  rt.set_viewport = &CRACKDOWN_GUEST_FUNC(826AF650);
  rt.clear = &CRACKDOWN_GUEST_FUNC(826C04A0);
  rt.tiling_failed = &CRACKDOWN_GUEST_FUNC(826AF1B0);
  rt.begin_tiled_recording = &CRACKDOWN_GUEST_FUNC(826CE1C8);
  rt.end_tiled_recording = &CRACKDOWN_GUEST_FUNC(826CE360);
  rt.tiling_surface = 0x820E9E08u;
  rt.tiling_rect = 0x820E9E20u;
  rt.pix_slot = 0x820007C0u;
  rt.pix_slot_2 = 0x82000924u;
  rt.tile_select = &CRACKDOWN_GUEST_FUNC(826CD7D8);
  rt.tile_resources = &CRACKDOWN_GUEST_FUNC(826CD9F8);
  rt.tile_wait = &CRACKDOWN_GUEST_FUNC(826CD950);
  rt.lock_l2 = &__imp__KeLockL2;
  rt.unlock_l2 = &__imp__KeUnlockL2;
  rt.clear_depth_offset = 0x820EE230u;
  rt.clear_depth_scale = 0x820EE228u;
  rt.resolve_format_table = 0x820E9D88u;
  rt.resolve_default_point = 0x82056C94u;
  rt.resolve_pixel_shader = 0x8206735Cu;
  rt.resolve_offset_float = 0x8207047Cu;
  rt.primitive_table = 0x82088398u;
  return true;
}();
}  // namespace
// IDirect3DQuery9::Issue (D3, docs/D3D.md): Any360's native, the runtime's own code when it declines.
CRACKDOWN_BIND_D3D(826C0B38, QueryIssueOrOriginal)
// D3DResource_AddRef / D3DResource_Release (any360_d3d_native_refcounts).
CRACKDOWN_BIND_D3D(826ACC90, ResourceAddRefOrOriginal)
CRACKDOWN_BIND_D3D(826ACD08, ResourceReleaseOrOriginal)
// The clear under the rect wrapper sub_826C04A0 (D3dClear).
CRACKDOWN_BIND_D3D(826BFD88, ClearOrOriginal)
// The draws' fetch-constant and wait-group uploads.
CRACKDOWN_BIND_D3D(826C5D40, FlushFetchConstantsOrOriginal)
CRACKDOWN_BIND_D3D(826C5BC0, FlushWaitGroupOrOriginal)
// The draws' state group (register 0x2203 per tile, 0x2000, 0x2104).
CRACKDOWN_BIND_D3D(826C5768, FlushStateOrOriginal)
// The draws' shader flush (constant lists, IM_LOAD, shader programs).
CRACKDOWN_BIND_D3D(826C6C48, FlushShadersOrOriginal)
// The occlusion query's begin and end (its result address per tile, EVENT_WRITE_ZPD).
CRACKDOWN_BIND_D3D(826C05C8, QueryOcclusionOrOriginal)
// A clear's draw of one target (its rect draws through the allocator, the fast clear's packed color).
CRACKDOWN_BIND_D3D(826BF8C0, ClearTargetOrOriginal)
// A fence (the scratch value, a wait for the GPU's counter, an interrupt).
CRACKDOWN_BIND_D3D(826BB5C8, FenceOrOriginal)
// The viewport and scissor: the window scissor's packets (PM4 or records), the scissor, the viewport on its
// floats, SetViewport and a surface's viewport (their packets through the first).
CRACKDOWN_BIND_D3D(826AF370, WindowScissorPacketsOrOriginal)
CRACKDOWN_BIND_ANY360(826B1B60, D3dState<d3d_state::ApplyScissor>)
CRACKDOWN_BIND_ANY360(826AF650, D3dState<d3d_state::ViewportFloats>)
CRACKDOWN_BIND_ANY360(826B1C60, D3dState<d3d_state::Viewport>)
CRACKDOWN_BIND_ANY360(826AF2D8, D3dState<d3d_state::ViewportOfSurface>)
// D3DResource_GetType.
CRACKDOWN_BIND_ANY360(826ACDB0, D3dState<d3d_state::ResourceType>)
// The block of a GPU texture format.
CRACKDOWN_BIND_ANY360(826ACFE8, D3dState<d3d_state::FormatBlock>)
// DrawPrimitiveUP's body (its BeginVertices and memcpy the title's entries, bound).
CRACKDOWN_BIND_ANY360(826B9688, D3dState<d3d_state::DrawVerticesUp>)
// A texture's sizes from its fetch constant.
CRACKDOWN_BIND_ANY360(826AD598, D3dState<d3d_state::TextureDimensions>)
// A texture level's bytes (its sizes aligned to the format's blocks).
CRACKDOWN_BIND_ANY360(826AD108, D3dState<d3d_state::TextureLevelBytes>)
// The C runtime functions Any360 has natives for, as Any360's tools/xdk_crt.py finds them in this guest's generated
// code by their instructions (the builds' locale, tables and registers read from the bodies, copied from its output).
// Most run as host routines only with --any360_xdk_unchecked=true (their in-game check, --any360_xdk_verify=true);
// otherwise their own code runs. ceil (82AB5FD0) and _add_exp (82AC4470) stay on decomp/ (bound below).
static const ::any360::host::rexglue::xdk::CrtParseBuild kParse_82AB5EA8{0x82BA44C8, false, 3, -1, -1, -1, 10u, 0u, 23};
CRACKDOWN_BIND_ANY360_WITH(82AB5EA8, CrtParseNative, &kParse_82AB5EA8)
static const ::any360::host::rexglue::xdk::CrtParseBuild kParse_82AB5EB8{0x82BA44C8, true, 3, -1, -1, -1, 10u, 0u, 24};
CRACKDOWN_BIND_ANY360_WITH(82AB5EB8, CrtParseNative, &kParse_82AB5EB8)
CRACKDOWN_BIND_ANY360(82AB5EC8, CrtFloorNative)  // floor
CRACKDOWN_BIND_ANY360(82AB61F0, CrtMemcpySNative)  // memcpy_s
CRACKDOWN_BIND_ANY360(82AB62C8, CrtMemmoveSNative)  // memmove_s
static const ::any360::xdk::CrtAsinBuild kTable_82AB65F0{0x82BA3C20};  // asin_acos
CRACKDOWN_BIND_ANY360_WITH(82AB65F0, CrtAsinAcosNative, &kTable_82AB65F0)
CRACKDOWN_BIND_ANY360(82AB9D58, CrtWcschrNative)  // wcschr
CRACKDOWN_BIND_ANY360(82ABAED0, CrtWcsicmpNative)  // _wcsicmp
static const ::any360::host::rexglue::xdk::CrtParseBuild kParse_82ABB320{0x82BA44C8, false, 4, 5, 6, 7, 0u, 0u, 23};
CRACKDOWN_BIND_ANY360_WITH(82ABB320, CrtParseNative, &kParse_82ABB320)
static const ::any360::host::rexglue::xdk::CrtParseBuild kParse_82ABB618{0x82BA44C8, false, 3, 4, 5, -1, 0u, 0u, 23};
CRACKDOWN_BIND_ANY360_WITH(82ABB618, CrtParseNative, &kParse_82ABB618)
static const ::any360::host::rexglue::xdk::CrtParseBuild kParse_82ABB638{0x82BA44C8, false, 3, 4, 5, -1, 0u, 1u, 23};
CRACKDOWN_BIND_ANY360_WITH(82ABB638, CrtParseNative, &kParse_82ABB638)
CRACKDOWN_BIND_ANY360(82ABCFB8, CrtWcsstrNative)  // wcsstr
static const ::any360::xdk::CrtCtypeBuild kCtype_82ABF498{0x82BA43E8, 0x103};
CRACKDOWN_BIND_ANY360_WITH(82ABF498, CrtCtypeNative, &kCtype_82ABF498)
static const ::any360::xdk::CrtCtypeBuild kCtype_82ABF4B8{0x82BA43E8, 0x4};
CRACKDOWN_BIND_ANY360_WITH(82ABF4B8, CrtCtypeNative, &kCtype_82ABF4B8)
static const ::any360::xdk::CrtCtypeBuild kCtype_82ABF4D8{0x82BA43E8, 0x80};
CRACKDOWN_BIND_ANY360_WITH(82ABF4D8, CrtCtypeNative, &kCtype_82ABF4D8)
static const ::any360::xdk::CrtCtypeBuild kCtype_82ABF4F8{0x82BA43E8, 0x8};
CRACKDOWN_BIND_ANY360_WITH(82ABF4F8, CrtCtypeNative, &kCtype_82ABF4F8)
static const ::any360::xdk::CrtCtypeBuild kCtype_82ABF518{0x82BA43E8, 0x107};
CRACKDOWN_BIND_ANY360_WITH(82ABF518, CrtCtypeNative, &kCtype_82ABF518)
CRACKDOWN_BIND_ANY360(82AC2BB0, CrtUint64ToDoubleNative)  // uint64_to_double
CRACKDOWN_BIND_ANY360(82AC3D40, CrtStrlenWordsNative)  // strlen_words
static const ::any360::host::rexglue::xdk::CrtParseBuild kParse_82AC4618{0x82BA44C8, true, 4, 5, 6, 7, 0u, 0u, 24};
CRACKDOWN_BIND_ANY360_WITH(82AC4618, CrtParseNative, &kParse_82AC4618)
static const ::any360::host::rexglue::xdk::CrtParseBuild kParse_82AC48F0{0x82BA44C8, true, 3, 4, 5, -1, 0u, 0u, 24};
CRACKDOWN_BIND_ANY360_WITH(82AC48F0, CrtParseNative, &kParse_82AC48F0)
// The D3D runtime's append to a recording buffer, RingAlloc (the command buffer's reservation; it declines where the
// runtime makes room first) and D3DVertexBuffer_Lock (with Any360's native draws).
CRACKDOWN_BIND_ANY360(826B3F30, D3dBufferAppend)
CRACKDOWN_BIND_ANY360(826BA458, D3dState<d3d_state::Reserve>)
CRACKDOWN_BIND_D3D(826ACE40, VertexBufferLockOrOriginal)
// XAudio's mix (xdk::XAudioMix), the caller of the bound ramp 82A4B6A0: lock 0x82D2AF58, XMemSet sub_82742E80 steps by
// the global 0x82B84FE8; vmaddfp fused (Any360's tools/xaudio_bindings.py crackdown).
CRACKDOWN_BIND_ANY360_WITH(82A4B7C8, XAudioMix, 0x82D2AF58, 0x82B84FE8, ::any360::xdk::VectorMultiplyAdd::kFused)
// XAudio's I3DL2 process (xdk::XAudioI3dl2Process): under the mix's lock 0x82D2AF58, the bound reverb 82A4DCF0.
REX_EXTERN(CRACKDOWN_GUEST_FUNC(82A4DCF0));
CRACKDOWN_BIND_ANY360_WITH(82A4F410, XAudioI3dl2Process, 0x82D2AF58, &CRACKDOWN_GUEST_FUNC(82A4DCF0))
// XAudio's XMA submit (xdk::XAudioXmaSubmit), no stack slots.
CRACKDOWN_BIND_ANY360_WITH(82A52850, XAudioXmaSubmit, ::any360::xdk::XAudioXmaSubmitStack::kNone)
// D3DDevice_CreateTexture (xdk::D3dCreateTexture), its build as Any360's tools/d3d_textures.py reads it: the
// allocator, the scope's put and end, the header's call, the frame, the table and the return sites.
REX_EXTERN(CRACKDOWN_GUEST_FUNC(823818E0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(82380BC0));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(82380C78));
REX_EXTERN(CRACKDOWN_GUEST_FUNC(826AE3C0));
namespace {
const ::any360::host::rexglue::xdk::D3dTextureBuild kD3dTextureBuild = {
    &CRACKDOWN_GUEST_FUNC(823818E0), nullptr, &CRACKDOWN_GUEST_FUNC(82380BC0), &CRACKDOWN_GUEST_FUNC(82380C78),
    &CRACKDOWN_GUEST_FUNC(826AE3C0),
    0x826AEC58u, 304u, 0x820E9D88u, 144u,
    0x826AEC94u, 0x826AED08u, 0x826AED40u, 0x826AECE8u,
    {0x826AED20u, 0x826AED28u}, {0x826AED58u, 0x826AED60u},
    0x00000000u, 0x00000000u, 0u};
}  // namespace
CRACKDOWN_BIND_ANY360_WITH(826AEC58, D3dCreateTexture, &kD3dTextureBuild)
// IDirect3DQuery9::GetData (xdk::d3d_state::QueryGetData) with crackdown_d3d_query_get_data, its own code otherwise.
CRACKDOWN_BIND(826C0D38, D3dQueryGetData)
// The render and sampler state fields (any360::xdk::d3d_fields).
CRACKDOWN_BIND_ANY360(826B0E90, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kPrimitiveResetEnable>>)
CRACKDOWN_BIND_ANY360(826AF8E8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kFillMode>>)
CRACKDOWN_BIND_ANY360(826B0530, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kMultiSampleAntiAlias>>)
CRACKDOWN_BIND_ANY360(826B0EB0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetPrimitiveResetEnable>>)
CRACKDOWN_BIND_ANY360(826AF908, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetFillMode>>)
CRACKDOWN_BIND_ANY360(826B0550, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>>)
CRACKDOWN_BIND_ANY360(826B0EC0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kPrimitiveResetIndex>>)
CRACKDOWN_BIND_ANY360(826B0EE0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetPrimitiveResetIndex>>)
CRACKDOWN_BIND_ANY360(826B0048, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kZFunc>>)
CRACKDOWN_BIND_ANY360(826B00C0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kTwoSidedStencilMode>>)
CRACKDOWN_BIND_ANY360(826B00F8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kStencilFunc>>)
CRACKDOWN_BIND_ANY360(826B0128, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kStencilFail>>)
CRACKDOWN_BIND_ANY360(826B0198, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kStencilPass>>)
CRACKDOWN_BIND_ANY360(826B0160, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kStencilZFail>>)
CRACKDOWN_BIND_ANY360(826B01C8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilFunc>>)
CRACKDOWN_BIND_ANY360(826B01F8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilFail>>)
CRACKDOWN_BIND_ANY360(826B0268, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilPass>>)
CRACKDOWN_BIND_ANY360(826B0230, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilZFail>>)
CRACKDOWN_BIND_ANY360(826B0070, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetZFunc>>)
CRACKDOWN_BIND_ANY360(826B00E8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetTwoSidedStencilMode>>)
CRACKDOWN_BIND_ANY360(826B0118, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetStencilFunc>>)
CRACKDOWN_BIND_ANY360(826B0150, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetStencilFail>>)
CRACKDOWN_BIND_ANY360(826B01B8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetStencilPass>>)
CRACKDOWN_BIND_ANY360(826B0188, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetStencilZFail>>)
CRACKDOWN_BIND_ANY360(826B01E8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetCcwStencilFunc>>)
CRACKDOWN_BIND_ANY360(826B0220, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetCcwStencilFail>>)
CRACKDOWN_BIND_ANY360(826B0288, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetCcwStencilPass>>)
CRACKDOWN_BIND_ANY360(826B0258, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetCcwStencilZFail>>)
CRACKDOWN_BIND_ANY360(826B0EE8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kAlphaToMaskEnable>>)
CRACKDOWN_BIND_ANY360(826B0F18, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kAlphaToMaskOffsets>>)
CRACKDOWN_BIND_ANY360(826B0F08, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetAlphaToMaskEnable>>)
CRACKDOWN_BIND_ANY360(826B10A0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kHiZControlBit3>>)
CRACKDOWN_BIND_ANY360(826B10D0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kHiZControlBit2>>)
CRACKDOWN_BIND_ANY360(826B1100, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kHiZControlBit5>>)
CRACKDOWN_BIND_ANY360(826B1130, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kHiZControlByte1>>)
CRACKDOWN_BIND_ANY360(826B10C0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetHiZControlBit3>>)
CRACKDOWN_BIND_ANY360(826B10F0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetHiZControlBit2>>)
CRACKDOWN_BIND_ANY360(826B1120, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetHiZControlBit5>>)
CRACKDOWN_BIND_ANY360(826B0298, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kStencilRef>>)
CRACKDOWN_BIND_ANY360(826B02B8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kStencilMask>>)
CRACKDOWN_BIND_ANY360(826B02D8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kStencilWriteMask>>)
CRACKDOWN_BIND_ANY360(826B02F8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilRef>>)
CRACKDOWN_BIND_ANY360(826B0318, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilMask>>)
CRACKDOWN_BIND_ANY360(826B0338, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilWriteMask>>)
CRACKDOWN_BIND_ANY360(826B0010, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetZEnable>>)
CRACKDOWN_BIND_ANY360(826B00B8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetStencilEnable>>)
CRACKDOWN_BIND_ANY360(826B03B8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetScissorTestEnable>>)
CRACKDOWN_BIND_ANY360(826B05B8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetColorWriteEnable>>)
CRACKDOWN_BIND_ANY360(826B05F8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetColorWriteEnable1>>)
CRACKDOWN_BIND_ANY360(826B0638, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetColorWriteEnable2>>)
CRACKDOWN_BIND_ANY360(826B0678, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetColorWriteEnable3>>)
CRACKDOWN_BIND_ANY360(826B0B98, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable>>)
CRACKDOWN_BIND_ANY360(826B0C48, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable1>>)
CRACKDOWN_BIND_ANY360(826B0CF8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable2>>)
CRACKDOWN_BIND_ANY360(826B0DA8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable3>>)
CRACKDOWN_BIND_ANY360(826AFA60, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetBlendOp>>)
CRACKDOWN_BIND_ANY360(826AFBF0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetBlendOpAlpha>>)
CRACKDOWN_BIND_ANY360(826B18B0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kAddressU>>)
CRACKDOWN_BIND_ANY360(826B1900, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kAddressV>>)
CRACKDOWN_BIND_ANY360(826B1950, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kAddressW>>)
CRACKDOWN_BIND_ANY360(826B1490, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kMipFilter>>)
CRACKDOWN_BIND_ANY360(826B19F8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kHGradientExpAdjust>>)
CRACKDOWN_BIND_ANY360(826B1A50, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kVGradientExpAdjust>>)
CRACKDOWN_BIND_ANY360(826B1AA8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kForceBorderWToMax>>)
CRACKDOWN_BIND_ANY360(826B19A0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kTrilinearThreshold>>)
CRACKDOWN_BIND_ANY360(826B1840, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kBorderColor>>)
CRACKDOWN_BIND_ANY360(826B18E8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetAddressU>>)
CRACKDOWN_BIND_ANY360(826B1938, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetAddressV>>)
CRACKDOWN_BIND_ANY360(826B1988, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetAddressW>>)
CRACKDOWN_BIND_ANY360(826B14D0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetMipFilter>>)
CRACKDOWN_BIND_ANY360(826B1890, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetBorderColor>>)
CRACKDOWN_BIND_ANY360(826B15E8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetMaxAnisotropy>>)
CRACKDOWN_BIND_ANY360(826B17B0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetMaxMipLevel>>)
CRACKDOWN_BIND_ANY360(826B07A0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap0>>)
CRACKDOWN_BIND_ANY360(826B07C0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap1>>)
CRACKDOWN_BIND_ANY360(826B07E8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap2>>)
CRACKDOWN_BIND_ANY360(826B0810, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap3>>)
CRACKDOWN_BIND_ANY360(826B0838, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap4>>)
CRACKDOWN_BIND_ANY360(826B0860, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap5>>)
CRACKDOWN_BIND_ANY360(826B0888, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap6>>)
CRACKDOWN_BIND_ANY360(826B08B0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap7>>)
CRACKDOWN_BIND_ANY360(826B08D0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap8>>)
CRACKDOWN_BIND_ANY360(826B08F0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap9>>)
CRACKDOWN_BIND_ANY360(826B0918, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap10>>)
CRACKDOWN_BIND_ANY360(826B0940, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap11>>)
CRACKDOWN_BIND_ANY360(826B0968, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap12>>)
CRACKDOWN_BIND_ANY360(826B0990, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap13>>)
CRACKDOWN_BIND_ANY360(826B09B8, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap14>>)
CRACKDOWN_BIND_ANY360(826B09E0, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kWrap15>>)
CRACKDOWN_BIND_ANY360(826B0A10, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetWrap1>>)
CRACKDOWN_BIND_ANY360(826B0A20, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetWrap2>>)
CRACKDOWN_BIND_ANY360(826B0A30, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetWrap3>>)
CRACKDOWN_BIND_ANY360(826B0A50, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetWrap5>>)
CRACKDOWN_BIND_ANY360(826B0A70, D3dState<d3d_state::Field<any360::xdk::d3d_fields::kGetWrap7>>)
// The CPU lock of a resource (its fence, the cache flush of its pages or the device's pending range, its lines).
CRACKDOWN_BIND_D3D(826AC8F0, ResourceLockOrOriginal)
// The kick's submit: the segment to the command processor directly, not through the ring (D6).
CRACKDOWN_BIND_D3D(826BAD58, RingSubmitOrOriginal)
// The kick's segments: closed (its end packets, its submit or chaining), the next one opened (D6).
CRACKDOWN_BIND_D3D(826BB1A0, SegmentCloseOrOriginal)
CRACKDOWN_BIND_D3D(826BB0C0, SegmentEndOrOriginal)
CRACKDOWN_BIND_D3D(826BB348, SegmentSubmitOrOriginal)
CRACKDOWN_BIND_D3D(826BA5C8, ChainSegmentOrOriginal)
// The tiled recording: its lists opened and closed, each tile's bin select handed to the command processor (D6).
CRACKDOWN_BIND_D3D(826CE1C8, BeginTiledRecordingOrOriginal)
CRACKDOWN_BIND_D3D(826CE360, EndTiledRecordingOrOriginal)
CRACKDOWN_BIND_D3D(826CD7D8, TileSelectOrOriginal)
// The DPC's tile ops interpreter: each recorded segment submitted once a tile (D6).
CRACKDOWN_BIND_D3D(826CDAF8, TileOpsOrOriginal)
CRACKDOWN_BIND(82A59450, XAudioFill256)
CRACKDOWN_BIND(82A59318, XAudioFill512)
CRACKDOWN_BIND(82A594B8, XAudioFill1024)
CRACKDOWN_BIND(82A593E8, XAudioFill2048)
CRACKDOWN_BIND(82A59520, XAudioFill4096)
// zlib 1.1.4's inflate_fast: the PNG loader's copy (libpng 1.0.5). D3DX's copy (0x8281BE00, the same instructions)
// is not bound: no run has called it.
CRACKDOWN_BIND(82A88378, ZlibInflateFast)
// libpng 1.0.5's png_read_filter_row (the PNG loader's copy). D3DX's (0x8280F5C8): not bound (no run checked it).
CRACKDOWN_BIND(82A7F5D0, PngReadFilterRow)
CRACKDOWN_BIND(824EC668, EntityDestroyed)
CRACKDOWN_BIND(826A7698, FrameLoop)
CRACKDOWN_BIND(826A6B50, SimulationUpdate)
CRACKDOWN_BIND_REPLACEMENT(8254C568, FrameDelta)
CRACKDOWN_BIND(82324938, TimingUpdate)
CRACKDOWN_BIND(823263D8, FrameTimer)
CRACKDOWN_BIND(826B1150, PresentInterval)
CRACKDOWN_BIND(826BC568, SwapPacket)
CRACKDOWN_BIND(826BC3D0, SwapCallback)
CRACKDOWN_BIND(826BB4F0, GpuFence)
CRACKDOWN_BIND(826BBEE0, GpuPoll)
CRACKDOWN_BIND(82678768, MenuPopupOpen)
CRACKDOWN_BIND(826587F8, MenuPopupYes)
CRACKDOWN_BIND(826586B0, MenuPopupNo)
CRACKDOWN_BIND(82658560, MenuPopupDestroyed)
CRACKDOWN_BIND(82381F28, MenuStringById)
CRACKDOWN_BIND(82677CB8, MenuBlockDestroyed)
CRACKDOWN_BIND(824FD840, AimUpdate)
CRACKDOWN_BIND(82287130, CameraUpdate)
CRACKDOWN_BIND(826A8940, EngineMovie)
CRACKDOWN_BIND(82624A30, PlayVideo)
CRACKDOWN_BIND(82653FC0, SequenceFrame)
CRACKDOWN_BIND(823819A0, ApplyLanguage)
CRACKDOWN_BIND(824A1708, VehicleAction)

CRACKDOWN_BIND(824EFD98, OrbConstructed)
CRACKDOWN_BIND(824EFE68, OrbDestroyed)
CRACKDOWN_BIND(826400D8, OrbMapViewConstructed)
CRACKDOWN_BIND(82640A50, OrbMapViewDestroyed)
CRACKDOWN_BIND(82627528, OrbFrontendScreenConstructed)
CRACKDOWN_BIND(82627640, OrbFrontendScreenDestroyed)
CRACKDOWN_BIND(823E9490, OrbListDescriptorShown)
CRACKDOWN_BIND(823E96F8, OrbListDescriptorPosition)
CRACKDOWN_BIND(823E9C30, OrbMinimapProjection)

CRACKDOWN_BIND(826B9FF8, D3dDrawIndexedVertices)
CRACKDOWN_BIND(826B9C08, D3dDrawVertices)
CRACKDOWN_BIND(826B91E0, D3dBeginVertices)
CRACKDOWN_BIND(826B96D0, D3dBeginIndexedVertices)
CRACKDOWN_BIND(826C04A0, D3dClear)
CRACKDOWN_BIND(826BE578, D3dResolve)
CRACKDOWN_BIND(826B3C48, D3dSetShaderGprAllocation)
CRACKDOWN_BIND(826C3750, D3dRunCommandBuffer)
CRACKDOWN_BIND(82326728, SceneTargetsCreate)
CRACKDOWN_BIND(825A76E0, PostProcessConstructed)
CRACKDOWN_BIND(826AED90, D3dCreateRenderTarget)
CRACKDOWN_BIND(826BD488, D3dBeginTiling)

CRACKDOWN_BIND(826BDA38, D3dEndTiling)
CRACKDOWN_BIND(826BD300, D3dSetPredication)
CRACKDOWN_BIND(826C3D90, CommandBufferFixup)
CRACKDOWN_BIND(826C6A50, D3dBindShaderLiterals)
CRACKDOWN_BIND(826BB408, D3dRingSegmentSwitch)
CRACKDOWN_BIND(823B4F20, RenderObjects)
CRACKDOWN_BIND(823BA308, RenderObjects)
CRACKDOWN_BIND(8240A0B8, RenderHud)
CRACKDOWN_BIND(824099B8, RenderHud)
CRACKDOWN_BIND(8270D160, RenderHud)

// The scene's render passes, called in this order by the scene bracket sub_82326A90 (HLE_RENDERER_PLAN.md).
CRACKDOWN_BIND(8251FA20, RenderPass1)
CRACKDOWN_BIND(825D3910, RenderPass2)
CRACKDOWN_BIND(825DBD98, RenderPass3)
CRACKDOWN_BIND(825DC790, RenderPass4)
CRACKDOWN_BIND(825C80D0, RenderPass5)
CRACKDOWN_BIND(825A9C20, RenderPass6)
CRACKDOWN_BIND(825A9CF0, RenderPass7)
CRACKDOWN_BIND(825A9E80, RenderPass8)
CRACKDOWN_BIND(825A8C90, RenderPass9)
CRACKDOWN_BIND(825D8258, RenderPass10)
CRACKDOWN_BIND(825B4718, RenderPass11)
CRACKDOWN_BIND(825AD5F0, RenderPass12)
CRACKDOWN_BIND(82568DE0, RenderPass13)
CRACKDOWN_BIND(825D1EC0, RenderPass14)
CRACKDOWN_BIND(825A9490, RenderPass15)
CRACKDOWN_BIND(825A8AA0, RenderPass16)
CRACKDOWN_BIND(825CB478, RenderPass17)
CRACKDOWN_BIND(82351F60, RenderPass18)
CRACKDOWN_BIND(825E12F8, RenderPass19)
CRACKDOWN_BIND(825AA490, RenderPass20)
CRACKDOWN_BIND(825B7930, RenderPass21)
CRACKDOWN_BIND(825BA9F8, RenderPass22)
CRACKDOWN_BIND(825B5728, RenderPass23)
CRACKDOWN_BIND(825B1950, RenderPass24)
CRACKDOWN_BIND(825A9A80, RenderPass25)

// The title's entry point is named xstart, not sub_<address>.
REX_EXTERN(CRACKDOWN_GUEST_JOIN(__imp__, xstart));
REX_HOOK_RAW(xstart) { crackdown::hooks::TitleEntry(ctx, base, CRACKDOWN_GUEST_JOIN(__imp__, xstart)); }

CRACKDOWN_GUEST_CALL(8232EA18)
CRACKDOWN_GUEST_CALL(826544E0)

namespace {
const crackdown::hooks::GuestCalls kCalls = {
    CRACKDOWN_GUEST_ORIGINAL(8232EA18),
    CRACKDOWN_GUEST_ORIGINAL(826544E0),
};
}  // namespace

const crackdown::GuestImage crackdown::guests::kBase = {
    crackdown::content::GuestBuild::kBase,
    "base game",
    &PPCImageConfig,
    &kCalls,
};

// Native translations (src/decomp, Any360 stage 2): each replaces the recompiled function outright; decomp_io_tests
// proves it equal to the original on random inputs.
CRACKDOWN_BIND_REPLACEMENT(8213BC38, decomp::Sub_8213BC38)
CRACKDOWN_BIND_REPLACEMENT(82144D80, decomp::Sub_82144D80)
CRACKDOWN_BIND_REPLACEMENT(8216F470, decomp::Sub_8216F470)
CRACKDOWN_BIND_REPLACEMENT(821CAA40, decomp::Sub_821CAA40)
CRACKDOWN_BIND_REPLACEMENT(821E72D0, decomp::Sub_821E72D0)
CRACKDOWN_BIND_REPLACEMENT(821E8E90, decomp::Sub_821E8E90)
CRACKDOWN_BIND_REPLACEMENT(822B7408, decomp::Sub_822B7408)
CRACKDOWN_BIND_REPLACEMENT(823E9BD0, decomp::Sub_823E9BD0)
CRACKDOWN_BIND_REPLACEMENT(82794868, decomp::Sub_82794868)
CRACKDOWN_BIND_REPLACEMENT(8294AA18, decomp::Sub_8294AA18)
CRACKDOWN_BIND_REPLACEMENT(82981388, decomp::Sub_82981388)
CRACKDOWN_BIND_REPLACEMENT(82A94078, decomp::Sub_82A94078)
CRACKDOWN_BIND_REPLACEMENT(82B47D50, decomp::Sub_82B47D50)
CRACKDOWN_BIND_REPLACEMENT(82340008, decomp::Sub_82340008)
CRACKDOWN_BIND_REPLACEMENT(823925C0, decomp::Sub_823925C0)
CRACKDOWN_BIND_REPLACEMENT(823B7838, decomp::Sub_823B7838)
CRACKDOWN_BIND_REPLACEMENT(82463160, decomp::Sub_82463160)
CRACKDOWN_BIND_REPLACEMENT(8246DAE0, decomp::Sub_8246DAE0)
CRACKDOWN_BIND_REPLACEMENT(824ABED0, decomp::Sub_824ABED0)
CRACKDOWN_BIND_REPLACEMENT(824DA608, decomp::Sub_824DA608)
CRACKDOWN_BIND_REPLACEMENT(825FF080, decomp::Sub_825FF080)
CRACKDOWN_BIND_REPLACEMENT(8272F260, decomp::Sub_8272F260)
CRACKDOWN_BIND_REPLACEMENT(82944E58, decomp::Sub_82944E58)
CRACKDOWN_BIND_REPLACEMENT(82A95780, decomp::Sub_82A95780)
CRACKDOWN_BIND_REPLACEMENT(8213F180, decomp::Sub_8213F180)
CRACKDOWN_BIND_REPLACEMENT(821BFCC0, decomp::Sub_821BFCC0)
CRACKDOWN_BIND_REPLACEMENT(821F58D0, decomp::Sub_821F58D0)
CRACKDOWN_BIND_REPLACEMENT(82258550, decomp::Sub_82258550)
CRACKDOWN_BIND_REPLACEMENT(82270B80, decomp::Sub_82270B80)
CRACKDOWN_BIND_REPLACEMENT(822EBBB0, decomp::Sub_822EBBB0)
CRACKDOWN_BIND_REPLACEMENT(82311448, decomp::Sub_82311448)
CRACKDOWN_BIND_REPLACEMENT(82326300, decomp::Sub_82326300)
CRACKDOWN_BIND_REPLACEMENT(82369348, decomp::Sub_82369348)
CRACKDOWN_BIND_REPLACEMENT(824879B8, decomp::Sub_824879B8)
CRACKDOWN_BIND_REPLACEMENT(824888C8, decomp::Sub_824888C8)
CRACKDOWN_BIND_REPLACEMENT(825065E0, decomp::Sub_825065E0)
CRACKDOWN_BIND_REPLACEMENT(8253C118, decomp::Sub_8253C118)
CRACKDOWN_BIND_REPLACEMENT(8265CDC8, decomp::Sub_8265CDC8)
CRACKDOWN_BIND_REPLACEMENT(8269B3C8, decomp::Sub_8269B3C8)
CRACKDOWN_BIND_REPLACEMENT(8273B2F8, decomp::Sub_8273B2F8)
CRACKDOWN_BIND_REPLACEMENT(82793BB8, decomp::Sub_82793BB8)
CRACKDOWN_BIND_REPLACEMENT(8281BDD0, decomp::Sub_8281BDD0)
CRACKDOWN_BIND_REPLACEMENT(828D2700, decomp::Sub_828D2700)
CRACKDOWN_BIND_REPLACEMENT(82993038, decomp::Sub_82993038)
CRACKDOWN_BIND_REPLACEMENT(829F1AD8, decomp::Sub_829F1AD8)
CRACKDOWN_BIND_REPLACEMENT(82A85C38, decomp::Sub_82A85C38)
CRACKDOWN_BIND_REPLACEMENT(82A89BE0, decomp::Sub_82A89BE0)
CRACKDOWN_BIND_REPLACEMENT(82B1F4A8, decomp::Sub_82B1F4A8)
CRACKDOWN_BIND_REPLACEMENT(82B1F4D0, decomp::Sub_82B1F4D0)
CRACKDOWN_BIND_REPLACEMENT(821681D0, decomp::Sub_821681D0)
CRACKDOWN_BIND_REPLACEMENT(821C5D38, decomp::Sub_821C5D38)
CRACKDOWN_BIND_REPLACEMENT(821C5D70, decomp::Sub_821C5D70)
CRACKDOWN_BIND_REPLACEMENT(82202068, decomp::Sub_82202068)
CRACKDOWN_BIND_REPLACEMENT(822ECBC0, decomp::Sub_822ECBC0)
CRACKDOWN_BIND_REPLACEMENT(822FE9F0, decomp::Sub_822FE9F0)
CRACKDOWN_BIND_REPLACEMENT(82305158, decomp::Sub_82305158)
CRACKDOWN_BIND_REPLACEMENT(8230EE50, decomp::Sub_8230EE50)
CRACKDOWN_BIND_REPLACEMENT(82315E00, decomp::Sub_82315E00)
CRACKDOWN_BIND_REPLACEMENT(824748B0, decomp::Sub_824748B0)
CRACKDOWN_BIND_REPLACEMENT(82474CA8, decomp::Sub_82474CA8)
CRACKDOWN_BIND_REPLACEMENT(8258AEA8, decomp::Sub_8258AEA8)
CRACKDOWN_BIND_REPLACEMENT(825BFA18, decomp::Sub_825BFA18)
CRACKDOWN_BIND_REPLACEMENT(8261BCF8, decomp::Sub_8261BCF8)
CRACKDOWN_BIND_REPLACEMENT(8264FAA0, decomp::Sub_8264FAA0)
CRACKDOWN_BIND_REPLACEMENT(82793ED8, decomp::Sub_82793ED8)
CRACKDOWN_BIND_REPLACEMENT(827F4660, decomp::Sub_827F4660)
CRACKDOWN_BIND_REPLACEMENT(82832F88, decomp::Sub_82832F88)
CRACKDOWN_BIND_REPLACEMENT(8287A968, decomp::Sub_8287A968)
CRACKDOWN_BIND_REPLACEMENT(8293D600, decomp::Sub_8293D600)
CRACKDOWN_BIND_REPLACEMENT(829518F0, decomp::Sub_829518F0)
CRACKDOWN_BIND_REPLACEMENT(82AC4470, decomp::Sub_82AC4470)
CRACKDOWN_BIND_REPLACEMENT(82AEDC80, decomp::Sub_82AEDC80)
CRACKDOWN_BIND_REPLACEMENT(82B0FDA8, decomp::Sub_82B0FDA8)
CRACKDOWN_BIND_REPLACEMENT(82B0FE18, decomp::Sub_82B0FE18)
CRACKDOWN_BIND_REPLACEMENT(8216F4E8, decomp::Sub_8216F4E8)
CRACKDOWN_BIND_REPLACEMENT(821F3320, decomp::Sub_821F3320)
CRACKDOWN_BIND_REPLACEMENT(821F39B0, decomp::Sub_821F39B0)
CRACKDOWN_BIND_REPLACEMENT(82284F58, decomp::Sub_82284F58)
CRACKDOWN_BIND_REPLACEMENT(822EB240, decomp::Sub_822EB240)
CRACKDOWN_BIND_REPLACEMENT(822FB238, decomp::Sub_822FB238)
CRACKDOWN_BIND_REPLACEMENT(8230A578, decomp::Sub_8230A578)
CRACKDOWN_BIND_REPLACEMENT(82315CE0, decomp::Sub_82315CE0)
CRACKDOWN_BIND_REPLACEMENT(823FA9A8, decomp::Sub_823FA9A8)
CRACKDOWN_BIND_REPLACEMENT(82473790, decomp::Sub_82473790)
CRACKDOWN_BIND_REPLACEMENT(82479668, decomp::Sub_82479668)
CRACKDOWN_BIND_REPLACEMENT(825D3808, decomp::Sub_825D3808)
CRACKDOWN_BIND_REPLACEMENT(825F6CC8, decomp::Sub_825F6CC8)
CRACKDOWN_BIND_REPLACEMENT(82626BE8, decomp::Sub_82626BE8)
CRACKDOWN_BIND_REPLACEMENT(82694200, decomp::Sub_82694200)
CRACKDOWN_BIND_REPLACEMENT(827944D8, decomp::Sub_827944D8)
CRACKDOWN_BIND_REPLACEMENT(82794510, decomp::Sub_82794510)
CRACKDOWN_BIND_REPLACEMENT(8281B120, decomp::Sub_8281B120)
CRACKDOWN_BIND_REPLACEMENT(828FEE28, decomp::Sub_828FEE28)
CRACKDOWN_BIND_REPLACEMENT(82953330, decomp::Sub_82953330)
CRACKDOWN_BIND_REPLACEMENT(829EBFF8, decomp::Sub_829EBFF8)
CRACKDOWN_BIND_REPLACEMENT(82A3F0A0, decomp::Sub_82A3F0A0)
CRACKDOWN_BIND_REPLACEMENT(82A792E0, decomp::Sub_82A792E0)
CRACKDOWN_BIND_REPLACEMENT(82B37038, decomp::Sub_82B37038)
CRACKDOWN_BIND_REPLACEMENT(82B37118, decomp::Sub_82B37118)
CRACKDOWN_BIND_REPLACEMENT(8213E3C8, decomp::Sub_8213E3C8)
CRACKDOWN_BIND_REPLACEMENT(82185E40, decomp::Sub_82185E40)
CRACKDOWN_BIND_REPLACEMENT(8218DC98, decomp::Sub_8218DC98)
CRACKDOWN_BIND_REPLACEMENT(82213798, decomp::Sub_82213798)
CRACKDOWN_BIND_REPLACEMENT(822E9A98, decomp::Sub_822E9A98)
CRACKDOWN_BIND_REPLACEMENT(822F9FA0, decomp::Sub_822F9FA0)
CRACKDOWN_BIND_REPLACEMENT(82303670, decomp::Sub_82303670)
CRACKDOWN_BIND_REPLACEMENT(823CA8F0, decomp::Sub_823CA8F0)
CRACKDOWN_BIND_REPLACEMENT(823CAA10, decomp::Sub_823CAA10)
CRACKDOWN_BIND_REPLACEMENT(8240B648, decomp::Sub_8240B648)
CRACKDOWN_BIND_REPLACEMENT(82476C50, decomp::Sub_82476C50)
CRACKDOWN_BIND_REPLACEMENT(82581ED0, decomp::Sub_82581ED0)
CRACKDOWN_BIND_REPLACEMENT(82597840, decomp::Sub_82597840)
CRACKDOWN_BIND_REPLACEMENT(826011F8, decomp::Sub_826011F8)
CRACKDOWN_BIND_REPLACEMENT(82652B30, decomp::Sub_82652B30)
CRACKDOWN_BIND_REPLACEMENT(82726F50, decomp::Sub_82726F50)
CRACKDOWN_BIND_REPLACEMENT(82726FC8, decomp::Sub_82726FC8)
CRACKDOWN_BIND_REPLACEMENT(82807698, decomp::Sub_82807698)
CRACKDOWN_BIND_REPLACEMENT(8284D670, decomp::Sub_8284D670)
CRACKDOWN_BIND_REPLACEMENT(8298FA58, decomp::Sub_8298FA58)
CRACKDOWN_BIND_REPLACEMENT(829F0F40, decomp::Sub_829F0F40)
CRACKDOWN_BIND_REPLACEMENT(82AB52F0, decomp::Sub_82AB52F0)
CRACKDOWN_BIND_REPLACEMENT(82AB5FD0, decomp::Sub_82AB5FD0)
CRACKDOWN_BIND_REPLACEMENT(82B48FE8, decomp::Sub_82B48FE8)
CRACKDOWN_BIND_REPLACEMENT(82B4A590, decomp::Sub_82B4A590)
CRACKDOWN_BIND_REPLACEMENT(821577C0, decomp::Sub_821577C0)
CRACKDOWN_BIND_REPLACEMENT(821584F8, decomp::Sub_821584F8)
CRACKDOWN_BIND_REPLACEMENT(82158588, decomp::Sub_82158588)
CRACKDOWN_BIND_REPLACEMENT(82271AD8, decomp::Sub_82271AD8)
CRACKDOWN_BIND_REPLACEMENT(822F9AD8, decomp::Sub_822F9AD8)
CRACKDOWN_BIND_REPLACEMENT(822FD2E8, decomp::Sub_822FD2E8)
CRACKDOWN_BIND_REPLACEMENT(8230E280, decomp::Sub_8230E280)
CRACKDOWN_BIND_REPLACEMENT(8232EFB0, decomp::Sub_8232EFB0)
CRACKDOWN_BIND_REPLACEMENT(823CD950, decomp::Sub_823CD950)
CRACKDOWN_BIND_REPLACEMENT(8240B7B8, decomp::Sub_8240B7B8)
CRACKDOWN_BIND_REPLACEMENT(82474CE0, decomp::Sub_82474CE0)
CRACKDOWN_BIND_REPLACEMENT(82477E88, decomp::Sub_82477E88)
CRACKDOWN_BIND_REPLACEMENT(8250ADE0, decomp::Sub_8250ADE0)
CRACKDOWN_BIND_REPLACEMENT(825111A8, decomp::Sub_825111A8)
CRACKDOWN_BIND_REPLACEMENT(826D5C28, decomp::Sub_826D5C28)
CRACKDOWN_BIND_REPLACEMENT(82730D90, decomp::Sub_82730D90)
CRACKDOWN_BIND_REPLACEMENT(827C7F08, decomp::Sub_827C7F08)
CRACKDOWN_BIND_REPLACEMENT(8283EEC8, decomp::Sub_8283EEC8)
CRACKDOWN_BIND_REPLACEMENT(82846518, decomp::Sub_82846518)
CRACKDOWN_BIND_REPLACEMENT(8297DEB0, decomp::Sub_8297DEB0)
CRACKDOWN_BIND_REPLACEMENT(8298D7B0, decomp::Sub_8298D7B0)
CRACKDOWN_BIND_REPLACEMENT(82A24A70, decomp::Sub_82A24A70)
CRACKDOWN_BIND_REPLACEMENT(82AB52B0, decomp::Sub_82AB52B0)
CRACKDOWN_BIND_REPLACEMENT(82B4A610, decomp::Sub_82B4A610)
CRACKDOWN_BIND_REPLACEMENT(82B4A7A0, decomp::Sub_82B4A7A0)
CRACKDOWN_BIND_REPLACEMENT(82157A18, decomp::Sub_82157A18)
CRACKDOWN_BIND_REPLACEMENT(821584B0, decomp::Sub_821584B0)
CRACKDOWN_BIND_REPLACEMENT(82158540, decomp::Sub_82158540)
CRACKDOWN_BIND_REPLACEMENT(82213708, decomp::Sub_82213708)
CRACKDOWN_BIND_REPLACEMENT(822137E0, decomp::Sub_822137E0)
CRACKDOWN_BIND_REPLACEMENT(822FC1A8, decomp::Sub_822FC1A8)
CRACKDOWN_BIND_REPLACEMENT(82314E50, decomp::Sub_82314E50)
CRACKDOWN_BIND_REPLACEMENT(82316328, decomp::Sub_82316328)
CRACKDOWN_BIND_REPLACEMENT(823D19A8, decomp::Sub_823D19A8)
CRACKDOWN_BIND_REPLACEMENT(8240B8D0, decomp::Sub_8240B8D0)
CRACKDOWN_BIND_REPLACEMENT(82474118, decomp::Sub_82474118)
CRACKDOWN_BIND_REPLACEMENT(824C55E8, decomp::Sub_824C55E8)
CRACKDOWN_BIND_REPLACEMENT(82581CF8, decomp::Sub_82581CF8)
CRACKDOWN_BIND_REPLACEMENT(8259FD50, decomp::Sub_8259FD50)
CRACKDOWN_BIND_REPLACEMENT(825FBDB8, decomp::Sub_825FBDB8)
CRACKDOWN_BIND_REPLACEMENT(82740710, decomp::Sub_82740710)
CRACKDOWN_BIND_REPLACEMENT(82794E68, decomp::Sub_82794E68)
CRACKDOWN_BIND_REPLACEMENT(82832BF8, decomp::Sub_82832BF8)
CRACKDOWN_BIND_REPLACEMENT(8285E988, decomp::Sub_8285E988)
CRACKDOWN_BIND_REPLACEMENT(8294DDD0, decomp::Sub_8294DDD0)
CRACKDOWN_BIND_REPLACEMENT(829DC450, decomp::Sub_829DC450)
CRACKDOWN_BIND_REPLACEMENT(82A4BF98, decomp::Sub_82A4BF98)
CRACKDOWN_BIND_REPLACEMENT(82A97790, decomp::Sub_82A97790)
CRACKDOWN_BIND_REPLACEMENT(82B0FEC0, decomp::Sub_82B0FEC0)
CRACKDOWN_BIND_REPLACEMENT(82B52010, decomp::Sub_82B52010)
CRACKDOWN_BIND_REPLACEMENT(82140CE0, decomp::Sub_82140CE0)
CRACKDOWN_BIND_REPLACEMENT(8215A4A0, decomp::Sub_8215A4A0)
CRACKDOWN_BIND_REPLACEMENT(821AA050, decomp::Sub_821AA050)
CRACKDOWN_BIND_REPLACEMENT(822C5EC8, decomp::Sub_822C5EC8)
CRACKDOWN_BIND_REPLACEMENT(822DEFD0, decomp::Sub_822DEFD0)
CRACKDOWN_BIND_REPLACEMENT(822F0F08, decomp::Sub_822F0F08)
CRACKDOWN_BIND_REPLACEMENT(82307B70, decomp::Sub_82307B70)
CRACKDOWN_BIND_REPLACEMENT(82309F98, decomp::Sub_82309F98)
CRACKDOWN_BIND_REPLACEMENT(8232AD98, decomp::Sub_8232AD98)
CRACKDOWN_BIND_REPLACEMENT(8240BC48, decomp::Sub_8240BC48)
CRACKDOWN_BIND_REPLACEMENT(82475DD0, decomp::Sub_82475DD0)
CRACKDOWN_BIND_REPLACEMENT(824DE458, decomp::Sub_824DE458)
CRACKDOWN_BIND_REPLACEMENT(82555B38, decomp::Sub_82555B38)
CRACKDOWN_BIND_REPLACEMENT(82581E18, decomp::Sub_82581E18)
CRACKDOWN_BIND_REPLACEMENT(825A7068, decomp::Sub_825A7068)
CRACKDOWN_BIND_REPLACEMENT(8273CC98, decomp::Sub_8273CC98)
CRACKDOWN_BIND_REPLACEMENT(82794140, decomp::Sub_82794140)
CRACKDOWN_BIND_REPLACEMENT(82845E00, decomp::Sub_82845E00)
CRACKDOWN_BIND_REPLACEMENT(8287CCF0, decomp::Sub_8287CCF0)
CRACKDOWN_BIND_REPLACEMENT(8292D4B0, decomp::Sub_8292D4B0)
CRACKDOWN_BIND_REPLACEMENT(8298A828, decomp::Sub_8298A828)
CRACKDOWN_BIND_REPLACEMENT(82A45648, decomp::Sub_82A45648)
CRACKDOWN_BIND_REPLACEMENT(82A85FD0, decomp::Sub_82A85FD0)
CRACKDOWN_BIND_REPLACEMENT(82B0FF08, decomp::Sub_82B0FF08)
CRACKDOWN_BIND_REPLACEMENT(82B0FF58, decomp::Sub_82B0FF58)
CRACKDOWN_BIND_REPLACEMENT(82140C90, decomp::Sub_82140C90)
CRACKDOWN_BIND_REPLACEMENT(82199AA8, decomp::Sub_82199AA8)
CRACKDOWN_BIND_REPLACEMENT(821A9C00, decomp::Sub_821A9C00)
CRACKDOWN_BIND_REPLACEMENT(822979C8, decomp::Sub_822979C8)
CRACKDOWN_BIND_REPLACEMENT(823159A0, decomp::Sub_823159A0)
CRACKDOWN_BIND_REPLACEMENT(8232AD48, decomp::Sub_8232AD48)
CRACKDOWN_BIND_REPLACEMENT(823EA600, decomp::Sub_823EA600)
CRACKDOWN_BIND_REPLACEMENT(8240C038, decomp::Sub_8240C038)
CRACKDOWN_BIND_REPLACEMENT(8247A720, decomp::Sub_8247A720)
CRACKDOWN_BIND_REPLACEMENT(82481B08, decomp::Sub_82481B08)
CRACKDOWN_BIND_REPLACEMENT(8258C098, decomp::Sub_8258C098)
CRACKDOWN_BIND_REPLACEMENT(825DD2B0, decomp::Sub_825DD2B0)
CRACKDOWN_BIND_REPLACEMENT(825F1890, decomp::Sub_825F1890)
CRACKDOWN_BIND_REPLACEMENT(8272A530, decomp::Sub_8272A530)
CRACKDOWN_BIND_REPLACEMENT(82793DF8, decomp::Sub_82793DF8)
CRACKDOWN_BIND_REPLACEMENT(827C5CC8, decomp::Sub_827C5CC8)
CRACKDOWN_BIND_REPLACEMENT(828397B8, decomp::Sub_828397B8)
CRACKDOWN_BIND_REPLACEMENT(8284DBD8, decomp::Sub_8284DBD8)
CRACKDOWN_BIND_REPLACEMENT(8285B180, decomp::Sub_8285B180)
CRACKDOWN_BIND_REPLACEMENT(829EC830, decomp::Sub_829EC830)
CRACKDOWN_BIND_REPLACEMENT(829F1438, decomp::Sub_829F1438)
CRACKDOWN_BIND_REPLACEMENT(82AAAB88, decomp::Sub_82AAAB88)
CRACKDOWN_BIND_REPLACEMENT(82AED2C0, decomp::Sub_82AED2C0)
CRACKDOWN_BIND_REPLACEMENT(82B0FB40, decomp::Sub_82B0FB40)
CRACKDOWN_BIND_REPLACEMENT(82B22708, decomp::Sub_82B22708)
CRACKDOWN_BIND_REPLACEMENT(82150CF0, decomp::Sub_82150CF0)
CRACKDOWN_BIND_REPLACEMENT(821A17C8, decomp::Sub_821A17C8)
CRACKDOWN_BIND_REPLACEMENT(821BC260, decomp::Sub_821BC260)
CRACKDOWN_BIND_REPLACEMENT(82312AB8, decomp::Sub_82312AB8)
CRACKDOWN_BIND_REPLACEMENT(823137F8, decomp::Sub_823137F8)
CRACKDOWN_BIND_REPLACEMENT(82315270, decomp::Sub_82315270)
CRACKDOWN_BIND_REPLACEMENT(8240BAC8, decomp::Sub_8240BAC8)
CRACKDOWN_BIND_REPLACEMENT(82445008, decomp::Sub_82445008)
CRACKDOWN_BIND_REPLACEMENT(824A3BC8, decomp::Sub_824A3BC8)
CRACKDOWN_BIND_REPLACEMENT(82586538, decomp::Sub_82586538)
CRACKDOWN_BIND_REPLACEMENT(82587D30, decomp::Sub_82587D30)
CRACKDOWN_BIND_REPLACEMENT(825DD398, decomp::Sub_825DD398)
CRACKDOWN_BIND_REPLACEMENT(8272C558, decomp::Sub_8272C558)
CRACKDOWN_BIND_REPLACEMENT(82794F60, decomp::Sub_82794F60)
CRACKDOWN_BIND_REPLACEMENT(82795160, decomp::Sub_82795160)
CRACKDOWN_BIND_REPLACEMENT(82839CF0, decomp::Sub_82839CF0)
CRACKDOWN_BIND_REPLACEMENT(82844E88, decomp::Sub_82844E88)
CRACKDOWN_BIND_REPLACEMENT(828CDC28, decomp::Sub_828CDC28)
CRACKDOWN_BIND_REPLACEMENT(82957EE8, decomp::Sub_82957EE8)
CRACKDOWN_BIND_REPLACEMENT(829DCDC8, decomp::Sub_829DCDC8)
CRACKDOWN_BIND_REPLACEMENT(829EC030, decomp::Sub_829EC030)
CRACKDOWN_BIND_REPLACEMENT(82A4F8A8, decomp::Sub_82A4F8A8)
CRACKDOWN_BIND_REPLACEMENT(82A85E18, decomp::Sub_82A85E18)
CRACKDOWN_BIND_REPLACEMENT(82B47F28, decomp::Sub_82B47F28)
CRACKDOWN_BIND_REPLACEMENT(82B6F290, decomp::Sub_82B6F290)
CRACKDOWN_BIND_REPLACEMENT(82150C98, decomp::Sub_82150C98)
CRACKDOWN_BIND_REPLACEMENT(8218DF60, decomp::Sub_8218DF60)
CRACKDOWN_BIND_REPLACEMENT(8219A2C0, decomp::Sub_8219A2C0)
CRACKDOWN_BIND_REPLACEMENT(8219A318, decomp::Sub_8219A318)
CRACKDOWN_BIND_REPLACEMENT(82308DE8, decomp::Sub_82308DE8)
CRACKDOWN_BIND_REPLACEMENT(82315780, decomp::Sub_82315780)
CRACKDOWN_BIND_REPLACEMENT(823A41D8, decomp::Sub_823A41D8)
CRACKDOWN_BIND_REPLACEMENT(823A4248, decomp::Sub_823A4248)
CRACKDOWN_BIND_REPLACEMENT(8241BDB8, decomp::Sub_8241BDB8)
CRACKDOWN_BIND_REPLACEMENT(8241F868, decomp::Sub_8241F868)
CRACKDOWN_BIND_REPLACEMENT(824A05D0, decomp::Sub_824A05D0)
CRACKDOWN_BIND_REPLACEMENT(8250F0F0, decomp::Sub_8250F0F0)
CRACKDOWN_BIND_REPLACEMENT(8273C678, decomp::Sub_8273C678)
CRACKDOWN_BIND_REPLACEMENT(82794C58, decomp::Sub_82794C58)
CRACKDOWN_BIND_REPLACEMENT(82794FB8, decomp::Sub_82794FB8)
CRACKDOWN_BIND_REPLACEMENT(828C6468, decomp::Sub_828C6468)
CRACKDOWN_BIND_REPLACEMENT(82987A58, decomp::Sub_82987A58)
CRACKDOWN_BIND_REPLACEMENT(8298A330, decomp::Sub_8298A330)
CRACKDOWN_BIND_REPLACEMENT(8298C970, decomp::Sub_8298C970)
CRACKDOWN_BIND_REPLACEMENT(82A151E8, decomp::Sub_82A151E8)
CRACKDOWN_BIND_REPLACEMENT(82A95278, decomp::Sub_82A95278)
CRACKDOWN_BIND_REPLACEMENT(82AD8038, decomp::Sub_82AD8038)
CRACKDOWN_BIND_REPLACEMENT(82B11740, decomp::Sub_82B11740)
CRACKDOWN_BIND_REPLACEMENT(82B47DA0, decomp::Sub_82B47DA0)
CRACKDOWN_BIND_REPLACEMENT(82B47E60, decomp::Sub_82B47E60)
CRACKDOWN_BIND_REPLACEMENT(82157808, decomp::Sub_82157808)
CRACKDOWN_BIND_REPLACEMENT(82157A60, decomp::Sub_82157A60)
CRACKDOWN_BIND_REPLACEMENT(82172648, decomp::Sub_82172648)
CRACKDOWN_BIND_REPLACEMENT(8219D658, decomp::Sub_8219D658)
CRACKDOWN_BIND_REPLACEMENT(82302828, decomp::Sub_82302828)
CRACKDOWN_BIND_REPLACEMENT(82315B78, decomp::Sub_82315B78)
CRACKDOWN_BIND_REPLACEMENT(82326348, decomp::Sub_82326348)
CRACKDOWN_BIND_REPLACEMENT(82391118, decomp::Sub_82391118)
CRACKDOWN_BIND_REPLACEMENT(82462D98, decomp::Sub_82462D98)
CRACKDOWN_BIND_REPLACEMENT(82462E60, decomp::Sub_82462E60)
CRACKDOWN_BIND_REPLACEMENT(82471460, decomp::Sub_82471460)
CRACKDOWN_BIND_REPLACEMENT(8249E760, decomp::Sub_8249E760)
CRACKDOWN_BIND_REPLACEMENT(8270D108, decomp::Sub_8270D108)
CRACKDOWN_BIND_REPLACEMENT(8278EA38, decomp::Sub_8278EA38)
CRACKDOWN_BIND_REPLACEMENT(827945C0, decomp::Sub_827945C0)
CRACKDOWN_BIND_REPLACEMENT(82795010, decomp::Sub_82795010)
CRACKDOWN_BIND_REPLACEMENT(82988798, decomp::Sub_82988798)
CRACKDOWN_BIND_REPLACEMENT(8298F838, decomp::Sub_8298F838)
CRACKDOWN_BIND_REPLACEMENT(829A3680, decomp::Sub_829A3680)
CRACKDOWN_BIND_REPLACEMENT(82A27D10, decomp::Sub_82A27D10)
CRACKDOWN_BIND_REPLACEMENT(82A52168, decomp::Sub_82A52168)
CRACKDOWN_BIND_REPLACEMENT(82AB2FF0, decomp::Sub_82AB2FF0)
CRACKDOWN_BIND_REPLACEMENT(82B12560, decomp::Sub_82B12560)
CRACKDOWN_BIND_REPLACEMENT(82B12638, decomp::Sub_82B12638)
CRACKDOWN_BIND_REPLACEMENT(82B12710, decomp::Sub_82B12710)

// The D3D self-test (any360_d3d_selftest: Any360's docs/D3D.md): the D3D functions with a native replacement, run
// both ways on generated inputs at the first frame. The device's command buffer pointer is at +48 in this runtime.
#include "any360/host/d3d_cases.h"
ANY360_D3D_CASE(set_shader_constants, "set shader constants", CRACKDOWN_GUEST_ORIGINAL(826B2F68), SetShaderConstants);
ANY360_D3D_CASE(dirty_constants, "dirty constants", CRACKDOWN_GUEST_ORIGINAL(826C5EA0), DirtyUpload<48, false>);
ANY360_D3D_CASE(dirty_words, "dirty words", CRACKDOWN_GUEST_ORIGINAL(826C5B00), DirtyUpload<48, true>);
ANY360_D3D_CASE(dirty_constants_records, "dirty constants (records)", CRACKDOWN_GUEST_ORIGINAL(826C5EA0),
                DirtyUpload<48, false, true>);
ANY360_D3D_CASE(dirty_words_records, "dirty words (records)", CRACKDOWN_GUEST_ORIGINAL(826C5B00),
                DirtyUpload<48, true, true>);
namespace {
namespace xs = any360::host::rexglue::xdk::d3d_state;
namespace cs = any360::host::rexglue::d3d::state;
}  // namespace
ANY360_D3D_CASE(blend_color_source, "blend color source", CRACKDOWN_GUEST_ORIGINAL(826AFA70),
                State<xs::BlendField<D3dBlendField::kColorSource>, cs::Blend>);
ANY360_D3D_CASE(blend_color_operation, "blend color operation", CRACKDOWN_GUEST_ORIGINAL(826AF9E0),
                State<xs::BlendField<D3dBlendField::kColorOperation>, cs::Blend>);
ANY360_D3D_CASE(blend_color_destination, "blend color destination", CRACKDOWN_GUEST_ORIGINAL(826AFB00),
                State<xs::BlendField<D3dBlendField::kColorDestination>, cs::Blend>);
ANY360_D3D_CASE(blend_alpha_source, "blend alpha source", CRACKDOWN_GUEST_ORIGINAL(826AFC00),
                State<xs::BlendField<D3dBlendField::kAlphaSource>, cs::Blend>);
ANY360_D3D_CASE(blend_alpha_operation, "blend alpha operation", CRACKDOWN_GUEST_ORIGINAL(826AFB90),
                State<xs::BlendField<D3dBlendField::kAlphaOperation>, cs::Blend>);
ANY360_D3D_CASE(blend_alpha_destination, "blend alpha destination", CRACKDOWN_GUEST_ORIGINAL(826AFC70),
                State<xs::BlendField<D3dBlendField::kAlphaDestination>, cs::Blend>);
ANY360_D3D_CASE(blend_enable, "blend enable", CRACKDOWN_GUEST_ORIGINAL(826AF950), State<xs::BlendEnable, cs::Blend>);
ANY360_D3D_CASE(separate_alpha_blend, "separate alpha blend", CRACKDOWN_GUEST_ORIGINAL(826AFCE0),
                State<xs::SeparateAlphaBlend, cs::Blend>);
ANY360_D3D_CASE(vertex_bools, "vertex bool constants", CRACKDOWN_GUEST_ORIGINAL(826B3178),
                State<xs::BoolConstants<false>, cs::Constants<128, 4>>);
ANY360_D3D_CASE(pixel_bools, "pixel bool constants", CRACKDOWN_GUEST_ORIGINAL(826B31D8),
                State<xs::BoolConstants<true>, cs::Constants<128, 4>>);
ANY360_D3D_CASE(vertex_ints, "vertex int constants", CRACKDOWN_GUEST_ORIGINAL(826B3238),
                State<xs::IntConstants<false>, cs::Constants<16, 16>>);
ANY360_D3D_CASE(pixel_ints, "pixel int constants", CRACKDOWN_GUEST_ORIGINAL(826B3290),
                State<xs::IntConstants<true>, cs::Constants<16, 16>>);
ANY360_D3D_CASE(pixel_floats, "pixel float constants", CRACKDOWN_GUEST_ORIGINAL(826B3070),
                State<xs::PixelConstants, cs::PixelFloats>);
ANY360_D3D_CASE(set_texture, "SetTexture", CRACKDOWN_GUEST_ORIGINAL(826AF038), State<xs::SetTexture, cs::Texture>);
ANY360_D3D_CASE(viewport_enable, "ViewportEnable", CRACKDOWN_GUEST_ORIGINAL(826B0AA0), State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(depth_bias, "DepthBias", CRACKDOWN_GUEST_ORIGINAL(826B0488), State<xs::DepthBias, cs::DepthBias>);
ANY360_D3D_CASE(set_render_target, "SetRenderTarget", CRACKDOWN_GUEST_ORIGINAL(826B1EE0), State<xs::SetRenderTarget, cs::Surfaces<false>>);
ANY360_D3D_CASE(set_depth_stencil, "SetDepthStencilSurface", CRACKDOWN_GUEST_ORIGINAL(826B2218), State<xs::SetDepthStencilSurface, cs::Surfaces<true>>);
ANY360_D3D_CASE(cull_mode, "SetRenderState_CullMode", CRACKDOWN_GUEST_ORIGINAL(826AF8B8), State<xs::CullMode, cs::RenderStateFields>);
ANY360_D3D_CASE(alpha_test, "SetRenderState_AlphaTestEnable", CRACKDOWN_GUEST_ORIGINAL(826AF918), State<xs::AlphaTestEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(alpha_func, "SetRenderState_AlphaFunc", CRACKDOWN_GUEST_ORIGINAL(826AFDE0), State<xs::AlphaFunc, cs::RenderStateFields>);
ANY360_D3D_CASE(blend_factor, "SetRenderState_BlendFactor", CRACKDOWN_GUEST_ORIGINAL(826AFE10), State<xs::BlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(z_enable, "SetRenderState_ZEnable", CRACKDOWN_GUEST_ORIGINAL(826AFFD8), State<xs::ZEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(z_write, "SetRenderState_ZWriteEnable", CRACKDOWN_GUEST_ORIGINAL(826B0018), State<xs::ZWriteEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(clip_enable, "SetRenderState_ClipPlaneEnable", CRACKDOWN_GUEST_ORIGINAL(826B0358), State<xs::ClipPlaneEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(slope_bias, "SetRenderState_SlopeScaleDepthBias", CRACKDOWN_GUEST_ORIGINAL(826B03C0), State<xs::SlopeScaleDepthBias, cs::RenderStateFields>);
ANY360_D3D_CASE(set_indices, "SetIndices", CRACKDOWN_GUEST_ORIGINAL(826B3A98), State<xs::SetIndices, cs::RenderStateFields>);
ANY360_D3D_CASE(clip_plane, "SetClipPlane", CRACKDOWN_GUEST_ORIGINAL(826B2698), State<xs::SetClipPlane, cs::ClipPlane>);
ANY360_D3D_CASE(get_cull, "GetRenderState_CullMode", CRACKDOWN_GUEST_ORIGINAL(826AF8D8), State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kCullMode>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_alpha_test, "GetRenderState_AlphaTestEnable", CRACKDOWN_GUEST_ORIGINAL(826AF940), State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kAlphaTestEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_blend, "GetRenderState_BlendEnable", CRACKDOWN_GUEST_ORIGINAL(826AF9D0), State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kBlendEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_src_blend, "GetRenderState_SrcBlend", CRACKDOWN_GUEST_ORIGINAL(826AFAF0), State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kSrcBlend>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_dest_blend, "GetRenderState_DestBlend", CRACKDOWN_GUEST_ORIGINAL(826AFB80), State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kDestBlend>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_alpha_func, "GetRenderState_AlphaFunc", CRACKDOWN_GUEST_ORIGINAL(826AFE00), State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kAlphaFunc>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_z_write, "GetRenderState_ZWriteEnable", CRACKDOWN_GUEST_ORIGINAL(826B0038), State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kZWriteEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_blend_factor, "GetRenderState_BlendFactor", CRACKDOWN_GUEST_ORIGINAL(826AFEB0), State<xs::GetBlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(sampler_aniso, "SetSamplerState anisotropy", CRACKDOWN_GUEST_ORIGINAL(826B1580), State<xs::SamplerAnisotropy, cs::SamplerStates>);
ANY360_D3D_CASE(sampler_lod1, "SetSamplerState LOD flag 1", CRACKDOWN_GUEST_ORIGINAL(826B1270), State<xs::SamplerLodFlag<1>, cs::SamplerStates>);
ANY360_D3D_CASE(sampler_lod0, "SetSamplerState LOD flag 0", CRACKDOWN_GUEST_ORIGINAL(826B13F8), State<xs::SamplerLodFlag<0>, cs::SamplerStates>);
ANY360_D3D_CASE(window_scissor_pm4, "WindowScissorPackets (PM4)", CRACKDOWN_GUEST_ORIGINAL(826AF370), state::WindowScissor<false>);
ANY360_D3D_CASE(window_scissor_records, "WindowScissorPackets (records)", CRACKDOWN_GUEST_ORIGINAL(826AF370), state::WindowScissor<true>);
ANY360_D3D_CASE(apply_scissor, "ApplyScissor", CRACKDOWN_GUEST_ORIGINAL(826B1B60), State<xs::ApplyScissor, cs::Viewports<0>>);
ANY360_D3D_CASE(viewport_floats, "SetViewport (floats)", CRACKDOWN_GUEST_ORIGINAL(826AF650), State<xs::ViewportFloats, cs::Viewports<1>>);
ANY360_D3D_CASE(set_viewport, "SetViewport", CRACKDOWN_GUEST_ORIGINAL(826B1C60), State<xs::Viewport, cs::Viewports<2>>);
ANY360_D3D_CASE(viewport_of_surface, "Viewport of a surface", CRACKDOWN_GUEST_ORIGINAL(826AF2D8), State<xs::ViewportOfSurface, cs::Viewports<3>>);
ANY360_D3D_CASE(query_get_data, "Query GetData", CRACKDOWN_GUEST_ORIGINAL(826C0D38), State<xs::QueryGetData, cs::Queries>);
ANY360_D3D_TEXTURE_CASE(create_texture, "D3D CreateTexture", CRACKDOWN_GUEST_ORIGINAL(826AEC58), kD3dTextureBuild);
ANY360_D3D_CASE(resource_type, "D3DResource GetType", CRACKDOWN_GUEST_ORIGINAL(826ACDB0), State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(format_block, "Format block", CRACKDOWN_GUEST_ORIGINAL(826ACFE8), State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(draw_vertices_up, "DrawVerticesUP", CRACKDOWN_GUEST_ORIGINAL(826B9688), State<xs::DrawVerticesUp, cs::DrawUps>);
ANY360_D3D_CASE(texture_dimensions, "Texture dimensions", CRACKDOWN_GUEST_ORIGINAL(826AD598), State<xs::TextureDimensions, cs::TextureDimensionInputs>);
ANY360_D3D_CASE(texture_level_bytes, "Texture level bytes", CRACKDOWN_GUEST_ORIGINAL(826AD108), State<xs::TextureLevelBytes, cs::TextureLevelInputs>);
// The render and sampler state fields (any360::xdk::d3d_fields).
ANY360_D3D_CASE(field_826B0E90, "Field_SetRenderState_PrimitiveResetEnable", CRACKDOWN_GUEST_ORIGINAL(826B0E90), State<xs::Field<any360::xdk::d3d_fields::kPrimitiveResetEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kPrimitiveResetEnable>>);
ANY360_D3D_CASE(field_826AF8E8, "Field_SetRenderState_FillMode", CRACKDOWN_GUEST_ORIGINAL(826AF8E8), State<xs::Field<any360::xdk::d3d_fields::kFillMode>, cs::FieldInputs<any360::xdk::d3d_fields::kFillMode>>);
ANY360_D3D_CASE(field_826B0530, "Field_SetRenderState_MultiSampleAntiAlias", CRACKDOWN_GUEST_ORIGINAL(826B0530), State<xs::Field<any360::xdk::d3d_fields::kMultiSampleAntiAlias>, cs::FieldInputs<any360::xdk::d3d_fields::kMultiSampleAntiAlias>>);
ANY360_D3D_CASE(field_826B0EB0, "Field_GetRenderState_PrimitiveResetEnable", CRACKDOWN_GUEST_ORIGINAL(826B0EB0), State<xs::Field<any360::xdk::d3d_fields::kGetPrimitiveResetEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetPrimitiveResetEnable>>);
ANY360_D3D_CASE(field_826AF908, "Field_GetRenderState_FillMode", CRACKDOWN_GUEST_ORIGINAL(826AF908), State<xs::Field<any360::xdk::d3d_fields::kGetFillMode>, cs::FieldInputs<any360::xdk::d3d_fields::kGetFillMode>>);
ANY360_D3D_CASE(field_826B0550, "Field_GetRenderState_MultiSampleAntiAlias", CRACKDOWN_GUEST_ORIGINAL(826B0550), State<xs::Field<any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>, cs::FieldInputs<any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>>);
ANY360_D3D_CASE(field_826B0EC0, "Field_SetRenderState_PrimitiveResetIndex", CRACKDOWN_GUEST_ORIGINAL(826B0EC0), State<xs::Field<any360::xdk::d3d_fields::kPrimitiveResetIndex>, cs::FieldInputs<any360::xdk::d3d_fields::kPrimitiveResetIndex>>);
ANY360_D3D_CASE(field_826B0EE0, "Field_GetRenderState_PrimitiveResetIndex", CRACKDOWN_GUEST_ORIGINAL(826B0EE0), State<xs::Field<any360::xdk::d3d_fields::kGetPrimitiveResetIndex>, cs::FieldInputs<any360::xdk::d3d_fields::kGetPrimitiveResetIndex>>);
ANY360_D3D_CASE(field_826B0048, "Field_SetRenderState_ZFunc", CRACKDOWN_GUEST_ORIGINAL(826B0048), State<xs::Field<any360::xdk::d3d_fields::kZFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kZFunc>>);
ANY360_D3D_CASE(field_826B00C0, "Field_SetRenderState_TwoSidedStencilMode", CRACKDOWN_GUEST_ORIGINAL(826B00C0), State<xs::Field<any360::xdk::d3d_fields::kTwoSidedStencilMode>, cs::FieldInputs<any360::xdk::d3d_fields::kTwoSidedStencilMode>>);
ANY360_D3D_CASE(field_826B00F8, "Field_SetRenderState_StencilFunc", CRACKDOWN_GUEST_ORIGINAL(826B00F8), State<xs::Field<any360::xdk::d3d_fields::kStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilFunc>>);
ANY360_D3D_CASE(field_826B0128, "Field_SetRenderState_StencilFail", CRACKDOWN_GUEST_ORIGINAL(826B0128), State<xs::Field<any360::xdk::d3d_fields::kStencilFail>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilFail>>);
ANY360_D3D_CASE(field_826B0198, "Field_SetRenderState_StencilPass", CRACKDOWN_GUEST_ORIGINAL(826B0198), State<xs::Field<any360::xdk::d3d_fields::kStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilPass>>);
ANY360_D3D_CASE(field_826B0160, "Field_SetRenderState_StencilZFail", CRACKDOWN_GUEST_ORIGINAL(826B0160), State<xs::Field<any360::xdk::d3d_fields::kStencilZFail>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilZFail>>);
ANY360_D3D_CASE(field_826B01C8, "Field_SetRenderState_CCW_StencilFunc", CRACKDOWN_GUEST_ORIGINAL(826B01C8), State<xs::Field<any360::xdk::d3d_fields::kCcwStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilFunc>>);
ANY360_D3D_CASE(field_826B01F8, "Field_SetRenderState_CCW_StencilFail", CRACKDOWN_GUEST_ORIGINAL(826B01F8), State<xs::Field<any360::xdk::d3d_fields::kCcwStencilFail>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilFail>>);
ANY360_D3D_CASE(field_826B0268, "Field_SetRenderState_CCW_StencilPass", CRACKDOWN_GUEST_ORIGINAL(826B0268), State<xs::Field<any360::xdk::d3d_fields::kCcwStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilPass>>);
ANY360_D3D_CASE(field_826B0230, "Field_SetRenderState_CCW_StencilZFail", CRACKDOWN_GUEST_ORIGINAL(826B0230), State<xs::Field<any360::xdk::d3d_fields::kCcwStencilZFail>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilZFail>>);
ANY360_D3D_CASE(field_826B0070, "Field_GetRenderState_ZFunc", CRACKDOWN_GUEST_ORIGINAL(826B0070), State<xs::Field<any360::xdk::d3d_fields::kGetZFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kGetZFunc>>);
ANY360_D3D_CASE(field_826B00E8, "Field_GetRenderState_TwoSidedStencilMode", CRACKDOWN_GUEST_ORIGINAL(826B00E8), State<xs::Field<any360::xdk::d3d_fields::kGetTwoSidedStencilMode>, cs::FieldInputs<any360::xdk::d3d_fields::kGetTwoSidedStencilMode>>);
ANY360_D3D_CASE(field_826B0118, "Field_GetRenderState_StencilFunc", CRACKDOWN_GUEST_ORIGINAL(826B0118), State<xs::Field<any360::xdk::d3d_fields::kGetStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilFunc>>);
ANY360_D3D_CASE(field_826B0150, "Field_GetRenderState_StencilFail", CRACKDOWN_GUEST_ORIGINAL(826B0150), State<xs::Field<any360::xdk::d3d_fields::kGetStencilFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilFail>>);
ANY360_D3D_CASE(field_826B01B8, "Field_GetRenderState_StencilPass", CRACKDOWN_GUEST_ORIGINAL(826B01B8), State<xs::Field<any360::xdk::d3d_fields::kGetStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilPass>>);
ANY360_D3D_CASE(field_826B0188, "Field_GetRenderState_StencilZFail", CRACKDOWN_GUEST_ORIGINAL(826B0188), State<xs::Field<any360::xdk::d3d_fields::kGetStencilZFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilZFail>>);
ANY360_D3D_CASE(field_826B01E8, "Field_GetRenderState_CCW_StencilFunc", CRACKDOWN_GUEST_ORIGINAL(826B01E8), State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilFunc>>);
ANY360_D3D_CASE(field_826B0220, "Field_GetRenderState_CCW_StencilFail", CRACKDOWN_GUEST_ORIGINAL(826B0220), State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilFail>>);
ANY360_D3D_CASE(field_826B0288, "Field_GetRenderState_CCW_StencilPass", CRACKDOWN_GUEST_ORIGINAL(826B0288), State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilPass>>);
ANY360_D3D_CASE(field_826B0258, "Field_GetRenderState_CCW_StencilZFail", CRACKDOWN_GUEST_ORIGINAL(826B0258), State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilZFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilZFail>>);
ANY360_D3D_CASE(field_826B0EE8, "Field_SetRenderState_AlphaToMaskEnable", CRACKDOWN_GUEST_ORIGINAL(826B0EE8), State<xs::Field<any360::xdk::d3d_fields::kAlphaToMaskEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kAlphaToMaskEnable>>);
ANY360_D3D_CASE(field_826B0F18, "Field_SetRenderState_AlphaToMaskOffsets", CRACKDOWN_GUEST_ORIGINAL(826B0F18), State<xs::Field<any360::xdk::d3d_fields::kAlphaToMaskOffsets>, cs::FieldInputs<any360::xdk::d3d_fields::kAlphaToMaskOffsets>>);
ANY360_D3D_CASE(field_826B0F08, "Field_GetRenderState_AlphaToMaskEnable", CRACKDOWN_GUEST_ORIGINAL(826B0F08), State<xs::Field<any360::xdk::d3d_fields::kGetAlphaToMaskEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAlphaToMaskEnable>>);
ANY360_D3D_CASE(field_826B10A0, "Field_D3D_SetHiZControlBit3", CRACKDOWN_GUEST_ORIGINAL(826B10A0), State<xs::Field<any360::xdk::d3d_fields::kHiZControlBit3>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlBit3>>);
ANY360_D3D_CASE(field_826B10D0, "Field_D3D_SetHiZControlBit2", CRACKDOWN_GUEST_ORIGINAL(826B10D0), State<xs::Field<any360::xdk::d3d_fields::kHiZControlBit2>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlBit2>>);
ANY360_D3D_CASE(field_826B1100, "Field_D3D_SetHiZControlBit5", CRACKDOWN_GUEST_ORIGINAL(826B1100), State<xs::Field<any360::xdk::d3d_fields::kHiZControlBit5>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlBit5>>);
ANY360_D3D_CASE(field_826B1130, "Field_D3D_SetHiZControlByte1", CRACKDOWN_GUEST_ORIGINAL(826B1130), State<xs::Field<any360::xdk::d3d_fields::kHiZControlByte1>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlByte1>>);
ANY360_D3D_CASE(field_826B10C0, "Field_D3D_GetHiZControlBit3", CRACKDOWN_GUEST_ORIGINAL(826B10C0), State<xs::Field<any360::xdk::d3d_fields::kGetHiZControlBit3>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHiZControlBit3>>);
ANY360_D3D_CASE(field_826B10F0, "Field_D3D_GetHiZControlBit2", CRACKDOWN_GUEST_ORIGINAL(826B10F0), State<xs::Field<any360::xdk::d3d_fields::kGetHiZControlBit2>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHiZControlBit2>>);
ANY360_D3D_CASE(field_826B1120, "Field_D3D_GetHiZControlBit5", CRACKDOWN_GUEST_ORIGINAL(826B1120), State<xs::Field<any360::xdk::d3d_fields::kGetHiZControlBit5>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHiZControlBit5>>);
ANY360_D3D_CASE(field_826B0298, "Field_SetRenderState_StencilRef", CRACKDOWN_GUEST_ORIGINAL(826B0298), State<xs::Field<any360::xdk::d3d_fields::kStencilRef>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilRef>>);
ANY360_D3D_CASE(field_826B02B8, "Field_SetRenderState_StencilMask", CRACKDOWN_GUEST_ORIGINAL(826B02B8), State<xs::Field<any360::xdk::d3d_fields::kStencilMask>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilMask>>);
ANY360_D3D_CASE(field_826B02D8, "Field_SetRenderState_StencilWriteMask", CRACKDOWN_GUEST_ORIGINAL(826B02D8), State<xs::Field<any360::xdk::d3d_fields::kStencilWriteMask>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilWriteMask>>);
ANY360_D3D_CASE(field_826B02F8, "Field_SetRenderState_CCW_StencilRef", CRACKDOWN_GUEST_ORIGINAL(826B02F8), State<xs::Field<any360::xdk::d3d_fields::kCcwStencilRef>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilRef>>);
ANY360_D3D_CASE(field_826B0318, "Field_SetRenderState_CCW_StencilMask", CRACKDOWN_GUEST_ORIGINAL(826B0318), State<xs::Field<any360::xdk::d3d_fields::kCcwStencilMask>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilMask>>);
ANY360_D3D_CASE(field_826B0338, "Field_SetRenderState_CCW_StencilWriteMask", CRACKDOWN_GUEST_ORIGINAL(826B0338), State<xs::Field<any360::xdk::d3d_fields::kCcwStencilWriteMask>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilWriteMask>>);
ANY360_D3D_CASE(field_826B0010, "Field_GetRenderState_ZEnable", CRACKDOWN_GUEST_ORIGINAL(826B0010), State<xs::Field<any360::xdk::d3d_fields::kGetZEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetZEnable>>);
ANY360_D3D_CASE(field_826B00B8, "Field_GetRenderState_StencilEnable", CRACKDOWN_GUEST_ORIGINAL(826B00B8), State<xs::Field<any360::xdk::d3d_fields::kGetStencilEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilEnable>>);
ANY360_D3D_CASE(field_826B03B8, "Field_GetRenderState_ScissorTestEnable", CRACKDOWN_GUEST_ORIGINAL(826B03B8), State<xs::Field<any360::xdk::d3d_fields::kGetScissorTestEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetScissorTestEnable>>);
ANY360_D3D_CASE(field_826B05B8, "Field_GetRenderState_ColorWriteEnable", CRACKDOWN_GUEST_ORIGINAL(826B05B8), State<xs::Field<any360::xdk::d3d_fields::kGetColorWriteEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetColorWriteEnable>>);
ANY360_D3D_CASE(field_826B05F8, "Field_GetRenderState_ColorWriteEnable1", CRACKDOWN_GUEST_ORIGINAL(826B05F8), State<xs::Field<any360::xdk::d3d_fields::kGetColorWriteEnable1>, cs::FieldInputs<any360::xdk::d3d_fields::kGetColorWriteEnable1>>);
ANY360_D3D_CASE(field_826B0638, "Field_GetRenderState_ColorWriteEnable2", CRACKDOWN_GUEST_ORIGINAL(826B0638), State<xs::Field<any360::xdk::d3d_fields::kGetColorWriteEnable2>, cs::FieldInputs<any360::xdk::d3d_fields::kGetColorWriteEnable2>>);
ANY360_D3D_CASE(field_826B0678, "Field_GetRenderState_ColorWriteEnable3", CRACKDOWN_GUEST_ORIGINAL(826B0678), State<xs::Field<any360::xdk::d3d_fields::kGetColorWriteEnable3>, cs::FieldInputs<any360::xdk::d3d_fields::kGetColorWriteEnable3>>);
ANY360_D3D_CASE(field_826B0B98, "Field_GetRenderState_HighPrecisionBlendEnable", CRACKDOWN_GUEST_ORIGINAL(826B0B98), State<xs::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable>>);
ANY360_D3D_CASE(field_826B0C48, "Field_GetRenderState_HighPrecisionBlendEnable1", CRACKDOWN_GUEST_ORIGINAL(826B0C48), State<xs::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable1>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable1>>);
ANY360_D3D_CASE(field_826B0CF8, "Field_GetRenderState_HighPrecisionBlendEnable2", CRACKDOWN_GUEST_ORIGINAL(826B0CF8), State<xs::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable2>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable2>>);
ANY360_D3D_CASE(field_826B0DA8, "Field_GetRenderState_HighPrecisionBlendEnable3", CRACKDOWN_GUEST_ORIGINAL(826B0DA8), State<xs::Field<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable3>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHighPrecisionBlendEnable3>>);
ANY360_D3D_CASE(field_826AFA60, "Field_GetRenderState_BlendOp", CRACKDOWN_GUEST_ORIGINAL(826AFA60), State<xs::Field<any360::xdk::d3d_fields::kGetBlendOp>, cs::FieldInputs<any360::xdk::d3d_fields::kGetBlendOp>>);
ANY360_D3D_CASE(field_826AFBF0, "Field_GetRenderState_BlendOpAlpha", CRACKDOWN_GUEST_ORIGINAL(826AFBF0), State<xs::Field<any360::xdk::d3d_fields::kGetBlendOpAlpha>, cs::FieldInputs<any360::xdk::d3d_fields::kGetBlendOpAlpha>>);
ANY360_D3D_CASE(field_826B18B0, "Field_SetSamplerState_AddressU", CRACKDOWN_GUEST_ORIGINAL(826B18B0), State<xs::Field<any360::xdk::d3d_fields::kAddressU>, cs::FieldInputs<any360::xdk::d3d_fields::kAddressU>>);
ANY360_D3D_CASE(field_826B1900, "Field_SetSamplerState_AddressV", CRACKDOWN_GUEST_ORIGINAL(826B1900), State<xs::Field<any360::xdk::d3d_fields::kAddressV>, cs::FieldInputs<any360::xdk::d3d_fields::kAddressV>>);
ANY360_D3D_CASE(field_826B1950, "Field_SetSamplerState_AddressW", CRACKDOWN_GUEST_ORIGINAL(826B1950), State<xs::Field<any360::xdk::d3d_fields::kAddressW>, cs::FieldInputs<any360::xdk::d3d_fields::kAddressW>>);
ANY360_D3D_CASE(field_826B1490, "Field_SetSamplerState_MipFilter", CRACKDOWN_GUEST_ORIGINAL(826B1490), State<xs::Field<any360::xdk::d3d_fields::kMipFilter>, cs::FieldInputs<any360::xdk::d3d_fields::kMipFilter>>);
ANY360_D3D_CASE(field_826B19F8, "Field_SetSamplerState_HGradientExpAdjust", CRACKDOWN_GUEST_ORIGINAL(826B19F8), State<xs::Field<any360::xdk::d3d_fields::kHGradientExpAdjust>, cs::FieldInputs<any360::xdk::d3d_fields::kHGradientExpAdjust>>);
ANY360_D3D_CASE(field_826B1A50, "Field_SetSamplerState_VGradientExpAdjust", CRACKDOWN_GUEST_ORIGINAL(826B1A50), State<xs::Field<any360::xdk::d3d_fields::kVGradientExpAdjust>, cs::FieldInputs<any360::xdk::d3d_fields::kVGradientExpAdjust>>);
ANY360_D3D_CASE(field_826B1AA8, "Field_D3D_SetSamplerForceBorderWToMax", CRACKDOWN_GUEST_ORIGINAL(826B1AA8), State<xs::Field<any360::xdk::d3d_fields::kForceBorderWToMax>, cs::FieldInputs<any360::xdk::d3d_fields::kForceBorderWToMax>>);
ANY360_D3D_CASE(field_826B19A0, "Field_SetSamplerState_TrilinearThreshold", CRACKDOWN_GUEST_ORIGINAL(826B19A0), State<xs::Field<any360::xdk::d3d_fields::kTrilinearThreshold>, cs::FieldInputs<any360::xdk::d3d_fields::kTrilinearThreshold>>);
ANY360_D3D_CASE(field_826B1840, "Field_SetSamplerState_BorderColor", CRACKDOWN_GUEST_ORIGINAL(826B1840), State<xs::Field<any360::xdk::d3d_fields::kBorderColor>, cs::FieldInputs<any360::xdk::d3d_fields::kBorderColor>>);
ANY360_D3D_CASE(field_826B18E8, "Field_GetSamplerState_AddressU", CRACKDOWN_GUEST_ORIGINAL(826B18E8), State<xs::Field<any360::xdk::d3d_fields::kGetAddressU>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAddressU>>);
ANY360_D3D_CASE(field_826B1938, "Field_GetSamplerState_AddressV", CRACKDOWN_GUEST_ORIGINAL(826B1938), State<xs::Field<any360::xdk::d3d_fields::kGetAddressV>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAddressV>>);
ANY360_D3D_CASE(field_826B1988, "Field_GetSamplerState_AddressW", CRACKDOWN_GUEST_ORIGINAL(826B1988), State<xs::Field<any360::xdk::d3d_fields::kGetAddressW>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAddressW>>);
ANY360_D3D_CASE(field_826B14D0, "Field_GetSamplerState_MipFilter", CRACKDOWN_GUEST_ORIGINAL(826B14D0), State<xs::Field<any360::xdk::d3d_fields::kGetMipFilter>, cs::FieldInputs<any360::xdk::d3d_fields::kGetMipFilter>>);
ANY360_D3D_CASE(field_826B1890, "Field_GetSamplerState_BorderColor", CRACKDOWN_GUEST_ORIGINAL(826B1890), State<xs::Field<any360::xdk::d3d_fields::kGetBorderColor>, cs::FieldInputs<any360::xdk::d3d_fields::kGetBorderColor>>);
ANY360_D3D_CASE(field_826B15E8, "Field_GetSamplerState_MaxAnisotropy", CRACKDOWN_GUEST_ORIGINAL(826B15E8), State<xs::Field<any360::xdk::d3d_fields::kGetMaxAnisotropy>, cs::FieldInputs<any360::xdk::d3d_fields::kGetMaxAnisotropy>>);
ANY360_D3D_CASE(field_826B17B0, "Field_GetSamplerState_MaxMipLevel", CRACKDOWN_GUEST_ORIGINAL(826B17B0), State<xs::Field<any360::xdk::d3d_fields::kGetMaxMipLevel>, cs::FieldInputs<any360::xdk::d3d_fields::kGetMaxMipLevel>>);
ANY360_D3D_CASE(field_826B07A0, "Field_SetRenderState_Wrap0", CRACKDOWN_GUEST_ORIGINAL(826B07A0), State<xs::Field<any360::xdk::d3d_fields::kWrap0>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap0>>);
ANY360_D3D_CASE(field_826B07C0, "Field_SetRenderState_Wrap1", CRACKDOWN_GUEST_ORIGINAL(826B07C0), State<xs::Field<any360::xdk::d3d_fields::kWrap1>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap1>>);
ANY360_D3D_CASE(field_826B07E8, "Field_SetRenderState_Wrap2", CRACKDOWN_GUEST_ORIGINAL(826B07E8), State<xs::Field<any360::xdk::d3d_fields::kWrap2>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap2>>);
ANY360_D3D_CASE(field_826B0810, "Field_SetRenderState_Wrap3", CRACKDOWN_GUEST_ORIGINAL(826B0810), State<xs::Field<any360::xdk::d3d_fields::kWrap3>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap3>>);
ANY360_D3D_CASE(field_826B0838, "Field_SetRenderState_Wrap4", CRACKDOWN_GUEST_ORIGINAL(826B0838), State<xs::Field<any360::xdk::d3d_fields::kWrap4>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap4>>);
ANY360_D3D_CASE(field_826B0860, "Field_SetRenderState_Wrap5", CRACKDOWN_GUEST_ORIGINAL(826B0860), State<xs::Field<any360::xdk::d3d_fields::kWrap5>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap5>>);
ANY360_D3D_CASE(field_826B0888, "Field_SetRenderState_Wrap6", CRACKDOWN_GUEST_ORIGINAL(826B0888), State<xs::Field<any360::xdk::d3d_fields::kWrap6>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap6>>);
ANY360_D3D_CASE(field_826B08B0, "Field_SetRenderState_Wrap7", CRACKDOWN_GUEST_ORIGINAL(826B08B0), State<xs::Field<any360::xdk::d3d_fields::kWrap7>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap7>>);
ANY360_D3D_CASE(field_826B08D0, "Field_SetRenderState_Wrap8", CRACKDOWN_GUEST_ORIGINAL(826B08D0), State<xs::Field<any360::xdk::d3d_fields::kWrap8>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap8>>);
ANY360_D3D_CASE(field_826B08F0, "Field_SetRenderState_Wrap9", CRACKDOWN_GUEST_ORIGINAL(826B08F0), State<xs::Field<any360::xdk::d3d_fields::kWrap9>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap9>>);
ANY360_D3D_CASE(field_826B0918, "Field_SetRenderState_Wrap10", CRACKDOWN_GUEST_ORIGINAL(826B0918), State<xs::Field<any360::xdk::d3d_fields::kWrap10>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap10>>);
ANY360_D3D_CASE(field_826B0940, "Field_SetRenderState_Wrap11", CRACKDOWN_GUEST_ORIGINAL(826B0940), State<xs::Field<any360::xdk::d3d_fields::kWrap11>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap11>>);
ANY360_D3D_CASE(field_826B0968, "Field_SetRenderState_Wrap12", CRACKDOWN_GUEST_ORIGINAL(826B0968), State<xs::Field<any360::xdk::d3d_fields::kWrap12>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap12>>);
ANY360_D3D_CASE(field_826B0990, "Field_SetRenderState_Wrap13", CRACKDOWN_GUEST_ORIGINAL(826B0990), State<xs::Field<any360::xdk::d3d_fields::kWrap13>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap13>>);
ANY360_D3D_CASE(field_826B09B8, "Field_SetRenderState_Wrap14", CRACKDOWN_GUEST_ORIGINAL(826B09B8), State<xs::Field<any360::xdk::d3d_fields::kWrap14>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap14>>);
ANY360_D3D_CASE(field_826B09E0, "Field_SetRenderState_Wrap15", CRACKDOWN_GUEST_ORIGINAL(826B09E0), State<xs::Field<any360::xdk::d3d_fields::kWrap15>, cs::FieldInputs<any360::xdk::d3d_fields::kWrap15>>);
ANY360_D3D_CASE(field_826B0A10, "Field_GetRenderState_Wrap1", CRACKDOWN_GUEST_ORIGINAL(826B0A10), State<xs::Field<any360::xdk::d3d_fields::kGetWrap1>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap1>>);
ANY360_D3D_CASE(field_826B0A20, "Field_GetRenderState_Wrap2", CRACKDOWN_GUEST_ORIGINAL(826B0A20), State<xs::Field<any360::xdk::d3d_fields::kGetWrap2>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap2>>);
ANY360_D3D_CASE(field_826B0A30, "Field_GetRenderState_Wrap3", CRACKDOWN_GUEST_ORIGINAL(826B0A30), State<xs::Field<any360::xdk::d3d_fields::kGetWrap3>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap3>>);
ANY360_D3D_CASE(field_826B0A50, "Field_GetRenderState_Wrap5", CRACKDOWN_GUEST_ORIGINAL(826B0A50), State<xs::Field<any360::xdk::d3d_fields::kGetWrap5>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap5>>);
ANY360_D3D_CASE(field_826B0A70, "Field_GetRenderState_Wrap7", CRACKDOWN_GUEST_ORIGINAL(826B0A70), State<xs::Field<any360::xdk::d3d_fields::kGetWrap7>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap7>>);
ANY360_D3D_CASE(resource_addref, "Resource AddRef", CRACKDOWN_GUEST_ORIGINAL(826ACC90), state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", CRACKDOWN_GUEST_ORIGINAL(826ACD08), state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(set_stream_source, "SetStreamSource", CRACKDOWN_GUEST_ORIGINAL(826B1D30),
                State<xs::SetStreamSource, cs::Stream>);
ANY360_D3D_CASE(min_filter, "sampler min filter", CRACKDOWN_GUEST_ORIGINAL(826B1180),
                State<xs::SamplerFilter<false>, cs::SamplerFilter>);
ANY360_D3D_CASE(mag_filter, "sampler mag filter", CRACKDOWN_GUEST_ORIGINAL(826B1308),
                State<xs::SamplerFilter<true>, cs::SamplerFilter>);
ANY360_D3D_CASE(vertex_declaration, "SetVertexDeclaration", CRACKDOWN_GUEST_ORIGINAL(826B1E50),
                State<xs::SetVertexDeclaration, cs::VertexDeclaration>);
ANY360_D3D_CASE(pixel_shader, "SetPixelShader", CRACKDOWN_GUEST_ORIGINAL(826B3458),
                State<xs::SetShader<false>, cs::Shader<false>>);
ANY360_D3D_CASE(vertex_shader, "SetVertexShader", CRACKDOWN_GUEST_ORIGINAL(826B3848),
                State<xs::SetShader<true>, cs::Shader<true>>);
ANY360_D3D_CASE(flush_range, "CPU range flush", CRACKDOWN_GUEST_ORIGINAL(826C4C70),
                State<xs::FlushCpuRange, cs::FlushRange>);
ANY360_D3D_CASE(draw_indexed_helpers, "DrawIndexedVertices (helpers)", CRACKDOWN_GUEST_ORIGINAL(826B9FF8),
                state::DrawIndexed<false, true>);
ANY360_D3D_CASE(draw_indexed_pm4, "DrawIndexedVertices (PM4)", CRACKDOWN_GUEST_ORIGINAL(826B9FF8), state::DrawIndexed<false>);
ANY360_D3D_CASE(draw_indexed_records, "DrawIndexedVertices (records)", CRACKDOWN_GUEST_ORIGINAL(826B9FF8),
                state::DrawIndexed<true>);
ANY360_D3D_CASE(draw_vertices_pm4, "DrawVertices (PM4)", CRACKDOWN_GUEST_ORIGINAL(826B9C08),
                state::DrawIndexed<false, true, false>);
ANY360_D3D_CASE(draw_vertices_records, "DrawVertices (records)", CRACKDOWN_GUEST_ORIGINAL(826B9C08),
                state::DrawIndexed<true, true, false>);
ANY360_D3D_CASE(begin_vertices_pm4, "DrawBeginVertices (PM4)", CRACKDOWN_GUEST_ORIGINAL(826B91E0),
                state::Begin<false, false>);
ANY360_D3D_CASE(begin_vertices_records, "DrawBeginVertices (records)", CRACKDOWN_GUEST_ORIGINAL(826B91E0),
                state::Begin<true, false>);
ANY360_D3D_CASE(begin_indexed_pm4, "DrawBeginIndexedVertices (PM4)", CRACKDOWN_GUEST_ORIGINAL(826B96D0),
                state::Begin<false, true>);
ANY360_D3D_CASE(begin_indexed_records, "DrawBeginIndexedVertices (records)", CRACKDOWN_GUEST_ORIGINAL(826B96D0),
                state::Begin<true, true>);
ANY360_D3D_CASE(predication_pm4, "SetPredication (PM4)", CRACKDOWN_GUEST_ORIGINAL(826BD300), state::Predication<false>);
ANY360_D3D_CASE(predication_records, "SetPredication (records)", CRACKDOWN_GUEST_ORIGINAL(826BD300),
                state::Predication<true>);
ANY360_D3D_CASE(query_pm4, "Query Issue (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C0B38), state::Query<false>);
ANY360_D3D_CASE(query_records, "Query Issue (records)", CRACKDOWN_GUEST_ORIGINAL(826C0B38), state::Query<true>);
ANY360_D3D_CASE(clear, "Clear (PM4)", CRACKDOWN_GUEST_ORIGINAL(826BFD88), state::ClearCase<false>);
ANY360_D3D_CASE(clear_records, "Clear (records)", CRACKDOWN_GUEST_ORIGINAL(826BFD88), state::ClearCase<true>);
ANY360_D3D_CASE(fetch_upload, "Fetch constants upload (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C5D40),
                state::GroupHelper<false, false>);
ANY360_D3D_CASE(fetch_upload_records, "Fetch constants upload (records)", CRACKDOWN_GUEST_ORIGINAL(826C5D40),
                state::GroupHelper<true, false>);
ANY360_D3D_CASE(wait_group, "Wait group upload (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C5BC0),
                state::GroupHelper<false, true>);
ANY360_D3D_CASE(wait_group_records, "Wait group upload (records)", CRACKDOWN_GUEST_ORIGINAL(826C5BC0),
                state::GroupHelper<true, true>);
ANY360_D3D_CASE(state_helper, "State helper (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C5768), state::StateHelper<false>);
ANY360_D3D_CASE(state_helper_records, "State helper (records)", CRACKDOWN_GUEST_ORIGINAL(826C5768),
                state::StateHelper<true>);
ANY360_D3D_CASE(constant_list, "Constant list (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C6A50), state::ConstantListCase<false>);
ANY360_D3D_CASE(constant_list_records, "Constant list (records)", CRACKDOWN_GUEST_ORIGINAL(826C6A50),
                state::ConstantListCase<true>);
// Not bound (the shader flush reaches it natively): the generated function is the original.
ANY360_D3D_CASE(fetch_patch, "Vertex fetch patch", CRACKDOWN_GUEST_FUNC(826C6010), state::FetchPatch);
ANY360_D3D_CASE(shader_link, "Shader link", CRACKDOWN_GUEST_FUNC(826C67A0), state::ShaderLink);
ANY360_D3D_CASE(occlusion_helper, "Occlusion helper (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C05C8),
                state::OcclusionHelper<false>);
ANY360_D3D_CASE(occlusion_helper_records, "Occlusion helper (records)", CRACKDOWN_GUEST_ORIGINAL(826C05C8),
                state::OcclusionHelper<true>);
ANY360_D3D_CASE(clear_target, "Clear target (PM4)", CRACKDOWN_GUEST_ORIGINAL(826BF8C0), state::ClearTargetCase<false>);
ANY360_D3D_CASE(clear_target_records, "Clear target (records)", CRACKDOWN_GUEST_ORIGINAL(826BF8C0),
                state::ClearTargetCase<true>);
ANY360_D3D_CASE(swap_packet, "Swap packet (PM4)", CRACKDOWN_GUEST_ORIGINAL(826BC568), state::SwapPacketCase<false>);
ANY360_D3D_CASE(swap_packet_records, "Swap packet (records)", CRACKDOWN_GUEST_ORIGINAL(826BC568),
                state::SwapPacketCase<true>);
ANY360_D3D_CASE(fence, "Fence (PM4)", CRACKDOWN_GUEST_ORIGINAL(826BB5C8), state::FenceCase<false>);
ANY360_D3D_CASE(fence_records, "Fence (records)", CRACKDOWN_GUEST_ORIGINAL(826BB5C8), state::FenceCase<true>);
ANY360_D3D_CASE(segment_end, "Segment end (PM4)", CRACKDOWN_GUEST_ORIGINAL(826BB0C0), state::SegmentEndCase<false>);
ANY360_D3D_CASE(segment_end_records, "Segment end (records)", CRACKDOWN_GUEST_ORIGINAL(826BB0C0),
                state::SegmentEndCase<true>);
ANY360_D3D_CASE(chain_segment, "Chain segment", CRACKDOWN_GUEST_ORIGINAL(826BA5C8), state::ChainSegmentCase);
ANY360_D3D_CASE(replay, "Replay command buffer (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C3750), state::ReplayCase<false>);
ANY360_D3D_CASE(replay_records, "Replay command buffer (records)", CRACKDOWN_GUEST_ORIGINAL(826C3750),
                state::ReplayCase<true>);
ANY360_D3D_CASE(shader_helper, "Shader helper (PM4)", CRACKDOWN_GUEST_ORIGINAL(826C6C48), state::ShaderHelper<false>);
ANY360_D3D_CASE(shader_helper_records, "Shader helper (records)", CRACKDOWN_GUEST_ORIGINAL(826C6C48),
                state::ShaderHelper<true>);
ANY360_D3D_CASE(resolve, "Resolve (PM4)", CRACKDOWN_GUEST_ORIGINAL(826BE578), state::ResolveCase<false>);
ANY360_D3D_CASE(resolve_records, "Resolve (records)", CRACKDOWN_GUEST_ORIGINAL(826BE578), state::ResolveCase<true>);
