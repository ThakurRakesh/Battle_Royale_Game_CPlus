#include "BotController.h"
#include "IWorld.h"
#include <cmath>
#include <algorithm>
#include <limits>

namespace skyfire::domain {

namespace {
// DDA raycast against a simple world: returns true if line from a to b is
// unobstructed (terrain height sampled along the way).
[[maybe_unused]] bool lineOfSight(const Vec3& a, const Vec3& b, const IWorld& world) {
    const int steps = 20;
    Vec3 dir = b - a;
    float len = dir.length();
    if (len <= 0.f) return true;
    Vec3 step = dir * (1.f / steps);
    Vec3 cur = a;
    for (int i = 1; i < steps; ++i) {
        cur = cur + step;
        float ground = world.sampleHeight(cur.x, cur.z, 0x12345678u);
        // bot eye height ~1.6m; blocked if below terrain
        if (cur.y < ground + 1.0f) return false;
    }
    return true;
}

float reactionTimeFor(BotDifficulty d) {
    switch (d) {
        case BotDifficulty::Easy:   return 0.600f;
        case BotDifficulty::Medium: return 0.350f;
        case BotDifficulty::Hard:   return 0.150f;
    }
    return 0.350f;
}

[[maybe_unused]] float visionConeFor(BotDifficulty d) {
    switch (d) {
        case BotDifficulty::Easy:   return 60.f * kPi / 180.f;
        case BotDifficulty::Medium: return 90.f * kPi / 180.f;
        case BotDifficulty::Hard:   return 120.f * kPi / 180.f;
    }
    return 60.f * kPi / 180.f;
}

[[maybe_unused]] float visionRangeFor(BotDifficulty d) {
    switch (d) {
        case BotDifficulty::Easy:   return 60.f;
        case BotDifficulty::Medium: return 90.f;
        case BotDifficulty::Hard:   return 120.f;
    }
    return 60.f;
}
} // namespace

BotController::BotController(ActorId selfId, BotDifficulty difficulty,
                             std::string callsign)
    : m_selfId(selfId), m_difficulty(difficulty), m_callsign(std::move(callsign)) {
    // base reaction jitter per difficulty
    m_reactionTimer = reactionTimeFor(m_difficulty);
}

void BotController::Tick(float dt, ActorId selfId, const IWorld& world) {
    m_selfId = selfId;
    m_stateTimer += dt;
    m_reactionTimer += dt;
    updateFSM(dt, selfId, world);
}

std::string BotController::stateName() const {
    switch (m_state) {
        case State::InPlane: return "InPlane";
        case State::Skydiving: return "Skydiving";
        case State::Parachuting: return "Parachuting";
        case State::Looting: return "Looting";
        case State::RotatingToSafeZone: return "RotatingToSafeZone";
        case State::Engaging: return "Engaging";
        case State::TakingCover: return "TakingCover";
        case State::UsingSkill: return "UsingSkill";
        case State::EnteringVehicle: return "EnteringVehicle";
        case State::DrivingVehicle: return "DrivingVehicle";
        case State::ExitingVehicle: return "ExitingVehicle";
        case State::Reviving: return "Reviving";
        case State::LootUpgrading: return "LootUpgrading";
        case State::UsingConsumable: return "UsingConsumable";
    }
    return "Unknown";
}

BotDifficulty BotController::difficulty() const { return m_difficulty; }
std::string BotController::callsign() const { return m_callsign; }

BotController::State BotController::updateFSM(float dt, ActorId selfId,
                                               const IWorld& world) {
    (void)dt;
    (void)selfId;
    (void)world;
    // Stubbed FSM: maintain current state, no heap allocation.
    // Full implementation: DDA vision scan for enemies, loot pathfinding,
    // storm rotation, vehicle enter/exit, revive, consumable, skill use.
    // Per-bot cost must stay < 0.1 ms/tick.
    return m_state;
}

} // namespace skyfire::domain
