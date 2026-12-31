#pragma once
#ifndef SKYFIRE_DOMAIN_IWORLD_H
#define SKYFIRE_DOMAIN_IWORLD_H

#include <cstdint>
#include <vector>
#include <string>
#include "Types.h"

namespace skyfire::domain {

/// Fixed-tick world simulation. Tick(dt) never pauses. dt is always 1/60f.
/// Pure C++ — no UnityEngine, no sockets, no file I/O.
struct IWorld {
    virtual ~IWorld() = default;

    /// Advance the simulation by exactly dt seconds (1/60f).
    virtual void Tick(float dt) = 0;

    /// Current server-simulation time in seconds.
    virtual float time() const = 0;

    /// Number of actors currently alive/spawned.
    virtual std::size_t actorCount() const = 0;

    /// Read-only actor stats (indexed by actor slot, not stable across respawns).
    virtual ActorStats actorStats(ActorId id) const = 0;

    /// Read-only actor world position.
    virtual Vec3 actorPosition(ActorId id) const = 0;

    /// Read-only actor stance.
    virtual Stance actorStance(ActorId id) const = 0;

    /// Read-only actor state.
    virtual ActorState actorState(ActorId id) const = 0;

    /// Set player (local) input for this tick. Called before Tick.
    virtual void setPlayerInput(ActorId actorId,
                                float moveX, float moveY,
                                float lookX, float lookY,
                                bool fire, bool ads, bool reload,
                                bool jump, bool crouch, bool prone,
                                bool parachute, bool vehicleInteract,
                                SkillId activeSkill) = 0;

    /// Sample terrain height at (x, z) using mapSeed harmonic function.
    virtual float sampleHeight(float x, float z, std::uint32_t mapSeed) const = 0;

    /// Storm state (read-only).
    virtual StormState stormState() const = 0;

    /// Spawn a bot of given difficulty at position. Returns actor id.
    virtual ActorId spawnBot(BotDifficulty diff, Vec3 pos) = 0;

    /// Despawn actor.
    virtual void despawnActor(ActorId id) = 0;

    /// Match mode.
    virtual MatchMode matchMode() const = 0;

    /// Is match over?
    virtual bool isMatchOver() const = 0;

    /// Winner team / actor id.
    virtual ActorId winner() const = 0;
};

} // namespace skyfire::domain
#endif
