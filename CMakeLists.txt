# crackdown - ReXGlue Recompiled Project
#
# SDK wiring lives in cmake/rexglue_pregenerated.cmake; the recompiled guests (base game and Title Update 6) in
# cmake/crackdown_guests.cmake.

cmake_minimum_required(VERSION 3.25)
project(crackdown VERSION 0.6.2 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Where tools/codegen.ps1 and tools/package-linux.sh unpack the pinned SDK.
if(WIN32)
    set(CRACKDOWN_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tools/rexglue/win-amd64")
else()
    set(CRACKDOWN_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tools/rexglue/linux-amd64")
endif()
list(APPEND CMAKE_PREFIX_PATH "${CRACKDOWN_SDK_DIR}")

get_property(_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT _multi_config AND NOT CMAKE_BUILD_TYPE MATCHES "^(Debug|RelWithDebInfo|Release)$")
    message(FATAL_ERROR "Set CMAKE_BUILD_TYPE to Debug, RelWithDebInfo or Release (the presets and tools/build.ps1 "
        "do): the ReXGlue runtime and GPU plugin are checked per configuration")
endif()

# Release binaries must not carry the build machine's folders (__FILE__ in log calls).
add_compile_options("$<$<CONFIG:Release>:-fmacro-prefix-map=${CMAKE_CURRENT_SOURCE_DIR}=.>")

include(cmake/rexglue_pregenerated.cmake)

# The player settings store (trg::SettingsStore, trg::TextFileSettings) and the process scheduling helper,
# kept from TRG Launcher 1.1.0 (MIT, TekRantGaming) in third_party/trg.
add_subdirectory(third_party/trg)

set(CRACKDOWN_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/achievements_input.cpp
    src/achievements_overlay.cpp
    src/active_log.cpp
    src/aspect_render.cpp
    src/audio_mixer_priority.cpp
    src/audio_guest_sync.cpp
    src/audio_pcm_firewall.cpp
    src/audio_wave_timeout.cpp
    src/cache_device.cpp
    src/character_step_fixes.cpp
    src/crowd_step_fixes.cpp
    src/cheat_hooks.cpp
    src/cheat_menu_input.cpp
    src/cheat_menu_overlay.cpp
    src/cheats.cpp
    src/content_fs.cpp
    src/content_install.cpp
    src/content_state.cpp
    src/crash_report.cpp
    src/decomp/leaf_batch1.cpp
    src/decomp/leaf_batch2.cpp
    src/decomp/leaf_batch3.cpp
    src/decomp/leaf_batch4.cpp
    src/decomp/leaf_batch5.cpp
    src/decomp/leaf_batch6.cpp
    src/decomp/leaf_batch7.cpp
    src/decomp/leaf_batch8.cpp
    src/decomp/leaf_batch9.cpp
    src/decomp/leaf_batch10.cpp
    src/decomp/leaf_batch11.cpp
    src/decomp/leaf_batch12.cpp
    src/decomp/leaf_batch13.cpp
    src/crt_native.cpp
    src/dlc.cpp
    src/entity_registry.cpp
    src/font_atlas.cpp
    src/font_rerender.cpp
    src/frame_pacing.cpp
    src/frame_rate.cpp
    src/game_files.cpp
    src/glyph_overlay.cpp
    src/gpu_fence_wait.cpp
    src/graphics_adapters.cpp
    src/guest_fault_log.cpp
    src/guest_image.cpp
    src/hang_watchdog.cpp
    src/hle_capture.cpp
    src/hle_records.cpp
    src/single_tile_scene.cpp
    src/log_filter.cpp
    src/log_path.cpp
    src/main_menu_quit.cpp
    src/massive_server_guard.cpp
    src/mouse_look.cpp
    src/nan_guards.cpp
    src/orb_map.cpp
    src/physics_telemetry.cpp
    src/platform.cpp
    src/save_compat.cpp
    src/save_generation.cpp
    src/session_log.cpp
    src/settings.cpp
    src/settings_file.cpp
    src/startup_selection.cpp
    src/stfs.cpp
    src/title_compat.cpp
    src/title_language.cpp
    src/title_update.cpp
    src/user_data.cpp
    src/vehicle_action_step.cpp
    src/visibility_grid_guard.cpp
    src/window_host.cpp
    src/xdvdfs.cpp
    src/skip_intro.cpp
    src/ui_fonts.cpp
)
# Stricter checks for the project's own C++ only: not the generated code, the SDK headers (system includes) or the SDK
# sources rexglue_configure_target adds to this target.
set(CRACKDOWN_WARNINGS -Wall -Wextra
    -Wshadow-all -Wimplicit-fallthrough -Wnull-dereference -Wformat=2 -Wundef -Wcast-qual -Wextra-semi
    -Wunreachable-code-aggressive -Wconditional-uninitialized -Wloop-analysis -Wrange-loop-analysis -Wcomma
    -Wunused-member-function -Wunused-template -Wdeprecated -Wsuggest-override -Wnewline-eof)
set_property(SOURCE ${CRACKDOWN_SOURCES} APPEND PROPERTY COMPILE_OPTIONS
    "$<$<COMPILE_LANG_AND_ID:CXX,Clang,AppleClang>:${CRACKDOWN_WARNINGS}>")

if(WIN32)
    # Resource 1 is the first icon in the executable: Explorer, and SDL's window class, use it. The icon is
    # generated from packaging/icons/app-icon.svg by tools/make-app-icon.py and is committed to the repository.
    enable_language(RC)
    set(CRACKDOWN_ICON "${CMAKE_CURRENT_SOURCE_DIR}/packaging/icons/app-icon.ico")
    if(EXISTS "${CRACKDOWN_ICON}")
        set(CRACKDOWN_RC_ICON_LINE "1 ICON \"${CRACKDOWN_ICON}\"")
    else()
        set(CRACKDOWN_RC_ICON_LINE "")
        message(STATUS "No packaging/icons/app-icon.ico: the executable gets no icon (run tools/make-app-icon.py)")
    endif()
    string(REPLACE "\\" "/" CRACKDOWN_RC_ICON_LINE "${CRACKDOWN_RC_ICON_LINE}")
    set(CRACKDOWN_VERSION_COMMA "${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},0")
    set(CRACKDOWN_EXE_NAME crackdown)
    configure_file(packaging/windows/crackdown.rc.in "${CMAKE_CURRENT_BINARY_DIR}/crackdown.rc" @ONLY)
    if(EXISTS "${CRACKDOWN_ICON}")
        set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/crackdown.rc" PROPERTIES OBJECT_DEPENDS "${CRACKDOWN_ICON}")
    endif()
    list(APPEND CRACKDOWN_SOURCES "${CMAKE_CURRENT_BINARY_DIR}/crackdown.rc")
    add_executable(crackdown WIN32 ${CRACKDOWN_SOURCES})
    set(CRACKDOWN_APP_MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows/crackdown.manifest")
    target_link_options(crackdown PRIVATE "LINKER:/MANIFESTINPUT:${CRACKDOWN_APP_MANIFEST}")
    set_property(TARGET crackdown APPEND PROPERTY LINK_DEPENDS "${CRACKDOWN_APP_MANIFEST}")
else()
    add_executable(crackdown ${CRACKDOWN_SOURCES})
endif()

rexglue_setup_host_target(crackdown GPU_PLUGINS xenos)
target_link_libraries(crackdown PRIVATE trg::settings)

# Test branch: the GPU through Any360 (any360::sys + any360::gfx) behind the any360_gpu setting
# (src/any360_graphics.cpp). Any360's layers come from its checkout, built with this toolchain.
set(CRACKDOWN_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../any360" CACHE PATH "Any360 checkout (github.com/GaetanVigner/Any360)")
set(ANY360_REFERENCE_SDK "${CRACKDOWN_SDK_DIR}" CACHE PATH "ReXGlue SDK install Any360 builds against" FORCE)
# The XMA decoder (audio group): Any360 builds the SDK's FFmpeg itself (its layer/sys/third_party/ffmpeg), with
# FFmpeg's x86 assembly when NASM is found (on the PATH, else tools/nasm: tools/get-nasm.ps1; Linux: the nasm
# package); without it, its C version. ANY360_FFMPEG_INCLUDE is for ANY360_FFMPEG_VENDORED=OFF (the SDK's libraries).
find_program(ANY360_NASM nasm HINTS "${CMAKE_CURRENT_SOURCE_DIR}/tools/nasm"
             DOC "NASM, for FFmpeg's x86 assembly in Any360's XMA decoder (absent: its C versions)")
set(ANY360_FFMPEG_INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/../crackdown-xbox360-recompiled/out/rexglue-sdk-src/thirdparty/FFmpeg"
    CACHE PATH "FFmpeg headers of the ReXGlue SDK (thirdparty/FFmpeg of its source), with ANY360_FFMPEG_VENDORED=OFF")
add_subdirectory("${CRACKDOWN_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(crackdown PRIVATE any360_host_rexglue)
# Line tables for Any360's code (not the recompiled title's) and a PDB, for profiles symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(crackdown PRIVATE "-Wl,/DEBUG")
endif()
target_compile_definitions(crackdown PRIVATE
    CRACKDOWN_PORT_VERSION="${PROJECT_VERSION}")

if(WIN32)
    target_link_libraries(crackdown PRIVATE shcore synchronization dxgi dbghelp)
    # The SDK stages its DLLs only when the program links, so a rebuilt runtime or GPU plugin has to make it link
    # again; the check and staging targets below and tools/build.ps1 also verify the staged copies.
    foreach(_sdk_dll rexruntime rexruntimed rexruntimerd rexgpu-xenos rexgpu-xenosd rexgpu-xenosrd)
        if(EXISTS "${CRACKDOWN_SDK_DIR}/bin/${_sdk_dll}.dll")
            set_property(TARGET crackdown APPEND PROPERTY LINK_DEPENDS "${CRACKDOWN_SDK_DIR}/bin/${_sdk_dll}.dll")
        endif()
    endforeach()
else()
    # The SDK stages the runtime beside the program only on Windows and macOS; the RPATH is $ORIGIN.
    add_custom_command(TARGET crackdown POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:crackdown>"
        VERBATIM
    )
    foreach(_sdk_lib rexruntime rexruntimed rexruntimerd rexgpu-xenos rexgpu-xenosd rexgpu-xenosrd)
        if(EXISTS "${CRACKDOWN_SDK_DIR}/lib/lib${_sdk_lib}.so")
            set_property(TARGET crackdown APPEND PROPERTY LINK_DEPENDS "${CRACKDOWN_SDK_DIR}/lib/lib${_sdk_lib}.so")
        endif()
    endforeach()
endif()

# Every build checks that tools/rexglue holds the runtime and GPU plugin built from the patches, and that the
# copies next to the program are those; tools/build.ps1 and tools/build.sh rebuild them when they are not.
if(WIN32)
    # Windows PowerShell has a fixed path, unlike a Store pwsh; the module path a parent pwsh sets breaks it.
    find_program(CRACKDOWN_WINDOWS_POWERSHELL NAMES powershell REQUIRED)
    set(CRACKDOWN_REXGLUE_CHECK "${CMAKE_COMMAND}" -E env --unset=PSModulePath
        "${CRACKDOWN_WINDOWS_POWERSHELL}" -NoProfile -ExecutionPolicy Bypass
        -File "${CMAKE_CURRENT_SOURCE_DIR}/tools/build-patched-rexruntime.ps1" -Check -Config $<CONFIG>)
    set(CRACKDOWN_REXGLUE_STAGED -Staged)
else()
    find_program(CRACKDOWN_BASH bash REQUIRED)
    set(CRACKDOWN_REXGLUE_CHECK "${CRACKDOWN_BASH}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/build-patched-rexruntime.sh"
        --check "${CRACKDOWN_SDK_DIR}" --config $<CONFIG>)
    set(CRACKDOWN_REXGLUE_STAGED --staged)
endif()
add_custom_target(crackdown_rexglue_check COMMAND ${CRACKDOWN_REXGLUE_CHECK} VERBATIM)
add_dependencies(crackdown crackdown_rexglue_check)
add_custom_target(crackdown_rexglue_staging ALL
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE:rex::gpu-xenos>"
        "$<TARGET_FILE_DIR:crackdown>"
    COMMAND ${CRACKDOWN_REXGLUE_CHECK} ${CRACKDOWN_REXGLUE_STAGED} "$<TARGET_FILE_DIR:crackdown>"
    VERBATIM
)
add_dependencies(crackdown_rexglue_staging crackdown)

# ThinLTO in Release and RelWithDebInfo; the runtime and GPU plugin are prebuilt. Debug compiles at -O0, which marks
# every function optnone, so LTO would optimize nothing there.
function(crackdown_enable_thinlto target)
    set(_lto "$<CONFIG:Release,RelWithDebInfo>")
    if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
        # lld-link runs the LTO backend at -O2 unless told otherwise; Release compiles at -O3.
        set(_link -flto=thin "$<$<CONFIG:Release>:-Wl,/opt:lldlto=3>"
            "-Wl,/lldltocache:${CMAKE_BINARY_DIR}/lto-cache")
    elseif(UNIX AND NOT APPLE AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        set(_link -flto=thin -fuse-ld=lld "-Wl,--thinlto-cache-dir=${CMAKE_BINARY_DIR}/lto-cache")
    else()
        return()
    endif()
    target_compile_options(${target} PRIVATE "$<$<AND:${_lto},$<COMPILE_LANGUAGE:CXX>>:-flto=thin>")
    get_target_property(_type ${target} TYPE)
    if(NOT _type STREQUAL "OBJECT_LIBRARY")
        target_link_options(${target} PRIVATE "$<${_lto}:${_link}>")
    endif()
endfunction()
crackdown_enable_thinlto(crackdown)

include(cmake/crackdown_guests.cmake)

# The runtime reads its cvars from <exe dir>/crackdown.toml.
add_custom_command(TARGET crackdown POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/config/crackdown.toml"
        "$<TARGET_FILE_DIR:crackdown>"
    VERBATIM
)

# The button glyph sheet the font overlay reads from <exe dir>/glyphs (src/glyph_overlay.cpp).
add_custom_command(TARGET crackdown POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:crackdown>/glyphs"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/packaging/glyphs/button_glyphs.dds"
        "${CMAKE_CURRENT_SOURCE_DIR}/packaging/glyphs/button_glyphs.toml"
        "$<TARGET_FILE_DIR:crackdown>/glyphs"
    VERBATIM
)

# Runtime-linked tests, not part of the default build. Each copies the runtime next to itself; tools/test.ps1 runs the
# pure-logic tests in tests/ without the runtime.
function(crackdown_add_runtime_test name source)
    add_executable(${name} EXCLUDE_FROM_ALL "tests/${source}")
    target_link_libraries(${name} PRIVATE rex::runtime)
    target_compile_options(${name} PRIVATE -Wall -Wextra)
    add_custom_command(TARGET ${name} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:${name}>"
        VERBATIM
    )
    if(NOT WIN32)
        set_target_properties(${name} PROPERTIES BUILD_RPATH "$ORIGIN")
    endif()
endfunction()
crackdown_add_runtime_test(crackdown_physical_heap_stress physical_heap_stress.cpp)
crackdown_add_runtime_test(crackdown_title_thread_shutdown_tests title_thread_shutdown_tests.cpp)
crackdown_add_runtime_test(crackdown_shutdown_order_tests shutdown_order_tests.cpp)

# Log file selection and the Detailed logging filter need the runtime's logger registry.
function(crackdown_add_logging_test name)
    add_executable(${name} EXCLUDE_FROM_ALL ${ARGN})
    target_include_directories(${name} PRIVATE src)
    target_compile_options(${name} PRIVATE -Wall -Wextra)
    target_link_libraries(${name} PRIVATE rex::runtime)
    if(WIN32)
        target_link_libraries(${name} PRIVATE shell32)
    endif()
    add_custom_command(TARGET ${name} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:${name}>"
        VERBATIM
    )
    if(NOT WIN32)
        set_target_properties(${name} PROPERTIES BUILD_RPATH "$ORIGIN")
    endif()
endfunction()
crackdown_add_logging_test(crackdown_active_log_tests
    tests/active_log_tests.cpp
    src/active_log.cpp
    src/log_filter.cpp
)
crackdown_add_logging_test(crackdown_log_filter_tests
    tests/log_filter_tests.cpp
    src/active_log.cpp
    src/crash_report.cpp
    src/log_filter.cpp
    src/session_log.cpp
)
target_compile_definitions(crackdown_log_filter_tests PRIVATE CRACKDOWN_SRC_DIR="${CMAKE_CURRENT_SOURCE_DIR}/src")

# RenderDoc detection test (Linux; the fake library goes into renderdoc/, out of reach of the runtime's RUNPATH).
if(UNIX AND NOT APPLE)
    add_library(crackdown_fake_renderdoc SHARED EXCLUDE_FROM_ALL tests/fake_renderdoc.cpp)
    set_target_properties(crackdown_fake_renderdoc PROPERTIES OUTPUT_NAME renderdoc
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/renderdoc")
    crackdown_add_runtime_test(crackdown_renderdoc_detect_tests renderdoc_detect_tests.cpp)
    target_link_libraries(crackdown_renderdoc_detect_tests PRIVATE rex::renderdoc ${CMAKE_DL_LIBS})
    add_dependencies(crackdown_renderdoc_detect_tests crackdown_fake_renderdoc)
endif()

# Writes the decrypted guest image of the supported XEX (the input of tools/make-app-icon.py and of the analysis
# tools): cmake --build <dir> --target crackdown_dump_image
add_executable(crackdown_dump_image EXCLUDE_FROM_ALL tools/dump_image/main.cpp)
target_link_libraries(crackdown_dump_image PRIVATE rex::runtime)
add_custom_command(TARGET crackdown_dump_image POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:crackdown_dump_image>"
    VERBATIM
)
