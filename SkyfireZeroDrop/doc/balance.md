# Skyfire: Zerodrop — Gameplay Balance

## Weapon roster (TTK = (ceil(HP/dmg) − 1) × (60/RPM))

| Class | Range | Body | RPM | T100 (shots) | T100 (s) | T200 (shots) | T200 (s) |
|---|---|---|---|---|---|---|---|
| Pistol | 0–30 m | 18 | 400 | 6 | 0.75 | 12 | 1.65 |
| SMG | 0–40 m | 20 | 900 | 5 | 0.27 | 10 | 0.60 |
| Shotgun | 0–15 m | 100 (8×12.5) | 90 | 1 | 0.00 | 2 | 0.67 |
| AR | 40–120 m | 30 | 600 | 4 | 0.30 | 7 | 0.60 |
| DMR | 80–200 m | 55 | 200 | 2 | 0.30 | 4 | 0.90 |
| Sniper body | 100–400 m | 90 | 40 | 2 | 1.50 | 3 | 3.00 |
| Sniper head | 100–400 m | 180 | 40 | 1 | 0.00 | 2 | 1.50 |

- Sniper head = 180. Helmet Lv3 → 99 → survives at 1 HP.
- Headshot multiplier 2.0× body.
- Rarity +5% damage per tier (Common 0 → Legendary +20%).
- Attachments: muzzle, grip, mag, optic (max 4). Ammo: light/medium/heavy/shells.
- Recoil: 12-point curve per weapon (ScriptableObject equivalent = `WeaponDef` table).

## Storm — 6 phases
| Phase | Wait | Shrink | Total | Radius | DPS |
|---|---|---|---|---|---|
| 1 | 90 s | 60 s | 150 s | 750→500 m | 1 |
| 2 | 60 s | 45 s | 105 s | 500→350 m | 2 |
| 3 | 45 s | 40 s | 85 s | 350→220 m | 4 |
| 4 | 30 s | 30 s | 60 s | 220→120 m | 6 |
| 5 | 20 s | 25 s | 45 s | 120→60 m | 8 |
| 6 | 15 s | 20 s | 35 s | 60→0 m | 12 |

## ZeroDrop
- Altitude 400 m AGL. Freefall vertical 60 m/s, horizontal 30 m/s. Glide:dive 1:3. Parachute auto at 40 m. Landing hit-stop 0.3 s.
- Active skills: 30 s cooldown at plane exit; POI landing −2 s (28 s); open field 30 s. Passives always active.

## HP / Armor / Healing
- HP 100/100, Shield 0/100. Headshot 2.0×. Helmet Lv0 0% / Lv1 −15% / Lv2 −30% / Lv3 −45%.
- Bandage +15 HP (2s, stack 10); Medkit +75 HP (6s, stack 3); Shield Cell +25 (3s, stack 10); Shield Battery +75 (5s, stack 3); Energy Drink +20% move 15s (1s, stack 5).

## Skills & counters
| Skill | Counter |
|---|---|
| Deploy Barrier (250 HP, 20 s) | Frag ×2, Shotgun 5 m (3 hits) |
| Adrenaline Dash (2 s, 25 s CD) | Flashbang, Silent Step, stun |
| Recon Pulse (40 m / 3 s) | Smoke (blocks), Silent Step (15 m detection) |
| Nano-Repair Aura (20 HP/s, 5 s, 30 s CD) | Frag (interrupt), any damage (1 s interrupt) |
| Armor Master | Sniper head |
| Quick Draw | Flashbang |
| Silent Step | Recon still reveals at 15 m |
| Storm Runner | N/A (passive) |

- No unanswerable skill. Enemy skills: directional audio 40 m + awareness ring telegraph.

## Bots
- Vehicle: enter when storm forces >100 m rotation; exit at 50 m safe zone / enemy 30 m / damage >50%. Max 80% speed.
- Revive: no enemy 50 m, never storm phase 5+.
- Loot upgrade: +1 tier only, never mid-fight (enemy 40 m).
- Consumable: HP <50 or shield <25, no enemy 20 m.
- Difficulty: Easy 600 ms/6°/60 m; Medium 350 ms/3°/90 m; Hard 150 ms/1°/120 m.

## Economy
- Credits: 500/day matches + 300/day missions = 800/day cap (excess discarded). Cannot buy premium/paid BP.
- Crystals: purchase only. Fragments: earn-only (Luck Royale duplicates = 50 fragments).
- XP: xpToNext(level) = 1000 + (level−1)×400. Cum(50) = 519,400.
