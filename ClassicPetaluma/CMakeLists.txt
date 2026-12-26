cmake_minimum_required(VERSION 3.22)

project(ClassicPetaluma VERSION 0.1.2 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# 8.0.12 is the first version used here that carries the ASIO headers, so the Windows app needs no separate SDK folder.
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.12
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(ClassicPetaluma
    COMPANY_NAME "Umberfield Audio"
    PLUGIN_MANUFACTURER_CODE uFx1
    PLUGIN_CODE ClPe
    FORMATS VST3 Standalone AU
    PRODUCT_NAME "Classic Petaluma"
    BUNDLE_ID com.ufxaudio.classicpetaluma
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/icon.png"
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Classic Petaluma needs your audio input to process it."
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx Distortion)

# JUCE has just made an .ico or .icns from icon.png. Ours go in their place: they have a simpler drawing for the small sizes.
get_target_property(icon_dir ClassicPetaluma JUCE_GENERATED_SOURCES_DIRECTORY)
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    configure_file(assets/icon/icon.ico "${icon_dir}/icon.ico" COPYONLY)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    configure_file(assets/icon/icon.icns "${icon_dir}/Icon.icns" COPYONLY)
endif()

juce_add_binary_data(PetalumaData NAMESPACE PetalumaData HEADER_NAME PetalumaData.h SOURCES
    assets/jukebox.jpg
    assets/SpecialElite.ttf
    assets/JosefinSans-SemiBold.ttf
    assets/JosefinSans-Bold.ttf)

target_sources(ClassicPetaluma PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/Look.h
    Source/UserPresets.h
    Source/Emblem.h
    Source/dsp/AmpCore.h
    Source/dsp/GraphicEq.h
    Source/dsp/PowerHouse.h
    Source/dsp/Petaluma.h)

# the app's own window, shared by every Umberfield plugin: a maximize button, and a corner grip that stops at the screen's edges
target_sources(ClassicPetaluma_Standalone PRIVATE Source/StandaloneApp.cpp)
target_compile_definitions(ClassicPetaluma_Standalone PRIVATE JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1)

target_compile_definitions(ClassicPetaluma PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    $<$<PLATFORM_ID:Windows>:JUCE_ASIO=1>)

target_link_libraries(ClassicPetaluma
    PRIVATE
        PetalumaData
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# JUCE-free test of the sound engine
enable_testing()
add_executable(ClassicPetalumaDspTest tests/DspTest.cpp)
add_test(NAME ClassicPetalumaDspTest COMMAND ClassicPetalumaDspTest)
