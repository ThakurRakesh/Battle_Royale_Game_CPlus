#include "Lobby.h"
#include <raylib.h>
#include <algorithm>

namespace skyfire::presentation {

bool isMouseInRect(int x, int y, int w, int h) {
    Vector2 m = GetMousePosition();
    return m.x >= x && m.x <= x + w && m.y >= y && m.y <= y + h;
}

bool wasClicked(int x, int y, int w, int h, bool enabled) {
    return enabled && isMouseInRect(x, y, w, h) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

Lobby::Lobby(std::shared_ptr<LanNetworkBridge> lanBridge)
    : m_lanBridge(std::move(lanBridge)) {
    m_loadout = std::make_unique<LoadoutScreen>();
    m_store = std::make_unique<StoreScreen>();
    m_luckRoyale = std::make_unique<LuckRoyaleScreen>();
    m_appearance = std::make_unique<AppearanceScreen>();
    m_settings = std::make_unique<SettingsScreen>();
    m_botLeagues = std::make_unique<BotLeaguesScreen>();
}

Lobby::~Lobby() = default;

void Lobby::resetRequests() {
    m_startOffline = false;
    m_startHost = false;
    m_startJoin = false;
}

void Lobby::update(float dt) {
    m_animTime += dt;
    if (m_current == Screen::LanBrowser && m_lanBridge)
        m_lanBridge->update(dt);

    // Update active sub-screen
    switch (m_current) {
        case Screen::Loadout: m_loadout->update(dt); break;
        case Screen::Store: m_store->update(dt); break;
        case Screen::LuckRoyale:
            m_luckRoyale->update(dt);
            if (m_luckRoyale->wantsSpin()) m_luckRoyale->clearSpinRequest();
            break;
        case Screen::Appearance: m_appearance->update(dt); break;
        case Screen::Settings: m_settings->update(dt); break;
        case Screen::BotLeagues: m_botLeagues->update(dt); break;
        default: break;
    }
}

void Lobby::drawButton(int x, int y, int w, int h, const char* label,
                       bool highlighted, bool enabled) {
    Color bg = enabled
        ? (highlighted ? Color{0x44, 0x66, 0xAA, 0xFF} : Color{0x33, 0x33, 0x33, 0xDD})
        : Color{0x22, 0x22, 0x22, 0x88};
    Color fg = enabled ? RAYWHITE : GRAY;
    DrawRectangle(x, y, w, h, bg);
    DrawRectangleLines(x, y, w, h, enabled ? WHITE : Color{0x55, 0x55, 0x55, 0xFF});
    int tw = MeasureText(label, 20);
    DrawText(label, x + (w - tw) / 2, y + (h - 20) / 2, 20, fg);
}

void Lobby::drawHome(int screenW, int screenH) {
    int pad = 40;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    DrawText("SKYFIRE: ZERODROP", sx, sy, 34, RAYWHITE);
    DrawText("v1.0 — Offline-First Battle Royale", sx, sy + 40, 18, GRAY);
    sy += 90;

    DrawText("Credits: 0   |   Crystals: 0   |   Fragments: 0", sx, sy, 18, LIGHTGRAY);
    sy += 34;
    DrawText("Mode: Solo   |   Map: Launch (1.5 km)", sx, sy, 18, LIGHTGRAY);
    sy += 34;

    // Center showcase
    int showX = sx + sw / 2 - 200;
    int showY = sy;
    DrawRectangle(showX, showY, 400, 300, Color{0x22, 0x22, 0x22, 0xFF});
    DrawRectangleLines(showX, showY, 400, 300, Color{0x66, 0x66, 0x66, 0xFF});
    DrawText("3D Character Showcase", showX + 100, showY + 140, 20, GRAY);
    DrawText("(2K v1 — Ultra/High 60 Hz, Med 30 Hz, Low 30 Hz)",
             showX + 40, showY + 170, 14, DARKGRAY);

    // Right rail: Bot Leagues card
    int leagueX = sx + sw - 260;
    int leagueY = sy;
    DrawRectangle(leagueX, leagueY, 240, 200, Color{0x2a, 0x2a, 0x2a, 0xFF});
    DrawRectangleLines(leagueX, leagueY, 240, 200, Color{0x55, 0x55, 0x55, 0xFF});
    DrawText("BOT LEAGUES", leagueX + 12, leagueY + 12, 18, RAYWHITE);
    DrawText("Rookie · Veteran · Elite · Champion", leagueX + 12, leagueY + 38, 14, LIGHTGRAY);
    DrawText("30-day UTC reset", leagueX + 12, leagueY + 56, 14, GRAY);
    DrawText("Soft Lock: OFF", leagueX + 12, leagueY + 74, 14, GRAY);

    sy += 320;

    // Bottom-right: PLAY
    int btnW = 240, btnH = 64;
    int playX = sx + sw - btnW - 20;
    int playY = sy;

    drawButton(sx, playY, 170, 40, "Mode: Solo", false);
    drawButton(sx + 180, playY, 170, 40, "Map: Launch", false);

    bool playHover = isMouseInRect(playX, playY, btnW, btnH);
    drawButton(playX, playY, btnW, btnH, "PLAY", playHover);
    if (wasClicked(playX, playY, btnW, btnH, true)) m_startOffline = true;
    DrawText("Offline: 1 + 49 bots <= 8s", playX, playY + btnH + 6, 14, GRAY);

    // LAN Party
    int lanY = playY + btnH + 40;
    bool lanHover = isMouseInRect(playX, lanY, btnW, btnH);
    drawButton(playX, lanY, btnW, btnH, "LAN Party", lanHover);
    if (wasClicked(playX, lanY, btnW, btnH, true)) {
        m_current = Screen::LanBrowser;
    }

    // Left rail
    int railX = sx;
    int railY = playY;
    struct MenuItem { const char* label; Screen target; };
    MenuItem items[] = {
        {"Loadout", Screen::Loadout},
        {"Store (Diamond Shop)", Screen::Store},
        {"Luck Royale (Free Spin)", Screen::LuckRoyale},
        {"Appearance", Screen::Appearance},
        {"Bot Leagues", Screen::BotLeagues},
        {"Settings", Screen::Settings},
    };
    for (auto& it : items) {
        bool h = isMouseInRect(railX, railY, 220, 36);
        drawButton(railX, railY, 220, 36, it.label, h);
        if (wasClicked(railX, railY, 220, 36, true)) m_current = it.target;
        railY += 44;
    }

    DrawText("v1: Friends / Guild / Chat hidden (coming v2)", sx, sh - 30, 14, DARKGRAY);
}

void Lobby::drawLanBrowser(int screenW, int screenH) {
    int pad = 40;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    DrawText("LAN PARTY", sx, sy, 28, RAYWHITE);
    sy += 40;

    int btnW = 160, btnH = 40;
    bool hostHover = isMouseInRect(sx, sy, btnW, btnH);
    drawButton(sx, sy, btnW, btnH, "Host", hostHover);
    if (wasClicked(sx, sy, btnW, btnH, true)) {
        if (m_lanBridge) m_lanBridge->startHost(9999, 9998);
        m_startHost = true;
    }
    bool refHover = isMouseInRect(sx + btnW + 12, sy, btnW, btnH);
    drawButton(sx + btnW + 12, sy, btnW, btnH, "Refresh", refHover);
    sy += btnH + 14;

    if (m_lanBridge && m_lanBridge->isHost()) {
        DrawText("Hosting on UDP 9999 + TCP 9998 (PQC handshake)", sx, sy, 16, LIGHTGRAY);
        sy += 24;
    }

    DrawText("Discovered hosts:", sx, sy, 16, GRAY);
    sy += 24;

    auto hosts = m_lanBridge ? m_lanBridge->browseHosts() : std::vector<LanHost>{};
    if (hosts.empty()) {
        DrawText("No LAN rooms found. Tap PLAY to fight bots.", sx, sy, 16, GRAY);
        sy += 24;
        DrawText("Host / Refresh above.", sx, sy, 14, DARKGRAY);
    } else {
        for (std::size_t i = 0; i < hosts.size(); ++i) {
            const auto& h = hosts[i];
            int rowY = sy + (int)i * 30;
            bool sel = (m_selectedHost == i);
            bool hov = isMouseInRect(sx, rowY - 4, sw - 40, 26);
            Color bg = sel ? Color{0x44, 0x66, 0xAA, 0xFF}
                          : (hov ? Color{0x44, 0x44, 0x44, 0xCC} : Color{0x22, 0x22, 0x22, 0xCC});
            DrawRectangle(sx, rowY, sw - 40, 26, bg);
            DrawText(TextFormat("%s  (%d/%d)", h.callsign.c_str(),
                                h.playerCount, h.maxPlayers),
                     sx + 8, rowY + 4, 16, RAYWHITE);
            DrawText(TextFormat("tcp:%d", h.tcpPort),
                     sx + sw - 120, rowY + 4, 14, LIGHTGRAY);
            if (hov && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                m_selectedHost = i;
            }
        }
    }

    sy = sh - 80;
    bool joinEnabled = !hosts.empty() && m_selectedHost < hosts.size();
    bool joinHover = isMouseInRect(sx, sy, btnW, btnH);
    drawButton(sx, sy, btnW, btnH, "Join", joinHover, joinEnabled);
    if (wasClicked(sx, sy, btnW, btnH, joinEnabled)) {
        if (m_lanBridge && m_selectedHost < hosts.size())
            m_startJoin = m_lanBridge->connectTo(hosts[m_selectedHost]);
    }
    bool backHover = isMouseInRect(sx + btnW + 12, sy, btnW, btnH);
    drawButton(sx + btnW + 12, sy, btnW, btnH, "Back", backHover);
    if (wasClicked(sx + btnW + 12, sy, btnW, btnH, true)) m_current = Screen::Home;
}

void Lobby::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    switch (m_current) {
        case Screen::Home: drawHome(screenW, screenH); break;
        case Screen::LanBrowser: drawLanBrowser(screenW, screenH); break;
        case Screen::Loadout: m_loadout->draw(screenW, screenH); break;
        case Screen::Store: m_store->draw(screenW, screenH); break;
        case Screen::LuckRoyale: m_luckRoyale->draw(screenW, screenH); break;
        case Screen::Appearance: m_appearance->draw(screenW, screenH); break;
        case Screen::Settings: m_settings->draw(screenW, screenH); break;
        case Screen::BotLeagues: m_botLeagues->draw(screenW, screenH); break;
    }
}

} // namespace skyfire::presentation
