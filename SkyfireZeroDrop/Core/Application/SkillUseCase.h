#pragma once
#ifndef SKYFIRE_APPLICATION_SKILL_USE_CASE_H
#define SKYFIRE_APPLICATION_SKILL_USE_CASE_H

#include <cstdint>
#include "Domain/Types.h"
#include "Domain/ISkillSystem.h"

namespace skyfire::application {

/// Use case: attempt to cast an active skill. Host validates cooldown,
/// skill level, timing. Returns a human-readable outcome key.
class SkillUseCase {
public:
    struct Outcome {
        bool success = false;
        std::string key;  // localization key e.g. "skill.cooldown", "skill.cast.barrier"
        float cooldownRemaining = 0.f;
    };

    /// Attempt active skill cast. Pure domain validation.
    static Outcome attemptCast(skyfire::domain::ISkillSystem& skillSys,
                               skyfire::domain::ActorId actorId,
                               skyfire::domain::ActiveSkill skill,
                               skyfire::domain::Vec3 worldPos);
};

} // namespace skyfire::application
#endif
