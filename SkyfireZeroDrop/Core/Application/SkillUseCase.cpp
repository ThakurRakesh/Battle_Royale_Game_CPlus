#include "SkillUseCase.h"

namespace skyfire::application {

SkillUseCase::Outcome SkillUseCase::attemptCast(
    skyfire::domain::ISkillSystem& skillSys, skyfire::domain::ActorId actorId,
    skyfire::domain::ActiveSkill skill, skyfire::domain::Vec3 /*worldPos*/) {

    SkillUseCase::Outcome out;
    if (skill == skyfire::domain::ActiveSkill::None) {
        out.success = false;
        out.key = "skill.none";
        return out;
    }

    float cd = skillSys.activeCooldownRemaining(actorId);
    if (cd > 0.f) {
        out.success = false;
        out.key = "skill.cooldown";
        out.cooldownRemaining = cd;
        return out;
    }

    if (!skillSys.castActiveSkill(actorId, skill, skyfire::domain::Vec3{})) {
        out.success = false;
        out.key = "skill.cast_failed";
        return out;
    }

    out.success = true;
    out.key = "skill.cast";
    out.cooldownRemaining = skillSys.activeCooldownRemaining(actorId);
    return out;
}

} // namespace skyfire::application
