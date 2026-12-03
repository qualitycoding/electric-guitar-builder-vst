cmake_minimum_required(VERSION 3.31.6)
project(electric_guitar_builder_vst VERSION 0.1.0 LANGUAGES CXX)
if(MSVC)
  # M_PI etc. are gated behind _USE_MATH_DEFINES on MSVC and must be
  # defined before any <cmath> inclusion, so set it globally here.
  add_compile_definitions(_USE_MATH_DEFINES)
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The render inner loop is written for SIMD (4-lane, branch-free). Enable
# x86-64-v2 (SSE4.1, 2009+) when the compiler supports it; everything still
# compiles and runs correctly without it.
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-march=x86-64-v2" EGB_HAS_X86_64_V2)
if(EGB_HAS_X86_64_V2)
  add_compile_options(-march=x86-64-v2)
endif()
# The modal accumulation pass has an 8-oscillator (2x 4-double) SIMD path
# gated on __AVX2__. Lane arithmetic is per-oscillator and identical across
# lane widths, so renders stay bit-identical (T-010).
if(MSVC)
  check_cxx_compiler_flag("/arch:AVX2" EGB_HAS_AVX2)
else()
  check_cxx_compiler_flag("-mavx2" EGB_HAS_AVX2)
endif()
if(EGB_HAS_AVX2)
  if(MSVC)
    add_compile_options(/arch:AVX2)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
      # clang-cl: same no-contraction rule as the GCC/clang build so renders
      # stay bit-identical to the recorded reference values.
      add_compile_options(/clang:-ffp-contract=off)
    endif()
  else()
    # -ffp-contract=off: the SSE2 build has no FMA, so contraction must stay
    # disabled to keep renders bit-identical to the recorded reference values.
    add_compile_options(-mavx2 -ffp-contract=off)
  endif()
endif()
# Floating-point contraction must also be off where the AVX2 flag does not apply (ARM64 builds): otherwise the compiler
# fuses multiply-adds differently in the vector loop and in the tail loop, so the same note renders with last-bit
# differences for different host block sizes (T-057 failed at block 37 on linux-arm64 and macos-arm64, D-046).
if(NOT MSVC AND NOT EGB_HAS_AVX2)
  check_cxx_compiler_flag("-ffp-contract=off" EGB_HAS_FP_CONTRACT_OFF)
  if(EGB_HAS_FP_CONTRACT_OFF)
    add_compile_options(-ffp-contract=off)
  endif()
endif()
# An 8-double (AVX-512) modal path was measured here and rejected: on the
# AVX-512 build host the 16-oscillator inner loop is SLOWER under ASan/UBSan
# than the 4-double AVX2 path (73 s vs 62 s ASan; 104 s vs 86 s UBSan per
# T-017 run) — the scalar extract/store traffic and licensing throttling eat
# the wider lanes' gain. The VEC8 branch in engine.cpp stays available but is
# compiled only when __AVX512F__ is defined, which no build flag enables.

