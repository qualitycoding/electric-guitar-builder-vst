# Electric Guitar Builder VST3 plug-in (D-046). A separate CMake project: the full JUCE tree via add_subdirectory
# (juceaide, GUI modules), unlike the root project's minimal headless module set used for tests.
#
#   cmake -G Ninja -S plugin -B build-vst3 -DCMAKE_BUILD_TYPE=Release
#   cmake --build build-vst3 --target egb_vst3_VST3
#
# The bundle is written to build-vst3/egb_vst3_artefacts/Release/VST3/Electric Guitar Builder.vst3.
cmake_minimum_required(VERSION 3.31.6)
project(electric_guitar_builder_vst3 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

get_filename_component(EGB_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(EGB_JUCE_DIR "${EGB_ROOT}/third_party/JUCE" CACHE PATH "JUCE at the commit pinned in plan/ENVIRONMENT.md")
if(NOT EXISTS "${EGB_JUCE_DIR}/CMakeLists.txt")
  message(FATAL_ERROR "JUCE not found at ${EGB_JUCE_DIR}; provision the pinned commit first (see plan/ENVIRONMENT.md).")
endif()
add_subdirectory("${EGB_JUCE_DIR}" JUCE)

# Same code-generation rules as the engine build (root CMakeLists.txt): the modal passes are bit-identical across SIMD
# widths only if floating-point contraction stays off, and the AVX2 path is the performance baseline on x86-64.
include(CheckCXXCompilerFlag)
set(EGB_ENGINE_FLAGS "")
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|x64")
  if(MSVC)
    check_cxx_compiler_flag("/arch:AVX2" EGB_HAS_AVX2)
    if(EGB_HAS_AVX2)
      list(APPEND EGB_ENGINE_FLAGS /arch:AVX2)
      if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        list(APPEND EGB_ENGINE_FLAGS /clang:-ffp-contract=off)
      endif()
    endif()
  else()
    check_cxx_compiler_flag("-mavx2" EGB_HAS_AVX2)
    if(EGB_HAS_AVX2)
      list(APPEND EGB_ENGINE_FLAGS -march=x86-64-v2 -mavx2 -ffp-contract=off)
    endif()
  endif()
elseif(NOT MSVC)
  list(APPEND EGB_ENGINE_FLAGS -ffp-contract=off)
endif()

execute_process(COMMAND git rev-parse HEAD WORKING_DIRECTORY "${EGB_ROOT}"
  OUTPUT_VARIABLE EGB_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
if(EGB_COMMIT STREQUAL "" AND DEFINED ENV{GITHUB_SHA})
  set(EGB_COMMIT "$ENV{GITHUB_SHA}")
endif()

juce_add_plugin(egb_vst3
  COMPANY_NAME "qualitycoding"
  PLUGIN_MANUFACTURER_CODE Egbq
  PLUGIN_CODE Egb1
  FORMATS VST3
  PRODUCT_NAME "Electric Guitar Builder"
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  VST3_CATEGORIES Instrument Synth
  COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(egb_vst3 PRIVATE
  plugin_entry.cpp
  ../src/vst_processor.cpp
  ../src/param_access.cpp
  ../src/plugin_processor.cpp
  ../src/engine.cpp
  ../src/physics.cpp)

target_include_directories(egb_vst3 PRIVATE ../include ../src)
# M_PI etc. are gated behind _USE_MATH_DEFINES on MSVC (the root project defines it for every target, see CMakeLists.txt).
target_compile_definitions(egb_vst3 PRIVATE
  _USE_MATH_DEFINES
  EGB_WITH_EDITOR=1
  EGB_COMMIT="${EGB_COMMIT}"
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_DISPLAY_SPLASH_SCREEN=0
  JUCE_REPORT_APP_USAGE=0)
target_compile_options(egb_vst3 PRIVATE ${EGB_ENGINE_FLAGS})
target_link_libraries(egb_vst3
  PRIVATE juce::juce_audio_processors
  PUBLIC juce::juce_recommended_config_flags)
