# Crackdown: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

0 of 248 imports run on `any360::sys`; 248 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| stateless | 41 | 41 | 0 | 0 | 0 |
| files | 16 | 16 | 0 | 0 | 0 |
| objects | 22 | 22 | 0 | 0 | 0 |
| threads | 32 | 32 | 0 | 0 | 0 |
| memory | 15 | 15 | 0 | 0 | 0 |
| xam | 90 | 87 | 0 | 0 | 3 |
| input | 4 | 4 | 0 | 0 | 0 |
| audio | 7 | 7 | 0 | 0 | 0 |
| video | 21 | 10 | 0 | 11 | 0 |

<details><summary>stateless: 41 calls</summary>

`DbgBreakPoint` (opt-in) `DbgPrint` (opt-in) `ExGetXConfigSetting` (opt-in) `KeBugCheck` (opt-in) `KeBugCheckEx` (opt-in) `KeEnableFpuExceptions` (opt-in) `RtlCaptureContext` (opt-in) `RtlCompareMemoryUlong` (opt-in) `RtlFillMemoryUlong` (opt-in) `RtlImageXexHeaderField` (opt-in) `RtlInitAnsiString` (opt-in) `RtlInitUnicodeString` (opt-in) `RtlMultiByteToUnicodeN` (opt-in) `RtlNtStatusToDosError` (opt-in) `RtlRaiseException` (opt-in) `RtlTimeFieldsToTime` (opt-in) `RtlTimeToTimeFields` (opt-in) `RtlUnicodeToMultiByteN` (opt-in) `RtlUnwind` (opt-in) `XGetAVPack` (opt-in) `XGetGameRegion` (opt-in) `XGetLanguage` (opt-in) `XamGetExecutionId` (opt-in) `XamGetSystemVersion` (opt-in) `XamVoiceClose` (opt-in) `XamVoiceCreate` (opt-in) `XamVoiceHeadsetPresent` (opt-in) `XamVoiceSubmitPacket` (opt-in) `XeCryptBnQwBeSigVerify` (opt-in) `XeCryptRotSumSha` (opt-in) `XeCryptSha` (opt-in) `XeKeysConsolePrivateKeySign` (opt-in) `XeKeysConsoleSignatureVerification` (opt-in) `XeKeysGetKey` (opt-in) `__C_specific_handler` (opt-in) `_snwprintf` (opt-in) `_vscwprintf` (opt-in) `_vsnprintf` (opt-in) `sprintf` (opt-in) `swprintf` (opt-in) `vswprintf` (opt-in)

</details>

<details><summary>files: 16 calls</summary>

`IoDismountVolumeByFileHandle` (opt-in) `NtCreateFile` (opt-in) `NtDeviceIoControlFile` (opt-in) `NtFlushBuffersFile` (opt-in) `NtOpenFile` (opt-in) `NtQueryDirectoryFile` (opt-in) `NtQueryFullAttributesFile` (opt-in) `NtQueryInformationFile` (opt-in) `NtQueryVolumeInformationFile` (opt-in) `NtReadFile` (opt-in) `NtSetInformationFile` (opt-in) `NtWriteFile` (opt-in) `ObCreateSymbolicLink` (opt-in) `ObDeleteSymbolicLink` (opt-in) `StfsControlDevice` (opt-in) `StfsCreateDevice` (opt-in)

</details>

<details><summary>objects: 22 calls</summary>

`KeInitializeSemaphore` (opt-in) `KeReleaseSemaphore` (opt-in) `KeResetEvent` (opt-in) `KeSetEvent` (opt-in) `KeWaitForMultipleObjects` (opt-in) `KeWaitForSingleObject` (opt-in) `NtCancelTimer` (opt-in) `NtClearEvent` (opt-in) `NtClose` (opt-in) `NtCreateEvent` (opt-in) `NtCreateMutant` (opt-in) `NtCreateSemaphore` (opt-in) `NtCreateTimer` (opt-in) `NtDuplicateObject` (opt-in) `NtReleaseMutant` (opt-in) `NtReleaseSemaphore` (opt-in) `NtSetEvent` (opt-in) `NtSetTimerEx` (opt-in) `NtWaitForMultipleObjectsEx` (opt-in) `NtWaitForSingleObjectEx` (opt-in) `ObDereferenceObject` (opt-in) `ObReferenceObjectByHandle` (opt-in)

