cmake_minimum_required(VERSION 3.21)
project(SkyfireZeroDrop VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Desktop-friendly: Windows x64 default, ARM64 Android possible via toolchain file
if(NOWIN32 AND NOT APPLE AND NOT UNIX)
    message(FATAL_ERROR "Desktop target required for v1")
endif()

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(SKYFIRE_BUILD_TESTS "Build Core unit tests" ON)
option(SKYFIRE_BUILD_PRESENTATION "Build raylib desktop client" ON)
option(SKYFIRE_STEAM "Enable Steamworks.NET-equivalent (C++ steamapi) target" OFF)

# ---------------------------------------------------------------------------
# External: raylib (Presentation only). FetchContent keeps the repo clean.
# ---------------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.5
)
FetchContent_MakeAvailable(raylib)

# ---------------------------------------------------------------------------
# Subdirectories
# ---------------------------------------------------------------------------
add_subdirectory(Core)
if(SKYFIRE_BUILD_PRESENTATION)
    add_subdirectory(Presentation)
    # Desktop executable entry point
    add_executable(skyfire main.cpp)
    target_include_directories(skyfire PRIVATE
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/Core
    )
    target_link_libraries(skyfire PRIVATE skyfire_presentation)
    if(MSVC)
        target_link_options(skyfire PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
    endif()
endif()
if(SKYFIRE_BUILD_TESTS)
    add_subdirectory(Tests)
endif()
