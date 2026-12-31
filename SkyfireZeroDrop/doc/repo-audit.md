# Skyfire: Zerodrop — Repo Audit (License & IP)

## License rules followed
- GPL-3.0 sources (`OpenIGI`, `Project-IGI-Android-Port`) → **IDEAS ONLY**. No code copied.
- MIT sources → reusable, rewritten in C++.
- Unconfirmed repos → checked LICENSE before use; none copied into this repo.
- No third-party art assets. All art is original IP (placeholders/procedural in scaffold).

## Verified reference repos (patterns only, not code)
| # | Repo | Stack | License | Use |
|---|---|---|---|---|
| 1 | iamakbarJahangir/Last-Stand-Battle-Royale | Unity 6, C# | Unconfirmed | Lobby, LAN discovery, bot FSM, awareness ring, SO rules |
| 2 | jonathaneeckhout/godot-fps-multiplayer | Godot 4 | Unconfirmed | Lag comp, prediction, reconciliation |
| 3 | OpenIGI/OpenIGI | C#, .NET 10 | GPL-3.0 | IDEAS ONLY: deterministic loop, headless split, data tables |
| 4 | jaeyeong2659/BGCloneTeamProject | UE5, GAS | Unconfirmed | Skill pipeline concepts |
| 5 | zhenxiao-yu/PUBG-UNREAL | UE4, BP | MIT | Reusable (rewritten in C++): poses, inventory, weapons, ADS, recoil |
| 6 | EricSpencer00/fortnite-oneshot | JS | Unconfirmed | DESIGN ONLY: storm, loot, bots, HUD |
| 7 | VaibhavSoni24/Multiplayer-FPS | Godot 4.4 | Unconfirmed | UDP 9999 host/join |
| 8 | rayishere0/Project-IGI-Android-Port | C#, .NET 10, Android | GPL-3.0 | IDEAS ONLY: Android perf, render-scale tiers |

Rejected (not found): `jvanvurenj/progBR`, `glashoff/noob_tube`.

## Original design (no repo)
- Convertible 4x4 / 4x2 parachute vehicle.
- ZeroDrop drop sequence.

## Third-party dependencies
- raylib (zlib/libpng-style permissive) — presentation only.
- OpenSSL (Apache-style) — optional crypto backend for PqcProvider; falls back to pure-C++ reference.
- CMake, FetchContent.

## PQC attribution
BouncyCastle-equivalent cryptography. If BouncyCastle.Cryptography is used in any future C# port: MIT license, preserve via linker equivalent. In this C++ port, OpenSSL or pure-C++ reference is used.
