#pragma once
#ifndef SKYFIRE_PRESENTATION_LUCK_ROYALE_SCREEN_H
#define SKYFIRE_PRESENTATION_LUCK_ROYALE_SCREEN_H

#include <cstdint>
#include <string>
#include <vector>

namespace skyfire::presentation {

/// Luck Royale — free daily spin (UTC reset), no Crystal purchase path.
/// Pity: 50 non-rare spins -> guaranteed rare on 51. Duplicate -> 50 fragments.
class LuckRoyaleScreen {
public:
    enum class State { Idle, Spinning, Result };

    LuckRoyaleScreen();
    ~LuckRoyaleScreen();

    void update(float dt);
    void draw(int screenW, int screenH);

    bool wantsSpin() const { return m_wantsSpin; }
    void clearSpinRequest() { m_wantsSpin = false; }
    State state() const { return m_state; }

private:
    State m_state = State::Idle;
    bool m_wantsSpin = false;
    float m_spinTimer = 0.f;
    float m_resultTimer = 0.f;
    std::string m_lastReward;
    int m_pityCounter = 0;
    bool m_spinAvailable = true;  // daily UTC check
};

} // namespace skyfire::presentation
#endif
