#include "WeaponSystem.h"
#include "DDARaycast.h"
#include <cmath>
#include <algorithm>
#include <functional>

namespace skyfire::domain {

// ---------------------------------------------------------------------------
// TransformHistoryRing
// ---------------------------------------------------------------------------

void TransformHistoryRing::push(float timestamp, const Vec3& pos) {
    m_ring[m_head] = {timestamp, pos, true};
    m_head = (m_head + 1) % kCapacity;
    if (m_count < kCapacity) ++m_count;
}

bool TransformHistoryRing::sampleAt(float timestamp, Vec3& outPos) const {
    const float kTol = 0.02f;  // max 1 tick tolerance (~1/60 ≈ 0.0167s)
    float bestDiff = kTol + 1.f;
    bool found = false;
    for (std::size_t i = 0; i < m_count; ++i) {
        std::size_t idx = (m_head + kCapacity - m_count + i) % kCapacity;
        const auto& s = m_ring[idx];
        if (!s.valid) continue;
        float diff = std::fabsf(s.timestamp - timestamp);
        if (diff < bestDiff) {
            bestDiff = diff;
            outPos = s.position;
            found = true;
        }
    }
    return found;
}

void TransformHistoryRing::prune(float olderThan) {
    (void)olderThan;
}

// ---------------------------------------------------------------------------
// WeaponDef table (§8.6)
// ---------------------------------------------------------------------------

static const WeaponDef kWeaponTable[] = {
    {WeaponClass::Pistol,   30.f, 18.f,  400.f, 60.f / 400.f, 2.0f},
    {WeaponClass::SMG,      40.f, 20.f,  900.f, 60.f / 900.f, 2.0f},
    {WeaponClass::Shotgun,  15.f, 100.f, 90.f,  60.f / 90.f,  2.0f},
    {WeaponClass::AR,       120.f, 30.f,  600.f, 60.f / 600.f, 2.0f},
    {WeaponClass::DMR,      200.f, 55.f,  200.f, 60.f / 200.f, 2.0f},
    {WeaponClass::Sniper,   400.f, 90.f,  40.f,  60.f / 40.f,  2.0f},
};

const WeaponDef* WeaponSystem::defFor(WeaponClass k) const {
    for (const auto& w : kWeaponTable)
        if (w.klass == k) return &w;
    return nullptr;
}

// ---------------------------------------------------------------------------
// WeaponSystem
// ---------------------------------------------------------------------------

WeaponSystem::WeaponSystem() {
    m_actors.reserve(50);
}

std::vector<HitResult> WeaponSystem::fireWeapon(ActorId actorId, Vec3 origin,
                                                Vec3 aimDir,
                                                PacketSeq /*shotSequence*/,
                                                ActorHitTest hitTest) {
    std::vector<HitResult> results;

    auto it = std::find_if(m_actors.begin(), m_actors.end(),
                           [&](const ActorWeapon& w) {
                               return w.active && w.id == actorId;
                           });
    if (it == m_actors.end() || !it->active) return results;

    const WeaponDef* wd = defFor(it->klass);
    if (!wd) return results;

    // Host-authoritative: dry fire check.
    if (it->ammo <= 0) return results;

    // Pellet count: shotgun = 8 pellets of 12.5 dmg each (§8.6).
    int pelletCount = (it->klass == WeaponClass::Shotgun) ? 8 : 1;
    float pelletDmg = wd->bodyDamage / (float)pelletCount;

    for (int p = 0; p < pelletCount; ++p) {
        // Slight spread for shotgun.
        Vec3 dir = aimDir;
        if (pelletCount > 1) {
            // deterministic pseudo-spread based on pellet index
            float spread = 0.08f * (float)(p - 4);
            // rotate aimDir slightly around up axis (simplified)
            dir = Vec3{aimDir.x + spread, aimDir.y, aimDir.z}.normalized();
        }

        // DDA raycast against terrain (world).
        auto worldHit = skyfire::domain::castTerrain(
            origin, dir, wd->range,
            [](float x, float z) {
                // terrain height sampled via world; here default harmonic
                float s = 0x12345678u * 0.001f;
                float h = 20.f * std::sinf(x * 0.005f + s)
                        + 15.f * std::cosf(z * 0.005f + s * 0.7f)
                        + 10.f * std::sinf((x + z) * 0.003f + s * 1.3f)
                        + 5.f * std::cosf(x * 0.01f - z * 0.01f + s * 2.1f);
                if (h < 0.f) h = 0.f;
                if (h > 200.f) h = 200.f;
                return h;
            },
            1.6f, 0.5f);

        // Actor hit-test (lag-compensated rewind handled by caller passing
        // rewound positions via hitTest).
        if (hitTest) {
            ActorId hitActor = kInvalidActorId;
            Vec3 hitPoint{};
            if (hitTest(origin, dir, wd->range, hitActor, hitPoint)) {
                HitResult hr;
                hr.hit = true;
                hr.target = hitActor;
                hr.headshot = false;  // caller sets headshot based on hit point
                hr.damage = pelletDmg;
                hr.hitPoint = hitPoint;
                hr.hitNormal = {0.f, 1.f, 0.f};
                results.push_back(hr);
                continue;  // pellet hit an actor, don't also report terrain
            }
        }

        // No actor hit: report terrain hit if within range (cosmetic).
        if (worldHit.hit && worldHit.distance <= wd->range) {
            HitResult hr;
            hr.hit = true;
            hr.target = kInvalidActorId;
            hr.damage = 0.f;  // terrain, no damage
            hr.headshot = false;
            hr.hitPoint = worldHit.point;
            hr.hitNormal = worldHit.normal;
            results.push_back(hr);
        }
    }

    it->ammo--;
    return results;
}

bool WeaponSystem::reloadWeapon(ActorId /*actorId*/) { return true; }

int32_t WeaponSystem::ammoCurrent(ActorId actorId) const {
    auto it = std::find_if(m_actors.begin(), m_actors.end(),
                           [&](const ActorWeapon& w) {
                               return w.active && w.id == actorId;
                           });
    return it != m_actors.end() ? it->ammo : 0;
}

int32_t WeaponSystem::ammoReserve(ActorId actorId) const {
    auto it = std::find_if(m_actors.begin(), m_actors.end(),
                           [&](const ActorWeapon& w) {
                               return w.active && w.id == actorId;
                           });
    return it != m_actors.end() ? it->reserve : 0;
}

void WeaponSystem::Tick(float dt) {
    // recoil decay (stored state only), history ring pruning
    (void)dt;
}

void WeaponSystem::recordTransform(ActorId actorId, Vec3 pos, float timestamp) {
    auto it = std::find_if(m_actors.begin(), m_actors.end(),
                           [&](const ActorWeapon& w) {
                               return w.active && w.id == actorId;
                           });
    if (it == m_actors.end()) {
        ActorWeapon aw;
        aw.id = actorId;
        aw.active = true;
        m_actors.push_back(aw);
        it = m_actors.end() - 1;
    }
    it->history.push(timestamp, pos);
}

bool WeaponSystem::rewindTransform(ActorId actorId, float timestamp, Vec3& outPos) {
    auto it = std::find_if(m_actors.begin(), m_actors.end(),
                           [&](const ActorWeapon& w) {
                               return w.active && w.id == actorId;
                           });
    if (it == m_actors.end()) return false;
    return it->history.sampleAt(timestamp, outPos);
}

} // namespace skyfire::domain
