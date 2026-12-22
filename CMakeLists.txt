cmake_minimum_required(VERSION 3.16)
project(CovidRiskAnalysis VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(CovidRiskAnalysis
    src/main.cpp
    src/FileManager.cpp
    src/QuickSort.cpp
    src/RiskService.cpp
)

file(COPY "${CMAKE_SOURCE_DIR}/data"
     DESTINATION "${CMAKE_BINARY_DIR}")

set_property(TARGET CovidRiskAnalysis PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
)

message(STATUS "Proje dizini: ${CMAKE_SOURCE_DIR}")
message(STATUS "Derleme dizini: ${CMAKE_BINARY_DIR}")
set_property(TARGET CovidRiskAnalysis PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)
target_include_directories(CovidRiskAnalysis PRIVATE include)

if(MSVC)
    target_compile_options(CovidRiskAnalysis PRIVATE /W4 /permissive-)
else()
    target_compile_options(CovidRiskAnalysis PRIVATE -Wall -Wextra -Wpedantic)
endif()
