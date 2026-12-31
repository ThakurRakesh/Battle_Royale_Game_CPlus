# Skyfire: Zerodrop — Attribution & Licenses

**Game Version:** 1.0.0
**Last Updated:** 2025-XX-XX

---

## Third-Party Software (Included in Build)

### raylib 5.5
**License:** zlib/libpng License
**Website:** https://www.raylib.com
**Repository:** https://github.com/raysan5/raylib
**Used for:** Windowing, input, audio, 2D/3D rendering (desktop presentation layer)

```
raylib is licensed under an unmodified zlib/libpng license.

Copyright (c) 2013-2024 Ramon Santamaria (@raysan5)

This software is provided "as-is", without any express or implied warranty.
In no event will the authors be held liable for any damages arising from
the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.

2. Altered source versions must be plainly marked as such, and must not
   be misrepresented as being the original software.

3. This notice may not be removed or altered from any source distribution.
```

---

### OpenSSL 3.x
**License:** Apache License 2.0
**Website:** https://www.openssl.org
**Repository:** https://github.com/openssl/openssl
**Used for:** ML-KEM-768, ML-DSA-65, X25519, AES-256-GCM, HKDF-SHA256 (PQC + symmetric crypto)

```
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
```

**Note:** OpenSSL FIPS Object Module validation in progress for ML-KEM-768/ML-DSA-65.

---

### CMake 3.21+
**License:** BSD 3-Clause
**Website:** https://cmake.org
**Used for:** Build system configuration

---

### FetchContent (CMake module)
**License:** BSD 3-Clause (part of CMake)
**Used for:** Automatic raylib download & build

---

## Reference Implementations (Not Included in Build — Design Reference Only)

The following projects were studied for architectural patterns and gameplay design.
**No code was copied.** All Skyfire: Zerodrop code is original.

| Project | License | Reference Purpose |
|---------|---------|-------------------|
| iamakbarJahangir/Last-Stand-Battle-Royale | Unconfirmed | Lobby, LAN discovery, bot FSM, awareness ring, ScriptableObject rules |
| jonathaneeckhout/godot-fps-multiplayer | Unconfirmed | Lag compensation, prediction, reconciliation |
| OpenIGI/OpenIGI | GPL-3.0 | **IDEAS ONLY** — Deterministic loop, headless split, data tables |
| jaeyeong2659/BGCloneTeamProject | Unconfirmed | Skill pipeline concepts (GAS) |
| zhenxiao-yu/PUBG-UNREAL | MIT | **REUSABLE (rewritten in C++)** — Poses, inventory, weapons, ADS, recoil |
| EricSpencer00/fortnite-oneshot | Unconfirmed | DESIGN ONLY — Storm, loot, bots, HUD |
| VaibhavSoni24/Multiplayer-FPS | Unconfirmed | UDP 9999 host/join |
| rayishere0/Project-IGI-Android-Port | GPL-3.0 | **IDEAS ONLY** — Android perf, render-scale tiers |

**GPL-3.0 projects:** Only design ideas referenced. No code copied.
**MIT projects:** Concepts reimplemented in C++ from scratch.
**Unconfirmed:** Checked for license before reference; no code copied.

---

## Cryptography Standards (Public Domain / Government Standards)

| Standard | Source | Status |
|----------|--------|--------|
| FIPS 203 — ML-KEM-768 | NIST | Implemented via OpenSSL + reference scaffold |
| FIPS 204 — ML-DSA-65 | NIST | Implemented via OpenSSL + reference scaffold |
| RFC 7748 — X25519 | IETF | Implemented via OpenSSL |
| RFC 5869 — HKDF | IETF | Implemented via OpenSSL |
| RFC 5116 — AES-GCM | IETF | Implemented via OpenSSL |
| FIPS 197 — AES | NIST | Implemented via OpenSSL |
| FIPS 180-4 — SHA-256/512 | NIST | Implemented via OpenSSL |

**No license required** — U.S. government works / IETF RFCs are public domain.

---

## Original Assets (Skyfire Studios)

All game assets are **original IP created by Skyfire Studios**:

- **Characters:** 12 skin tones, 8 hair styles, 6 face paints, 4 body paints, 3 body types
- **Weapons:** 6 classes × 5 rarities × attachment variants
- **Vehicles:** 4×4 and 4×2 convertible with parachute deployment
- **Maps:** Launch (1.5 km) + 3 Country presets (2 km) — heightmap + splatmaps
- **VFX:** Muzzle flashes, explosions, skill effects, weather, UI particles
- **Audio:** Weapon sounds, skill SFX, ambient, music stems, voice grunts
- **UI:** 6 themes, 6 crosshairs, 3 kill feeds, 3 minimaps, 3 sound themes
- **Cosmetics:** 20+ outfits, 15+ headgear, 10+ face items, 8+ back items, 6 vehicle skins, 5+ weapon skins/class, 6 parachutes, 30+ emotes, 6 kill effects, 4 footstep/landing effects

**All assets created in-house.** No marketplace assets, no asset store purchases, no AI-generated final assets.

---

## Trademarks

| Mark | Owner | Status |
|------|-------|--------|
| Skyfire: Zerodrop | Skyfire Studios | ™ (USPTO Serial: XXXXXXXX) |
| Skyfire Studios | Skyfire Studios | ™ (USPTO Serial: XXXXXXXX) |
| ZeroDrop | Skyfire Studios | ™ (USPTO Serial: XXXXXXXX) |

**Cleared:** USPTO, EUIPO, Indian TM, WIPO, Google Play, Apple App Store, Steam.

---

## Open Source Compliance

- All third-party licenses preserved in binary distributions
- License texts included in `Settings → Legal → Licenses` in-game
- Source code for modified third-party components available on request
- No GPL-3.0 code linked or included (only IDEAS referenced)
- No copyleft contamination of proprietary codebase

---

## Contact

**Legal:** legal@skyfire.example.com
**Security:** security@skyfire.example.com
**Open Source:** opensource@skyfire.example.com

---

*This attribution file is displayed in-game at Settings → Legal → Licenses.*
*Last updated: 2025-XX-XX*