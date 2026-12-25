# RTX CPU split: single tile on, render scale 2 + MSAA 4x, static HQ (2026-12-25)

One untimed launch on lot G (RTX, mask 0x0F00, 4 processors), the FPS-target series' "on" arm (same flags, uncapped),
profiled 40 s from 70 s (`--any360_profile_seconds=40 --any360_profile_after=70`, Any360 0.1.1324). Per-thread CPU
from the process's thread times at 70 s and 110 s (`threads-on-70.csv`, `threads-on-110.csv`); threads named by
their log lines. 188 FPS in the window (about 7,520 frames); "us a frame" = ms / 7.52.

The 0.1.1324 profiler overstates threads that run in short bursts (audio) 8-12x per function; the per-thread times
below come from the system's thread times, not from the profiler. Per-function figures of burst threads are marked
"overstated, 1324 profiler". Any360 0.1.1391 fixes that profiler (profiles of 0.1.1324-0.1.1390 overstate every bursty thread): the
function ranking is to be redone on 0.1.1391 or later before work is ranked from it.

## Threads (349 % of a core in all, 102 threads)

| thread | % of a core | what it is (log lines) | owner |
|---|---|---|---|
| t46104 | 77.2 | command processor and Any360's reports ("command processor per frame", "presenting") | Any360 gfx |
| t33208 | 75.4 | the title's render thread (`[SINGLE_TILE]` draw skipping, shader literals) | title code + Any360 D3D natives |
| t31268 | 54.3 | the title's main thread ("guest frames", "Frame rate: unlimited") | title code |
| t12128 | 50.2 | no log line; Vulkan recording (VulkanRenderer::Draw, AsyncRenderer, driver) by elimination | Any360 gfx + driver |
| t40000 | 20.7 | "Any360 system: waits" | Any360 sys |
| t21052, t18816, t38332, t9936, t17448, t8644 | 15.0, 13.9, 9.5, 7.1, 5.8, 4.6 | no log line (audio, streaming, Havok/AI workers) | unknown |
| t14588 | 10.3 | the profiler itself | measurement |

## Title functions by own time (with the host code they call)

| rank | address | own ms | us a frame | what | owner |
|---|---|---|---|---|---|
| 1 | 823B3328 | 8915.8 | 1186 | the engine's command buffer replay, `crackdown::hooks::D3dRunCommandBuffer` (2849 ms under it in the hook, `ScanPm4` 876 ms) | title code (port hook) |
| 2 | 82252150 | 3469.9 | 461 | game code, `vrsqrtefp`-heavy | title code |
| 3 | 825BB3B8 | 2331.8 | 310 | game code, once a frame | title code |
| 4 | 8225F9F8 | 1650.3 | 219 | game code | title code |
| 5 | 825543F8 | 1215.6 | 162 | game code | title code |
| 6 | 829A9F38 | 1192.7 | 159 | Havok Physics | middleware (Any360 database) |
| 7 | 82260318 | 985.4 | 131 | game code | title code |
| 8 | 822608A8 | 974.7 | 130 | game code | title code |
| 9 | 825AA008 | 858.8 | 114 | game code | title code |
| 10 | 82136C90 | 845.5 | 112 | game code | title code |
| 14 | 82A4F410 | 679.2 | 90 | XAudio I3DL2 process (Any360 native) | Any360, overstated, 1324 profiler |
| 20 | 82A220D0 | 502.7 | 67 | Kynapse (AI) | middleware (Any360 database) |

## Any360 host code (innermost frame)

| rank | function | ms | us a frame |
|---|---|---|---|
| 1 | any360::gfx::vk::VulkanRenderer::Draw | 8006.3 | 1065 |
| 2 | vkGetInstanceProcAddr (the NVIDIA driver, no symbols) | 7323.6 | 974 |
| 4 | any360::gfx::CommandProcessor::ExecutePacket | 4276.5 | 569 |
| 8 | any360::gfx::CommandProcessor::ExecuteType0 | 2156.6 | 287 |
| 9 | memmove | 2135.3 | 284 |
| 10 | any360::gfx::vk::WriteBackTiled | 1942.1 | 258 |
| 11 | any360::gfx::CommandProcessor::ExecuteType3 | 1679.6 | 223 |
| 13 | RtlSizeHeap | 1369.1 | 182 |
| 15 | VulkanRenderer::Draw lambda | 1055.4 | 140 |
| 20 | CommandProcessor::ExecuteRecord | 889.1 | 118 |
| 22 | TextureCache::ViewMiss | 867.1 | 115 |
| 25 | AsyncRenderer::Execute | 831.9 | 111 |

Reading: the frame is bound by the command processor thread (77 % of a core) and the title's render thread (75 %),
with the Vulkan recording thread at 50 %; the GPU works 2.6 ms a frame. The title's main thread is at 54 %.

Files: `profile-on.txt`, `profile-on.csv`, `threads-on-70.csv`, `threads-on-110.csv`.