get_filename_component(EGB_JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../egb-juce" ABSOLUTE CACHE)
if (NOT EXISTS "${EGB_JUCE_DIR}/modules/juce_core/juce_core.cpp")
  get_filename_component(EGB_JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/JUCE" ABSOLUTE)
endif()

# Minimal JUCE module set, compiled directly (no juceaide/helper tools, so the
# build works on non-executable mounts and minimal hosts). The full JUCE
# add_subdirectory path with the VST3 target is the separate project in
# plugin/CMakeLists.txt (D-046).
add_library(egb_juce STATIC
  ${EGB_JUCE_DIR}/modules/juce_core/juce_core_CompilationTime.cpp
  ${EGB_JUCE_DIR}/modules/juce_core/juce_core.cpp
  ${EGB_JUCE_DIR}/modules/juce_events/juce_events.cpp
  ${EGB_JUCE_DIR}/modules/juce_audio_basics/juce_audio_basics.cpp
  ${EGB_JUCE_DIR}/modules/juce_audio_processors_headless/juce_audio_processors_headless.cpp)
target_include_directories(egb_juce PUBLIC ${EGB_JUCE_DIR}/modules)
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/egb_AppConfig.h
"#pragma once\n"
"#define JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED 1\n"
"#define JUCE_MODULE_AVAILABLE_juce_core 1\n"
"#define JUCE_MODULE_AVAILABLE_juce_events 1\n"
"#define JUCE_MODULE_AVAILABLE_juce_audio_basics 1\n"
"#define JUCE_MODULE_AVAILABLE_juce_audio_processors_headless 1\n")
if(MSVC)
  target_compile_options(egb_juce PUBLIC /FI"${CMAKE_CURRENT_BINARY_DIR}/egb_AppConfig.h")
else()
  target_compile_options(egb_juce PUBLIC -include ${CMAKE_CURRENT_BINARY_DIR}/egb_AppConfig.h)
endif()
target_compile_definitions(egb_juce PUBLIC
  JUCE_GLOBAL_MODULE_SETTINGS=1
  JUCE_STANDALONE_APPLICATION=0
  JUCE_USE_CURL=0
  JUCE_WEB_BROWSER=0
  JUCE_WASAPI=0
  JUCE_DIRECTSOUND=0
  JUCE_ALSA=0
  JUCE_JACK=0
  JUCE_USE_XRANDR=0
  JUCE_USE_XINERAMA=0
  JUCE_USE_XCURSOR=0
  JUCE_USE_XCOMPOSITE=0
  JUCE_USE_XSHM=0
  JUCE_DISPLAY_SPLASH_SCREEN=0
  JUCE_REPORT_APP_USAGE=0
  JUCE_MODAL_LOOPS_PERMITTED=1)
if(APPLE)
  enable_language(OBJCXX)
  # JUCE module headers pull in Cocoa/Foundation on macOS, so every TU that
  # includes them must compile as Objective-C++.
  set_source_files_properties(
    ${EGB_JUCE_DIR}/modules/juce_core/juce_core_CompilationTime.cpp
    ${EGB_JUCE_DIR}/modules/juce_core/juce_core.cpp
    ${EGB_JUCE_DIR}/modules/juce_events/juce_events.cpp
    ${EGB_JUCE_DIR}/modules/juce_audio_basics/juce_audio_basics.cpp
    ${EGB_JUCE_DIR}/modules/juce_audio_processors_headless/juce_audio_processors_headless.cpp
    src/engine.cpp src/plugin_processor.cpp src/vst_processor.cpp src/param_access.cpp src/contract_main.cpp
    PROPERTIES LANGUAGE OBJCXX)
  target_link_libraries(egb_juce PUBLIC
    "-framework Cocoa" "-framework Carbon" "-framework IOKit"
    "-framework CoreServices" "-framework Security"
    "-framework SystemConfiguration" "-framework Accelerate"
    "-framework CoreAudio" "-framework CoreMIDI" "-framework AudioToolbox" pthread)
else()
  if(NOT WIN32)
    target_link_libraries(egb_juce PUBLIC pthread dl rt)
  endif()
endif()

add_library(egb_core STATIC src/engine.cpp src/plugin_processor.cpp src/physics.cpp src/vst_processor.cpp src/param_access.cpp)
target_include_directories(egb_core PUBLIC include)
target_link_libraries(egb_core PUBLIC egb_juce)

add_executable(egb_contract src/contract_main.cpp)
string(SHA256 EGB_LOCK_SHA256 "${CMAKE_CURRENT_SOURCE_DIR}/requirements-lock.txt")
execute_process(COMMAND git rev-parse HEAD WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  OUTPUT_VARIABLE EGB_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
if(EGB_COMMIT STREQUAL "" AND DEFINED ENV{GITHUB_SHA})
  # Container jobs may check out via the REST API (no .git); the Actions
  # sha is the same commit the metadata must record.
  set(EGB_COMMIT "$ENV{GITHUB_SHA}")
endif()
target_compile_definitions(egb_contract PRIVATE
  EGB_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  EGB_COMMIT="${EGB_COMMIT}"
  EGB_LOCK_SHA256="${EGB_LOCK_SHA256}")
target_link_libraries(egb_contract PRIVATE egb_core)

# Amendment 03 demo renderer (S-LISTEN-2)
add_executable(egb_demo src/demo_main.cpp)
target_compile_definitions(egb_demo PRIVATE EGB_COMMIT="${EGB_COMMIT}" EGB_LOCK_SHA256="${EGB_LOCK_SHA256}")
target_link_libraries(egb_demo PRIVATE egb_core)
