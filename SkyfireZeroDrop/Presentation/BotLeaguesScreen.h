#pragma once
#ifndef SKYFIRE_PRESENTATION_BOT_LEAGUES_SCREEN_H
#define SKYFIRE_PRESENTATION_BOT_LEAGUES_SCREEN_H

#include <cstdint>
#include <string>
#include <chrono>

namespace skyfire::presentation {

/// Bot Leagues — offline ladder, 4 tiers, 30-day UTC reset.
/// Clock integrity: monotonic + UTC tamper detection (Soft Lock).
class BotLeaguesScreen {
public:
    enum class League { Rookie, Veteran, Elite, Champion };

    BotLeaguesScreen();
    ~BotLeaguesScreen();

    void update(float dt);
    void draw(int screenW, int screenH);

private:
    League m_playerLeague = League::Rookie;
    bool m_softLocked = false;
    std::chrono::system_clock::time_point m_seasonEnd;
    float m_animTime = 0.f;
};

} // namespace skyfire::presentation
#endif
