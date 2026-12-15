# The parts of TRG Launcher 1.1.0 (https://github.com/TekRantGaming/trg-launcher, revision b384a28c, MIT,
# TekRantGaming) the game still uses: the player settings store and the process scheduling helper. NOTICE.md lists
# what was kept and changed.
add_library(trg_settings STATIC
    src/settings.cpp
    src/game_helpers.cpp
)
add_library(trg::settings ALIAS trg_settings)
target_include_directories(trg_settings PUBLIC include)
# Written for C++17: in C++20 and later u8string() is a different type.
set_target_properties(trg_settings PROPERTIES CXX_STANDARD 17)
if(WIN32)
    target_link_libraries(trg_settings PRIVATE winmm)
    target_compile_definitions(trg_settings PRIVATE _CRT_SECURE_NO_WARNINGS)
    # Windows SDKs before 10.0.22000 lack this power throttling flag (its value there is 0x4); the call ignores it on
    # Windows 10, which does not know it.
    include(CheckSymbolExists)
    check_symbol_exists(PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION "windows.h" CRACKDOWN_HAS_PPT_IGNORE_TIMER)
    if(NOT CRACKDOWN_HAS_PPT_IGNORE_TIMER)
        target_compile_definitions(trg_settings PRIVATE PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION=0x4)
    endif()
endif()
