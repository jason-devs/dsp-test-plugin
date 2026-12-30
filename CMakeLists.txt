cmake_minimum_required(VERSION 3.22)

project(DSPTestPlugin VERSION 0.0.0)

# C++ configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# CPM
include(cmake/CPM.cmake)

# JUCE
CPMAddPackage(
    NAME JUCE
    GITHUB_REPOSITORY juce-framework/JUCE
    GIT_TAG 8.0.12
    OPTIONS
        "JUCE_BUILD_EXAMPLES OFF"
        "JUCE_BUILD_EXTRAS OFF"
)

# Plugin definition
juce_add_plugin(DSPTestPlugin
    COMPANY_NAME "Otherfield Audio"
    BUNDLE_ID "com.otherfieldaudio.dsptest"

    PLUGIN_MANUFACTURER_CODE Otfl
    PLUGIN_CODE Dspt

    PRODUCT_NAME "DSP Test"

    FORMATS
        AU
        VST3
        Standalone

    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE

    EDITOR_WANTS_KEYBOARD_FOCUS FALSE

    COPY_PLUGIN_AFTER_BUILD TRUE
)

# Avoid mismatch build failure
target_compile_definitions(DSPTestPlugin
    PRIVATE
        JUCE_VST3_CAN_REPLACE_VST2=0
)

# Source files
target_sources(DSPTestPlugin
    PRIVATE
        src/audio_processor.cpp
        include/audio_processor.h
)

# Header directory
target_include_directories(DSPTestPlugin
    PRIVATE
        include
)

# C++20
target_compile_features(DSPTestPlugin
    PRIVATE
        cxx_std_20
)

# JUCE modules and recommended configuration
target_link_libraries(DSPTestPlugin
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_gui_extra

        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Generate JUCE header
juce_generate_juce_header(DSPTestPlugin)
