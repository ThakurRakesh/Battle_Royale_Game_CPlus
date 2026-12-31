#pragma once
#ifndef SKYFIRE_DOMAIN_IWEAPON_SYSTEM_H
#define SKYFIRE_DOMAIN_IWEAPON_SYSTEM_H

#include <cstdint>
#include <vector>
#include "Types.h"

namespace skyfire::domain {

/// Weapon system with lag compensation: TransformHistoryRing 64-tick buffer,
/// host rewind hit validation (max 1 tick tolerance).
/// Never trusts client-sent damage, position, cooldowns.
struct IWeaponSystem {
    virtual ~IWeaponSystem() = default;

    /// Fire weapon for actor at aim direction. Returns hit results.
    /// Host-authoritative: validates timing, ammo, range.
    virtual std::vector<HitResult> fireWeapon(ActorId actorId,
                                              Vec3 origin,
                                              Vec3 aimDir,
                                              PacketSeq shotSequence) = 0;

    /// Reload weapon for actor.
    virtual bool reloadWeapon(ActorId actorId) = 0;

    /// Ammo remaining for actor's current weapon.
    virtual int32_t ammoCurrent(ActorId actorId) const = 0;

    /// Ammo reserve for actor's current weapon.
    virtual int32_t ammoReserve(ActorId actorId) const = 0;

    /// Tick weapon state (recoil decay, history ring pruning).
    virtual void Tick(float dt) = 0;

    /// Record a transform sample into the history ring (called each tick per actor).
    virtual void recordTransform(ActorId actorId, Vec3 pos, float timestamp) = 0;

    /// Rewind actor transform to given timestamp (lag comp). Returns true if found.
    virtual bool rewindTransform(ActorId actorId, float timestamp, Vec3& outPos) = 0;
};

} // namespace skyfire::domain
#endif
