# 2026-12-24: Any360's ready natives bound in Crackdown

Branch `bind-ready-natives-2`, built and tested with Any360 0.1.1204 (f5b986a0). Every launch minimized, Radeon,
processors 0xF000 (`--any360_cpu_affinity`, held in every log), city route
(`--any360_input_script=12:start,16:a,20:a,24:a,28:a,32:a,40:a,50:a`).

## Bound

- C runtime (`tools/xdk_crt.py` of Any360): atoi 82AB5EA8, floor 82AB5EC8, memcpy_s 82AB61F0, memmove_s 82AB62C8,
  asin/acos 82AB65F0, wcschr 82AB9D58, _wcsicmp 82ABAED0, strtol 82ABB320 / 82ABB618, strtoul 82ABB638,
  wcsstr 82ABCFB8, character class 82ABF498 / 82ABF4B8 / 82ABF4D8 / 82ABF4F8 / 82ABF518, unsigned 64-bit to double
  82AC2BB0, strlen (words) 82AC3D40.
- D3D: the command buffer reserve (RingAlloc) 826BA458, D3DDevice_CreateTexture 826AEC58; D3DQuery_GetData 826C0D38
  behind `crackdown_d3d_query_get_data` (off; its own A/B pending).
- XAudio: the mix 82A4B7C8 (kFused), the XMA submit 82A52850.
- `any360_xdk_unchecked = true` in `config/crackdown.toml`.

Left out of this push: the I3DL2 process 82A4F410 (its profile time was the old reverb's, below; bound again next), _strtoi64 and the D3D buffer append (no
call on the route), D3DVertexBuffer_Lock (D3D handler binds frozen: the verify does not cover them), ceil and _add_exp
(already on decompiled replacements), _finite / _sptype (no call), Get/SetLastError, Havok's byte loops (middleware).

## In-game check (`--any360_xdk_verify=true`, 170 s)

- `verify-0.1.1164.log`: 125,000,000 calls, 0 different.
- `verify-0.1.1204.log` (the six copy natives fixed in 1204): 125,000,000 calls, 0 different, 0 hangs, 0 errors.
  New kinds: memmove_s 10,110,138; memcpy_s 1,917,687; XAudio mix 1,085,791; floor 948,999; unsigned 64-bit to
  double 468,595; asin / acos 328,815; character class 156,278; _wcsicmp 54,604; I3DL2 process 47,466; XMA submit
  41,807; D3D command buffer 11,512; strtol 9,845; wcsstr 819; CreateTexture 381; wcschr 381; strlen (words) 49.
  Copies: memcpy 4,658,190; forward copy 314,446; memmove 38,938; XMemCpy 873,221.

## A/B (`bench2.ps1`, `ab/`)

5 + 5 launches alternating on the one exe, 135 s each, uncapped (`--crackdown_frame_rate=0 --vsync=false
--any360_gpu_vblank_hz=1000`), both arms with a non-empty `--any360_xdk_skip`: before skips the 16 new kinds, after
skips `exp` (not bound). Periods after 70 s (`frame_lows.py runs.txt . --after 70`, `ab/frame_lows.txt`), 30 an arm;
0 launches disturbed (`ab/procs.txt`: mean 4.4 s of other processes' CPU per 10 s).

| | before | after | z |
|---|---|---|---|
| FPS (mean / median) | 25.2 / 25.3 | 25.3 / 25.3 | -0.28 |
| 10% low | 24.8 | 25.0 | -1.73 |
| 1% low | 20.4 | 20.4 | -0.25 |
| dips: 1% low, slowest frame | 19.2, 53.9 ms | 19.2, 52.8 ms | +0.10, +0.63 |
| private memory | 2230 MB | 2233 MB | |
| CPU % of a core | 70 | 70 | +1.23 |
| GPU % | 98 | 98 | -0.22 |
| FPS per CPU % / per GPU % | 0.36 / 0.26 | 0.36 / 0.26 | -1.58 / -0.05 |

Neutral: the Radeon runs at 98%, the frame rate is the GPU's.

Profiles (40 s after 70 s, `ab/profile-*`), inclusive time:

| function | before | after |
|---|---|---|
| XAudio mix 82A4B7C8 | 2545 ms | 879 ms |
| XMA submit (sys XmaWriteRegister) | 912 ms | 863 ms |
| I3DL2 process 82A4F410 | 168 ms | 481 ms |

The I3DL2 process's time is the reverb's: the host rows give XAudioReverbLeafFma (the reverb bound at 82A4DCF0 since
November) 167.7 ms before and 466.8 ms of the 477.6 ms under RunI3dl2ProcessSlow after; the process and its route add
about 11 ms. The same leaf took 2.8x longer in the second launch, one launch an arm, so the profile does not show the
process native slower. It was left out of 1920cf8 on the earlier reading and is bound again with the new reverb
(XAudioI3dl2Reverb) in the next build, both verified in game before they ship. Checked and profiled on Any360 0.1.1324: `../2026-12-25-i3dl2-reverb`.
