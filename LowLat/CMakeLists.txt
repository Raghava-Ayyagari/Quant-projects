cmake_minimum_required(VERSION 3.18)
project(LinAlg VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# LTO/IPO for all build types (must be set before the targets are created)
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported)
if(ipo_supported)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()

find_package(OpenMP REQUIRED)

# Warnings and optimizations shared by every target
add_library(build_flags INTERFACE)
if(MSVC)
    target_compile_options(build_flags INTERFACE /W4 /O2 /arch:AVX2 /fp:fast)
else()
    target_compile_options(build_flags INTERFACE
        -Wall -Wextra -Wpedantic
        -O3 -march=native -ffast-math -funroll-loops)
endif()

# Library: everything in src/ except the file containing main()
set(APP_MAIN "${CMAKE_CURRENT_SOURCE_DIR}/src/test.cpp")
file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(REMOVE_ITEM LIB_SOURCES "${APP_MAIN}")

add_library(linalg_core STATIC ${LIB_SOURCES})
target_include_directories(linalg_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(linalg_core PUBLIC OpenMP::OpenMP_CXX PRIVATE build_flags)

# Your existing program
add_executable(${PROJECT_NAME} "${APP_MAIN}")
target_link_libraries(${PROJECT_NAME} PRIVATE linalg_core build_flags)

# Benchmark against NumPy
option(BUILD_BENCHMARKS "Build the Google Benchmark target" ON)
if(BUILD_BENCHMARKS)
    find_package(benchmark REQUIRED)
    find_package(Python3 REQUIRED COMPONENTS Interpreter Development)
    find_package(pybind11 CONFIG REQUIRED)

    add_executable(bench bench/bench.cpp)
    target_link_libraries(bench PRIVATE
        linalg_core build_flags benchmark::benchmark pybind11::embed)
endif()