</details>

<details><summary>threads: 32 calls</summary>

`ExCreateThread` (opt-in) `ExTerminateThread` (opt-in) `HalReturnToFirmware` (opt-in) `KeAcquireSpinLockAtRaisedIrql` (opt-in) `KeDelayExecutionThread` (opt-in) `KeEnterCriticalRegion` (opt-in) `KeGetCurrentProcessType` (opt-in) `KeLeaveCriticalRegion` (opt-in) `KeQueryPerformanceFrequency` (opt-in) `KeQuerySystemTime` (opt-in) `KeRaiseIrqlToDpcLevel` (opt-in) `KeReleaseSpinLockFromRaisedIrql` (opt-in) `KeRestoreFloatingPointState` (opt-in) `KeResumeThread` (opt-in) `KeSaveFloatingPointState` (opt-in) `KeSetAffinityThread` (opt-in) `KeSetBasePriorityThread` (opt-in) `KeTlsAlloc` (opt-in) `KeTlsFree` (opt-in) `KeTlsGetValue` (opt-in) `KeTlsSetValue` (opt-in) `KfAcquireSpinLock` (opt-in) `KfLowerIrql` (opt-in) `KfReleaseSpinLock` (opt-in) `KiApcNormalRoutineNop` (opt-in) `NtResumeThread` (opt-in) `NtSuspendThread` (opt-in) `RtlEnterCriticalSection` (opt-in) `RtlInitializeCriticalSection` (opt-in) `RtlInitializeCriticalSectionAndSpinCount` (opt-in) `RtlLeaveCriticalSection` (opt-in) `RtlTryEnterCriticalSection` (opt-in)

</details>

<details><summary>memory: 15 calls</summary>

`KeLockL2` (opt-in) `KeUnlockL2` (opt-in) `MmAllocatePhysicalMemoryEx` (opt-in) `MmFreePhysicalMemory` (opt-in) `MmGetPhysicalAddress` (opt-in) `MmQueryAddressProtect` (opt-in) `MmQueryStatistics` (opt-in) `MmSetAddressProtect` (opt-in) `NtAllocateVirtualMemory` (opt-in) `NtFreeVirtualMemory` (opt-in) `NtQueryVirtualMemory` (opt-in) `RtlFreeAnsiString` (opt-in) `RtlUnicodeStringToAnsiString` (opt-in) `XamAlloc` (opt-in) `XamFree` (opt-in)

</details>

<details><summary>xam: 90 calls</summary>

