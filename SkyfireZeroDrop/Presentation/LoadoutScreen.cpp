#include "LoadoutScreen.h"
#include <raylib.h>
#include <algorithm>

namespace skyfire::presentation {

namespace {
const char* weaponClassName(skyfire::domain::WeaponClass w) {
    switch (w) {
        case skyfire::domain::WeaponClass::Pistol: return "Pistol";
        case skyfire::domain::WeaponClass::SMG: return "SMG";
        case skyfire::domain::WeaponClass::Shotgun: return "Shotgun";
        case skyfire::domain::WeaponClass::AR: return "AR";
        case skyfire::domain::WeaponClass::DMR: return "DMR";
        case skyfire::domain::WeaponClass::Sniper: return "Sniper";
        default: return "Unknown";
    }
}
const char* activeSkillName(skyfire::domain::ActiveSkill s) {
    switch (s) {
        case skyfire::domain::ActiveSkill::None: return "None";
        case skyfire::domain::ActiveSkill::DeployBarrier: return "Deploy Barrier";
        case skyfire::domain::ActiveSkill::AdrenalineDash: return "Adrenaline Dash";
        case skyfire::domain::ActiveSkill::ReconPulse: return "Recon Pulse";
        case skyfire::domain::ActiveSkill::NanoRepairAura: return "Nano-Repair Aura";
        default: return "?";
    }
}
const char* passiveSkillName(skyfire::domain::PassiveSkill s) {
    switch (s) {
        case skyfire::domain::PassiveSkill::None: return "None";
        case skyfire::domain::PassiveSkill::ArmorMaster: return "Armor Master";
        case skyfire::domain::PassiveSkill::QuickDraw: return "Quick Draw";
        case skyfire::domain::PassiveSkill::SilentStep: return "Silent Step";
        case skyfire::domain::PassiveSkill::StormRunner: return "Storm Runner";
        default: return "?";
    }
}
const char* throwableName(skyfire::domain::ThrowableType t) {
    switch (t) {
        case skyfire::domain::ThrowableType::Frag: return "Frag";
        case skyfire::domain::ThrowableType::Smoke: return "Smoke";
        case skyfire::domain::ThrowableType::Flashbang: return "Flashbang";
    }
    return "?";
}
} // namespace

LoadoutScreen::LoadoutScreen() {
    m_slots.resize(4);
    // Slot 0 default
    m_slots[0].primary = skyfire::domain::WeaponClass::AR;
    m_slots[0].secondary = skyfire::domain::WeaponClass::Pistol;
    m_slots[0].active = skyfire::domain::ActiveSkill::DeployBarrier;
    m_slots[0].passive1 = skyfire::domain::PassiveSkill::ArmorMaster;
    m_slots[0].passive2 = skyfire::domain::PassiveSkill::QuickDraw;
}

LoadoutScreen::~LoadoutScreen() = default;

void LoadoutScreen::update(float /*dt*/) {
    // Keyboard navigation between slots / fields
    if (IsKeyPressed(KEY_TAB)) {
        m_activeSlot = (m_activeSlot + 1) % m_slots.size();
    }
}

void LoadoutScreen::draw(int screenW, int screenH) {
    ClearBackground(Color{0x1a, 0x1a, 0x1a, 0xFF});
    int pad = 40;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    DrawText("LOADOUT (4 slots)", sx, sy, 28, RAYWHITE);
    sy += 44;

    for (std::size_t i = 0; i < m_slots.size(); ++i) {
        int rowW = sw;
        int rowH = 120;
        drawSlot(sx, sy, rowW, rowH, i, i == m_activeSlot);
        sy += rowH + 12;
    }

    // Bottom hints
    DrawText("TAB: switch slot  |  LEFT/RIGHT: cycle field  |  UP/DOWN: change value  |  ESC: back",
             sx, sh - 30, 16, GRAY);
}

void LoadoutScreen::drawSlot(int x, int y, int w, int h, std::size_t idx,
                             bool isActive) {
    auto& slot = m_slots[idx];
    Color bg = isActive ? Color{0x33, 0x44, 0x66, 0xFF} : Color{0x22, 0x22, 0x22, 0xDD};
    Color border = isActive ? Color{0x88, 0xAA, 0xFF, 0xFF} : Color{0x44, 0x44, 0x44, 0xFF};

    DrawRectangle(x, y, w, h, bg);
    DrawRectangleLines(x, y, w, h, border);

    int cx = x + 16;
    int cy = y + 12;
    int colW = 180;

    DrawText(TextFormat("SLOT %zu", idx + 1), cx, cy, 20,
             isActive ? RAYWHITE : LIGHTGRAY);
    cy += 28;

    // Primary
    DrawText("Primary:", cx, cy, 16, GRAY);
    DrawText(weaponClassName(slot.primary), cx + 90, cy, 16,
             isActive ? RAYWHITE : LIGHTGRAY);
    // Secondary
    DrawText("Secondary:", cx + colW, cy, 16, GRAY);
    DrawText(weaponClassName(slot.secondary), cx + colW + 90, cy, 16,
             isActive ? RAYWHITE : LIGHTGRAY);
    cy += 24;

    // Active
    DrawText("Active:", cx, cy, 16, GRAY);
    DrawText(activeSkillName(slot.active), cx + 90, cy, 16,
             isActive ? RAYWHITE : LIGHTGRAY);
    // Throwables
    DrawText("Throwable:", cx + colW, cy, 16, GRAY);
    DrawText(TextFormat("%s x%d", throwableName(slot.throwable), slot.throwableCount),
             cx + colW + 90, cy, 16, isActive ? RAYWHITE : LIGHTGRAY);
    cy += 24;

    // Passive 1
    DrawText("Passive 1:", cx, cy, 16, GRAY);
    DrawText(passiveSkillName(slot.passive1), cx + 90, cy, 16,
             isActive ? RAYWHITE : LIGHTGRAY);
    // Passive 2
    DrawText("Passive 2:", cx + colW, cy, 16, GRAY);
    DrawText(passiveSkillName(slot.passive2), cx + colW + 90, cy, 16,
             isActive ? RAYWHITE : LIGHTGRAY);
}

} // namespace skyfire::presentation
