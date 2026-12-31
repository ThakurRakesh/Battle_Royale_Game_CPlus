# Presentation layer: raylib desktop client. Depends on Core only.
add_library(skyfire_presentation STATIC
    App.h App.cpp
    Renderer.h Renderer.cpp
    Input.h Input.cpp
    HUD.h HUD.cpp
    Lobby.h Lobby.cpp
    LanNetworkBridge.h LanNetworkBridge.cpp
    LoadoutScreen.h LoadoutScreen.cpp
    StoreScreen.h StoreScreen.cpp
    LuckRoyaleScreen.h LuckRoyaleScreen.cpp
    AppearanceScreen.h AppearanceScreen.cpp
    SettingsScreen.h SettingsScreen.cpp
    BotLeaguesScreen.h BotLeaguesScreen.cpp
    FTUEManager.h FTUEManager.cpp
)

# Core Infrastructure additions
add_library(skyfire_telemetry STATIC
    Core/Infrastructure/Telemetry/Telemetry.h
    Core/Infrastructure/Telemetry/Telemetry.cpp
)
target_include_directories(skyfire_telemetry PRIVATE ${PROJECT_SOURCE_DIR}/Core)
target_link_libraries(skyfire_telemetry PRIVATE skyfire_core)

# Android platform (only built for Android target)
# add_library(skyfire_android STATIC
#     Core/Infrastructure/Android/AndroidPlatform.h
#     Core/Infrastructure/Android/AndroidPlatform.cpp
# )
# target_include_directories(skyfire_android PRIVATE ${PROJECT_SOURCE_DIR}/Core)
# target_link_libraries(skyfire_android PRIVATE skyfire_core)

# Pre-launch check tool (console)
add_executable(skyfire_prelaunch_check Tools/PrelaunchCheck.cpp)
target_include_directories(skyfire_prelaunch_check PRIVATE ${PROJECT_SOURCE_DIR}/Core)
target_link_libraries(skyfire_prelaunch_check PRIVATE skyfire_core)
if(MSVC)
    target_link_options(skyfire_prelaunch_check PRIVATE /SUBSYSTEM:CONSOLE)
endif()

target_include_directories(skyfire_presentation PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/Core
)

target_link_libraries(skyfire_presentation PRIVATE skyfire_core raylib::raylib)

if(MSVC)
    target_compile_options(skyfire_presentation PRIVATE /W4 /WX /O2 /std:c++20)
    target_link_options(skyfire_presentation PRIVATE /SUBSYSTEM:WINDOWS)
else()
    target_compile_options(skyfire_presentation PRIVATE -Wall -Wextra -Werror -O2 -std=c++20)
endif()
