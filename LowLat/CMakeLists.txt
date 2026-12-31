cmake_minimum_required(VERSION 3.16)
project(LinAlg VERSION 0.1.0 LANGUAGES CXX)

# Enforce C++17 (change to 20 or 23 if desired) and disable non-standard compiler extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Release build if not specified so optimizations apply automatically
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
endif()

# Export compile_commands.json (useful for IDEs, clangd, and static analysis)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Collect source files from src/
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

# Create the executable target
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# Include headers from include/ (if you have public/shared headers)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link OpenMP
find_package(OpenMP REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE OpenMP::OpenMP_CXX)

# Enable helpful compiler warnings + aggressive Release optimizations
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /W4 /O2 /arch:AVX2 /fp:fast
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall -Wextra -Wpedantic
        -O3 -march=native -ffast-math -funroll-loops
    )
endif()

# Enable LTO/IPO across ALL build types (not just Release)
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported)
if(ipo_supported)
    set_property(TARGET ${PROJECT_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()
