#include "GameSkillSystem.h"
#include <algorithm>

namespace skyfire::domain {

void GameSkillSystem::ensureActor(ActorId actorId) {
    if (find(actorId)) return;
    ActorSkill a;
    a.id = actorId;
    a.active = true;
    a.level = 1;
    a.xp = 0;
    m_actors.push_back(a);
}

GameSkillSystem::ActorSkill* GameSkillSystem::find(ActorId actorId) {
    for (auto& a : m_actors) if (a.active && a.id == actorId) return &a;
    return nullptr;
}
const GameSkillSystem::ActorSkill* GameSkillSystem::find(ActorId actorId) const {
    for (const auto& a : m_actors) if (a.active && a.id == actorId) return &a;
    return nullptr;
}

bool GameSkillSystem::castActiveSkill(ActorId actorId, ActiveSkill skill, Vec3 /*worldPos*/) {
    auto* a = find(actorId);
    if (!a) return false;
    if (a->activeCooldown > 0.f) return false;
    // set cooldown based on active skill
    float cd = 30.f;  // default 30s
    a->activeCooldown = cd;
    a->activeSkill = skill;
    return true;
}

void GameSkillSystem::Tick(float dt) {
    for (auto& a : m_actors) {
        if (!a.active) continue;
        if (a.activeCooldown > 0.f) {
            a.activeCooldown -= dt;
            if (a.activeCooldown < 0.f) a.activeCooldown = 0.f;
        }
    }
}

float GameSkillSystem::activeCooldownRemaining(ActorId actorId) const {
    auto* a = find(actorId);
    return a ? a->activeCooldown : 0.f;
}

uint8_t GameSkillSystem::activeLevel(ActorId actorId) const {
    auto* a = find(actorId);
    return a ? a->activeLevel : 1;
}

uint8_t GameSkillSystem::passiveLevel(ActorId actorId, PassiveSkill /*skill*/) const {
    auto* a = find(actorId);
    return a ? (a->passive1 == PassiveSkill::None ? 1 : a->p1Level) : 1;
}

bool GameSkillSystem::addXp(ActorId actorId, int32_t xp) {
    auto* a = find(actorId);
    if (!a) return false;
    a->xp += xp;
    // xpToNext(level) = 1000 + (level-1)*400
    bool leveled = false;
    while (true) {
        int32_t need = 1000 + (a->level - 1) * 400;
        if (a->xp >= need) {
            a->xp -= need;
            if (a->level < 255) a->level++;
            leveled = true;
        } else break;
    }
    return leveled;
}

uint8_t GameSkillSystem::level(ActorId actorId) const {
    auto* a = find(actorId);
    return a ? a->level : 1;
}

} // namespace skyfire::domain
