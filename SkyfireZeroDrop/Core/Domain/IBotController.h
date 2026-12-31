#pragma once
#ifndef SKYFIRE_DOMAIN_IBOT_CONTROLLER_H
#define SKYFIRE_DOMAIN_IBOT_CONTROLLER_H

#include <cstdint>
#include <vector>
#include "Types.h"

namespace skyfire::domain {

struct IWorld;  // forward declaration (matches IWorld.h)

/// Bot FSM controller. One instance per bot actor. < 0.1 ms/tick per bot.
struct IBotController {
    virtual ~IBotController() = default;

    /// Update bot for one tick. Returns intended input commands.
    virtual void Tick(float dt, ActorId selfId, const IWorld& world) = 0;

    /// Current FSM state name (for debug / kill feed).
    virtual std::string stateName() const = 0;

    /// Current difficulty.
    virtual BotDifficulty difficulty() const = 0;

    /// Callsign (original, 60 in string table).
    virtual std::string callsign() const = 0;
};

} // namespace skyfire::domain
#endif
