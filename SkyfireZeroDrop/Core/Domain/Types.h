#pragma once
#ifndef SKYFIRE_DOMAIN_TYPES_H
#define SKYFIRE_DOMAIN_TYPES_H

#include <cstdint>
#include <cstddef>
#include <array>
#include <string>
#include <vector>
#include <optional>
#include <cmath>

namespace skyfire::domain {

// ---------------------------------------------------------------------------
// Core fixed-point / math helpers (deterministic, no UnityEngine)
// ---------------------------------------------------------------------------

constexpr float kPi = 3.14159265358979323846f;
constexpr float kInv60 = 1.0f / 60.0f;

inline float smoothFactor(float sharpness, float dt) {
    // factor = 1 - exp(-sharpness * dt)
    return 1.0f - std::expf(-sharpness * dt);
}

inline float clamp01(float v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

// ---------------------------------------------------------------------------
// Identifiers
// ---------------------------------------------------------------------------

using ActorId = std::uint32_t;
using WeaponId = std::uint32_t;
using SkillId = std::uint32_t;
using ItemId = std::uint32_t;
using PacketSeq = std::uint64_t;

// Invalid id sentinel
constexpr ActorId kInvalidActorId = 0u;

// ---------------------------------------------------------------------------
// Enums
// ---------------------------------------------------------------------------

enum class Stance : std::uint8_t { Stand, Crouch, Prone };

enum class ActorState : std::uint8_t {
    InPlane,
    Skydiving,
    Parachuting,
    Grounded,
    DBNO,
    Dead,
    InVehicle
};

enum class Team : std::uint8_t { None = 0, A, B, C, D, E, F };

enum class WeaponClass : std::uint8_t {
    Pistol, SMG, Shotgun, AR, DMR, Sniper, Throwable, Melee
};

enum class Rarity : std::uint8_t { Common, Uncommon, Rare, Epic, Legendary };

enum class ConsumableType : std::uint8_t {
    Bandage, Medkit, ShieldCell, ShieldBattery, EnergyDrink
};

enum class ThrowableType : std::uint8_t { Frag, Smoke, Flashbang };

enum class BotDifficulty : std::uint8_t { Easy, Medium, Hard };

enum class StormPhase : std::uint8_t { One, Two, Three, Four, Five, Six, None };

enum class MatchMode : std::uint8_t { Solo, Duo, Squad3, Squad4, Squad6 };

enum class ActiveSkill : std::uint8_t {
    None, DeployBarrier, AdrenalineDash, ReconPulse, NanoRepairAura
};

enum class PassiveSkill : std::uint8_t {
    None, ArmorMaster, QuickDraw, SilentStep, StormRunner
};

// ---------------------------------------------------------------------------
// Math types
// ---------------------------------------------------------------------------

struct Vec3 {
    float x = 0.f, y = 0.f, z = 0.f;
    Vec3() = default;
    constexpr Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }

    float lengthSq() const { return x * x + y * y + z * z; }
    float length() const { return std::sqrtf(lengthSq()); }
    Vec3 normalized() const { float l = length(); return l > 0.f ? *this * (1.f / l) : Vec3{0,0,0}; }
    float dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    Vec3 cross(const Vec3& o) const {
        return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x};
    }
    float dist(const Vec3& o) const { return (*this - o).length(); }
};

struct Vec2 {
    float x = 0.f, y = 0.f;
    Vec2() = default;
    constexpr Vec2(float x_, float y_) : x(x_), y(y_) {}
    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    float length() const { return std::sqrtf(x * x + y * y); }
};

// ---------------------------------------------------------------------------
// Actor / combat data
// ---------------------------------------------------------------------------

struct ActorStats {
    float hp = 100.f;        // 0..100
    float shield = 0.f;      // 0..100
    uint8_t helmetLevel = 0; // 0..3
    uint8_t armorLevel = 0;  // 0..3
    bool isDbno = false;
    float dbnoBleedTimeLeft = 0.f;
};

struct Loadout {
    WeaponClass primary = WeaponClass::AR;
    WeaponClass secondary = WeaponClass::Pistol;
    ActiveSkill active = ActiveSkill::None;
    PassiveSkill passive1 = PassiveSkill::None;
    PassiveSkill passive2 = PassiveSkill::None;
    // throwable loadout
    ThrowableType throwable = ThrowableType::Frag;
    int8_t throwableCount = 3;
};

struct HitResult {
    bool hit = false;
    ActorId target = kInvalidActorId;
    float damage = 0.f;
    bool headshot = false;
    Vec3 hitPoint{};
    Vec3 hitNormal{};
};

// ---------------------------------------------------------------------------
// Storm
// ---------------------------------------------------------------------------

struct StormPhaseDef {
    StormPhase phase;
    float waitSeconds;
    float shrinkSeconds;
    float radiusStart;
    float radiusEnd;
    float dps;
};

struct StormState {
    StormPhase phase = StormPhase::None;
    float phaseTimer = 0.f;   // time elapsed in current phase
    float radius = 0.f;
    Vec2 center{};
    float dps = 0.f;
    bool isShrinking = false;
};

// ---------------------------------------------------------------------------
// Loot
// ---------------------------------------------------------------------------

struct LootItem {
    ItemId id = 0;
    WeaponClass weaponClass = WeaponClass::Pistol;
    Rarity rarity = Rarity::Common;
    int32_t ammo = 0;
    ConsumableType consumable = ConsumableType::Bandage;
    int32_t consumableCount = 1;
    Vec3 position{};
};

// ---------------------------------------------------------------------------
// Network / packet (Domain-level, no socket)
// ---------------------------------------------------------------------------

struct PacketHeader {
    std::uint32_t msgId = 0;
    PacketSeq sequence = 0;
    ActorId actorId = kInvalidActorId;
};

} // namespace skyfire::domain

#endif // SKYFIRE_DOMAIN_TYPES_H
