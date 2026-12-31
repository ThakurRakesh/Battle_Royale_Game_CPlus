#include "FTUEManager.h"
#include <raylib.h>
#include <algorithm>

namespace skyfire::presentation {

FTUEManager::FTUEManager() = default;
FTUEManager::~FTUEManager() = default;

void FTUEManager::load(const std::vector<std::uint8_t>& saveData) {
    // Parse FTUE state from save blob (JSON would be real impl)
    // For now: if save exists and has data, assume FTUE complete
    if (!saveData.empty()) {
        // Simplified: check for a marker
        m_state.current = Phase::Complete;
    } else {
        m_state.current = Phase::PrivacyConsent;
    }
}

std::vector<std::uint8_t> FTUEManager::save() const {
    // Serialize state to blob (simplified - real impl uses JSON)
    std::vector<std::uint8_t> data;
    // Just mark as complete
    data.push_back(m_state.current == Phase::Complete ? 1 : 0);
    return data;
}

void FTUEManager::update(float dt) {
    m_animTime += dt;
    // Auto-advance for demo phases
    if (m_state.current == Phase::PrivacyConsent && IsKeyPressed(KEY_ENTER)) {
        onPrivacyAccepted(true);
    }
    if (m_state.current == Phase::AgeGate && IsKeyPressed(KEY_ENTER)) {
        onAgeConfirmed(true);
    }
    if (m_state.current == Phase::GraphicsTier && IsKeyPressed(KEY_ENTER)) {
        onGraphicsTierSelected(0);
    }
    if (m_state.current == Phase::Sensitivity && IsKeyPressed(KEY_ENTER)) {
        onSensitivitySet(0.5f, 0.4f);
    }
}

void FTUEManager::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    int cx = screenW / 2;
    int cy = screenH / 2;