`ExRegisterTitleTerminateNotification` (opt-in) `NetDll_WSACloseEvent` (opt-in) `NetDll_WSACreateEvent` (opt-in) `NetDll_WSAEventSelect` (opt-in) `NetDll_WSAGetLastError` (opt-in) `NetDll_WSAStartup` (opt-in) `NetDll_WSAWaitForMultipleEvents` (opt-in) `NetDll_XNetConnect` (opt-in) `NetDll_XNetCreateKey` (opt-in) `NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetGetTitleXnAddr` (opt-in) `NetDll_XNetInAddrToString` (opt-in) `NetDll_XNetInAddrToXnAddr` (opt-in) `NetDll_XNetQosListen` (opt-in) `NetDll_XNetQosLookup` (opt-in) `NetDll_XNetQosRelease` (opt-in) `NetDll_XNetRandom` (opt-in) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetServerToInAddr` (opt-in) `NetDll_XNetStartup` (opt-in) `NetDll_XNetUnregisterKey` (stub) `NetDll_XNetXnAddrToInAddr` (opt-in) `NetDll___WSAFDIsSet` (opt-in) `NetDll_accept` (opt-in) `NetDll_bind` (opt-in) `NetDll_closesocket` (opt-in) `NetDll_connect` (opt-in) `NetDll_getpeername` (opt-in) `NetDll_getsockname` (opt-in) `NetDll_getsockopt` (opt-in) `NetDll_inet_addr` (opt-in) `NetDll_ioctlsocket` (opt-in) `NetDll_listen` (opt-in) `NetDll_recv` (opt-in) `NetDll_recvfrom` (opt-in) `NetDll_select` (opt-in) `NetDll_send` (opt-in) `NetDll_sendto` (opt-in) `NetDll_setsockopt` (opt-in) `NetDll_shutdown` (opt-in) `NetDll_socket` (opt-in) `XMsgCancelIORequest` (opt-in) `XMsgInProcessCall` (opt-in) `XMsgStartIORequest` (opt-in) `XMsgStartIORequestEx` (opt-in) `XNetLogonGetTitleID` (opt-in) `XNotifyGetNext` (opt-in) `XamContentClose` (opt-in) `XamContentCreateEnumerator` (opt-in) `XamContentCreateEx` (opt-in) `XamContentDelete` (opt-in) `XamContentGetDeviceState` (opt-in) `XamContentLaunchImage` (opt-in) `XamCreateEnumeratorHandle` (opt-in) `XamEnumerate` (opt-in) `XamGetPrivateEnumStructureFromHandle` (opt-in) `XamLoaderLaunchTitle` (opt-in) `XamLoaderSetLaunchData` (opt-in) `XamLoaderTerminateTitle` (opt-in) `XamNotifyCreateListener` (opt-in) `XamParseGamerTileKey` (opt-in) `XamReadTileToTexture` (opt-in) `XamSessionCreateHandle` (opt-in) `XamSessionRefObjByHandle` (opt-in) `XamShowDeviceSelectorUI` (opt-in) `XamShowFriendsUI` (opt-in) `XamShowGamerCardUIForXUID` (opt-in) `XamShowMarketplaceUI` (opt-in) `XamShowMessageBoxUIEx` (opt-in) `XamShowSigninUI` (opt-in) `XamTaskCloseHandle` (opt-in) `XamTaskSchedule` (opt-in) `XamTaskShouldExit` (opt-in) `XamUserAreUsersFriends` (opt-in) `XamUserCheckPrivilege` (opt-in) `XamUserCreateAchievementEnumerator` (opt-in) `XamUserCreateStatsEnumerator` (opt-in) `XamUserGetMembershipTierFromXUID` (opt-in) `XamUserGetName` (opt-in) `XamUserGetOnlineCountryFromXUID` (opt-in) `XamUserGetSigninState` (opt-in) `XamUserGetXUID` (opt-in) `XamUserReadProfileSettings` (opt-in) `XamUserWriteProfileSettings` (opt-in) `XexCheckExecutablePrivilege` (opt-in) `XexGetModuleHandle` (opt-in) `XexGetModuleSection` (opt-in) `XexGetProcedureAddress` (opt-in) `XexLoadImage` (opt-in) `XexUnloadImage` (opt-in)

</details>

<details><summary>input: 4 calls</summary>

`XamInputGetCapabilities` (opt-in) `XamInputGetKeystrokeEx` (opt-in) `XamInputGetState` (opt-in) `XamInputSetState` (opt-in)

</details>

<details><summary>audio: 7 calls</summary>

`XAudioGetVoiceCategoryVolume` (opt-in) `XAudioGetVoiceCategoryVolumeChangeMask` (opt-in) `XAudioRegisterRenderDriverClient` (opt-in) `XAudioSubmitRenderDriverFrame` (opt-in) `XAudioUnregisterRenderDriverClient` (opt-in) `XMACreateContext` (opt-in) `XMAReleaseContext` (opt-in)

</details>

<details><summary>video: 21 calls</summary>

`VdCallGraphicsNotificationRoutines` (opt-in) `VdEnableDisableClockGating` (unbound) `VdEnableRingBufferRPtrWriteBack` (opt-in) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdGetSystemCommandBuffer` (opt-in) `VdInitializeEngines` (opt-in) `VdInitializeRingBuffer` (opt-in) `VdInitializeScalerCommandBuffer` (opt-in) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `VdSetGraphicsInterruptCallback` (opt-in) `VdSetSystemCommandBufferGpuIdentifierAddress` (opt-in) `VdShutdownEngines` (opt-in) `VdSwap` (opt-in) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: opt-in on `main`: `--any360_gpu=true` (resolution scale, host MSAA, pipeline cache); 160-220 FPS at 1440p with 4x MSAA in the city on an RTX 5070 Ti.

