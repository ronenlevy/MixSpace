cmake_minimum_required(VERSION 3.24)

project(MixSpace VERSION 0.0.1)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_XCODE_GENERATE_SCHEME OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CPM_DOWNLOAD_VERSION 0.34.0)
set(CPM_DOWNLOAD_LOCATION "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")

if (NOT EXISTS ${CPM_DOWNLOAD_LOCATION})
    message(STATUS "Downloading CPM.cmake to ${CPM_DOWNLOAD_LOCATION}")
    file(DOWNLOAD https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake ${CPM_DOWNLOAD_LOCATION})
endif ()

include(${CPM_DOWNLOAD_LOCATION})

CPMAddPackage(
    NAME juce
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG origin/master
)

set(SourceFiles
        Source/Main.cpp
        Source/AppRoot.h
        Source/AppRoot.cpp
        Source/MainComponent.h
        Source/MainComponent.cpp
        Source/UI/StartScreenComponent.h
        Source/UI/StartScreenComponent.cpp
        Source/UI/GlassButtonLookAndFeel.h
        Source/UI/GlassButtonLookAndFeel.cpp
        Source/StemSeparation/StemSeparationRunner.h
        Source/StemSeparation/StemSeparationRunner.cpp
        Source/UI/BubbleComponent.h
        Source/UI/BubbleComponent.cpp
        Source/UI/BubbleDepthPresenter.h
        Source/UI/BubbleDepthPresenter.cpp
        Source/UI/TrackStrip.h
        Source/UI/TrackStrip.cpp
        Source/UI/TrackControlPanel.h
        Source/UI/TrackControlPanel.cpp
        Source/UI/StudioMonitorComponent.h
        Source/UI/StudioMonitorComponent.cpp
        Source/Models/BubbleState.h
        Source/Constants/FileNames.h
        Source/Constants/DefaultValues.h
        Source/AudioAnalysis/AudioAnalayzer.cpp
        Source/AudioAnalysis/AudioAnalayzer.h
        Source/AudioAnalysis/DepthRanker.cpp
        Source/AudioAnalysis/DepthRanker.h
        Source/AudioTrack/AudioTrack.cpp
        Source/AudioTrack/AudioTrack.h
        Source/AudioTrack/TrackColourPalette.cpp
        Source/AudioTrack/TrackColourPalette.h
        Source/NCAbackground/NcaParams.h
        Source/NCAbackground/NcaEngine.h
        Source/NCAbackground/NcaEngine.cpp
)

set(ONNXRUNTIME_PREFIX /opt/homebrew/opt/onnxruntime)

juce_add_gui_app(${PROJECT_NAME}
        COMPANY_NAME theaudioprogrammer
        PRODUCT_NAME "MixSpace"
)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SourceFiles})

target_sources(${PROJECT_NAME} PRIVATE ${SourceFiles})

target_include_directories(${PROJECT_NAME} PRIVATE ${ONNXRUNTIME_PREFIX}/include/onnxruntime)

set_target_properties(${PROJECT_NAME} PROPERTIES
        BUILD_RPATH "${ONNXRUNTIME_PREFIX}/lib"
        INSTALL_RPATH "${ONNXRUNTIME_PREFIX}/lib"
)

target_compile_definitions(${PROJECT_NAME}
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(${PROJECT_NAME}
        PUBLIC
        juce::juce_analytics
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_opengl
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
        ${ONNXRUNTIME_PREFIX}/lib/libonnxruntime.dylib
)
