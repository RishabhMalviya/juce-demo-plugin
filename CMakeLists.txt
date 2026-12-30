cmake_minimum_required(VERSION 3.22)

project(MyPlugin VERSION 0.0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
string(CONCAT JUCE_REPO_URL "https://" "github" ".com/" "juce-framework" "/JUCE.git")
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY ${JUCE_REPO_URL}
    GIT_TAG        9.0.7
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

set(PLUGIN_FORMATS VST3)
if(APPLE)
    list(APPEND PLUGIN_FORMATS AU)
endif()
juce_add_plugin(MyPlugin
    COMPANY_NAME             "MyCompany"
    BUNDLE_ID                "com.mycompany.myplugin"
    IS_SYNTH                 FALSE
    NEEDS_MIDI_INPUT         FALSE
    NEEDS_MIDI_OUTPUT        FALSE
    IS_MIDI_EFFECT           FALSE
    COPY_PLUGIN_AFTER_BUILD  TRUE
    PLUGIN_MANUFACTURER_CODE Mcmp
    PLUGIN_CODE              Mplg
    FORMATS                  ${PLUGIN_FORMATS}
    PRODUCT_NAME             "MyPlugin"
)

target_sources(MyPlugin
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(MyPlugin
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(MyPlugin
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
