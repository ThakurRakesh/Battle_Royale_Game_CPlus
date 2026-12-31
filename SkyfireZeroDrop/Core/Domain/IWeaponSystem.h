#pragma once
#ifndef SKYFIRE_DOMAIN_IWEAPON_SYSTEM_H
#define SKYFIRE_DOMAIN_IWEAPON_SYSTEM_H

#include <cstdint>
#include <vector>
#include <functional>
#include "Types.h"

namespace skyfire::domain {

/// Weapon system with lag compensation: TransformHistoryRing 64-tick buffer,
/// host rewind hit validation (max 1 tick tolerance).
/// Never trusts client-sent damage, position, cooldowns.
struct IWeaponSystem {
    virtual ~IWeaponSystem() = default;

    /// Actor hit-test callback: given an aim ray, returns whether an actor is
    /// hit and at which world point. Used for lag-compensated rewind.
    using ActorHitTest = std::function<bool(Vec3 origin, Vec3 dir, float maxRange,
                                            ActorId& outHitActor, Vec3& outHitPoint)>;

    /// Fire weapon for actor at aim direction. Returns hit results.
    /// Host-authoritative: validates timing, ammo, range. shotSequence is the
    /// client's packet sequence; host validates against its own clock.
    virtual std::vector<HitResult> fireWeapon(ActorId actorId,
                                              Vec3 origin,
                                              Vec3 aimDir,
                                              PacketSeq shotSequence,
                                              ActorHitTest hitTest = nullptr) = 0;

    virtual bool reloadWeapon(ActorId actorId) = 0;
    virtual int32_t ammoCurrent(ActorId actorId) const = 0;
    virtual int32_t ammoReserve(ActorId actorId) const = 0;
    virtual void Tick(float dt) = 0;

    /// Record a transform sample into the history ring (called each tick per actor).
    virtual void recordTransform(ActorId actorId, Vec3 pos, float timestamp) = 0;

    /// Rewind actor transform to given timestamp (lag comp). Returns true if found.
    virtual bool rewindTransform(ActorId actorId, float timestamp, Vec3& outPos) = 0;
};

} // namespace skyfire::domain
#endif
