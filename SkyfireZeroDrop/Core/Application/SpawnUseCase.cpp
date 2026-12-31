#include "SpawnUseCase.h"
#include "Domain/IWorld.h"
#include <algorithm>

namespace skyfire::application {

SpawnUseCase::FillPlan SpawnUseCase::computeFillPlan(
    skyfire::domain::MatchMode mode, std::uint32_t humanCount) {

    FillPlan plan;
    plan.mode = mode;
    plan.humanCount = std::min<std::uint32_t>(humanCount, 50);

    // Humans per team slot based on mode.
    std::uint32_t squadSize = 1;
    switch (mode) {
        case skyfire::domain::MatchMode::Solo:    squadSize = 1; break;
        case skyfire::domain::MatchMode::Duo:     squadSize = 2; break;
        case skyfire::domain::MatchMode::Squad3:  squadSize = 3; break;
        case skyfire::domain::MatchMode::Squad4:  squadSize = 4; break;
        case skyfire::domain::MatchMode::Squad6:  squadSize = 6; break;
        default: squadSize = 1;
    }

    // Fill to exactly 50 actors: 8x6+2, 12x4+2, 16x3+2, 25x2, 50x1.
    std::uint32_t botCount = 0;
    if (plan.humanCount >= 50) {
        botCount = 0;
    } else {
        botCount = 50 - plan.humanCount;
        // Clamp bot count to a multiple-friendly fill where possible.
        // For simplicity keep total exactly 50.
    }
    plan.botCount = botCount;

    // Distribute bot difficulties: scale with player level not available here;
    // default mix: 50% Easy, 30% Medium, 20% Hard.
    std::uint32_t easy = (botCount * 50) / 100;
    std::uint32_t medium = (botCount * 30) / 100;
    std::uint32_t hard = botCount - easy - medium;
    for (std::uint32_t i = 0; i < easy; ++i)
        plan.botDifficulties.push_back(skyfire::domain::BotDifficulty::Easy);
    for (std::uint32_t i = 0; i < medium; ++i)
        plan.botDifficulties.push_back(skyfire::domain::BotDifficulty::Medium);
    for (std::uint32_t i = 0; i < hard; ++i)
        plan.botDifficulties.push_back(skyfire::domain::BotDifficulty::Hard);

    return plan;
}

void SpawnUseCase::apply(skyfire::domain::IWorld& world, const FillPlan& plan) {
    // Humans already exist; spawn bots at plane positions staggered.
    // Actual spawn positions are set by the world / drop plane logic.
    for (std::uint32_t i = 0; i < plan.botCount; ++i) {
        skyfire::domain::Vec3 dropPos{
            100.f + static_cast<float>(i) * 5.f,
            400.f,  // drop altitude AGL
            100.f + static_cast<float>(i) * 5.f
        };
        world.spawnBot(plan.botDifficulties[i % plan.botDifficulties.size()], dropPos);
    }
}

} // namespace skyfire::application
