# Skyfire: Zerodrop — Art & Animation Pipeline (C++ Desktop)

## v1 = 2K masters → tiered LODs

| Class | v1 | v2 |
|---|---|---|
| Characters | 2K PBR | 4K |
| Weapons | 2K PBR | 4K |
| Vehicle | 2K PBR | 4K |
| POI props | 1K PBR | 2K |
| Terrain splat | 2K | 4K |
| Skybox | 2K | 4K/8K |
| VFX flipbooks | 1K | 4K |
| UI hero panels | 2K | 4K |

## Tier LOD
```
2K MASTER (v1)
   ├── Ultra  → 2K
   ├── High   → 2K
   ├── Medium → 1K
   └── Low    → 512
```
- LOD0 2K / LOD1 1K / LOD2 512. Hero meshes ship all three.
- Addressables groups (C++ equivalent: `AddressableLoader` tier bundles): `Art_Ultra`, `Art_High`, `Art_Medium`, `Art_Low`.
- Occlusion + frustum culling mandatory.
- Compression: BC7 (Windows), ASTC 6×6 / 4×4 (Android), ETC2 fallback.

## Animation tiers
| Tier | Playback | Skeleton | Tris |
|---|---|---|---|
| Ultra | 60 Hz | ≤ 60 bones | ≤ 40 K |
| High | 60 Hz | ≤ 60 bones | ≤ 40 K |
| Medium | 30 Hz + LOD | ≤ 45 bones | ≤ 25 K |
| Low | 30 Hz + LOD | ≤ 30 bones | ≤ 12 K |

- Ragdoll cosmetic only. Root motion Ultra/High; in-place Medium/Low.

## Memory budgets
| Tier | VRAM | RAM | FPS target |
|---|---|---|---|
| Ultra | 2 GB | 6 GB | 120+ |
| High | 1 GB | 4 GB | 90 |
| Medium | 512 MB | 3 GB | 60 |
| Low | 256 MB | 2 GB | 45 |

- FPS caps: 30 / 45 / 60 / 90 / 120 / Unlimited. Default = tier target. Adaptive render scale if frame time > 18 ms (50–100%).

## Lobby art
- 3D showcase: 2K Ultra/High, 1K Medium, 512 Low.
- Background: 60 Hz Ultra/High, 30 Hz Medium/Low.
- URP Forward+ (Ultra/High, Bloom/DOF/TAA); Forward (Medium/Low, no post-FX).

## Desktop notes
- C++ port uses raylib; PBR/shader tiers map to raylib material shader variants. Tier selection at boot, persisted in save.
