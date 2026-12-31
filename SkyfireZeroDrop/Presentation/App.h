#pragma once
#ifndef SKYFIRE_PRESENTATION_APP_H
#define SKYFIRE_PRESENTATION_APP_H

#include <memory>
#include <cstdint>
#include "Domain/IWorld.h"
#include "Domain/SkyfireWorld.h"
#include "Domain/GameSkillSystem.h"
#include "Domain/WeaponSystem.h"
#include "Domain/IAudioMixerCore.h"
#include "Infrastructure/Crypto/PqcProvider.h"
#include "Infrastructure/Network/LanUdpTransport.h"
#include "Infrastructure/Telemetry/Telemetry.h"
#include "Presentation/Lobby.h"
#include "Presentation/HUD.h"
#include "Presentation/LanNetworkBridge.h"
#include "Presentation/FTUEManager.h"

namespace skyfire::presentation {

/// Bootstrap / composition root. Owns the world + systems + render loop.
/// Depends on Application/Domain/Infrastructure only.
class App {
public:
    enum class State { Home, Match };

    App();
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    /// Initialize (window, systems, load save). Returns false on hard failure.
    bool init();

    /// Run the desktop loop. Returns exit code.
    int run();

    void shutdown();

private:
    void processInput(float dt);
    void updateHud();
    void handleLobbyRequests();

    std::unique_ptr<skyfire::domain::SkyfireWorld> m_world;
    std::shared_ptr<skyfire::domain::GameSkillSystem> m_skillSys;
    std::shared_ptr<skyfire::domain::WeaponSystem> m_weaponSys;
    std::shared_ptr<skyfire::domain::IAudioMixerCore> m_audio;

    std::shared_ptr<skyfire::infrastructure::PqcProvider> m_pqc;
    std::unique_ptr<skyfire::infrastructure::LanUdpTransport> m_udp;
    std::shared_ptr<LanNetworkBridge> m_lanBridge;

    std::unique_ptr<Lobby> m_lobby;
    std::unique_ptr<HUD> m_hud;

    State m_state = State::Home;
    bool m_running = false;
    int m_winWidth = 1280;
    int m_winHeight = 720;

    // Fixed-tick accumulator (dt always 1/60f)
    float m_accumulator = 0.f;
    static constexpr float kFixedDt = 1.f / 60.f;

    // Adaptive render scale (§2.8)
    float m_renderScale = 1.0f;
    float m_targetFPS = 120.f;

    // FTUE
    std::unique_ptr<FTUEManager> m_ftue;
    bool m_ftueComplete = false;

    // Telemetry
    std::unique_ptr<skyfire::infrastructure::Telemetry> m_telemetry;
};

} // namespace skyfire::presentation
#endif
