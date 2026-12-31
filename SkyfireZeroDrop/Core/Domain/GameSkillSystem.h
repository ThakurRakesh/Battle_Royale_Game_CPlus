#pragma once
#ifndef SKYFIRE_DOMAIN_GAME_SKILL_SYSTEM_H
#define SKYFIRE_DOMAIN_GAME_SKILL_SYSTEM_H

#include <cstdint>
#include <vector>
#include "Domain/Types.h"
#include "Domain/ISkillSystem.h"

namespace skyfire::domain {

/// Skill system: 1 Active + 2 Passive per actor, XP Lv 1-3.
/// Active starts 30s cooldown at plane exit; POI landing -2s (28s).
class GameSkillSystem : public ISkillSystem {
public:
    GameSkillSystem() = default;
    ~GameSkillSystem() override = default;

    bool castActiveSkill(ActorId actorId, ActiveSkill skill, Vec3 worldPos) override;
    void Tick(float dt) override;
    float activeCooldownRemaining(ActorId actorId) const override;
    uint8_t activeLevel(ActorId actorId) const override;
    uint8_t passiveLevel(ActorId actorId, PassiveSkill skill) const override;
    bool addXp(ActorId actorId, int32_t xp) override;
    uint8_t level(ActorId actorId) const override;

    /// Ensure actor exists with default skills.
    void ensureActor(ActorId actorId);

private:
    struct ActorSkill {
        ActorId id = kInvalidActorId;
        bool active = false;
        uint8_t level = 1;
        int32_t xp = 0;
        ActiveSkill activeSkill = ActiveSkill::None;
        uint8_t activeLevel = 1;
        float activeCooldown = 0.f;  // seconds remaining
        PassiveSkill passive1 = PassiveSkill::None;
        PassiveSkill passive2 = PassiveSkill::None;
        uint8_t p1Level = 1, p2Level = 1;
    };

    ActorSkill* find(ActorId actorId);
    const ActorSkill* find(ActorId actorId) const;
    std::vector<ActorSkill> m_actors;
};

} // namespace skyfire::domain
#endif
