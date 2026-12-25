# FPS targets at render scale 2 + host MSAA 4x, single-tile scene off / on (2026-12-25)

The owner's targets (2026-12-24): a 1% low of at least 60 FPS on the Radeon and 500 FPS on the RTX, at render scale x2
with MSAA 4x. Exe: fork/main 8887928's build, "Any360 0.1.1324 (47111a0d)".

Setup: `--any360_render_scale=2 --any360_msaa_samples=4`, uncapped (`--crackdown_frame_rate=0 --vsync=false
--any360_gpu_vblank_hz=1000`), the arms differ only by `--crackdown_single_tile_scene` (off / on; on drops the title's
own MSAA on the main scene to 1x, the host MSAA stays 4x). Route: "static HQ" (the HQ input script, the player standing
in the agency hub). 5 counted launches an arm, alternating, 135 s each, compared over 70-130 s
(`tools/frame_lows.py --after 70`). Each lot under its own `-Lane AB` ticket: lot R (Radeon iGPU, mask 0xF000, 4
threads) then lot G (RTX, 4 threads: mask 0x0F00, 2 cores + SMT). No launch capped (every one GPU- or CPU-bound, none at 60 or
30), none DISTURBED. GPU ms a frame: Any360's "GPU per frame" line in the window.

| Static HQ | Radeon off | Radeon on | RTX, 4 threads (2 cores + SMT) off | RTX, 4 threads (2 cores + SMT) on |
|---|---|---|---|---|
| FPS mean | 8.0 | 15.3 | 106.6 | 211.8 |
| 10% low | 7.8 | 15.2 | 96.4 | 178.1 |
| 1% low | 7.2 | 14.1 | 44.2 | 98.7 |
| GPU ms a frame | 125.6 | 66.4 | 6.9 | 2.6 |
| GPU% | 99 | 100 | 75 | 57 |
| CPU% of a core | 32 | 41 | 232 | 342 |
| FPS per CPU% | 0.25 | 0.38 | 0.46 | 0.62 |
| private memory mean | 2996 MB | 4420 MB | 3084 MB | 4235 MB |
| 1% low target | 60 | 60 | 500 | 500 |

Every arm is under its target. The Radeon is GPU-bound (125.6 / 66.4 ms of GPU work a frame). The RTX, 4 threads (2 cores + SMT), is CPU-bound on
them (232 / 342 % of a core, GPU at 75 / 57 %, 6.9 / 2.6 ms of GPU work a frame): with the single tile on,
the GPU work alone would allow about 385 FPS. All off/on differences: z -6.65 (FPS, 10% and 1% lows).

The small-machine reference is 2 logical threads + the Radeon (lane B, mask 0x5000), measured apart; the RTX on 4
threads is not it.

Captures (`shot-off.png`, `shot-on.png` a lot at 100 s, 2560x1440) are kept outside the repository. A "moving" route
is being written; its series gets its own rows.

Files: `R/` and `G/` (`ab.log`, `runs.txt`, `lows.txt`, `procs.txt`), `ab1324.ps1`, `run-target.ps1`.
