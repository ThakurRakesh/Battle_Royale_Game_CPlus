#include "SettingsScreen.h"
#include <raylib.h>

namespace skyfire::presentation {

SettingsScreen::SettingsScreen() = default;
SettingsScreen::~SettingsScreen() = default;

void SettingsScreen::update(float /*dt*/) {
    // Tab switching
    if (IsKeyPressed(KEY_ONE)) m_tab = Tab::Graphics;
    if (IsKeyPressed(KEY_TWO)) m_tab = Tab::Audio;
    if (IsKeyPressed(KEY_THREE)) m_tab = Tab::Controls;
    if (IsKeyPressed(KEY_FOUR)) m_tab = Tab::HUD;
    if (IsKeyPressed(KEY_FIVE)) m_tab = Tab::Gameplay;
    if (IsKeyPressed(KEY_SIX)) m_tab = Tab::Accessibility;
    if (IsKeyPressed(KEY_SEVEN)) m_tab = Tab::Account;
}

void SettingsScreen::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    int pad = 40;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    DrawText("SETTINGS", sx, sy, 28, RAYWHITE);
    sy += 38;

    // Tab bar
    const char* tabs[] = {"Graphics", "Audio", "Controls", "HUD", "Gameplay", "Accessibility", "Account"};
    int tabW = 110, tabH = 32;
    for (int i = 0; i < 7; ++i) {
        int x = sx + i * (tabW + 6);
        bool sel = (m_tab == (Tab)i);
        DrawRectangle(x, sy, tabW, tabH,
                      sel ? Color{0x44, 0x66, 0xAA, 0xFF} : Color{0x22, 0x22, 0x22, 0xDD});
        DrawRectangleLines(x, sy, tabW, tabH,
                           sel ? Color{0x88, 0xAA, 0xFF, 0xFF} : Color{0x44, 0x44, 0x44, 0xFF});
        int tw = MeasureText(tabs[i], 16);
        DrawText(tabs[i], x + (tabW - tw) / 2, sy + 8, 16, sel ? RAYWHITE : LIGHTGRAY);
    }
    sy += tabH + 20;

    // Content per tab
    if (m_tab == Tab::Graphics) {
        DrawText("GRAPHICS", sx, sy, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
        sy += 28;

        const char* fpsOpts[] = {"30", "45", "60", "90", "120", "Unlimited"};
        DrawText(TextFormat("FPS Cap: %s (default = tier target)", fpsOpts[m_fpsCapIdx]), sx, sy, 18, LIGHTGRAY);
        sy += 24;

        const char* qualOpts[] = {"Auto", "Low", "Medium", "High", "Ultra"};
        DrawText(TextFormat("Quality: %s", qualOpts[m_qualityIdx]), sx, sy, 18, LIGHTGRAY);
        sy += 24;

        DrawText(TextFormat("Render Scale: %.0f%% (adaptive if >18ms/frame)", m_renderScale * 100.f), sx, sy, 18, LIGHTGRAY);
        sy += 24;

        const char* dispOpts[] = {"Windowed", "Borderless", "Fullscreen"};
        DrawText(TextFormat("Display Mode: %s", dispOpts[m_displayModeIdx]), sx, sy, 18, LIGHTGRAY);
        sy += 24;

        DrawText(TextFormat("V-Sync: %s", m_vsync ? "On" : "Off"), sx, sy, 18, LIGHTGRAY);
        sy += 24;

        DrawText(TextFormat("Fullscreen: %s", m_fullscreen ? "Yes" : "No"), sx, sy, 18, LIGHTGRAY);
        sy += 24;
    }
    else if (m_tab == Tab::Audio) {
        DrawText("AUDIO", sx, sy, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
        sy += 28;
        DrawText(TextFormat("Master: %.0f%%", m_masterVol * 100), sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText(TextFormat("Music: %.0f%%", m_musicVol * 100), sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText(TextFormat("SFX: %.0f%%", m_sfxVol * 100), sx, sy, 18, LIGHTGRAY); sy += 22;
        const char* focusOpts[] = {"Mute", "Duck (-20dB)", "Keep"};
        DrawText(TextFormat("On Focus Loss: %s", focusOpts[m_focusLossAudio]), sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Mobile Interruption: Pause (fixed, not configurable)", sx, sy, 16, GRAY);
        sy += 22;
    }
    else if (m_tab == Tab::Controls) {
        DrawText("CONTROLS", sx, sy, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
        sy += 28;
        DrawText(TextFormat("Look Sensitivity: %.0f%%", m_sensitivity * 100), sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText(TextFormat("ADS Sensitivity: %.0f%%", m_adsSensitivity * 100), sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText(TextFormat("Invert Y: %s", m_invertY ? "On" : "Off"), sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText(TextFormat("Gyro (mobile): %s", m_gyroEnabled ? "On" : "Off"), sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Full keybind remap (Input System) — coming in v1", sx, sy, 16, GRAY);
        sy += 22;
        DrawText("Touch HUD drag-drop — coming in v1", sx, sy, 16, GRAY);
    }
    else if (m_tab == Tab::HUD) {
        DrawText("HUD CUSTOMIZATION", sx, sy, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
        sy += 28;
        DrawText("Drag-drop editor (safe-area clamped) — opens in-match via Pause > HUD", sx, sy, 18, LIGHTGRAY);
        sy += 24;
        DrawText("Presets: Default / Compact / Right-hand", sx, sy, 18, LIGHTGRAY);
        sy += 24;
        DrawText("Left-handed mirror — coming in v1", sx, sy, 18, LIGHTGRAY);
    }
    else if (m_tab == Tab::Gameplay) {
        DrawText("GAMEPLAY", sx, sy, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
        sy += 28;
        DrawText("Aim Assist: Standard (mobile) / Off (PC)", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Auto-fire: per weapon class (SMG/AR/Pistol On)", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Gyro ADS only — coming in v1", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Friendly Fire display: Off (custom lobbies only)", sx, sy, 18, LIGHTGRAY);
    }
    else if (m_tab == Tab::Accessibility) {
        DrawText("ACCESSIBILITY", sx, sy, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
        sy += 28;
        DrawText("Colorblind: Off / Protanopia / Deuteranopia / Tritanopia", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Text Size: Small / Default / Large", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Subtitles: On (scaffold)", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Haptics: On / Off", sx, sy, 18, LIGHTGRAY); sy += 22;
    }
    else if (m_tab == Tab::Account) {
        DrawText("ACCOUNT & SUPPORT", sx, sy, 20, Color{0xAA, 0xAA, 0xFF, 0xFF});
        sy += 28;
        DrawText("Profile: nickname editable (3-16 chars, profanity filtered)", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Phone switch: save is device-local (no cloud in v1)", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Support: email draft with device ID, save version, telemetry", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Attribution: BouncyCastle MIT + Unity notices", sx, sy, 18, LIGHTGRAY); sy += 22;
        DrawText("Language selector: Hidden in v1 (English only)", sx, sy, 18, GRAY);
    }

    // Bottom hints
    DrawText("1-7: tabs  |  ESC: back", pad, sh - 30, 16, GRAY);
}

} // namespace skyfire::presentation
