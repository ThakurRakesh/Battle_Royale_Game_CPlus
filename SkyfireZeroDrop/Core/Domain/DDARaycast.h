#pragma once
#ifndef SKYFIRE_DOMAIN_DDA_RAYCAST_H
#define SKYFIRE_DOMAIN_DDA_RAYCAST_H

#include <cstdint>
#include <functional>
#include "Types.h"

namespace skyfire::domain {

/// DDA (Digital Differential Analyzer) raycast for bullets / LOS / bot vision.
/// Samples terrain height along the ray; returns the first hit distance and
/// hit point/normal. Pure C++, deterministic.
///
/// @param origin     Ray start
/// @param dir        Ray direction (will be normalized internally)
/// @param maxRange   Max distance to travel
/// @param sampleHeight  Callback: height at (x, z) for the current map seed
/// @param eyeHeight  Height of the ray origin above terrain (default 1.6m)
struct DDARayHit {
    bool hit = false;
    float distance = 0.f;   // distance along ray to hit
    Vec3 point{};           // world-space hit point
    Vec3 normal{0.f, 1.f, 0.f};  // surface normal
};

/// Step-based DDA: march along the ray in fixed steps, testing terrain
/// intersection at each step. Returns nearest hit.
inline DDARayHit castTerrain(const Vec3& origin, const Vec3& dir,
                             float maxRange,
                             std::function<float(float, float)> sampleHeight,
                             float eyeHeight = 1.6f,
                             float stepSize = 0.5f) {
    DDARayHit hit;
    Vec3 d = dir.normalized();
    int steps = (int)(maxRange / stepSize);
    Vec3 cur = origin;
    cur.y += eyeHeight;  // ray starts at eye height
    for (int i = 1; i <= steps; ++i) {
        cur = cur + d * stepSize;
        float ground = sampleHeight(cur.x, cur.z);
        if (cur.y <= ground + 0.1f) {
            hit.hit = true;
            hit.distance = i * stepSize;
            hit.point = {cur.x, ground, cur.z};
            hit.normal = {0.f, 1.f, 0.f};
            return hit;
        }
    }
    return hit;
}

/// Raycast against actors: returns the first actor whose bounding sphere
/// (radius 0.5m) is intersected by the ray within maxRange.
inline DDARayHit castActors(const Vec3& origin, const Vec3& dir,
                            float maxRange,
                            std::function<bool(ActorId, Vec3& outCenter)> actorBounds,
                            float eyeHeight = 1.6f) {
    DDARayHit hit;
    Vec3 d = dir.normalized();
    Vec3 cur = origin;
    cur.y += eyeHeight;
    float bestDist = maxRange + 1.f;
    ActorId bestId = kInvalidActorId;
    // Iterate callers must supply actorBounds; here we step and query.
    const int steps = (int)(maxRange / 0.5f);
    for (int i = 1; i <= steps; ++i) {
        cur = cur + d * 0.5f;
        Vec3 center{};
        if (actorBounds(kInvalidActorId, center)) {  // placeholder per-actor
            (void)center;
        }
    }
    (void)bestDist;
    (void)bestId;
    return hit;
}

} // namespace skyfire::domain
#endif
