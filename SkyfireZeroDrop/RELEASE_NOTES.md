# Skyfire: Zerodrop — Release Notes

## Version 1.0.0 — Initial Release
**Date:** 2025-XX-XX
**Build:** 1.0.0.0
**Platform:** Windows 10/11 (x64), Android 13+ (ARM64)

---

### 🎮 What's New

**Skyfire: Zerodrop** is an original cross-platform Battle Royale built from the ground up in C++20 with Clean Architecture. No Unity, no Unreal — pure native performance.

#### Core Gameplay
- **50-actor matches:** 1 human + 49 AI bots (offline), or LAN multiplayer (up to 6 players + bots)
- **4 modes:** Solo, Duo, Squad (3/4/6)
- **2 maps at launch:** Launch Map (1.5×1.5 km) + 3 Country Presets (2×2 km)
- **Original ZeroDrop sequence:** 400m altitude, 60m/s freefall, 30m/s horizontal, auto-parachute at 40m
- **Convertible vehicles:** 4×4 (torque/grip) ↔ 4×2 (speed/drift) with air-drop deployment
- **Skill system:** 1 Active + 2 Passive per actor, XP levels 1–3
  - Actives: Deploy Barrier, Adrenaline Dash, Recon Pulse, Nano-Repair Aura
  - Passives: Armor Master, Quick Draw, Silent Step, Storm Runner
- **6-phase dynamic storm** with escalating DPS (1→12 over 8 minutes)
- **Full weapon roster:** Pistol, SMG, Shotgun, AR, DMR, Sniper + throwables (Frag/Smoke/Flashbang)
- **DBNO/Revive** for Duo/Squad modes

#### Technical Highlights
- **Fixed 60 Hz simulation tick** — deterministic, frame-rate independent
- **Host-authoritative LAN** with PQC handshake (ML-KEM-768 + ML-DSA-65 + X25519, AES-256-GCM)
- **Lag compensation:** 64-tick transform history, 1-tick rewind tolerance
- **Adaptive render scale** (50–100%) maintains target FPS
- **Zero GC pressure** in simulation hot path (verified 500-tick warmup)
- **Clean Architecture:** Domain/Application/Infrastructure/Presentation separation

#### Progression & Economy (Cosmetics Only)
- **XP system:** 1000 + 400×(level−1) per level, 50 levels + Prestige
- **Credits:** 800/day cap (matches + missions), buys Common cosmetics + loadout slots
- **Crystals:** Purchase only, buys Premium/Epic/Legendary cosmetics + Battle Pass
- **Fragments:** Earned from Luck Royale duplicates, spent in Fragment Shop
- **No loot boxes, no gacha, no random paid crates** — ESRB M / PEGI 18 compliant

#### Live Ops (Offline v1)
- **Luck Royale:** Free daily spin (UTC reset), pity at 50 spins → guaranteed Rare+
- **Diamond Shop:** 6 tabs (Featured/Bundles/Season/Credits/Fragments/Daily Deals) — direct purchase only
- **Bot Leagues:** 4 tiers (Rookie→Champion), 30-day UTC reset, milestone payouts bypass Credit cap
- **Battle Pass:** Season 1 local progression, 50 tiers + 10 tier-skip bundle
- **Missions:** Daily (3), Weekly (5), Seasonal (20)

#### Accessibility & Customization
- **HUD editor:** Drag-drop, resize (0.7×–1.5×), opacity (0.3–1.0), 3 presets, left-handed mirror
- **Colorblind modes:** Protanopia, Deuteranopia, Tritanopia
- **Text size:** Small / Default / Large
- **FPS cap:** 30/45/60/90/120/Unlimited
- **Gyro aiming** (mobile, ADS-only, recenter button)
- **Aim assist:** Off / Standard / Strong (mobile), cone + slowdown, LOS required

#### Character Customization (Free at First Boot)
- 12 skin tones, 8 hair styles × 10 colors, 6 face paints, 4 body paints
- 3 body types, 3 gender presentations, 3 voice pitches (cosmetic only)
- Costumes, weapon/vehicle/parachute skins, emotes, kill/footstep/landing effects
- 6 UI themes, 6 crosshair styles, 3 kill feed styles, 3 minimap themes, 3 sound themes

---

### 🐛 Known Issues (v1.0.0)

| Issue | Severity | Workaround | Fix Target |
|-------|----------|------------|------------|
| Android LAN beacon occasionally missed on first scan | Medium | Tap Refresh | v1.0.1 |
| Bot vehicle exit animation pops on low FPS | Low | N/A (cosmetic) | v1.1.0 |
| HUD layout reset on resolution change (windowed) | Low | Use Borderless/Fullscreen | v1.0.1 |
| Luck Royale spin animation stutters on Low tier | Low | N/A | v1.1.0 |
| Practice Range bot spawn sometimes overlaps player | Low | Re-enter range | v1.0.1 |

---

### 🔧 Technical Notes

- **Engine:** Custom C++20 + raylib 5.5 (desktop), native Android (ARM64)
- **Crypto:** OpenSSL 3.x (ML-KEM-768/X25519/ML-DSA-65/AES-GCM/HKDF)
- **Network:** UDP 9999 (gameplay) + TCP 9998 (PQC handshake)
- **Save:** AES-256-GCM + HMAC-SHA256, `save.json` + `.bak` rotation
- **Telemetry:** Local CSV only (10 MB rotation), manual export
- **Build:** CMake 3.21+, MSVC 14.52+ (Windows), Clang/NDK r26+ (Android)

---

### 📋 Credits

**Engine & Framework**
- raylib 5.5 (zlib/libpng license) — https://www.raylib.com
- OpenSSL 3.x (Apache 2.0) — https://www.openssl.org
- CMake, FetchContent

**Cryptography Reference**
- FIPS 203 (ML-KEM-768) / FIPS 204 (ML-DSA-65) — NIST standards
- Implementation references PQClean / liboqs (MIT/BSD)

**Inspiration & Patterns** (no code copied)
- Clean Architecture (Robert C. Martin)
- Game networking patterns (Gabriel Gambetta, Glenn Fiedler)
- Battle Royale design analysis (public postmortems)

**Asset Pipeline**
- Blender, Substance Painter, Aseprite, Figma
- Texture compression: BC7 (Win), ASTC 6×6/4×4 (Android), ETC2 fallback

---

### 📞 Support

- **Email:** support@skyfire.example.com
- **Discord:** discord.gg/skyfire-zerodrop (v2 feature)
- **FAQ:** https://skyfire.example.com/faq
- **Privacy Policy:** https://skyfire.example.com/privacy

---

### 📜 Legal

© 2025 Skyfire Studios. All rights reserved.
Skyfire: Zerodrop is a trademark of Skyfire Studios.
All game content is original IP. No third-party game assets used.
Ratings: ESRB M (17+) / PEGI 18 / USK 18 / CERO Z / IARC M.

**No loot boxes. No pay-to-win. Cosmetics only.**