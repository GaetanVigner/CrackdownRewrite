# D3D query GetData native: A/B on Any360 0.1.1324 (2026-12-25)

The arms differ only by `--crackdown_d3d_query_get_data` (off: the title's code, on: Any360's native). Exe: fork/main
8887928's build, "Any360 0.1.1324 (47111a0d)" in every log.

Setup: Radeon iGPU, lane R (mask 0xF000, 4 processors), city route, minimized, uncapped
(`--crackdown_frame_rate=0 --vsync=false --any360_gpu_vblank_hz=1000`), render scale 1, host MSAA 1, no skip list.
5 counted launches an arm, alternating off/on, 135 s each, compared over 70-130 s (`tools/frame_lows.py --after 70`).
The timed series held one `-Lane AB` machine-lock ticket after a free-RAM check (10 GB or more).

Cap check: no launch sits at 60 or 30 FPS (every 10 s period of the window at about 25 FPS, GPU-bound at 97 %).
DISTURBED: 4 launches replaced (off 5 and 9, on 8 and 10), listed in `disturbed.txt`; `procs.txt` has the busiest
processes every 10 s.

| | off | on (native) | z |
|---|---|---|---|
| FPS mean (steady) | 25.1 | 24.9 | +0.18 |
| 10% low (steady) | 24.5 | 24.0 | +1.99 |
| 1% low (steady) | 18.4 | 18.0 | +1.44 |
| 1% low (load dips) | 17.1 | 15.8 | +2.61 |
| slowest frame (load dips) | 60.4 ms | 67.2 ms | -2.61 |
| CPU% of a core | 70 | 71 | -0.53 |
| GPU% | 97 | 96 | +2.12 |
| FPS per GPU% | 0.26 | 0.26 | +0.18 |
| private memory mean | 2246 MB | 2255 MB | |

Result: no gain in steady frame rate; the load dips are slightly worse with the native (z 2.6). The native stays bound
(verified at 662,226 calls, 0 different); the dip result goes to the function handler.

Files: `ab.log` (per launch: FPS periods, cap check, MSAA/scale line, affinity mask), `runs.txt` (counted launches),
`lows.txt` (the `frame_lows.py` output), `disturbed.txt`, `procs.txt`, `ab1324.ps1` (the launch script).
