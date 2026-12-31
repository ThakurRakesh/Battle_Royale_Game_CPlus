#pragma once
#ifndef SKYFIRE_DOMAIN_BOT_CONTROLLER_H
#define SKYFIRE_DOMAIN_BOT_CONTROLLER_H

#include <cstdint>
#include <string>
#include "Domain/Types.h"
#include "Domain/IBotController.h"

namespace skyfire::domain {

/// Bot FSM controller. < 0.1 ms/tick per bot.
class BotController : public IBotController {
public:
    enum class State {
        InPlane, Skydiving, Parachuting, Looting, RotatingToSafeZone,
        Engaging, TakingCover, UsingSkill, EnteringVehicle, DrivingVehicle,
        ExitingVehicle, Reviving, LootUpgrading, UsingConsumable
    };

    BotController(ActorId selfId, BotDifficulty difficulty, std::string callsign);
    ~BotController() override = default;

    void Tick(float dt, ActorId selfId, const IWorld& world) override;
    std::string stateName() const override;
    BotDifficulty difficulty() const override;
    std::string callsign() const override;

private:
    State updateFSM(float dt, ActorId selfId, const IWorld& world);

    ActorId m_selfId = kInvalidActorId;
    BotDifficulty m_difficulty = BotDifficulty::Easy;
    std::string m_callsign;
    State m_state = State::InPlane;
    float m_stateTimer = 0.f;
    float m_reactionTimer = 0.f;
};

} // namespace skyfire::domain
#endif
