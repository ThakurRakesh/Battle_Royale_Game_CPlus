# Skyfire: Zerodrop — Architecture (C++ Desktop, Clean Architecture)

## Dependency Direction

```
Presentation (raylib desktop)
        ↓ depends on
Application (use cases)
        ↓ depends on
Domain (pure C++: types, IWorld, ISkillSystem, IWeaponSystem,
     IPqcProvider, ISaveSystem, ILocalization, IBotController)
        ↓ implemented by
Infrastructure (terrain, spatial hash, UDP/TCP, PQC, save, loaders)
```

- **Core** = Domain + Application + Infrastructure. Zero raylib / platform UI refs.
- **Presentation** = raylib window, input, HUD, lobby, renderer. Depends on Core only.
- Composition root = `Presentation::App` (single `main.cpp`). No hidden globals.
- Every Domain service is constructible and testable in a plain C++ console harness (`Tests/`).

## Module ASCII Diagrams

### Clean Architecture dependency
```
+---------------------+
|   Presentation      |  raylib, URP-style tiers, HUD, Lobby
|  (Assets/Presentation)
+---------------------+
          uses
+---------------------+
|    Application      |  SpawnUseCase, SkillUseCase, SaveUseCase
|   (Core/Application)
+---------------------+
          uses
+---------------------+
|      Domain         |  IWorld, ISkillSystem, IWeaponSystem,
|   (Core/Domain)     |  IPqcProvider, ISaveSystem, ILocalization
+---------------------+
          implemented by
+---------------------+
|   Infrastructure    |  TerrainAndHash, PqcProvider, LanUdpTransport,
|  (Core/Infrastructure)| LanTcpHandshake, SaveSystem, AddressableLoader
+---------------------+
```

### Fixed-tick sim loop
```
each frame (Presentation)
    accumulator += frameTime
    while accumulator >= 1/60s:
        processInput()          -> presentation only
        World.Tick(1/60f)       -> domain: storm, actors, combat
        SkillSystem.Tick()
        WeaponSystem.Tick()
        AudioMixerCore.Tick()
        accumulator -= 1/60s
render()                        -> presentation: interpolate + draw
```

`Tick()` never pauses. Cosmetic slow-mo is presentation `Time.timeScale` equivalent only.

## C++ Adaptation Notes (vs Unity spec)

| Unity concept | C++ desktop equivalent |
|---|---|
| Unity 6 + URP | raylib 5.5 desktop (Windows x64 / ARM64 Android via toolchain) |
| C# / IL2CPP | C++20 / native compiler (MSVC or Clang) |
| Addressables | `AddressableLoader` (manifest-driven tier paths) |
| BouncyCastle | `PqcProvider` (OpenSSL EVP hybrid + pure-C++ FIPS 203/204 reference) |
| PlayerPrefs / save | `SaveSystem` (AES-256-GCM + HMAC, `save.json`) |
| MonoBehaviour | Plain C++ classes + `App` composition root |

## Build (Visual Studio 2026)

1. Install Visual Studio 2026 with "Desktop development with C++" + CMake workload.
2. Open folder `D:\Official\C++\Games\SkyfireZeroDrop\` in VS 2026 (File → Open → Folder).
3. VS auto-detects `CMakeLists.txt` and configures CMake (x64-Debug or x64-Release).
4. Build target `skyfire` (desktop) or `skyfire_tests` (console).
5. For Android ARM64: add an NDK CMake toolchain file and target `skyfire` with `CMAKE_SYSTEM_NAME=Android`.

## Folders
```
Core/Domain        pure interfaces + types
Core/Application   use cases
Core/Infrastructure terrain, crypto, networking, save, loaders
Presentation       raylib desktop client
Tests              console test harness
doc                6 spec documents
```
