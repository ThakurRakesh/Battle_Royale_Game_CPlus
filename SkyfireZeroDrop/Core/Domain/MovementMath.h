#pragma once
#ifndef SKYFIRE_DOMAIN_MOVEMENT_MATH_H
#define SKYFIRE_DOMAIN_MOVEMENT_MATH_H

#include "Types.h"

namespace skyfire::domain::movement {

/// Drop plane -> skydive -> parachute -> grounded state machine math.
enum class DropPhase { Plane, Skydive, Parachute, Grounded };

/// Result of one movement integration step.
struct MoveResult {
    Vec3 position{};
    Vec3 velocity{};
    DropPhase phase = DropPhase::Plane;
    float altitudeAboveGround = 400.f;
    bool parachuteAutoDeployed = false;
};

/// Integrate drop movement for one tick (dt = 1/60f).
/// - Freefall vertical 60 m/s, horizontal 30 m/s.
/// - Glide:dive 1:3.
/// - Parachute auto at 40 m AGL.
/// - Landing hit-stop 0.3 s.
MoveResult integrateDrop(MoveResult prev, float dt,
                         bool playerWantsParachute,
                         float terrainHeightAtXZ);

/// Stand / crouch / prone speed modifiers.
constexpr float kSpeedStand = 1.0f;
constexpr float kSpeedCrouch = 0.6f;
constexpr float kSpeedProne = 0.3f;

/// Vehicle physics (4x4 vs 4x2).
struct VehicleParams {
    bool fourByFour = true;      // true=4x4 torque/grip, false=4x2 top speed/drift
    float maxSpeed = 40.f;       // m/s
    float acceleration = 15.f;   // m/s^2
    float turnSharpness = 4.f;   // for smoothFactor
    float grip = 1.0f;           // 1.0 = full grip
    float hillClimb = 1.0f;      // 4x4 better
};

/// Integrate vehicle movement for one tick. Returns new position + velocity.
Vec3 integrateVehicle(Vec3 position, Vec3 velocity, float forward,
                      float steer, float dt, const VehicleParams& p,
                      float terrainHeightAtXZ);

} // namespace skyfire::domain::movement

#endif
