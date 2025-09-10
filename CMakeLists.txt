cmake_minimum_required(VERSION 3.16)
project(MockOS VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler-specific options
if(MSVC)
    add_compile_options(/W4 /WX /permissive-)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Build type specific flags
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG -DMOCKOS_DEBUG)
    if(NOT MSVC)
        add_compile_options(-g -O0)
    endif()
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_definitions(-DNDEBUG)
    if(NOT MSVC)
        add_compile_options(-O3 -DNDEBUG)
    endif()
endif()

# Find packages
find_package(Threads REQUIRED)

# Include directories
include_directories(src)
include_directories(ui)

# Source files
file(GLOB_RECURSE CPU_SOURCES "src/cpu/*.cpp" "src/cpu/*.hpp")
file(GLOB_RECURSE MEMORY_SOURCES "src/memory/*.cpp" "src/memory/*.hpp")
file(GLOB_RECURSE KERNEL_SOURCES "src/kernel/*.cpp" "src/kernel/*.hpp")
file(GLOB_RECURSE FILESYSTEM_SOURCES "src/filesystem/*.cpp" "src/filesystem/*.hpp")
file(GLOB_RECURSE DRIVERS_SOURCES "src/drivers/*.cpp" "src/drivers/*.hpp")
file(GLOB_RECURSE USERSPACE_SOURCES "src/userspace/*.cpp" "src/userspace/*.hpp")
file(GLOB_RECURSE UI_SOURCES "ui/*.cpp" "ui/*.hpp")

# Main executable
add_executable(mockos
    src/main.cpp
    ${CPU_SOURCES}
    ${MEMORY_SOURCES}
    ${KERNEL_SOURCES}
    ${FILESYSTEM_SOURCES}
    ${DRIVERS_SOURCES}
    ${USERSPACE_SOURCES}
    ${UI_SOURCES}
)

target_include_directories(mockos PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(mockos Threads::Threads)

target_compile_features(mockos PRIVATE cxx_std_20)

# Set output directory
set_target_properties(mockos PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Testing
enable_testing()
find_package(GTest QUIET)

if(GTest_FOUND)
    file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
    
    add_executable(mockos_tests ${TEST_SOURCES})
    target_link_libraries(mockos_tests 
        GTest::gtest 
        GTest::gtest_main
        Threads::Threads
    )
    
    # Link test executable with source files (excluding main.cpp)
    target_sources(mockos_tests PRIVATE
        ${CPU_SOURCES}
        ${MEMORY_SOURCES}
        ${KERNEL_SOURCES}
        ${FILESYSTEM_SOURCES}
        ${DRIVERS_SOURCES}
        ${USERSPACE_SOURCES}
        ${UI_SOURCES}
    )
    
    add_test(NAME MockOSTests COMMAND mockos_tests)
endif()

# Tools
add_subdirectory(tools)

# Installation
install(TARGETS mockos DESTINATION bin)
install(DIRECTORY examples/ DESTINATION share/mockos/examples)
install(DIRECTORY docs/ DESTINATION share/doc/mockos)
