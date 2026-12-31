#pragma once
#ifndef SKYFIRE_PRESENTATION_APPEARANCE_SCREEN_H
#define SKYFIRE_PRESENTATION_APPEARANCE_SCREEN_H

#include <cstdint>
#include <string>
#include <vector>

namespace skyfire::presentation {

/// Character customization (cosmetic only, all free at first boot per §16.19).
/// Skin tone, hair, face paint, body paint, body type, gender presentation, voice pitch.
/// Costumes/skins purchased via Credits/Crystals.
class AppearanceScreen {
public:
    AppearanceScreen();
    ~AppearanceScreen();

    void update(float dt);
    void draw(int screenW, int screenH);

private:
    enum class Category { Character, Costumes, VehicleSkins, WeaponSkins, Emotes, UIThemes };
    Category m_cat = Category::Character;
    int m_skinTone = 0;          // 0-11
    int m_hairStyle = 0;         // 0-7
    int m_hairColor = 0;         // 0-9
    int m_facePaint = 0;         // 0-5
    int m_bodyPaint = 0;         // 0-3
    int m_bodyType = 1;          // 0=Slim, 1=Athletic, 2=Muscular
    int m_genderPres = 1;        // 0=Masc, 1=Fem, 2=Neutral
    int m_voicePitch = 1;        // 0=Low, 1=Mid, 2=High
};

} // namespace skyfire::presentation
#endif
