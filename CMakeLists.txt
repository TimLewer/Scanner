cmake_minimum_required(VERSION 3.21)

project(MalwareScanner VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable testing for gtest
enable_testing()

# Add ability to get lib via cmake
include(FetchContent)

# Try to find gtest
find_package(GTest QUIET)

# Fetch gtest if not available
if(NOT GTest_FOUND)
    message(STATUS "GTest not found, fetching from github latest gtest")

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.17.0
    )

    # Specific windows flag. It prevents overriding the parent project compiler and linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    # Create aliases to correct link gtest like a normal package
    if(NOT TARGET GTest::gtest)
        add_library(GTest::gtest ALIAS gtest)
    endif()

    if(NOT TARGET GTest::gmock)
        add_library(GTest::gmock ALIAS gmock)
    endif()
endif()

# Set output directories for binaries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(malware_scanner_lib)

add_executable(malware_scanner
    app/main.cpp
)

set_target_properties(malware_scanner PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

target_link_libraries(malware_scanner
    PRIVATE
        malware_scanner_lib
)

if(WIN32)
    set_target_properties(malware_scanner PROPERTIES WIN32_EXECUTABLE FALSE)
endif()

add_subdirectory(tests)
