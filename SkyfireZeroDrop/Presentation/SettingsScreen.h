#pragma once
#ifndef SKYFIRE_PRESENTATION_SETTINGS_SCREEN_H
#define SKYFIRE_PRESENTATION_SETTINGS_SCREEN_H

#include <cstdint>
#include <string>

namespace skyfire::presentation {

/// Settings menu: Graphics, Audio, Controls, HUD, Gameplay, Accessibility, Account.
/// All strings via localization table. Every setting persists in save.json.
class SettingsScreen {
public:
    SettingsScreen();
    ~SettingsScreen();

    void update(float dt);
    void draw(int screenW, int screenH);

private:
    enum class Tab { Graphics, Audio, Controls, HUD, Gameplay, Accessibility, Account };
    Tab m_tab = Tab::Graphics;

    // Graphics settings
    int m_fpsCapIdx = 5;        // 0=30,1=45,2=60,3=90,4=120,5=Unlimited
    int m_qualityIdx = 0;       // 0=Auto,1=Low,2=Med,3=High,4=Ultra
    float m_renderScale = 1.0f; // 0.5-1.0
    bool m_vsync = true;
    bool m_fullscreen = false;
    int m_displayModeIdx = 1;   // 0=Windowed,1=Borderless,2=Fullscreen

    // Audio
    float m_masterVol = 0.8f;
    float m_musicVol = 0.6f;
    float m_sfxVol = 0.9f;
    int m_focusLossAudio = 0;   // 0=Mute,1=Duck,2=Keep

    // Controls
    float m_sensitivity = 0.5f;
    float m_adsSensitivity = 0.4f;
    bool m_invertY = false;
    bool m_gyroEnabled = false;

    // HUD
    bool m_hudEditMode = false;
};

} // namespace skyfire::presentation
#endif
