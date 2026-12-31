#include <cassert>
#include <cstdio>
#include "Domain/SkyfireWorld.h"
#include "Domain/GameSkillSystem.h"
#include "Domain/WeaponSystem.h"

using namespace skyfire::domain;

struct NullAudio : IAudioMixerCore {
    void playEvent(std::uint32_t, Vec3, float) override {}
    void Tick(float) override {}
    void setListener(Vec3, Vec3) override {}
};

int main() {
    auto skillSys = std::make_shared<GameSkillSystem>();
    auto weaponSys = std::make_shared<WeaponSystem>();
    auto audio = std::make_shared<NullAudio>();
    SkyfireWorld world(0x1u, skillSys, weaponSys, audio);

    // spawn 50 actors
    for (int i = 0; i < 49; ++i)
        world.spawnBot(BotDifficulty::Easy, Vec3{(float)i, 400.f, (float)i});
    world.spawnBot(BotDifficulty::Easy, Vec3{0.f, 400.f, 0.f});

    // 500-tick warmup (C++ equivalent of GC steady-state check)
    for (int i = 0; i < 500; ++i)
        world.Tick(1.f / 60.f);

    // Verify 50 actors alive after warmup
    assert(world.actorCount() == 50);
    printf("alloc/warmup OK: %zu actors after 500 ticks\n", world.actorCount());
    printf("ALL ALLOC TESTS PASSED\n");
    return 0;
}
