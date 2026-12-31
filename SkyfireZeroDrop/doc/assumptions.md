# Skyfire: Zerodrop — Assumptions (C++ Desktop v1)

## Scope assumptions
- **v1 is offline-first + LAN only.** No online matchmaking, no server, no cloud save. v2 is server-backed.
- **Desktop-friendly first:** Windows x64 primary target. Android ARM64 possible via CMake toolchain (not the v1 ship target per user request).
- **Single-player offline match:** 1 human + 49 AI bots fills the 50-actor match.
- **LAN:** Host-authoritative. UDP 9999 gameplay + TCP 9998 PQC handshake. Beacon includes TCP port.
- **No third-party game networking** (Mirror/Photon/Fish-Net forbidden). Raw BSD/Winsock sockets only.
- **PQC:** ML-KEM-768 + ML-DSA-65 via BouncyCastle-equivalent (OpenSSL-backed hybrid + pure-C++ FIPS 203/204 reference stub). Full FIPS implementation to be hardened before ship.
- **Art:** No third-party art assets. All 2K v1 masters are original IP (placeholder/procedural in code scaffold).
- **Language:** English only in v1. Other languages are empty scaffolds.
- **Rating:** ESRB M / PEGI 18. Cosmetics-only. No loot boxes; Luck Royale is free-only; Diamond Shop is direct purchase.

## Technical assumptions
- `fixedDeltaTime = 1/60f`. `SkyfireWorld::Tick(dt)` always receives dt = 1/60s.
- GC discipline (C++ equivalent): no heap allocations in `Tick()` hot path after warmup; verified by instrumenting `operator new` / allocation counters in tests.
- `link.xml` equivalent: not applicable to native C++; BouncyCastle-equivalent linked statically or via OpenSSL.
- Steamworks only if Steam build target enabled (feature flag `SKYFIRE_STEAM`).

## What is NOT in v1
- Friends, Guild, Chat, Emoji exchange (server-backed v2).
- Voice chat.
- Cloud save / cross-device / online leaderboards.
- 4K on Android Low/Medium.
- Any claim of "quantum-safe" for offline mode.
