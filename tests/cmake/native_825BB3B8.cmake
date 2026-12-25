# native_825BB3B8_tests (Windows x64): src/native_825BB3B8.cpp against the recompiled sub_825BB3B8 and the four vector
# helpers it calls, extracted from the local generated/default tree at configure time as in decomp_originals.cmake.
# The test builds the native twice (as the port builds it, and the coverage build: one sprite per chunk, branch
# counters) and compiles every unit with -O2 -msse4.1 -ffp-contract=off. Without generated code the test is not added.
# No guest code is kept in the repository.

set(_n825_generated "${CMAKE_CURRENT_SOURCE_DIR}/../generated/default")
if(WIN32 AND CMAKE_SYSTEM_PROCESSOR MATCHES "AMD64|x86_64" AND EXISTS "${_n825_generated}/codegen.partition.json")
    set(_n825_partition "${_n825_generated}/codegen.partition.json")
    set(_n825_dir "${CMAKE_CURRENT_BINARY_DIR}/native_825BB3B8")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_n825_partition}")
    file(READ "${_n825_partition}" _n825_json)
    set(_n825_found TRUE)
    foreach(_address 825BB3B8 821865F0 82186B40 8213BAB0 8213BB18)
        string(REGEX MATCH "\"${_address}\": [0-9]+" _pair "${_n825_json}")
        if(NOT _pair)
            message(WARNING "native_825BB3B8_tests: ${_address} is not in ${_n825_partition}")
            set(_n825_found FALSE)
            continue()
        endif()
        string(REGEX REPLACE "^.*: " "" _index "${_pair}")
        file(READ "${_n825_generated}/crackdown_recomp.${_index}.cpp" _text)
        string(FIND "${_text}" "DEFINE_REX_FUNC(sub_${_address}) {" _start)
        if(_start EQUAL -1)
            message(WARNING "native_825BB3B8_tests: sub_${_address} not found in crackdown_recomp.${_index}.cpp")
            set(_n825_found FALSE)
            continue()
        endif()
        string(SUBSTRING "${_text}" ${_start} -1 _text)
        string(FIND "${_text}" "\n}\n" _end)
        math(EXPR _length "${_end} + 3")
        string(SUBSTRING "${_text}" 0 ${_length} _body)
        file(WRITE "${_n825_dir}/sub_${_address}.inc.new" "${_body}")
        configure_file("${_n825_dir}/sub_${_address}.inc.new" "${_n825_dir}/sub_${_address}.inc" COPYONLY)
    endforeach()

    if(_n825_found)
        add_library(native_825BB3B8_coverage OBJECT "${CRACKDOWN_SRC_DIR}/native_825BB3B8.cpp")
        target_compile_definitions(native_825BB3B8_coverage PRIVATE NATIVE_825BB3B8_COVERAGE NATIVE_825BB3B8_CHUNK=1
                                   NATIVE_825BB3B8_NAME=native_825BB3B8_cov)
        add_executable(native_825BB3B8_tests native_825BB3B8_tests.cpp native_825BB3B8_oracle_body.cpp
                       native_825BB3B8_oracle_helpers.cpp "${CRACKDOWN_SRC_DIR}/native_825BB3B8.cpp"
                       $<TARGET_OBJECTS:native_825BB3B8_coverage>)
        set_property(SOURCE native_825BB3B8_tests.cpp APPEND PROPERTY COMPILE_DEFINITIONS NATIVE_825BB3B8_COVERAGE)
        foreach(_target native_825BB3B8_coverage native_825BB3B8_tests)
            target_include_directories(${_target} PRIVATE "${CRACKDOWN_SRC_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}"
                                       "${_n825_dir}" "${_n825_generated}")
            target_include_directories(${_target} SYSTEM PRIVATE "${CRACKDOWN_SDK_DIR}/include"
                                       "${CRACKDOWN_SDK_DIR}/include/tracy")
            target_compile_definitions(${_target} PRIVATE SPDLOG_COMPILED_LIB SPDLOG_FMT_EXTERNAL NOMINMAX
                                       WIN32_LEAN_AND_MEAN)
            target_compile_options(${_target} PRIVATE -O2 -msse4.1 -ffp-contract=off)
        endforeach()
        add_test(NAME native_825BB3B8_tests COMMAND native_825BB3B8_tests --seeds 1000 --nobench)
        add_dependencies(crackdown_tests native_825BB3B8_tests)
        message(STATUS "native_825BB3B8_tests: sub_825BB3B8 and its helpers extracted from generated/default")
    endif()
endif()
