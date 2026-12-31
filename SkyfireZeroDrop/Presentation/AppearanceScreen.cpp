#include "AppearanceScreen.h"
#include <raylib.h>

namespace skyfire::presentation {

AppearanceScreen::AppearanceScreen() = default;
AppearanceScreen::~AppearanceScreen() = default;

void AppearanceScreen::update(float /*dt*/) {
    // Category switching
    if (IsKeyPressed(KEY_ONE)) m_cat = Category::Character;
    if (IsKeyPressed(KEY_TWO)) m_cat = Category::Costumes;
    if (IsKeyPressed(KEY_THREE)) m_cat = Category::VehicleSkins;
    if (IsKeyPressed(KEY_FOUR)) m_cat = Category::WeaponSkins;
    if (IsKeyPressed(KEY_FIVE)) m_cat = Category::Emotes;
    if (IsKeyPressed(KEY_SIX)) m_cat = Category::UIThemes;

    // Character category: cycle values with UP/DOWN
    if (m_cat == Category::Character) {
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
            int dir = IsKeyPressed(KEY_UP) ? -1 : 1;
            (void)dir;
            // Cycle through fields with TAB (not implemented fully)
        }
    }
}

void AppearanceScreen::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    int pad = 40;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    DrawText("APPEARANCE", sx, sy, 28, RAYWHITE);
    sy += 38;

    // Category tabs
    const char* cats[] = {"Character", "Costumes", "Vehicle Skins",
                          "Weapon Skins", "Emotes", "UI Themes"};
    int tabW = 130, tabH = 32;
    for (int i = 0; i < 6; ++i) {
        int x = sx + i * (tabW + 6);
        bool sel = (m_cat == (Category)i);
        DrawRectangle(x, sy, tabW, tabH,
                      sel ? Color{0x44, 0x66, 0xAA, 0xFF} : Color{0x22, 0x22, 0x22, 0xDD});
        DrawRectangleLines(x, sy, tabW, tabH,
                           sel ? Color{0x88, 0xAA, 0xFF, 0xFF} : Color{0x44, 0x44, 0x44, 0xFF});
        int tw = MeasureText(cats[i], 16);
        DrawText(cats[i], x + (tabW - tw) / 2, sy + 8, 16, sel ? RAYWHITE : LIGHTGRAY);
    }
    sy += tabH + 20;

    // 3D character preview placeholder
    int previewW = 300, previewH = 400;
    int px = sx + sw - previewW - 20;
    DrawRectangle(px, sy, previewW, previewH, Color{0x22, 0x22, 0x22, 0xFF});
    DrawRectangleLines(px, sy, previewW, previewH, Color{0x55, 0x55, 0x55, 0xFF});
    DrawText("3D Preview", px + 100, sy + 190, 20, GRAY);
    DrawText("(Skin tones free & equally represented)", px + 30, sy + 220, 14, DARKGRAY);

    // Left panel: controls
    if (m_cat == Category::Character) {
        DrawText("CHARACTER BASE (Free at first boot)", sx, sy, 18, Color{0xAA, 0xFF, 0xAA, 0xFF});
        sy += 28;

        struct Opt { const char* label; int* val; int max; };
        Opt opts[] = {
            {"Skin Tone (12)", &m_skinTone, 11},
            {"Hair Style (8)", &m_hairStyle, 7},
            {"Hair Color (10)", &m_hairColor, 9},
            {"Face Paint (6)", &m_facePaint, 5},
            {"Body Paint (4)", &m_bodyPaint, 3},
            {"Body Type: Slim/Athletic/Muscular", &m_bodyType, 2},
            {"Gender Pres: Masc/Fem/Neutral", &m_genderPres, 2},
            {"Voice Pitch: Low/Mid/High", &m_voicePitch, 2},
        };
        for (auto& o : opts) {
            DrawText(TextFormat("%s: %d", o.label, *o.val), sx, sy, 16, LIGHTGRAY);
            sy += 24;
        }
    } else {
        DrawText(TextFormat("%s — coming in v1", cats[(int)m_cat]), sx, sy, 18, GRAY);
    }

    // Bottom hints
    DrawText("1-6: categories  |  UP/DOWN: change  |  ESC: back",
             pad, sh - 30, 16, GRAY);
}

} // namespace skyfire::presentation
