cmake_minimum_required(VERSION 3.16)

project(BrainVisualizer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets 3DCore 3DRender 3DInput 3DLogic 3DExtras)

# Include current directory so it can find Amplifier_LIB.h
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/lsl/include
    ${CMAKE_CURRENT_SOURCE_DIR} 
)

set(PROJECT_SOURCES
    main.cpp
    Config.h
    DSPFilters.h
    MainWindow.h
    MainWindow.cpp
    BrainHeatmapMaterial.h
    BrainHeatmapMaterial.cpp
    EEGGraphWidget.h
    BrainRotator.h
    LSLReceiver.h
    LSLReceiver.cpp
    SourceEstimator.h
    SourceEstimator.cpp
    LiveAmpWidget.h
    LiveAmpWidget.cpp
)

add_executable(BrainVisualizer ${PROJECT_SOURCES})

target_link_libraries(BrainVisualizer PRIVATE 
    Qt6::Core 
    Qt6::Gui 
    Qt6::Widgets
    Qt6::3DCore 
    Qt6::3DRender 
    Qt6::3DInput 
    Qt6::3DLogic 
    Qt6::3DExtras
    
    # ---------------------------------------------------------
    # FIX: MSVC strictly requires the .lib files, not .dll files!
    # Ensure lsl.lib is located here, or adjust the path if it is in lsl/bin/
    # ---------------------------------------------------------
    ${CMAKE_CURRENT_SOURCE_DIR}/lsl/lib/lsl.lib
    ${CMAKE_CURRENT_SOURCE_DIR}/LiveAmpLib2.lib
)

add_custom_command(TARGET BrainVisualizer POST_BUILD
    # 1. Copy LSL DLL so Windows can run the app
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/lsl/bin/lsl.dll"
    $<TARGET_FILE_DIR:BrainVisualizer>
    
    # 2. Copy LiveAmp DLL so Windows can run the app
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/LiveAmpLib2.dll"
    $<TARGET_FILE_DIR:BrainVisualizer>
)