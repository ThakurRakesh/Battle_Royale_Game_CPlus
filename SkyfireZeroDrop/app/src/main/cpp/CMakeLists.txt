cmake_minimum_required(VERSION 3.22)
project(skyfire_android LANGUAGES CXX C)

# Android native library - JNI bridge to C++ Core
# The actual game logic is in the core C++ library; this is a thin JNI wrapper.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include the main project
add_subdirectory(${CMAKE_SOURCE_DIR}/../../../../../ Core)

# JNI wrapper
add_library(skyfire_jni SHARED
    JniBridge.cpp
    JniBridge.h
    AndroidMain.cpp
)

target_include_directories(skyfire_jni PRIVATE
    ${CMAKE_SOURCE_DIR}/../../../../../Core
    ${CMAKE_SOURCE_DIR}/../../../../../Presentation
)

target_link_libraries(skyfire_jni PRIVATE
    skyfire_core
    skyfire_presentation
    log
    android
    EGL
    GLESv3
    OpenSLES
)

# raylib is built as part of skyfire_presentation via FetchContent
# Ensure it links against Android GLES

# OpenSSL (if needed for PQC)
find_library(SSL ssl)
find_library(CRYPTO crypto)
if(SSL AND CRYPTO)
    target_link_libraries(skyfire_jni PRIVATE ${SSL} ${CRYPTO})
endif()