    switch (m_state.current) {
        case Phase::PrivacyConsent:
            DrawText("PRIVACY & DATA", cx - 120, cy - 100, 28, RAYWHITE);
            DrawText("Skyfire: Zerodrop is an offline-first game.", cx - 180, cy - 40, 18, LIGHTGRAY);
            DrawText("No personal data leaves your device.", cx - 180, cy - 16, 18, LIGHTGRAY);
            DrawText("No account required. No telemetry upload.", cx - 180, cy + 8, 18, LIGHTGRAY);
            DrawText("[ENTER] Accept and continue", cx - 140, cy + 60, 20, Color{0x00, 0xFF, 0x88, 0xFF});
            break;

        case Phase::AgeGate:
            DrawText("AGE GATE — 18+", cx - 80, cy - 100, 28, RAYWHITE);
            DrawText("This game contains realistic combat violence.", cx - 200, cy - 40, 18, LIGHTGRAY);
            DrawText("ESRB M (17+)  |  PEGI 18  |  USK 18  |  CERO Z", cx - 180, cy, 18, LIGHTGRAY);
            DrawText("[ENTER] I am 18 or older", cx - 130, cy + 60, 20, Color{0x00, 0xFF, 0x88, 0xFF});
            break;

        case Phase::GraphicsTier: {
            DrawText("GRAPHICS TIER", cx - 100, cy - 100, 28, RAYWHITE);
            const char* tiers[] = {"Auto (detect)", "Low (45 FPS)", "Medium (60 FPS)", "High (90 FPS)", "Ultra (120+ FPS)"};
            for (int i = 0; i < 5; ++i) {
                int y = cy - 40 + i * 30;
                bool sel = (m_state.graphicsTier == i);
                Color bg = sel ? Color{0x33, 0x55, 0x33, 0xFF} : Color{0x22, 0x22, 0x22, 0xDD};
                DrawRectangle(cx - 180, y, 360, 26, bg);
                DrawRectangleLines(cx - 180, y, 360, 26, sel ? Color{0x88, 0xFF, 0x88, 0xFF} : Color{0x44, 0x44, 0x44, 0xFF});
                DrawText(tiers[i], cx - 160, y + 4, 18, sel ? RAYWHITE : LIGHTGRAY);
            }
            DrawText("[UP/DOWN] Select  [ENTER] Confirm", cx - 150, cy + 120, 18, GRAY);
            if (IsKeyPressed(KEY_UP)) m_state.graphicsTier = (m_state.graphicsTier + 4) % 5;
            if (IsKeyPressed(KEY_DOWN)) m_state.graphicsTier = (m_state.graphicsTier + 1) % 5;
            break;
        }

        case Phase::Sensitivity:
            DrawText("SENSITIVITY", cx - 80, cy - 100, 28, RAYWHITE);
            DrawText(TextFormat("Look Sensitivity: %.0f%%", m_state.sensitivity * 100), cx - 150, cy - 40, 20, LIGHTGRAY);
            DrawText(TextFormat("ADS Sensitivity: %.0f%%", m_state.adsSensitivity * 100), cx - 150, cy, 20, LIGHTGRAY);
            DrawText("[LEFT/RIGHT] Adjust Look  [UP/DOWN] Adjust ADS  [ENTER] Done", cx - 200, cy + 60, 18, GRAY);
            if (IsKeyPressed(KEY_LEFT)) m_state.sensitivity = std::max(0.1f, m_state.sensitivity - 0.05f);
            if (IsKeyPressed(KEY_RIGHT)) m_state.sensitivity = std::min(2.0f, m_state.sensitivity + 0.05f);
            if (IsKeyPressed(KEY_DOWN)) m_state.adsSensitivity = std::max(0.1f, m_state.adsSensitivity - 0.05f);
            if (IsKeyPressed(KEY_UP)) m_state.adsSensitivity = std::min(2.0f, m_state.adsSensitivity + 0.05f);
            break;

        case Phase::TutorialMatch:
            DrawText("TUTORIAL MATCH", cx - 110, cy - 100, 28, RAYWHITE);
            DrawText("Learn: Move, Aim, Fire, Loot, Skill, Storm", cx - 180, cy - 40, 18, LIGHTGRAY);
            DrawText("Win a 1v2 vs Easy bots (5 min limit)", cx - 160, cy, 18, LIGHTGRAY);
            DrawText(TextFormat("Attempt %d/3", m_state.tutorialAttempts), cx - 40, cy + 40, 18, m_state.tutorialAttempts >= 3 ? Color{0xFF, 0x88, 0x88, 0xFF} : LIGHTGRAY);
            DrawText("[ENTER] Start Tutorial", cx - 120, cy + 80, 20, Color{0x00, 0xFF, 0x88, 0xFF});
            break;

        case Phase::PracticeRange:
            DrawText("PRACTICE RANGE UNLOCKED!", cx - 160, cy - 60, 28, Color{0x88, 0xFF, 0x88, 0xFF});
            DrawText("All weapons, attachments, throwables, vehicles available.", cx - 220, cy - 10, 18, LIGHTGRAY);
            DrawText("Use it to master recoil, drop sequences, and skill timing.", cx - 220, cy + 20, 18, LIGHTGRAY);
            DrawText("[ENTER] Continue to First Match", cx - 150, cy + 70, 20, Color{0x00, 0xFF, 0x88, 0xFF});
            break;

        case Phase::FirstMatch:
            DrawText("FIRST MATCH", cx - 80, cy - 60, 28, RAYWHITE);
            DrawText("45 Easy bots + 4 human-like Easy bots", cx - 170, cy - 20, 18, LIGHTGRAY);
            DrawText("Good luck!", cx - 40, cy + 20, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
            DrawText("[ENTER] Deploy", cx - 70, cy + 70, 20, Color{0x00, 0xFF, 0x88, 0xFF});
            break;

        case Phase::SecondMatch:
            DrawText("SECOND MATCH", cx - 85, cy - 60, 28, RAYWHITE);
            DrawText("35 Easy bots + 14 Medium bots", cx - 160, cy - 20, 18, LIGHTGRAY);
            DrawText("Difficulty scales with your level.", cx - 160, cy + 20, 18, LIGHTGRAY);
            DrawText("[ENTER] Deploy", cx - 70, cy + 70, 20, Color{0x00, 0xFF, 0x88, 0xFF});
            break;

        case Phase::StandardMatchmaking:
            DrawText("STANDARD MATCHMAKING", cx - 130, cy - 60, 28, RAYWHITE);
            DrawText("Full bot mix based on your level and mode.", cx - 170, cy - 20, 18, LIGHTGRAY);
            DrawText("Welcome to Skyfire: Zerodrop.", cx - 130, cy + 20, 18, Color{0xAA, 0xAA, 0xFF, 0xFF});
            DrawText("[ENTER] Play", cx - 55, cy + 70, 20, Color{0x00, 0xFF, 0x88, 0xFF});
            break;

        default: break;
    }
}

void FTUEManager::onPrivacyAccepted(bool accept) {
    if (accept) {
        m_state.privacyAccepted = true;
        advancePhase();
    }
}

void FTUEManager::onAgeConfirmed(bool confirm) {
    if (confirm) {
        m_state.ageConfirmed = true;
        advancePhase();
    }
}

void FTUEManager::onGraphicsTierSelected(int tier) {
    m_state.graphicsTier = tier;
    advancePhase();
}

void FTUEManager::onSensitivitySet(float sens, float adsSens) {
    m_state.sensitivity = sens;
    m_state.adsSensitivity = adsSens;
    advancePhase();
}

void FTUEManager::onTutorialMatchComplete(bool won) {
    m_state.tutorialAttempts++;
    if (won) {
        m_state.tutorialComplete = true;
        m_state.practiceRangeUnlocked = true;
        advancePhase();
    } else if (m_state.tutorialAttempts >= 3) {
        // Skip tutorial but practice range still requires unlock
        m_state.practiceRangeUnlocked = true;
        advancePhase();
    }
}

void FTUEManager::onMatchComplete(bool /*won*/) {
    m_state.matchCount++;
    if (m_state.current == Phase::FirstMatch) advancePhase();
    else if (m_state.current == Phase::SecondMatch) advancePhase();
    else if (m_state.current == Phase::StandardMatchmaking) {
        // Stay in standard
    }
}

void FTUEManager::advancePhase() {
    switch (m_state.current) {
        case Phase::PrivacyConsent: m_state.current = Phase::AgeGate; break;
        case Phase::AgeGate: m_state.current = Phase::GraphicsTier; break;
        case Phase::GraphicsTier: m_state.current = Phase::Sensitivity; break;
        case Phase::Sensitivity: m_state.current = Phase::TutorialMatch; break;
        case Phase::TutorialMatch: m_state.current = Phase::PracticeRange; break;
        case Phase::PracticeRange: m_state.current = Phase::FirstMatch; break;
        case Phase::FirstMatch: m_state.current = Phase::SecondMatch; break;
        case Phase::SecondMatch: m_state.current = Phase::StandardMatchmaking; break;
        case Phase::StandardMatchmaking: m_state.current = Phase::Complete; break;
        default: m_state.current = Phase::Complete; break;
    }
}

} // namespace skyfire::presentation
