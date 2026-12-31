# Android ARM64 toolchain for Skyfire: Zerodrop
# Usage: cmake -DCMAKE_TOOLCHAIN_FILE=android.toolchain.cmake \
#   -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33 \
#   -DANDROID_NDK=/path/to/ndk ..

set(CMAKE_SYSTEM_NAME Android)
set(CMAKE_SYSTEM_VERSION 33)  # API level (Android 13)

# NDK path - set via -DANDROID_NDK=... or ANDROID_NDK_HOME env
if(NOT ANDROID_NDK AND NOT $ENV{ANDROID_NDK_HOME})
    message(FATAL_ERROR "ANDROID_NDK not set. Pass -DANDROID_NDK=/path/to/ndk")
endif()

set(ANDROID_NDK ${ANDROID_NDK} CACHE PATH "Android NDK path")
set(ANDROID_ABI "arm64-v8a" CACHE STRING "Android ABI")
set(ANDROID_PLATFORM "android-33" CACHE STRING "Android platform version")

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -fvisibility=hidden")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC -fvisibility=hidden")

# Use clang from NDK
set(CMAKE_C_COMPILER   ${ANDROID_NDK}/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang)
set(CMAKE_CXX_COMPILER ${ANDROID_NDK}/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang++)
set(CMAKE_ASM_COMPILER ${ANDROID_NDK}/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang)

# Stl
set(ANDROID_STL c++_shared)

# Find OpenSSL for Android (if prebuilt)
# find_package(OpenSSL REQUIRED PATHS ${ANDROID_NDK}/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr)

# raylib for Android - will be built via FetchContent with this toolchain
# Note: raylib 5.5 supports Android via CMake

# Output
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/android/libs/${ANDROID_ABI})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/android/bin)

# Android-specific definitions
add_compile_definitions(
    SKYFIRE_ANDROID=1
    SKYFIRE_HAVE_OPENSSL=1
)

# JNI module name
set(ANDROID_LIB_NAME "skyfire")
