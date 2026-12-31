#include "StoreScreen.h"
#include <raylib.h>

namespace skyfire::presentation {

StoreScreen::StoreScreen() = default;
StoreScreen::~StoreScreen() = default;

void StoreScreen::update(float dt) {
    m_animTime += dt;
    // Tab switching via keys 1-6
    if (IsKeyPressed(KEY_ONE)) m_tab = Tab::Featured;
    if (IsKeyPressed(KEY_TWO)) m_tab = Tab::Bundles;
    if (IsKeyPressed(KEY_THREE)) m_tab = Tab::Season;
    if (IsKeyPressed(KEY_FOUR)) m_tab = Tab::Credits;
    if (IsKeyPressed(KEY_FIVE)) m_tab = Tab::Fragments;
    if (IsKeyPressed(KEY_SIX)) m_tab = Tab::DailyDeals;
}

void StoreScreen::drawTabBar(int screenW, int screenH) {
    int pad = 40;
    int y = pad + 50;
    int tabW = 140, tabH = 36;
    int startX = pad;

    const char* labels[] = {"Featured", "Bundles", "Season 1", "Credits", "Fragments", "Daily Deals"};
    for (int i = 0; i < 6; ++i) {
        bool sel = (m_tab == (Tab)i);
        int x = startX + i * (tabW + 8);
        Color bg = sel ? Color{0x44, 0x66, 0xAA, 0xFF} : Color{0x22, 0x22, 0x22, 0xDD};
        DrawRectangle(x, y, tabW, tabH, bg);
        DrawRectangleLines(x, y, tabW, tabH, sel ? Color{0x88, 0xAA, 0xFF, 0xFF} : Color{0x44, 0x44, 0x44, 0xFF});
        int tw = MeasureText(labels[i], 16);
        DrawText(labels[i], x + (tabW - tw) / 2, y + 10, 16, sel ? RAYWHITE : LIGHTGRAY);
    }
}

void StoreScreen::drawTabContent(int screenW, int screenH) {
    int pad = 40;
    int y = pad + 100;
    int x = pad;
    int sw = screenW - pad * 2;

    DrawText("Store unavailable — check connection.", x, y, 20, Color{0xFF, 0x88, 0x88, 0xFF});
    y += 30;
    DrawText("Retry button would go here.", x, y, 16, GRAY);
}

void StoreScreen::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    int pad = 40;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    // Currency display
    DrawText("DIAMOND SHOP — Direct Purchase Only", sx, sy, 28, RAYWHITE);
    sy += 30;
    DrawText("Crystals: 0   |   Credits: 0 (800/day cap)   |   Fragments: 0",
             sx, sy, 18, LIGHTGRAY);
    sy += 30;

    drawTabBar(screenW, screenH);
    drawTabContent(screenW, screenH);

    // Bottom hint
    DrawText("1-6: tabs  |  ESC: back", pad, sh - 30, 16, GRAY);
}

} // namespace skyfire::presentation
