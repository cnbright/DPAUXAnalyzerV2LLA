cmake_minimum_required(VERSION 3.13)

project(DisplayPortAUXAnalyzerV2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/AnalyzerSDK")
include("${CMAKE_CURRENT_SOURCE_DIR}/AnalyzerSDK/AnalyzerSDKConfig.cmake")

add_library(DisplayPortAUXAnalyzerV2 SHARED
    source/DisplayPortAUXAnalyzer.cpp
    source/DisplayPortAUXAnalyzer.h
    source/DisplayPortAUXAnalyzerResults.cpp
    source/DisplayPortAUXAnalyzerResults.h
    source/DisplayPortAUXAnalyzerSettings.cpp
    source/DisplayPortAUXAnalyzerSettings.h
    source/DisplayPortAUXSimulationDataGenerator.cpp
    source/DisplayPortAUXSimulationDataGenerator.h
)

target_compile_definitions(DisplayPortAUXAnalyzerV2 PRIVATE LOGIC2)
target_link_libraries(DisplayPortAUXAnalyzerV2 PRIVATE Saleae::AnalyzerSDK)
target_include_directories(DisplayPortAUXAnalyzerV2 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/source")

if(MSVC)
    target_compile_options(DisplayPortAUXAnalyzerV2 PRIVATE /W3)
else()
    target_compile_options(DisplayPortAUXAnalyzerV2 PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

set_target_properties(DisplayPortAUXAnalyzerV2 PROPERTIES
    PREFIX ""
    OUTPUT_NAME "DisplayPortAUXAnalyzerV2"
)
