#include "BotLeaguesScreen.h"
#include <raylib.h>
#include <chrono>
#include <ctime>
#include <cmath>

namespace skyfire::presentation {

BotLeaguesScreen::BotLeaguesScreen() {
    // Season end: next UTC midnight + 30 days
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#if defined(_WIN32)
    gmtime_s(&tm, &t);
#else
    gmtime_r(&t, &tm);
#endif
    tm.tm_hour = 0; tm.tm_min = 0; tm.tm_sec = 0;
    tm.tm_mday += 30;
    // timegm is POSIX; on Windows use _mkgmtime
#if defined(_WIN32)
    std::time_t endTs = _mkgmtime(&tm);
#else
    std::time_t endTs = timegm(&tm);
#endif
    m_seasonEnd = std::chrono::system_clock::from_time_t(endTs);
}

BotLeaguesScreen::~BotLeaguesScreen() = default;

void BotLeaguesScreen::update(float dt) {
    m_animTime += dt;
    // Check soft lock (placeholder - real impl uses monotonic + UTC)
}

void BotLeaguesScreen::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    int pad = 40;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    DrawText("BOT LEAGUES — Offline Ladder", sx, sy, 28, RAYWHITE);
    sy += 38;

    // Countdown
    auto now = std::chrono::system_clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::seconds>(m_seasonEnd - now);
    int days = (int)diff.count() / 86400;
    int hours = ((int)diff.count() % 86400) / 3600;
    DrawText(TextFormat("Season reset: %dd %dh (UTC)", days, hours), sx, sy, 18,
             m_softLocked ? Color{0xFF, 0x88, 0x88, 0xFF} : Color{0xAA, 0xFF, 0xAA, 0xFF});
    sy += 30;

    if (m_softLocked) {
        DrawText("SOFT LOCKED — League progress paused.",
                 sx, sy, 18, Color{0xFF, 0x88, 0x88, 0xFF});
        DrawText("Your clock moved back >24h. Play offline or wait 24h to resume.",
                 sx, sy + 22, 16, GRAY);
        DrawText("[Settings > Bot Leagues > Reset league timer] to recover manually.",
                 sx, sy + 44, 16, GRAY);
        sy += 80;
    }

    // League cards
    const char* names[] = {"Rookie", "Veteran", "Elite", "Champion"};
    const char* descs[] = {
        "Easy bots. Lv 1+. Reward: 200 Credits + badge",
        "Easy + Medium. Lv 5+. Reward: 400 Credits + badge",
        "Medium bots. Lv 10+. Reward: 800 Credits + badge",
        "Medium + Hard. Lv 20+. Reward: 1500 Credits + badge"
    };
    int cardW = (sw - 36) / 4;
    for (int i = 0; i < 4; ++i) {
        int x = sx + i * (cardW + 12);
        bool current = (i == (int)m_playerLeague);
        Color bg = current ? Color{0x33, 0x55, 0x33, 0xFF} : Color{0x22, 0x22, 0x22, 0xDD};
        Color border = current ? Color{0x88, 0xFF, 0x88, 0xFF} : Color{0x44, 0x44, 0x44, 0xFF};

        DrawRectangle(x, sy, cardW, 140, bg);
        DrawRectangleLines(x, sy, cardW, 140, border);

        DrawText(names[i], x + 12, sy + 12, 20, RAYWHITE);
        DrawText(descs[i], x + 12, sy + 40, 14, LIGHTGRAY);

        if (current) {
            DrawText("CURRENT", x + 12, sy + 100, 14, Color{0x88, 0xFF, 0x88, 0xFF});
        }
    }
    sy += 160;

    DrawText("Milestone payouts bypass daily Credit cap. Match earnings respect 800/day cap.",
             sx, sy, 14, GRAY);
    sy += 20;
    DrawText("Leagues use UTC + monotonic clock. Tamper >24h back -> Soft Lock.",
             sx, sy, 14, GRAY);

    DrawText("ESC: back", pad, sh - 30, 16, GRAY);
}

} // namespace skyfire::presentation
