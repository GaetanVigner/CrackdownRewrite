# Single-tile scene (#28): A/B on Any360 0.1.1324 (2026-12-25)

The arms differ only by `--crackdown_single_tile_scene` (off / on). The "on" logs show it engaged: "[SINGLE_TILE] main
scene: one tile, 1x MSAA (tile rects patched before xstart)" and "[SINGLE_TILE] skipping the title's tile-1 draws,
resolves and clears". Exe: fork/main 8887928's build, "Any360 0.1.1324 (47111a0d)".

Setup: Radeon iGPU, lane R (mask 0xF000, 4 processors), city route, minimized,
`--crackdown_frame_rate=0 --vsync=false --any360_gpu_vblank_hz=1000`, render scale 1, host MSAA 1, no skip list.
5 counted launches an arm, alternating, 135 s each, compared over 70-130 s (`tools/frame_lows.py --after 70`), under
one `-Lane AB` ticket. DISTURBED: none.

Cap check: the script marks every "on" launch CAPPED (`capped.txt`): its 10 s periods sit at 60.1-61.7 FPS (median
frame time 16.2-16.3 ms). That is a false positive. Both arms are GPU-bound: Any360's "GPU per frame" line gives 37.98 ms
of GPU work a frame off (25 FPS) and 16.20 ms on (61 FPS), the frame time itself, and the route stands still in the
hub, so the GPU time hardly moves. An untimed profiled "on" launch (`profile-on.txt`, 40 s after 70 s) shows the same
GPU time per frame (16.43 / 16.47 ms) and no title or host wait at 16.7 ms. The series is valid.

| | off | on | z |
|---|---|---|---|
| FPS mean (steady) | 25.2 | 60.5 | -6.65 |
| 10% low (steady) | 24.4 | 59.2 | -6.65 |
| 1% low (steady) | 18.8 | 32.9 | -6.65 |
| 1% low (load dips) | 17.5 | 29.1 | -2.61 |
| slowest frame (load dips) | 62.4 ms | 45.1 ms | +2.61 |
| CPU% of a core | 70 | 113 | -6.65 |
| GPU% | 97 | 99 | -6.62 |
| GPU work a frame | 38.0 ms | 16.2 ms | |
| FPS per GPU% | 0.26 | 0.61 | -6.65 |
| private memory mean | 2245 MB | 2132 MB | |

Result: the single-tile scene takes the GPU work of a frame from 38.0 to 16.2 ms on the Radeon (2.3x) and the frame
rate from 25.2 to 60.5 FPS (2.4x), the 1% low from 18.8 to 32.9 FPS, at 113 % against 70 % of a core of CPU.

Captures at 100 s (`shot-off.png`, `shot-on.png`, 1280x720, untimed launches on lane R): the same frame, no visible
difference beyond the character's animation pose.

Files: `ab.log`, `runs.txt`, `lows.txt`, `procs.txt`, `capped.txt` (false positive), `profile-on.txt`, `ab1324.ps1`, the two captures.
