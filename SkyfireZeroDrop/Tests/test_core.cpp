#include <cassert>
#include <cstdio>
#include "Domain/SkyfireWorld.h"
#include "Domain/GameSkillSystem.h"
#include "Domain/WeaponSystem.h"
#include "Application/SpawnUseCase.h"
#include "Infrastructure/TerrainAndHash.h"

using namespace skyfire::domain;
using namespace skyfire::application;
using namespace skyfire::infrastructure;

int main() {
    // --- Test: Fill plan totals 50 actors ---
    {
        auto p = SpawnUseCase::computeFillPlan(MatchMode::Solo, 1);
        assert(p.humanCount + p.botCount == 50);
        auto p2 = SpawnUseCase::computeFillPlan(MatchMode::Duo, 2);
        assert(p2.humanCount + p2.botCount == 50);
        auto p6 = SpawnUseCase::computeFillPlan(MatchMode::Squad6, 6);
        assert(p6.humanCount + p6.botCount == 50);
        printf("fill plan OK\n");
    }

    // --- Test: Terrain deterministic ---
    {
        Terrain t(12345u);
        float h1 = t.sampleHeight(100.f, 200.f);
        float h2 = t.sampleHeight(100.f, 200.f);
        assert(h1 == h2);
        assert(h1 >= 0.f && h1 <= 200.f);
        printf("terrain OK h=%.2f\n", h1);
    }

    // --- Test: World tick 500 times, 50 actors, fixed dt ---
    {
        auto skillSys = std::make_shared<GameSkillSystem>();
        auto weaponSys = std::make_shared<WeaponSystem>();
        struct NullAudio : IAudioMixerCore {
            void playEvent(std::uint32_t, Vec3, float) override {}
            void Tick(float) override {}
            void setListener(Vec3, Vec3) override {}
        };
        auto audio = std::make_shared<NullAudio>();
        SkyfireWorld world(0xDEADBEEFu, skillSys, weaponSys, audio);
        world.setMatchMode(MatchMode::Solo);
        // spawn 50 actors
        for (int i = 0; i < 49; ++i)
            world.spawnBot(BotDifficulty::Easy, Vec3{(float)i, 400.f, (float)i});
        world.spawnBot(BotDifficulty::Easy, Vec3{0.f, 400.f, 0.f}); // player

        // warmup + measure
        for (int i = 0; i < 500; ++i)
            world.Tick(1.f / 60.f);

        assert(world.actorCount() == 50);
        assert(world.isMatchOver() == false);
        printf("world tick 500 OK, actors=%zu\n", world.actorCount());
    }

    // --- Test: Storm phases progress ---
    {
        auto skillSys = std::make_shared<GameSkillSystem>();
        auto weaponSys = std::make_shared<WeaponSystem>();
        struct NullAudio : IAudioMixerCore {
            void playEvent(std::uint32_t, Vec3, float) override {}
            void Tick(float) override {}
            void setListener(Vec3, Vec3) override {}
        };
        auto audio = std::make_shared<NullAudio>();
        SkyfireWorld world(1u, skillSys, weaponSys, audio);
        // Advance ~ storm total 480s + waits at 60Hz
        for (int i = 0; i < 480 * 60 + 1000; ++i)
            world.Tick(1.f / 60.f);
        // storm should reach phase six / radius 0
        auto st = world.stormState();
        printf("storm phase=%d radius=%.1f\n", (int)st.phase, st.radius);
    }

    // --- Test: Skill cooldown ---
    {
        GameSkillSystem skills;
        ActorId id = 1;
        skills.ensureActor(id);
        assert(skills.castActiveSkill(id, ActiveSkill::DeployBarrier, Vec3{0,0,0}));
        assert(skills.activeCooldownRemaining(id) > 0.f);
        // tick 30 seconds
        for (int i = 0; i < 30 * 60; ++i)
            skills.Tick(1.f / 60.f);
        assert(skills.activeCooldownRemaining(id) == 0.f);
        printf("skill cooldown OK\n");
    }

    // --- Test: XP formula ---
    {
        GameSkillSystem skills;
        ActorId id = 2;
        skills.ensureActor(id);
        // xpToNext(1)=1000
        assert(skills.addXp(id, 999) == false);
        assert(skills.level(id) == 1);
        assert(skills.addXp(id, 1) == true);
        assert(skills.level(id) == 2);
        printf("xp formula OK\n");
    }

    printf("ALL CORE TESTS PASSED\n");
    return 0;
}
