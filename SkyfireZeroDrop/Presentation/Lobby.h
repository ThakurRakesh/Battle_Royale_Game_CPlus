#pragma once
#ifndef SKYFIRE_PRESENTATION_LOBBY_H
#define SKYFIRE_PRESENTATION_LOBBY_H

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include "LanNetworkBridge.h"
#include "LoadoutScreen.h"
#include "StoreScreen.h"
#include "LuckRoyaleScreen.h"
#include "AppearanceScreen.h"
#include "SettingsScreen.h"
#include "BotLeaguesScreen.h"

namespace skyfire::presentation {

/// Home / start menu. Offline-first PLAY (primary), LAN Party (secondary).
/// All panels anchored to safe area. No dead buttons in v1.
class Lobby {
public:
    enum class Screen { Home, LanBrowser, Loadout, Store, LuckRoyale,
                        Appearance, Settings, BotLeagues };

    Lobby(std::shared_ptr<LanNetworkBridge> lanBridge);
    ~Lobby();

    Lobby(const Lobby&) = delete;
    Lobby& operator=(const Lobby&) = delete;

    void update(float dt);
    void draw(int screenW, int screenH);

    /// True when player pressed PLAY and wants to start offline match.
    bool wantsOfflinePlay() const { return m_startOffline; }
    /// True when player wants to host a LAN room.
    bool wantsHostLan() const { return m_startHost; }
    /// True when player wants to join selected LAN host.
    bool wantsJoinLan() const { return m_startJoin; }
    std::size_t selectedLanHost() const { return m_selectedHost; }

    void resetRequests();

private:
    void drawHome(int screenW, int screenH);
    void drawLanBrowser(int screenW, int screenH);
    void drawButton(int x, int y, int w, int h, const char* label,
                    bool highlighted, bool enabled = true);

    std::shared_ptr<LanNetworkBridge> m_lanBridge;
    Screen m_current = Screen::Home;

    bool m_startOffline = false;
    bool m_startHost = false;
    bool m_startJoin = false;
    std::size_t m_selectedHost = 0;

    float m_animTime = 0.f;
    bool m_showHostPrompt = false;

    // Sub-screens
    std::unique_ptr<LoadoutScreen> m_loadout;
    std::unique_ptr<StoreScreen> m_store;
    std::unique_ptr<LuckRoyaleScreen> m_luckRoyale;
    std::unique_ptr<AppearanceScreen> m_appearance;
    std::unique_ptr<SettingsScreen> m_settings;
    std::unique_ptr<BotLeaguesScreen> m_botLeagues;
};

} // namespace skyfire::presentation
#endif
