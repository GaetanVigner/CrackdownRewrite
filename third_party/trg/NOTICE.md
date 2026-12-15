# TRG Launcher (excerpt)

From TRG Launcher 1.1.0, https://github.com/TekRantGaming/trg-launcher, revision
b384a28c712c9320eea8f9d50639dec49981b6c1. MIT License, Copyright (c) 2026 TekRantGaming (full text in
`packaging/licenses/THIRD-PARTY-LICENSES.txt`).

The launcher itself is no longer part of this port. Only what the game still uses is kept:

| File | From | Change |
|---|---|---|
| `include/trg/settings.h` | `include/trg/settings.h` | none |
| `src/settings.cpp` | `src/settings.cpp` | includes `file_io.h` instead of `trg/platform.h` |
| `src/file_io.h` | `src/platform.cpp` | only `OpenFile`, `RemoveFile`, `MoveFileOver` and `Widen` |
| `include/trg/game_helpers.h`, `src/game_helpers.cpp` | same paths | only `TuneProcessScheduling` |
