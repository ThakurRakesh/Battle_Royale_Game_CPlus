#pragma once
#ifndef SKYFIRE_DOMAIN_SKYFIRE_WORLD_H
#define SKYFIRE_DOMAIN_SKYFIRE_WORLD_H

#include <cstdint>
#include <vector>
#include <array>
#include <memory>
#include "Domain/Types.h"
#include "Domain/IWorld.h"
#include "Domain/ISkillSystem.h"
#include "Domain/IWeaponSystem.h"
#include "Domain/IBotController.h"
#include "Domain/IAudioMixer.h"  // forward-defined below
#include "Infrastructure/TerrainAndHash.h"

namespace skyfire::domain {

// Forward (audio mixer domain interface)
struct IAudioMixerCore {
    virtual ~IAudioMixerCore() = default;
    virtual void playEvent(std::uint32_t eventId, Vec3 pos, float volume) = 0;
    virtual void Tick(float dt) = 0;
};

/// The world simulation. Pre-allocated: 50 actors, loot, projectiles, barriers.
/// Fixed tick: dt is always 1/60f. Tick() never pauses.
class SkyfireWorld : public IWorld {
public:
    static constexpr std::size_t kMaxActors = 50;

    SkyfireWorld(std::uint32_t mapSeed,
                 std::shared_ptr<ISkillSystem> skillSys,
                 std::shared_ptr<IWeaponSystem> weaponSys,
                 std::shared_ptr<IAudioMixerCore> audio);
    ~SkyfireWorld() override = default;

    // IWorld
    void Tick(float dt) override;
    float time() const override { return m_time; }
    std::size_t actorCount() const override { return m_actorCount; }
    ActorStats actorStats(ActorId id) const override;
    Vec3 actorPosition(ActorId id) const override;
    Stance actorStance(ActorId id) const override;
    ActorState actorState(ActorId id) const override;
    void setPlayerInput(ActorId actorId, float moveX, float moveY,
                        float lookX, float lookY,
                        bool fire, bool ads, bool reload,
                        bool jump, bool crouch, bool prone,
                        bool parachute, bool vehicleInteract,
                        SkillId activeSkill) override;
    float sampleHeight(float x, float z, std::uint32_t mapSeed) const override;
    StormState stormState() const override { return m_storm; }
    ActorId spawnBot(BotDifficulty diff, Vec3 pos) override;
    void despawnActor(ActorId id) override;
    MatchMode matchMode() const override { return m_mode; }
    bool isMatchOver() const override { return m_matchOver; }
    ActorId winner() const override { return m_winner; }

    MatchMode mode() const { return m_mode; }
    void setMatchMode(MatchMode m) { m_mode = m; }

    const Terrain& terrain() const { return m_terrain; }
    const SpatialHashGrid& spatialHash() const { return m_spatialHash; }

private:
    void updateStorm(float dt);
    void updateActors(float dt);
    void resolveCombat(float dt);
    ActorId allocateActorId();

    std::uint32_t m_mapSeed;
    Terrain m_terrain;
    SpatialHashGrid m_spatialHash;
    MatchMode m_mode = MatchMode::Solo;

    float m_time = 0.f;
    std::size_t m_actorCount = 0;
    ActorId m_winner = kInvalidActorId;
    bool m_matchOver = false;

    StormState m_storm;

    // Actor arrays (pre-allocated, index == actor slot)
    struct Actor {
        ActorId id = kInvalidActorId;
        bool active = false;
        Vec3 position{};
        Vec3 velocity{};
        Vec3 lookDir{0,0,1};
        ActorStats stats;
        Stance stance = Stance::Stand;
        ActorState state = ActorState::InPlane;
        Team team = Team::None;
        Loadout loadout;
        float skillCooldown = 0.f;
        uint8_t activeLevel = 1;
        std::array<uint8_t, 2> passiveLevels{1,1};
        // drop state
        float altitudeAboveGround = 400.f;
        bool inVehicle = false;
        // vehicle
        Vec3 vehicleVelocity{};
        float vehicleSteer = 0.f;
    };
    std::vector<Actor> m_actors;

    std::shared_ptr<ISkillSystem> m_skillSys;
    std::shared_ptr<IWeaponSystem> m_weaponSys;
    std::shared_ptr<IAudioMixerCore> m_audio;

    // DDA history ring for lag comp (managed by WeaponSystem)
    // stored here for simplicity
};

} // namespace skyfire::domain
#endif
