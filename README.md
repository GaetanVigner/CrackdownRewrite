<!-- title_readme:header begin 38e547fc -->
# Crackdown (Xbox 360) — native PC recompilation (static recomp) on Any360

**Crackdown on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It follows [saulob's PC port](https://github.com/saulob/crackdown-xbox360-recompiled) (offline achievements, 4K and ultrawide, keyboard and mouse).

<!-- title_readme:header end -->
<!-- title_readme:badges begin 907998bb -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/CrackdownRewrite?label=release)](https://github.com/GaetanVigner/CrackdownRewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.1553-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey) [![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/4296-crackdown/)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin e5c328c5 -->
## Screenshots

<p align="center">
<img src="docs/city-any360.jpg" width="49%" alt="Crackdown Xbox 360 recompiled PC screenshot – Pacific City"/>
<img src="docs/screenshots/agency-1440p.jpg" width="49%" alt="Crackdown Xbox 360 recompiled PC screenshot – the Agency at 1440p"/>
</p>

Drawn by Any360's Vulkan renderer from our own runs of the recompiled game.

<!-- title_readme:screenshots end -->
<!-- title_readme:play begin 8e7d7641 -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/CrackdownRewrite/releases/latest](https://github.com/GaetanVigner/CrackdownRewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** Bring your own Crackdown disc.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin b1ed24a1 -->
## Benchmark

Frame rate uncapped, the same route every launch (title screen to Pacific City by a scripted input replay (--any360_input_script=12:start,16:a,...,50:a), 130 s a launch, 10 s periods: the first dropped as warm-up, the one with the lowest 1% low reported apart as the dip; gameplay only (the city), no menu in the counted periods); Ryzen 7 7800X3D (16 logical processors), RTX 5070 Ti, Windows 11. Each column is one Any360 version, newest on the right; older columns are kept as measured. The lows are the frame rates of the 90th and 99th percentile frame times: the stutter an average hides.

| | Any360 none (2026-11-26) | Any360 pre-0.1.568 (2026-11-26) |
|---|---:|---:|
| Average FPS | 269.1 | **293.8** |
| Median FPS | 273.2 | **303.9** |
| 10% low FPS | 254.7 | **242.0** |
| 1% low FPS | 215.3 | **195.7** |
| Private memory | 3.4 GB | **2.8 GB** |
| Render resolution | 1280x720 (1x) | **1280x720 (1x)** |
| Launches | 6 | **6** |
| Raw runs | [logs](docs/perf/2026-11-26-any360-vs-rexglue/README.md) | [logs](docs/perf/2026-11-26-any360-vs-rexglue/README.md) |

- Any360 none: ReXGlue only: the same build on ReXGlue's own kernel and Xenos GPU on D3D12, for comparison; memory grows through a run (2.4 to 3.4 GB). Minimized, uncapped.
- Any360 pre-0.1.568: any360::sys (8 groups) + any360::gfx Vulkan + XDK natives; memory flat. Minimized, uncapped.

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![Crackdown: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 0 of 248 on `any360::sys`, 234 more opt-in (behind a flag, ReXGlue answers them by default), 11 more in Any360 but not bound yet (ReXGlue answers them), 3 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features (opt-in: ReXGlue's GPU by default) |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 277 of 29,063 functions rewritten in C++ (1.0%), 28 more verified against the original |

Updated 2026-12-25, built and tested with Any360 0.1.1412 (fd6edb02). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

Any360 system groups / GPU are opt-in by flag; ReXGlue by default (`--any360_gpu=true --any360_sys_groups=all` for Any360). The switch to Any360 by default is being measured.

Library natives, 2026-12-24 (Any360 0.1.1204, f5b986a0): 16 more of Any360's natives bound (C runtime, the D3D command buffer and CreateTexture, XAudio's mix and XMA submit), checked in game with 0 different in 125,000,000 calls; the A/B is neutral on the GPU-bound Radeon and the XAudio mix costs 2.9x less. Evidence: [docs/perf/2026-12-24-ready-natives](docs/perf/2026-12-24-ready-natives/README.md).


## What still runs on ReXGlue

Offline audit, 2026-12-25, of the generated imports (248 system calls) against Any360 origin/main 9828b3cf:

- **System calls.** With every group switched on (`--any360_sys_groups=...`, as above), 237 go to `any360::sys`: 227 through `system_exports.inc` and 10 through the graphics binding. The other 11 still run in ReXGlue's kernel. They all exist in `any360::sys`, but neither binding include binds them:
  - video mode and display: `VdQueryVideoMode`, `XGetVideoMode`, `VdQueryVideoFlags`, `VdSetDisplayMode`, `VdGetCurrentDisplayInformation`, `VdGetCurrentDisplayGamma`;
  - EDRAM and the GPU's clocks: `VdEnableDisableClockGating`, `VdIsHSIOTrainingSucceeded`, `VdRetrainEDRAM`, `VdRetrainEDRAMWorker`;
  - `VdPersistDisplay`, which the graphics binding leaves to the runtime by design.

  Any360's fn-handler item F95 covers these calls: a binding include the title opts into, with a test. None is missing from Any360 and none is online-only; the online calls are bound to Any360's stubs.
- **Default.** The port does not call `SetDefaultSystemGroups`, so without `--any360_sys_groups` every system call, input included, stays on ReXGlue.
- **Input.** The port gives ReXGlue's input system a shared assignment in `src/crackdown_app.h`, so every pad drives user 0: Crackdown polls user 0 only. With the input group on Any360, Any360 installs its per-player slots in place of that assignment, so a second pad becomes user 1 and does nothing in game. Any360 has no option for a one-player title yet; it is tracked in Any360's `docs/coverage/blockers.json`.
- **Button glyphs.** The port's own overlay draws them (`src/glyph_overlay.cpp`, `src/font_atlas.cpp`): a rebuilt font atlas, glyph records swapped in guest memory, keyboard detection through ReXGlue's input capabilities. None of it goes through Any360's `GlyphPages`. Any360's `docs/GLYPHS.md` plans mechanism E (font glyph records) with Crackdown's adapter as its first user (phase 5), but it is not in Any360 yet.
- **Base.** By design, the recompiled code's context and memory, the runtime's startup, its logging and cvars, its loader, threads and window.

<!-- title_readme:stages begin d77fc6b9 -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | the whole game plays, as upstream's port does |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, opt-in on `main`: `--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio`; ReXGlue's runtime still answers the video calls that no Any360 binding has yet |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | opt-in on `main`: `--any360_gpu=true` (resolution scale, host MSAA, pipeline cache); 160-220 FPS at 1440p with 4x MSAA in the city on an RTX 5070 Ti |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | five memory functions (`memcpy`, its forward copy, `memmove`, `memset`, the vector copy), compared with the game's own code on every call in game (21 M calls in the city for the first three) |
| Game code | C++ rewritten function by function, checked against the recompiled original | the first functions rewritten and verified in a sandbox (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->
<!-- title_readme:built-on begin cd9e764d -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite) (this repository)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->
<!-- title_readme:running begin 0bf19e67 -->
## Running it

Both bindings are opt-in until they become the default:

```
crackdown.exe --any360_gpu=true --any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio
```

`--any360_gpu=true` draws the game through `any360::gfx` (160-220 FPS at 1440p with 4x MSAA in the city on an RTX 5070 Ti); `--any360_sys_groups` puts the game's system calls on `any360::sys`, but for the video calls that no Any360 binding has yet (ReXGlue's runtime answers them). The library functions run on `any360::xdk` by default (`--any360_xdk_natives=false` runs the game's own; `--any360_xdk_verify=true` runs both on every call and compares them). Left without a frame limit the title screen runs above 1,500 frames a second and does not take the Start button: `--crackdown_frame_rate=60` until that is fixed.

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 1c76478f -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools: `tools\build.ps1` builds `build\crackdown.exe`, as upstream's port does ([saulob's repository](https://github.com/saulob/crackdown-xbox360-recompiled) has upstream's page: installing, hotkeys, features, known issues). The build needs an [Any360](https://github.com/GaetanVigner/Any360) checkout next to this repository (`../any360`, or `-DCRACKDOWN_ANY360_DIR=<path>`).

<!-- title_readme:building end -->
<!-- title_readme:fork begin 860b5400 -->
## This fork

Besides Any360 under the game, this repository works on **a renderer that knows the game**: once the game's draws reach a renderer that understands them as passes and objects instead of Xbox 360 command packets, the same draw records feed FSR upscaling (motion vectors need per-object draw identity) and, later and optionally, ray-traced lighting. On the Steam Deck's four cores the emulation of the console's GPU, not the GPU itself, is the limit.

[![Native renderer progress](docs/progress/renderer/progress.svg)](docs/progress/renderer/PROGRESS.md)

<!-- title_readme:fork end -->
<!-- title_readme:credits begin 33118a9c -->
## Credits

- Crackdown by Realtime Worlds, published by Microsoft Game Studios (2007).
- [saulob/crackdown-xbox360-recompiled](https://github.com/saulob/crackdown-xbox360-recompiled), the PC port this repository follows.
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
## Thanks and contributors

This port stands on [saulob](https://github.com/saulob)'s [saulob/crackdown-xbox360-recompiled](https://github.com/saulob/crackdown-xbox360-recompiled): the PC port itself, and the later fixes being rewritten here.

- [DyllanM](https://github.com/DyllanM) (dyllanm): fixes for the ragdoll crash and the slope speed build-up, and the GPU command processor performance work (ThinLTO, constant state, per-draw bookkeeping, profile-guided optimization).
- [trevorcarr](https://github.com/trevorcarr) (Trevor Carr): agility and hidden orb markers on the minimap and the map, and the reverse engineering behind them.
- [Unowa001](https://github.com/Unowa001) (Jerrod), `Unowa001/crackdown-recomp` (BSD 3-Clause): keyboard and mouse input, audio hooks, GPU performance, vector math, XMA guards and frame timing work; see [THIRD-PARTY-LICENSES.txt](packaging/licenses/THIRD-PARTY-LICENSES.txt).
- Reports, logs, diagnoses, fixes and testing on saulob's port: [AhabsStudios](https://github.com/AhabsStudios), [b1enkz](https://github.com/b1enkz), [billyjanko](https://github.com/billyjanko), [ChrisRussell99](https://github.com/ChrisRussell99), [CreeckCo](https://github.com/CreeckCo), [CykaDelik](https://github.com/CykaDelik), [darklinkpower](https://github.com/darklinkpower), [DarkSkyline16](https://github.com/DarkSkyline16), [djultra64](https://github.com/djultra64), [DonatelloEsq](https://github.com/DonatelloEsq), [duberxl](https://github.com/duberxl), [evanft](https://github.com/evanft), [GeneralShrooms](https://github.com/GeneralShrooms), [gthornton080-spec](https://github.com/gthornton080-spec), [hoangmxd](https://github.com/hoangmxd), [JohnDwaynsen](https://github.com/JohnDwaynsen), [lurkser](https://github.com/lurkser), [Mast3rChief117](https://github.com/Mast3rChief117), [Mighty1Tib](https://github.com/Mighty1Tib), [MJM247](https://github.com/MJM247), [Mitchell-Monte](https://github.com/Mitchell-Monte), [Monogonomic](https://github.com/Monogonomic), [MrMixelplik](https://github.com/MrMixelplik), [odracir000](https://github.com/odracir000), [pmcc6100](https://github.com/pmcc6100), [pritomroyreal-cloud](https://github.com/pritomroyreal-cloud), [Pure2k8](https://github.com/Pure2k8), [Qrusher14242](https://github.com/Qrusher14242), [RageGreeny](https://github.com/RageGreeny), [Rahzadan](https://github.com/Rahzadan), [RedHotJoe100](https://github.com/RedHotJoe100), [sandymac](https://github.com/sandymac), [seaneecus](https://github.com/seaneecus), [SebSLF](https://github.com/SebSLF), [Sgierek106](https://github.com/Sgierek106), [smokesjackson420-ctrl](https://github.com/smokesjackson420-ctrl), [sonic123dream](https://github.com/sonic123dream), [Stupacabra](https://github.com/Stupacabra), [syko2k](https://github.com/syko2k), [theraineydaze](https://github.com/theraineydaze), [Timmyboy93](https://github.com/Timmyboy93), [UserGit-2021](https://github.com/UserGit-2021), [viggen66](https://github.com/viggen66), [Witcher1979](https://github.com/Witcher1979), [WNBDEV](https://github.com/WNBDEV), [youdontsay193](https://github.com/youdontsay193).

Missing someone? Open an issue and we will add you.

<!-- title_readme:legal begin af7aa87a -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Microsoft or Realtime Worlds; it contains none of their files, and Crackdown and its assets are not covered by this project's licence.

License: [GNU General Public License v2.0 only](LICENSE) for the original code in this project. Third-party components keep their licences: [packaging/licenses/ReXGlue-LICENSE.txt](packaging/licenses/ReXGlue-LICENSE.txt), [packaging/licenses/THIRD-PARTY-LICENSES.txt](packaging/licenses/THIRD-PARTY-LICENSES.txt).

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->