Still to do: make it the default renderer (today ReXGlue's Xenos emulation is), then drop the emulated GPU from the build.

- `main` needs an Any360 checkout next to the repository to build (`CRACKDOWN_ANY360_DIR`, by default `../any360`): make it optional, as in The Simpsons Game, or fetched by the build.
- The game-side draw records (HLE renderer, milestones H1-H4 below) feed a renderer that knows the game's passes instead of translating Xenos commands; they move onto `any360::gfx` once the emulated path is the fallback only.

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 4,171 | 487,670 | 39 | 0 | 4,132 |
| C runtime (CRT) | 595 | 41,884 | 48 | 0 | 547 |
| XDK D3D runtime | 556 | 35,345 | 197 | 132 | 359 |
| XDK audio (XAudio, XMA) | 484 | 28,795 | 17 | 0 | 467 |
| XDK Xbox Live and voice (XOnline, XHV) | 378 | 21,101 | 5 | 0 | 373 |
| libpng 1.0.5 and zlib 1.1.4 | 194 | 14,367 | 5 | 0 | 189 |
| XAPI (Win32 layer over the kernel and XAM) | 194 | 9,291 | 3 | 0 | 191 |
| zlib 1.2.3 | 9 | 2,512 | 0 | 1 | 9 |
| library functions among the game code | 6 | 95 | 0 | 0 | 6 |
| kernel import thunks | 2 | 6 | 0 | 0 | 2 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Havok Physics | 2,699 | 191,558 |
| Kynapse (AI) | 1,200 | 71,736 |
| SpeedTree | 560 | 42,091 |
| Lua | 600 | 30,433 |
| Massive (in-game advertising) | 381 | 16,924 |
| Bink video | 127 | 16,392 |

## 5. Game code as portable C++

28,786 of 29,063 game functions are still recompiled PowerPC (28 of them already have a sandbox test to check a rewrite against). The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 82Bxxxxx | 6,495 | 101,041 | 24 | 0 |
| code 821xxxxx | 3,828 | 209,969 | 41 | 0 |
| code 823xxxxx | 3,800 | 255,110 | 52 | 0 |
| code 825xxxxx | 3,787 | 247,017 | 52 | 0 |
| code 826xxxxx | 3,330 | 218,338 | 24 | 28 |
| code 824xxxxx | 3,306 | 253,049 | 47 | 0 |
| code 822xxxxx | 2,407 | 254,870 | 28 | 0 |
| code 82Axxxxx | 794 | 34,663 | 2 | 0 |
| code 829xxxxx | 675 | 33,289 | 5 | 0 |
| code 827xxxxx | 364 | 25,189 | 2 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Native renderer from the game's own draw records: H2 switch the scene one render pass at a time (depth prepass first), H3 every pass native, H4 draws recorded on several threads and per-object motion vectors.
- FSR upscaling on the Steam Deck, which needs those motion vectors.
- Steam Deck as the primary target: the same Vulkan renderer on Linux, CPU-bound today.
- Follow upstream releases (merged up to v0.6.2).

## Known problems

- Single-tile scene (experimental): a shadow ghost is left at some spots.
- Keyboard and mouse through `any360::sys` input are not checked (gamepad and vibration are).
- The licence repair of an installed DLC pack is covered by unit tests and a planted header only: not run with a real Four-Play package.
- The chosen language on a disc that ships `language.ini` is not checked in game (no such disc here).
