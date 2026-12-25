# XAudio I3DL2 reverb and process: in-game check and profiles (Any360 0.1.1324, 2026-12-25)

Exe: port2 `build-ready`, branch bind-i3dl2-reverb 97e3c6d, Any360 0.1.1324 (47111a0d), built 2026-12-25 01:32.
Binds checked: 82A4DCF0 XAudio I3DL2 reverb through `XAudioI3dl2Reverb` (build B, vmaddfp fused), and 82A4F410 XAudio
I3DL2 process through Any360's process with that reverb.

## In-game check

`verify.ps1`: one minimized launch, city route, 170 s, lot R (cores 0xF000, Radeon), `--any360_xdk_verify=true
--any360_xdk_unchecked=true --crackdown_d3d_query_get_data=true`. 127 M calls compared, 0 different, 0 hangs, 0 errors.

| Bind | Calls compared | Different |
|---|---|---|
| XAudio I3DL2 reverb 82A4DCF0 | 47,556 | 0 |
| XAudio I3DL2 process 82A4F410 | 47,554 (2 left to its own code) | 0 |

Counts per address (Any360 0.1.1324): the five XAudio fill addresses (8, 24, 8, 16, 8 calls), isdigit 82ABF4B8 (87,968)
and isspace 82ABF4F8 (68,310), all 0 different. isalpha, isxdigit and isalnum had no call; the 9,845 "strtol" calls fell
on a single address the periodic report does not name. Last summary lines: `verify-0.1.1324.txt`.

## Profiles (2 + 2)

`prof1324.ps1`: four profiled launches alternating, uncapped (`--crackdown_frame_rate=0 --vsync=false
--any360_gpu_vblank_hz=1000`), city route, minimized, lot R, 40 s sampled after 70 s. "noreverb" skips the reverb bind
(the title's code runs), "skipexp" skips only exp (not bound in Crackdown), so both arms take the same selecting route.
The first pair is DISTURBED (a Fable II run on the other lane took 11-21 s of CPU every 10 s, `procs.txt`); the second
pair is clean.

Time under the reverb 82A4DCF0 over 40 s (total: the function and the title functions it calls, 82A4C6B0, 82A4CE80,
82A4CF50, 82A4D1E8, 82A4D700...; the native replaces them all, so its own time is its total):

| | pair 1 (disturbed) | pair 2 (clean) |
|---|---|---|
| title's code (noreverb), total | 1653.5 ms (own 934.7) | 1037.5 ms (own 553.2) |
| Any360 XAudioI3dl2Reverb (skipexp) | 363.2 ms | 304.7 ms |
| speed, total against total | 4.55x | 3.40x |

The process 82A4F410's own route (RunI3dl2ProcessSlow) stays under 10 ms in every profile.
