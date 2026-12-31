#include "SkyfireWorld.h"
#include <algorithm>
#include <cmath>

namespace skyfire::domain {

SkyfireWorld::SkyfireWorld(std::uint32_t mapSeed,
                           std::shared_ptr<ISkillSystem> skillSys,
                           std::shared_ptr<IWeaponSystem> weaponSys,
                           std::shared_ptr<IAudioMixerCore> audio)
    : m_mapSeed(mapSeed), m_terrain(mapSeed),
      m_skillSys(std::move(skillSys)),
      m_weaponSys(std::move(weaponSys)),
      m_audio(std::move(audio)) {
    m_actors.reserve(kMaxActors);
    // Storm phase 1 init
    m_storm.phase = StormPhase::One;
    m_storm.phaseTimer = 0.f;
    m_storm.radius = 750.f;
    m_storm.center = {0.f, 0.f};
    m_storm.dps = 1.f;
    m_storm.isShrinking = false;
}

float SkyfireWorld::applyDamage(ActorId target, ActorId /*attacker*/,
                                float rawDamage, bool headshot,
                                const Vec3& /*hitPoint*/) {
    Actor* a = getActor(target);
    if (!a || !a->active) return 0.f;
    if (a->stats.hp <= 0.f) return 0.f;  // already dead/dbno

    float dmg = rawDamage;
    // Headshot multiplier 2.0x body (§8.6).
    if (headshot) dmg *= 2.0f;

    // Helmet reduction: Lv0 0% / Lv1 −15% / Lv2 −30% / Lv3 −45% (§8.4).
    static constexpr float kHelmetReduction[4] = {0.f, 0.15f, 0.30f, 0.45f};
    uint8_t hl = a->stats.helmetLevel;
    if (hl > 3) hl = 3;
    dmg *= (1.f - kHelmetReduction[hl]);

    if (dmg < 0.f) dmg = 0.f;

    // Shield absorbs first.
    float dealt = 0.f;
    if (a->stats.shield > 0.f) {
        float shieldTaken = std::min(a->stats.shield, dmg);
        a->stats.shield -= shieldTaken;
        dealt += shieldTaken;
        dmg -= shieldTaken;
    }
    // Remaining to HP.
    if (dmg > 0.f) {
        float hpTaken = std::min(a->stats.hp, dmg);
        a->stats.hp -= hpTaken;
        dealt += hpTaken;
    }

    // DBNO transition (§8.5): Solo = no DBNO (death). Duo/Squad = DBNO.
    if (a->stats.hp <= 0.f && a->stats.shield <= 0.f) {
        if (m_mode == MatchMode::Solo) {
            a->state = ActorState::Dead;
        } else {
            a->state = ActorState::DBNO;
            a->stats.isDbno = true;
            a->stats.dbnoBleedTimeLeft = 30.f;
            a->stats.hp = 0.f;
        }
    }

    return dealt;
}

float SkyfireWorld::processHits(const std::vector<HitResult>& hits,
                                ActorId attacker) {
    float totalDealt = 0.f;
    for (const auto& h : hits) {
        if (!h.hit || h.target == kInvalidActorId) continue;
        totalDealt += applyDamage(h.target, attacker, h.damage, h.headshot,
                                  h.hitPoint);
    }
    return totalDealt;
}

void SkyfireWorld::healActor(ActorId id, float amount) {
    Actor* a = getActor(id);
    if (!a || !a->active) return;
    a->stats.hp += amount;
    if (a->stats.hp > 100.f) a->stats.hp = 100.f;
    if (a->stats.isDbno && a->stats.hp > 0.f) {
        a->stats.isDbno = false;
        a->state = ActorState::Grounded;
    }
}

void SkyfireWorld::restoreShield(ActorId id, float amount) {
    Actor* a = getActor(id);
    if (!a || !a->active) return;
    a->stats.shield += amount;
    if (a->stats.shield > 100.f) a->stats.shield = 100.f;
}

void SkyfireWorld::visitActors(ActorVisitor visitor) const {
    for (const auto& a : m_actors) {
        if (!a.active) continue;
        if (!visitor(a.id, a.position, a.stats)) break;
    }
}

SkyfireWorld::Actor* SkyfireWorld::getActor(ActorId id) {
    for (auto& a : m_actors) {
        if (a.active && a.id == id) return &a;
    }
    return nullptr;
}

const SkyfireWorld::Actor* SkyfireWorld::getActor(ActorId id) const {
    for (const auto& a : m_actors) {
        if (a.active && a.id == id) return &a;
    }
    return nullptr;
}

ActorId SkyfireWorld::allocateActorId() {
    for (std::size_t i = 0; i < m_actors.size(); ++i) {
        if (!m_actors[i].active) {
            m_actors[i].active = true;
            m_actors[i].id = (ActorId)(i + 1);
            ++m_actorCount;
            return m_actors[i].id;
        }
    }
    if (m_actors.size() < kMaxActors) {
        Actor a;
        a.active = true;
        a.id = (ActorId)(m_actors.size() + 1);
        m_actors.push_back(a);
        ++m_actorCount;
        return a.id;
    }
    return kInvalidActorId;
}

void SkyfireWorld::Tick(float dt) {
    // Fixed tick. dt should be 1/60f. Never pauses.
    m_time += dt;
    updateStorm(dt);
    updateActors(dt);
    resolveCombat(dt);
    // skills + weapons tick
    if (m_skillSys) m_skillSys->Tick(dt);
    if (m_weaponSys) m_weaponSys->Tick(dt);
    if (m_audio) m_audio->Tick(dt);
    // refresh spatial hash each tick
    m_spatialHash.clear();
    for (auto& a : m_actors) {
        if (!a.active) continue;
        Vec3 min = a.position - Vec3{1.f,1.f,1.f};
        Vec3 max = a.position + Vec3{1.f,1.f,1.f};
        m_spatialHash.insert((std::uint64_t)a.id, min, max);
    }
}

void SkyfireWorld::updateStorm(float dt) {
    // 6-phase storm per §8.2
    static const StormPhaseDef phases[] = {
        {StormPhase::One,   90.f, 60.f, 750.f, 500.f, 1.f},
        {StormPhase::Two,   60.f, 45.f, 500.f, 350.f, 2.f},
        {StormPhase::Three, 45.f, 40.f, 350.f, 220.f, 4.f},
        {StormPhase::Four,  30.f, 30.f, 220.f, 120.f, 6.f},
        {StormPhase::Five,  20.f, 25.f, 120.f, 60.f,  8.f},
        {StormPhase::Six,   15.f, 20.f, 60.f,  0.f,  12.f},
    };
    int idx = (int)m_storm.phase;
    if (idx < 0 || idx >= 6) return;
    const auto& pd = phases[idx];

    m_storm.phaseTimer += dt;
    if (!m_storm.isShrinking && m_storm.phaseTimer >= pd.waitSeconds) {
        m_storm.isShrinking = true;
        m_storm.phaseTimer = 0.f;
    }
    if (m_storm.isShrinking) {
        float t = m_storm.phaseTimer / pd.shrinkSeconds;
        if (t >= 1.f) {
            // phase complete -> next phase
            m_storm.radius = pd.radiusEnd;
            m_storm.dps = pd.dps;
            if (idx + 1 < 6) {
                m_storm.phase = phases[idx + 1].phase;
                m_storm.phaseTimer = 0.f;
                m_storm.isShrinking = false;
                m_storm.radius = phases[idx + 1].radiusStart;
                m_storm.dps = phases[idx + 1].dps;
            } else {
                m_storm.radius = 0.f;
            }
        } else {
            m_storm.radius = pd.radiusStart + (pd.radiusEnd - pd.radiusStart) * t;
            m_storm.dps = pd.dps;
        }
    }
}

void SkyfireWorld::updateActors(float dt) {
    for (auto& a : m_actors) {
        if (!a.active) continue;
        // apply storm damage if outside safe zone
        float dist = a.position.dist(Vec3{m_storm.center.x, 0.f, m_storm.center.y});
        if (dist > m_storm.radius && m_storm.radius > 0.f) {
            a.stats.hp -= m_storm.dps * dt;
            if (a.stats.hp < 0.f) a.stats.hp = 0.f;
        }
        // movement integration (simple)
        a.position = a.position + a.velocity * dt;
        // snap to terrain
        float ground = m_terrain.sampleHeight(a.position.x, a.position.z);
        if (a.position.y < ground + 0.5f) {
            a.position.y = ground + 0.5f;
            a.velocity.y = 0.f;
        }
        if (a.stats.hp <= 0.f) a.state = ActorState::Dead;
    }
}

void SkyfireWorld::resolveCombat(float dt) {
    // host-authoritative hit validation via weapon system (called by presentation)
    (void)dt;
}

ActorStats SkyfireWorld::actorStats(ActorId id) const {
    for (const auto& a : m_actors) {
        if (a.active && a.id == id) return a.stats;
    }
    return ActorStats{};
}

Vec3 SkyfireWorld::actorPosition(ActorId id) const {
    for (const auto& a : m_actors) {
        if (a.active && a.id == id) return a.position;
    }
    return Vec3{};
}

Stance SkyfireWorld::actorStance(ActorId id) const {
    for (const auto& a : m_actors) {
        if (a.active && a.id == id) return a.stance;
    }
    return Stance::Stand;
}

ActorState SkyfireWorld::actorState(ActorId id) const {
    for (const auto& a : m_actors) {
        if (a.active && a.id == id) return a.state;
    }
    return ActorState::Dead;
}

void SkyfireWorld::setPlayerInput(ActorId /*actorId*/,
                                  float /*moveX*/, float /*moveY*/,
                                  float /*lookX*/, float /*lookY*/,
                                  bool /*fire*/, bool /*ads*/, bool /*reload*/,
                                  bool /*jump*/, bool /*crouch*/, bool /*prone*/,
                                  bool /*parachute*/, bool /*vehicleInteract*/,
                                  SkillId /*activeSkill*/) {
    // Input applied per-actor by presentation; stored on actor slot.
}

float SkyfireWorld::sampleHeight(float x, float z, std::uint32_t mapSeed) const {
    (void)mapSeed;
    return m_terrain.sampleHeight(x, z);
}

ActorId SkyfireWorld::spawnBot(BotDifficulty diff, Vec3 pos) {
    (void)diff;
    ActorId id = allocateActorId();
    if (id == kInvalidActorId) return id;
    for (auto& a : m_actors) {
        if (a.id == id) {
            a.position = pos;
            a.state = ActorState::InPlane;
            break;
        }
    }
    return id;
}

void SkyfireWorld::despawnActor(ActorId id) {
    for (auto& a : m_actors) {
        if (a.active && a.id == id) {
            a.active = false;
            a.id = kInvalidActorId;
            --m_actorCount;
            break;
        }
    }
}

} // namespace skyfire::domain
