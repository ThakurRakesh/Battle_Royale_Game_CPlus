# Core library: pure C++, zero UnityEngine/raylib refs.
# Compiles + runs in a plain .NET console test equivalent (here: plain C++ test harness).
add_library(skyfire_core STATIC
    Domain/Types.h
    Domain/IPqcProvider.h
    Domain/IWorld.h
    Domain/ISkillSystem.h
    Domain/IWeaponSystem.h
    Domain/IBotController.h
    Domain/ISaveSystem.h
    Domain/ILocalization.h
    Domain/MovementMath.h
    Domain/SkyfireWorld.h
    Domain/GameSkillSystem.h
    Domain/WeaponSystem.h
    Domain/BotController.h
    Domain/AudioMixerCore.h
    Domain/DDARaycast.h

    Application/SpawnUseCase.h
    Application/SkillUseCase.h
    Application/SaveUseCase.h

    Infrastructure/TerrainAndHash.h
    Infrastructure/TerrainAndHash.cpp
    Infrastructure/Crypto/PqcProvider.h
    Infrastructure/Crypto/PqcProvider.cpp
    Infrastructure/Network/LanUdpTransport.h
    Infrastructure/Network/LanUdpTransport.cpp
    Infrastructure/Network/LanTcpHandshake.h
    Infrastructure/Network/LanTcpHandshake.cpp
    Infrastructure/Save/SaveSystem.h
    Infrastructure/Save/SaveSystem.cpp
    Infrastructure/Loader/AddressableLoader.h
    Infrastructure/Loader/AddressableLoader.cpp
    Infrastructure/Telemetry/Telemetry.h
    Infrastructure/Telemetry/Telemetry.cpp
    Infrastructure/Android/AndroidPlatform.h
    Infrastructure/Android/AndroidPlatform.cpp
)

target_include_directories(skyfire_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Pure C++ console-compatible. No GUI subsystem.
if(MSVC)
    target_compile_options(skyfire_core PRIVATE /W4 /WX /O2 /GL /EHsc /std:c++20)
    target_link_options(skyfire_core PRIVATE /LTCG)
else()
    target_compile_options(skyfire_core PRIVATE -Wall -Wextra -Werror -O3 -std=c++20)
endif()

# Exception #1: BouncyCastle equivalent — here we use a header-only PQC stub
# implemented on top of OpenSSL-style primitives where available, otherwise
# a pure-C++ FIPS 203/204 reference subset. See Infrastructure/Crypto/PqcProvider.cpp.
find_package(OpenSSL QUIET)
if(OpenSSL_FOUND)
    target_link_libraries(skyfire_core PRIVATE OpenSSL::SSL OpenSSL::Crypto)
    target_compile_definitions(skyfire_core PRIVATE SKYFIRE_HAVE_OPENSSL=1)
else()
    message(STATUS "OpenSSL not found — using pure-C++ PQC reference subset")
endif()
