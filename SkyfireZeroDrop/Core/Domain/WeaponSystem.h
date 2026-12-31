#pragma once
#ifndef SKYFIRE_DOMAIN_WEAPON_SYSTEM_H
#define SKYFIRE_DOMAIN_WEAPON_SYSTEM_H

#include <cstdint>
#include <vector>
#include <array>
#include <functional>
#include "Domain/Types.h"
#include "Domain/IWeaponSystem.h"

namespace skyfire::domain {

/// Transform sample for lag compensation history ring (64 ticks).
struct TransformSample {
    float timestamp = 0.f;
    Vec3 position{};
    bool valid = false;
};

/// Fixed-size ring buffer of transform samples (64 ticks ~ 1 second at 60Hz).
class TransformHistoryRing {
public:
    static constexpr std::size_t kCapacity = 64;

    void push(float timestamp, const Vec3& pos);
    bool sampleAt(float timestamp, Vec3& outPos) const;  // nearest within 1 tick
    void prune(float olderThan);

private:
    std::array<TransformSample, kCapacity> m_ring{};
    std::size_t m_head = 0;
    std::size_t m_count = 0;
};

/// Weapon roster data per §8.6 (TTK formula).
struct WeaponDef {
    WeaponClass klass;
    float range;
    float bodyDamage;
    float rpm;           // rounds per minute
    float interval;      // 60/RPM seconds
    float headshotMult = 2.0f;
};

class WeaponSystem : public IWeaponSystem {
public:
    WeaponSystem();
    ~WeaponSystem() override = default;

    std::vector<HitResult> fireWeapon(ActorId actorId, Vec3 origin,
                                      Vec3 aimDir,
                                      PacketSeq shotSequence,
                                      ActorHitTest hitTest = nullptr) override;
    bool reloadWeapon(ActorId actorId) override;
    int32_t ammoCurrent(ActorId actorId) const override;
    int32_t ammoReserve(ActorId actorId) const override;
    void Tick(float dt) override;
    void recordTransform(ActorId actorId, Vec3 pos, float timestamp) override;
    bool rewindTransform(ActorId actorId, float timestamp, Vec3& outPos) override;

private:
    const WeaponDef* defFor(WeaponClass k) const;
    struct ActorWeapon {
        ActorId id = kInvalidActorId;
        bool active = false;
        WeaponClass klass = WeaponClass::AR;
        int32_t ammo = 30;
        int32_t reserve = 120;
        float nextFireTime = 0.f;
        TransformHistoryRing history;
    };
    std::vector<ActorWeapon> m_actors;
};

} // namespace skyfire::domain
#endif
