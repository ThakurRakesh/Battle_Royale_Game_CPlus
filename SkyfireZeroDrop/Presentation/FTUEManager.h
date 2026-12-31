#pragma once
#ifndef SKYFIRE_PRESENTATION_FTUE_MANAGER_H
#define SKYFIRE_PRESENTATION_FTUE_MANAGER_H

#include <cstdint>
#include <string>
#include <vector>

namespace skyfire::presentation {

/// FTUE (First Time User Experience) per §9.6:
/// 1. Boot → privacy consent → 18+ age gate → graphics tier → sensitivity
/// 2. Tutorial match (bot-only, 5 min): move, aim, fire, loot, skill, storm, win 1v2 Easy
/// 3. Practice range unlocks
/// 4. First match: 45 Easy + 4 human-like Easy
/// 5. Second: 35 Easy + 14 Medium
/// 6. Third: standard matchmaking
/// Skip tutorial after 3 attempts; practice range unlock still required.
class FTUEManager {
public:
    enum class Phase {
        None,               // FTUE complete
        PrivacyConsent,     // GDPR/DPDP/CCPA - offline game, no data leaves device
        AgeGate,            // 18+ confirmation
        GraphicsTier,       // Auto-detect or manual: Low/Med/High/Ultra
        Sensitivity,        // Look/ADS sliders
        TutorialMatch,      // 5-min guided match vs 2 Easy bots
        PracticeRange,      // Unlocked after tutorial
        FirstMatch,         // 45 Easy + 4 human-like Easy
        SecondMatch,        // 35 Easy + 14 Medium
        StandardMatchmaking,// Normal bot mix
        Complete            // All done
    };

    struct State {
        Phase current = Phase::None;
        int tutorialAttempts = 0;
        bool privacyAccepted = false;
        bool ageConfirmed = false;
        int graphicsTier = 0;      // 0=Auto, 1=Low, 2=Med, 3=High, 4=Ultra
        float sensitivity = 0.5f;  // 0-1
        float adsSensitivity = 0.4f;
        bool tutorialComplete = false;
        bool practiceRangeUnlocked = false;
        int matchCount = 0;        // post-FTUE matches played
    };

    FTUEManager();
    ~FTUEManager();

    void load(const std::vector<std::uint8_t>& saveData);
    std::vector<std::uint8_t> save() const;

    void update(float dt);
    void draw(int screenW, int screenH);

    Phase currentPhase() const { return m_state.current; }
    bool isComplete() const { return m_state.current == Phase::Complete; }
    const State& state() const { return m_state; }

    // Callbacks from sub-screens
    void onPrivacyAccepted(bool accept);
    void onAgeConfirmed(bool confirm);
    void onGraphicsTierSelected(int tier);
    void onSensitivitySet(float sens, float adsSens);
    void onTutorialMatchComplete(bool won);
    void onMatchComplete(bool won);

private:
    void advancePhase();
    void drawPhase(int screenW, int screenH);

    State m_state;
    float m_animTime = 0.f;
};

} // namespace skyfire::presentation
#endif
