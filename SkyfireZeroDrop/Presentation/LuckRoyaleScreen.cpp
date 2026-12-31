#include "LuckRoyaleScreen.h"
#include <raylib.h>
#include <cmath>
#include <ctime>

namespace skyfire::presentation {

LuckRoyaleScreen::LuckRoyaleScreen() = default;
LuckRoyaleScreen::~LuckRoyaleScreen() = default;

void LuckRoyaleScreen::update(float dt) {
    if (m_state == State::Spinning) {
        m_spinTimer += dt;
        if (m_spinTimer >= 2.5f) {  // spin animation duration
            m_state = State::Result;
            m_spinTimer = 0.f;
            m_resultTimer = 3.f;

            // Simulate reward (pity counter for rare+)
            m_pityCounter++;
            const char* rewards[] = {
                "50 Credits", "100 Credits", "500 Credits",
                "20 Fragments", "50 Fragments", "100 Fragments",
                "Common Skin: Urban Camo", "Rare Skin: Neon Pulse", "Legendary Skin: Void Walker"
            };
            int idx;
            if (m_pityCounter >= 51) {
                idx = 7; // guaranteed rare
                m_pityCounter = 0;
            } else {
                // weighted: common 80%, rare 19.5%, legendary 0.5%
                int r = GetRandomValue(0, 999);
                if (r < 800) idx = GetRandomValue(0, 2);        // credits
                else if (r < 900) idx = GetRandomValue(3, 5);    // fragments
                else if (r < 995) idx = GetRandomValue(6, 7);    // common/rare skin
                else idx = 8;                                     // legendary
            }
            m_lastReward = rewards[idx];
        }
    } else if (m_state == State::Result) {
        m_resultTimer -= dt;
        if (m_resultTimer <= 0.f) m_state = State::Idle;
    }

    // Spin key (S) — only if available and idle
    if (m_state == State::Idle && m_spinAvailable && IsKeyPressed(KEY_S)) {
        m_state = State::Spinning;
        m_wantsSpin = true;
    }
}

void LuckRoyaleScreen::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    int pad = 40;
    int cx = screenW / 2;
    int cy = screenH / 2;

    DrawText("LUCK ROYALE — Free Daily Spin (UTC Reset)", pad, pad, 24, RAYWHITE);
    DrawText("No Crystal purchase path. Duplicate -> 50 fragments.",
             pad, pad + 30, 16, GRAY);

    // Pity counter
    DrawText(TextFormat("Pity: %d / 50 (guaranteed rare+ on 51)", m_pityCounter),
             pad, pad + 54, 16, Color{0xAA, 0xAA, 0xFF, 0xFF});

    // Spin wheel placeholder
    int wheelR = 150;
    DrawCircleLines(cx, cy, (float)wheelR, Color{0x66, 0x66, 0x66, 0xFF});
    for (int i = 0; i < 12; ++i) {
        float ang = (float)i * 3.14159f * 2.f / 12.f;
        int x1 = cx + (int)(std::cosf(ang) * (wheelR - 30));
        int y1 = cy + (int)(std::sinf(ang) * (wheelR - 30));
        int x2 = cx + (int)(std::cosf(ang) * wheelR);
        int y2 = cy + (int)(std::sinf(ang) * wheelR);
        DrawLine(x1, y1, x2, y2, Color{0x44, 0x44, 0x44, 0xFF});
    }

    // Spin animation
    if (m_state == State::Spinning) {
        float progress = m_spinTimer / 2.5f;
        int seg = (int)(progress * 24) % 12;
        float ang = (float)seg * 3.14159f * 2.f / 12.f - 3.14159f / 2.f;
        int x = cx + (int)(std::cosf(ang) * (wheelR - 15));
        int y = cy + (int)(std::sinf(ang) * (wheelR - 15));
        DrawCircle(x, y, 12, Color{0xFF, 0xDD, 0x00, 0xFF});
    }

    // Result display
    if (m_state == State::Result) {
        DrawRectangle(screenW / 2 - 200, cy - 40, 400, 80,
                      Color{0x00, 0x88, 0x44, 0xDD});
        int tw = MeasureText(m_lastReward.c_str(), 24);
        DrawText(m_lastReward.c_str(), screenW / 2 - tw / 2, cy - 20, 24, RAYWHITE);
    }

    // Controls
    if (m_state == State::Idle && m_spinAvailable) {
        DrawText("Press [S] to SPIN", screenW / 2 - 90, screenH - 80, 20,
                 Color{0x00, 0xFF, 0x88, 0xFF});
    } else if (!m_spinAvailable) {
        DrawText("Daily spin used. Resets at UTC midnight.", screenW / 2 - 150,
                 screenH - 80, 18, GRAY);
    }

    // Fragment shop hint
    DrawText("Duplicates -> 50 fragments -> Fragment Shop (Store tab 5)",
             pad, screenH - 110, 16, GRAY);
    DrawText("ESC: back", pad, screenH - 30, 16, GRAY);
}

} // namespace skyfire::presentation
