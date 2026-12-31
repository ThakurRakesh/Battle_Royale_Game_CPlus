#!/usr/bin/env python3
"""Verify Skyfire: Zerodrop project structure completeness."""

import os
import sys
from pathlib import Path

REQUIRED_FILES = [
    # Root
    "CMakeLists.txt",
    "CMakePresets.json",
    "main.cpp",
    "README.md",
    "android.toolchain.cmake",
    "AndroidManifest.xml",
    "network_security_config.xml",
    "build.gradle",
    "packaging/README.md",

    # Core
    "Core/CMakeLists.txt",
    "Core/Domain/Types.h",
    "Core/Domain/IWorld.h",
    "Core/Domain/ISkillSystem.h",
    "Core/Domain/IWeaponSystem.h",
    "Core/Domain/IBotController.h",
    "Core/Domain/ISaveSystem.h",
    "Core/Domain/ILocalization.h",
    "Core/Domain/IPqcProvider.h",
    "Core/Domain/MovementMath.h",
    "Core/Domain/SkyfireWorld.h",
    "Core/Domain/SkyfireWorld.cpp",
    "Core/Domain/GameSkillSystem.h",
    "Core/Domain/GameSkillSystem.cpp",
    "Core/Domain/WeaponSystem.h",
    "Core/Domain/WeaponSystem.cpp",
    "Core/Domain/BotController.h",
    "Core/Domain/BotController.cpp",
    "Core/Domain/AudioMixerCore.h",
    "Core/Domain/DDARaycast.h",
    "Core/Application/SpawnUseCase.h",
    "Core/Application/SpawnUseCase.cpp",
    "Core/Application/SkillUseCase.h",
    "Core/Application/SkillUseCase.cpp",
    "Core/Application/SaveUseCase.h",
    "Core/Application/SaveUseCase.cpp",
    "Core/Infrastructure/TerrainAndHash.h",
    "Core/Infrastructure/TerrainAndHash.cpp",
    "Core/Infrastructure/Crypto/PqcProvider.h",
    "Core/Infrastructure/Crypto/PqcProvider.cpp",
    "Core/Infrastructure/Network/LanUdpTransport.h",
    "Core/Infrastructure/Network/LanUdpTransport.cpp",
    "Core/Infrastructure/Network/LanTcpHandshake.h",
    "Core/Infrastructure/Network/LanTcpHandshake.cpp",
    "Core/Infrastructure/Save/SaveSystem.h",
    "Core/Infrastructure/Save/SaveSystem.cpp",
    "Core/Infrastructure/Loader/AddressableLoader.h",
    "Core/Infrastructure/Loader/AddressableLoader.cpp",
    "Core/Infrastructure/Telemetry/Telemetry.h",
    "Core/Infrastructure/Telemetry/Telemetry.cpp",
    "Core/Infrastructure/Android/AndroidPlatform.h",
    "Core/Infrastructure/Android/AndroidPlatform.cpp",

    # Presentation
    "Presentation/CMakeLists.txt",
    "Presentation/App.h",
    "Presentation/App.cpp",
    "Presentation/Renderer.h",
    "Presentation/Renderer.cpp",
    "Presentation/Input.h",
    "Presentation/Input.cpp",
    "Presentation/HUD.h",
    "Presentation/HUD.cpp",
    "Presentation/Lobby.h",
    "Presentation/Lobby.cpp",
    "Presentation/LanNetworkBridge.h",
    "Presentation/LanNetworkBridge.cpp",
    "Presentation/LoadoutScreen.h",
    "Presentation/LoadoutScreen.cpp",
    "Presentation/StoreScreen.h",
    "Presentation/StoreScreen.cpp",
    "Presentation/LuckRoyaleScreen.h",
    "Presentation/LuckRoyaleScreen.cpp",
    "Presentation/AppearanceScreen.h",
    "Presentation/AppearanceScreen.cpp",
    "Presentation/SettingsScreen.h",
    "Presentation/SettingsScreen.cpp",
    "Presentation/BotLeaguesScreen.h",
    "Presentation/BotLeaguesScreen.cpp",
    "Presentation/FTUEManager.h",
    "Presentation/FTUEManager.cpp",

    # Tests
    "Tests/CMakeLists.txt",
    "Tests/test_core.cpp",
    "Tests/test_alloc.cpp",
    "Tests/AcceptanceTests.h",
    "Tests/AcceptanceTests.cpp",
    "Tests/AcceptanceRunner.cpp",

    # Docs
    "doc/architecture.md",
    "doc/assumptions.md",
    "doc/repo-audit.md",
    "doc/security.md",
    "doc/art-pipeline.md",
    "doc/balance.md",

    # Android
    "app/build.gradle",
    "app/proguard-rules.pro",
    "app/src/main/cpp/CMakeLists.txt",
    "app/src/main/cpp/JniBridge.h",
    "app/src/main/cpp/JniBridge.cpp",
    "app/src/main/cpp/AndroidMain.cpp",
    "app/src/main/java/com/skyfire/zerodrop/MainActivity.java",
    "app/src/main/res/layout/activity_main.xml",
    "app/src/main/res/values/strings.xml",

    # Tools
    "Tools/PrelaunchCheck.cpp",
]

OPTIONAL_FILES = [
    "app/src/main/res/drawable/splash.xml",
    "Assets/icon_512.png",
    "Assets/splash.png",
    "RELEASE_NOTES.md",
    "PRIVACY_POLICY.md",
    "ATTRIBUTION.md",
    "keystore/skyfire-release.jks",
    ".github/workflows/build.yml",
]

def main():
    root = Path(__file__).parent
    missing = []
    present = []

    for f in REQUIRED_FILES:
        p = root / f
        if p.exists():
            present.append(f)
        else:
            missing.append(f)

    optional_missing = []
    for f in OPTIONAL_FILES:
        p = root / f
        if not p.exists():
            optional_missing.append(f)

    print(f"Skyfire: Zerodrop Structure Verification")
    print(f"=========================================")
    print(f"Required files: {len(present)}/{len(REQUIRED_FILES)} present")
    print(f"Optional files: {len(OPTIONAL_FILES) - len(optional_missing)}/{len(OPTIONAL_FILES)} present")
    print()

    if missing:
        print("MISSING REQUIRED FILES:")
        for f in missing:
            print(f"  [FAIL] {f}")
        print()

    if optional_missing:
        print("MISSING OPTIONAL FILES (needed for shipping):")
        for f in optional_missing:
            print(f"  [WARN] {f}")
        print()

    if not missing:
        print("[OK] ALL REQUIRED FILES PRESENT")
        return 0
    else:
        print(f"[FAIL] {len(missing)} REQUIRED FILES MISSING")
        return 1

if __name__ == "__main__":
    sys.exit(main())