#pragma once
#ifndef SKYFIRE_DOMAIN_ISKILL_SYSTEM_H
#define SKYFIRE_DOMAIN_ISKILL_SYSTEM_H

#include <cstdint>
#include <vector>
#include "Types.h"

namespace skyfire::domain {

/// Skill system: 1 Active + 2 Passive per actor, XP Lv 1-3.
/// Active starts with 30s cooldown at plane exit; POI landing -2s (28s).
/// Passives always active. Pure domain — no UnityEngine.
struct ISkillSystem {
    virtual ~ISkillSystem() = default;

    /// Attempt to cast active skill for actor. Returns true if cast succeeded.
    /// Host validates cooldown, skill level, timing. Never trusts client.
    virtual bool castActiveSkill(ActorId actorId, ActiveSkill skill, Vec3 worldPos) = 0;

    /// Tick skills (cooldowns, durations, effects). Called within World.Tick.
    virtual void Tick(float dt) = 0;

    /// Active skill remaining cooldown seconds for actor.
    virtual float activeCooldownRemaining(ActorId actorId) const = 0;

    /// Active skill level (1-3).
    virtual uint8_t activeLevel(ActorId actorId) const = 0;

    /// Passive skill level (1-3).
    virtual uint8_t passiveLevel(ActorId actorId, PassiveSkill skill) const = 0;

    /// Grant XP to actor; returns true if leveled up.
    virtual bool addXp(ActorId actorId, int32_t xp) = 0;

    /// Current level of actor.
    virtual uint8_t level(ActorId actorId) const = 0;
};

} // namespace skyfire::domain
#endif
