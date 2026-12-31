# Skyfire: Zerodrop — Privacy Policy

**Effective Date:** 2025-XX-XX
**Version:** 1.0
**Contact:** privacy@skyfire.example.com

---

## 1. Overview

Skyfire: Zerodrop ("the Game") is an **offline-first** Battle Royale game. This Privacy Policy explains what data we collect, how we use it, and your rights.

**Key Principle:** The Game is designed to work entirely offline. No personal data leaves your device unless you explicitly choose to use LAN multiplayer (which only communicates with other devices on your local network).

---

## 2. Data We Collect

### 2.1 Data Stored Locally on Your Device
The following data is saved **only on your device** in encrypted form (`save.json`):

| Data Category | Examples | Purpose |
|---------------|----------|---------|
| **Progress** | Level, XP, Prestige, Battle Pass tier | Gameplay progression |
| **Currency** | Credits, Crystals, Fragments balances | Economy |
| **Cosmetics** | Owned skins, emotes, themes, loadouts | Customization |
| **Settings** | Graphics, audio, controls, HUD layout, sensitivity | Preferences |
| **Statistics** | Matches played, wins, kills, K/D, playtime | Career stats |
| **Match History** | Last 100 matches (placement, kills, damage) | Replay/review |
| **Bot Leagues** | Tier, season progress, Soft Lock state | Offline ladder |
| **Luck Royale** | Pity counter, daily spin timestamp | Free daily spin |
| **Profile** | Nickname (3–16 chars), avatar selection | Identity in LAN |
| **Recent LAN Players** | Last 20 LAN callsigns (local only) | Quick re-invite |

### 2.2 Data During LAN Multiplayer (Optional)
When you **host or join a LAN match**, the following is exchanged **only with other devices on your local Wi-Fi/Ethernet network**:

| Data | Recipients | Retention |
|------|------------|-----------|
| Nickname (16 bytes) | Other LAN players in match | Match duration only |
| Gameplay state (position, health, actions) | Host + clients | Match duration only |
| Encrypted session keys | Host ↔ clients | Session only (rotated every 10 min / 100k packets) |

**No data leaves your local network.** No internet connection is used for LAN play.

### 2.3 Data We Do NOT Collect
- ❌ Real name, email, phone number, address
- ❌ Device identifiers (IMEI, MAC, Android ID, IDFA)
- ❌ Location data (GPS, Wi-Fi scanning, Bluetooth)
- ❌ Contacts, photos, microphone, camera
- ❌ Advertising ID, tracking cookies
- ❌ Analytics sent to our servers (v1 has no servers)
- ❌ Crash reports uploaded automatically
- ❌ Social graph (friends, guilds, chat) — v2 only with consent

---

## 3. How We Use Your Data

| Purpose | Legal Basis (GDPR) |
|---------|-------------------|
| Save your progress & preferences | Contract (necessary for game function) |
| Enable LAN multiplayer | Legitimate interest (local network only) |
| Show your nickname to LAN players | Legitimate interest (match functionality) |
| Enforce daily Credit cap / spin timer | Contract (game economy rules) |
| Prevent save tampering | Legitimate interest (anti-cheat) |

---

## 4. Data Storage & Security

- **Encryption:** AES-256-GCM + HMAC-SHA256 on `save.json`
- **Key Management:** Platform keystore (Android Keystore / Windows DPAPI)
- **Integrity:** HMAC verification on every load; tampered saves → `.bak` + fresh start
- **Retention:** Until you uninstall the game or manually delete save data
- **Backup:** Not automatic. You may back up `save.json` manually.

---

## 5. Your Rights (GDPR / CCPA / DPDP)

| Right | How to Exercise |
|-------|-----------------|
| **Access** | View all data in Settings → Account → View Save Data |
| **Rectification** | Edit nickname/profile in Settings → Account |
| **Erasure** | Uninstall game, or Settings → Account → Delete All Data |
| **Portability** | Export `save.json` (Settings → Support → Export Save) |
| **Restriction** | Disable LAN in Settings → Gameplay |
| **Objection** | Not applicable (no processing beyond device) |
| **Automated Decision Opt-out** | Not applicable (no profiling) |

**No "Right to be Forgotten" request needed** — just uninstall.

---

## 6. Children's Privacy

The Game is rated **ESRB M (17+) / PEGI 18**. We do not knowingly collect data from users under 18. Age gate at first boot requires 18+ confirmation.

---

## 7. Third-Party Services (v1: None)

| Service | Purpose | Data Shared |
|---------|---------|-------------|
| **None in v1** | — | — |
| **v2 (future)** | Auth, matchmaking, friends, guilds, chat, cloud save | Only with explicit consent at sign-up |

**No Google Play Games, no Steamworks, no Firebase, no Adjust, no AppsFlyer in v1.**

---

## 7. Android Permissions

| Permission | Reason | Required for LAN |
|------------|--------|------------------|
| `CHANGE_WIFI_MULTICAST_STATE` | Receive LAN beacons | ✅ Yes |
| `NEARBY_WIFI_DEVICES` (API 33+) | Scan for LAN hosts | ✅ Yes |
| `ACCESS_WIFI_STATE` | Check Wi-Fi status | ✅ Yes |
| `INTERNET` | Not used in v1 (reserved for v2) | ❌ No |
| `VIBRATE` | Haptic feedback | ❌ Optional |
| `FOREGROUND_SERVICE` | LAN host keep-alive | ✅ Yes (host only) |

**No `READ_EXTERNAL_STORAGE` / `WRITE_EXTERNAL_STORAGE`** — uses scoped app storage only.

---

## 8. Data Transfers

**No international data transfers.** All data stays on your device or your local LAN.

---

## 9. Retention

| Data | Retention Period |
|------|-----------------|
| Save file | Until uninstall or manual delete |
| Match history | Last 100 matches (FIFO) |
| LAN session keys | Destroyed on match end |
| Recent LAN players | Last 20 (FIFO) |

---

## 10. Changes to This Policy

We will notify you in-game (Settings → Legal → Privacy Policy) of any material changes. Continued use after notice constitutes acceptance.

---

## 11. Contact

**Data Protection Officer:** privacy@skyfire.example.com
**Postal:** Skyfire Studios, [Address], [Country]

**Response Time:** Within 30 days (GDPR) / 45 days (CCPA).

---

## 12. Compliance References

- **GDPR** (EU 2016/679) — Arts. 12–22, 25, 32
- **CCPA/CPRA** (Cal. Civ. Code §1798.100+) — §§1798.100–199
- **DPDP Act 2023** (India) — Sections 4–14
- **PIPEDA** (Canada) — Principles 1–10
- **LGPD** (Brazil) — Arts. 7–11, 18
- **APPI** (Japan) — Articles 16–27

---

*This policy is part of the Game's Settings → Legal section. Last updated: 2025-XX-XX.*