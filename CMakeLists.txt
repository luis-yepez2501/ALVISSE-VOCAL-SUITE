cmake_minimum_required(VERSION 3.22)
project(ALVISSE_VOCAL_SUITE VERSION 0.1.0)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

# Embedded visual assets: the reference UI is compiled into the plugin.
juce_add_binary_data(ALVISSE_UI_ASSETS
    SOURCES
        Assets/ReferenceUI.webp
)

juce_add_plugin(ALVISSE_VOCAL_SUITE
    COMPANY_NAME "ALVISSE"
    PRODUCT_NAME "ALVISSE VOCAL SUITE"
    PLUGIN_MANUFACTURER_CODE Alvs
    PLUGIN_CODE Avs1
    FORMATS VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx
)

juce_generate_juce_header(ALVISSE_VOCAL_SUITE)

target_sources(ALVISSE_VOCAL_SUITE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(ALVISSE_VOCAL_SUITE PRIVATE cxx_std_17)

target_link_libraries(ALVISSE_VOCAL_SUITE PRIVATE
    ALVISSE_UI_ASSETS
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
)

target_compile_definitions(ALVISSE_VOCAL_SUITE PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
