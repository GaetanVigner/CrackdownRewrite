# Host MSAA 1x against 4x at render scale 2: A/B on Any360 0.1.1324 (2026-12-25)

The arms differ only by `--any360_msaa_samples` (off: 1, on: 4), both at `--any360_render_scale=2` (the owner's target
setting). The logs confirm it: "render targets at 2x the title's resolution, 1 sample(s) a pixel" (off) and
"host MSAA 4, render scale 2" (on). Exe: fork/main 8887928's build, "Any360 0.1.1324 (47111a0d)".

Setup: Radeon iGPU, lane R (mask 0xF000, 4 processors), city route, minimized, uncapped
(`--crackdown_frame_rate=0 --vsync=false --any360_gpu_vblank_hz=1000`), no skip list. 5 counted launches an arm,
alternating, 135 s each, compared over 70-130 s (`tools/frame_lows.py --after 70`), under one `-Lane AB` ticket.
Cap check: no launch near 60 or 30 FPS. DISTURBED: none.

| | MSAA 1x | MSAA 4x | z |
|---|---|---|---|
| FPS mean (steady) | 8.4 | 7.8 | +6.65 |
| 10% low (steady) | 8.2 | 7.7 | +6.02 |
| 1% low (steady) | 7.6 | 7.1 | +5.68 |
| 1% low (load dips) | 7.2 | 6.8 | +2.61 |
| slowest frame (load dips) | 138.4 ms | 147.5 ms | -2.61 |
| CPU% of a core | 32 | 32 | -0.39 |
| GPU% | 99 | 99 | -1.55 |
| FPS per GPU% | 0.09 | 0.08 | +6.65 |
| private memory mean | 2839 MB | 2996 MB | |

Result: 4x MSAA costs 7 % of the frame rate at render scale 2 (8.4 to 7.8 FPS) and 157 MB of memory. The Radeon is
far below the 60 FPS target at this setting either way (GPU-bound at 99 %): render scale 2 alone takes it from 25 FPS
(scale 1, same route) to 8.4 FPS. Captures (`shot-off.png`, `shot-on.png`, 2560x1440) are kept outside the
repository.

Files: `ab.log`, `runs.txt`, `lows.txt`, `procs.txt`, `ab1324.ps1`.
