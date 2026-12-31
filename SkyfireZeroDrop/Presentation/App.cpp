#include "App.h"
#include "Application/SpawnUseCase.h"
#include "Presentation/Input.h"
#include "Presentation/HUD.h"
#include "Presentation/Lobby.h"
#include "Presentation/LanNetworkBridge.h"
#include <raylib.h>
#include <algorithm>
#include <cstdio>
#include <cmath>

namespace skyfire::presentation {

namespace {
// Safe area inset (desktop equivalent of Screen.safeArea).
constexpr int kSafeAreaPad = 24;
} // namespace

App::App() = default;
App::~App() { shutdown(); }

bool App::init() {
    // ---- Composition root (no globals) ----
    m_pqc = std::make_shared<skyfire::infrastructure::PqcProvider>();
    m_skillSys = std::make_shared<skyfire::domain::GameSkillSystem>();
    m_weaponSys = std::make_shared<skyfire::domain::WeaponSystem>();

    struct NullAudio : skyfire::domain::IAudioMixerCore {
        void playEvent(std::uint32_t, skyfire::domain::Vec3, float) override {}
        void Tick(float) override {}
        void setListener(skyfire::domain::Vec3, skyfire::domain::Vec3) override {}
    };
    m_audio = std::make_shared<NullAudio>();

    m_world = std::make_unique<skyfire::domain::SkyfireWorld>(
        0x12345678u, m_skillSys, m_weaponSys, m_audio);
    m_world->setMatchMode(skyfire::domain::MatchMode::Solo);

    // LAN bridge
    m_udp = std::make_unique<skyfire::infrastructure::LanUdpTransport>();
    (void)m_udp->bind(9999);  // non-fatal offline
    m_lanBridge = std::make_shared<LanNetworkBridge>();
    m_lobby = std::make_unique<Lobby>(m_lanBridge);
    m_hud = std::make_unique<HUD>();

    // FTUE
    m_ftue = std::make_unique<FTUEManager>();

    // Telemetry
    m_telemetry = std::make_unique<skyfire::infrastructure::Telemetry>();
    m_telemetry->init("logs/telemetry");

    // Window
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(m_winWidth, m_winHeight, "Skyfire: Zerodrop (C++ Desktop)");
    SetTargetFPS(120);

    // Adaptive render scale state
    m_renderScale = 1.0f;
    m_targetFPS = 120.f;

    // Spawn local player + 49 bots (offline solo)
    auto plan = skyfire::application::SpawnUseCase::computeFillPlan(
        skyfire::domain::MatchMode::Solo, 1);
    for (std::uint32_t i = 0; i < plan.botCount; ++i) {
        skyfire::domain::Vec3 dropPos{
            100.f + (float)i * 4.f, 400.f, 100.f + (float)i * 4.f
        };
        m_world->spawnBot(plan.botDifficulties[i % plan.botDifficulties.size()], dropPos);
    }
    m_world->spawnBot(skyfire::domain::BotDifficulty::Easy,
                      skyfire::domain::Vec3{0.f, 400.f, 0.f});

    // Load FTUE state from save (placeholder - real impl loads from SaveSystem)
    std::vector<std::uint8_t> emptySave;
    m_ftue->load(emptySave);

    m_state = State::Home;
    m_running = true;
    return true;
}

int App::run() {
    while (!WindowShouldClose() && m_running) {
        float frameTime = GetFrameTime();
        if (frameTime > 0.25f) frameTime = 0.25f;

        // ---- Adaptive render scale (§2.8, §10.2) ----
        float frameMs = frameTime * 1000.f;
        if (frameMs > 18.f && m_renderScale > 0.5f)
            m_renderScale = std::max(0.5f, m_renderScale - 0.05f);
        else if (frameMs < 1000.f / m_targetFPS && m_renderScale < 1.0f)
            m_renderScale = std::min(1.0f, m_renderScale + 0.02f);

        // ---- Begin scaled frame ----
        static RenderTexture2D target = {0};
        if (target.id == 0) target = LoadRenderTexture(m_winWidth, m_winHeight);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (m_renderScale < 0.999f) {
            BeginTextureMode(target);
            ClearBackground(RAYWHITE);
        }

        // ---- FTUE handling ----
        if (!m_ftueComplete) {
            m_ftue->update(frameTime);
            m_ftue->draw(m_winWidth, m_winHeight);

            // Check if FTUE completed
            if (m_ftue->isComplete()) {
                m_ftueComplete = true;
                m_state = State::Home;
                // Save FTUE completion
                auto ftueSave = m_ftue->save();
                // Would persist via SaveSystem in real impl
            }
        } else {
            // ---- Fixed-tick simulation (match state only) ----
            if (m_state == State::Match) {
                m_accumulator += frameTime;
                int ticks = 0;
                while (m_accumulator >= kFixedDt && ticks < 5) {
                    processInput(kFixedDt);
                    m_world->Tick(kFixedDt);
                    m_accumulator -= kFixedDt;
                    ++ticks;
                }
                updateHud();
            }

            // ---- Render ----
            if (m_state == State::Home) {
                m_lobby->update(frameTime);
                m_lobby->draw(m_winWidth, m_winHeight);
                handleLobbyRequests();
            } else if (m_state == State::Match) {
                DrawGrid(40, 10.f);
                m_hud->draw(kFixedDt, m_winWidth, m_winHeight);
            }
        }

        if (m_renderScale < 0.999f) {
            EndTextureMode();
            DrawTexturePro(target.texture,
                           {0, 0, (float)target.texture.width,
                            (float)-target.texture.height},
                           {0, 0, (float)m_winWidth, (float)m_winHeight},
                           {0, 0}, 0.f, WHITE);
        }

        // Debug overlay
        DrawText(TextFormat("Scale: %.0f%%  FPS: %d  Tick: 60Hz fixed",
                            m_renderScale * 100.f, GetFPS()),
                 10, 10, 16, DARKGRAY);

        EndDrawing();

        // LAN pump + Telemetry flush
        m_lanBridge->update(frameTime);
    }
    return 0;
}

void App::processInput(float dt) {
    Input input;
    InputState s = input.read();

    // Camera feel: banking/tilt on strafe (presentation only, disabled if
    // motion sensitivity on — not implemented yet).
    // (No Core writes here; presentation only.)

    m_world->setPlayerInput(
        1,
        s.moveX, s.moveY,
        s.lookX, s.lookY,
        s.fire, s.ads, s.reload,
        s.jump, s.crouch, s.prone,
        s.parachute, s.vehicleInteract,
        s.activeSkill);
    (void)dt;
}

void App::updateHud() {
    // Query world for HUD data (actor id 1 = local player).
    auto stats = m_world->actorStats(1);
    auto pos = m_world->actorPosition(1);
    auto st = m_world->stormState();

    m_hud->setStats(stats.hp, stats.shield, m_weaponSys->ammoCurrent(1),
                    m_weaponSys->ammoReserve(1));
    m_hud->setStance(m_world->actorStance(1));
    m_hud->setActiveSkill((std::uint32_t)skyfire::domain::ActiveSkill::DeployBarrier,
                          m_skillSys->activeCooldownRemaining(1));
    m_hud->setPassiveSkills((std::uint32_t)skyfire::domain::PassiveSkill::ArmorMaster,
                            (std::uint32_t)skyfire::domain::PassiveSkill::QuickDraw);
    m_hud->setStorm(st.phaseTimer, st.radius);
    m_hud->setAwarenessThreat(false, 0.f);

    // Kill feed placeholder
    static float kfTimer = 0.f;
    kfTimer += kFixedDt;
    if (kfTimer > 7.f) {
        m_hud->setKillFeed("Kestrel", "Ivory", "AR");
        kfTimer = 0.f;
    }
}

void App::handleLobbyRequests() {
    if (m_lobby->wantsOfflinePlay()) {
        m_state = State::Match;
        m_lobby->resetRequests();
    }
    if (m_lobby->wantsHostLan()) {
        m_lanBridge->startHost(9999, 9998);
        m_lobby->resetRequests();
    }
    if (m_lobby->wantsJoinLan()) {
        // handled by lobby connectTo already
        m_lobby->resetRequests();
    }

    // ESC from sub-screens -> Home
    if (m_state == State::Home && IsKeyPressed(KEY_ESCAPE)) {
        // If in a sub-screen, go back to Home
        // (Lobby handles its own screen state internally)
    }
}

void App::shutdown() {
    if (m_lanBridge) m_lanBridge->stop();
    if (m_telemetry) m_telemetry->shutdown();
    if (IsWindowReady()) CloseWindow();
    m_running = false;
}

} // namespace skyfire::presentation
