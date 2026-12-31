# Skyfire: Zerodrop — C++ Desktop (Clean Architecture)

Original Battle Royale engine in **C++20**, desktop-first, adapted from the
SKYFIRE: ZERODROP master engineering prompt (v7.7). Clean Architecture
(Domain / Application / Infrastructure / Presentation), fixed 60 Hz tick,
host-authoritative LAN + PQC, offline-first.

## Stack
- **Language:** C++20
- **Build:** CMake 3.21+
- **Presentation:** raylib 5.5 (desktop window, input, rendering)
- **Core:** pure C++, zero platform/UI dependencies — compiles in a plain console harness
- **Crypto:** OpenSSL-backed hybrid (ML-KEM-768/X25519 + ML-DSA-65) with pure-C++ FIPS 203/204 reference fallback
- **Network:** raw Winsock/BSD sockets (UDP 9999 gameplay, TCP 9998 handshake)

## Visual Studio 2026 setup

1. Install **Visual Studio 2026** with the workload:
   - "Desktop development with C++"
   - "C++ CMake tools for Windows" (included with the above)
2. Open the project: **File → Open → Folder →**
   `D:\Official\C++\Games\SkyfireZeroDrop\`
3. VS auto-detects `CMakeLists.txt` and configures CMake. Choose configuration
   **x64-Release** (or x64-Debug).
4. **Build:** `skyfire` (desktop game) or `skyfire_tests` (console test harness).
   - Build → Build Solution (Ctrl+Shift+B), or build the specific target from
     Solution Explorer / CMake Targets view.
5. **Run:** Debug → Start Without Running (Ctrl+F5). The `skyfire` executable
   opens a 1280×720 window: offline solo match (1 human + 49 bots), WASD move,
   LMB fire, Shift ADS, R reload, Space jump.
6. **Tests:** build and run `skyfire_tests` (console). Verifies fill plans,
   terrain determinism, 500-tick warmup, storm, skill cooldowns, XP formula.

## Project layout
```
Core/Domain           pure interfaces + types (no raylib, no sockets, no crypto detail)
Core/Application      use cases (SpawnUseCase, SkillUseCase, SaveUseCase)
Core/Infrastructure   terrain, spatial hash, PQC, UDP/TCP, save, loaders
Presentation          raylib desktop client (App, Renderer, Input, HUD, Lobby, LanNetworkBridge)
Tests                 console test harness
doc/                  architecture.md, assumptions.md, repo-audit.md,
                      security.md, art-pipeline.md, balance.md
```

## C++ adaptation notes (from Unity spec)
| Unity concept | C++ desktop equivalent |
|---|---|
| Unity 6 + URP | raylib 5.5 desktop |
| C# / IL2CPP | C++20 / native (MSVC) |
| Addressables | `AddressableLoader` (tiered manifest) |
| BouncyCastle | `PqcProvider` (OpenSSL + pure-C++ reference) |
| PlayerPrefs/save | `SaveSystem` (AES-256-GCM + HMAC, `save.json`) |
| MonoBehaviour | Plain C++ classes; `App` = composition root |

## Android ARM64 (optional)
Add an NDK CMake toolchain file and configure with
`CMAKE_SYSTEM_NAME=Android`, `CMAKE_ANDROID_NDK`, `CMAKE_ANDROID_ARCH_ABI=arm64-v8a`.
Declare `CHANGE_WIFI_MULTICAST_STATE` + `WifiManager.MulticastLock` for LAN beacon
reception on Android.

## Docs
See `doc/*.md` for architecture, assumptions, repo audit, security, art pipeline,
and balance. The full product spec (home screen, HUD, leagues, settings, Luck
Royale, Diamond Shop, etc.) is retained in the master prompt and applies to this
C++ port layer-for-layer.
