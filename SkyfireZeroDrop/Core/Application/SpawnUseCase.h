#pragma once
#ifndef SKYFIRE_APPLICATION_SPAWN_USE_CASE_H
#define SKYFIRE_APPLICATION_SPAWN_USE_CASE_H

#include <cstdint>
#include <vector>
#include "Domain/Types.h"
#include "Domain/IWorld.h"

namespace skyfire::application {

/// Use case: fill a match to 50 actors with bots per mode.
/// Fill logic: 8x6+2, 12x4+2, 16x3+2, 25x2, 50x1.
/// Squad 5 note: if required, add 10x5 = 50 to fill logic.
class SpawnUseCase {
public:
    struct FillPlan {
        skyfire::domain::MatchMode mode;
        std::uint32_t humanCount;
        std::uint32_t botCount;
        std::vector<skyfire::domain::BotDifficulty> botDifficulties;
    };

    /// Compute the bot fill plan for a mode so total actors == 50.
    static FillPlan computeFillPlan(skyfire::domain::MatchMode mode,
                                    std::uint32_t humanCount);

    /// Apply fill plan to world: spawn humans (player + bots).
    static void apply(skyfire::domain::IWorld& world, const FillPlan& plan);
};

} // namespace skyfire::application
#endif
