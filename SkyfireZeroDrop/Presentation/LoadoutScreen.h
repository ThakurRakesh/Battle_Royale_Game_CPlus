#pragma once
#ifndef SKYFIRE_PRESENTATION_LOADOUT_SCREEN_H
#define SKYFIRE_PRESENTATION_LOADOUT_SCREEN_H

#include <cstdint>
#include <string>
#include <vector>
#include "Domain/Types.h"

namespace skyfire::presentation {

/// Loadout editor: 4 slots, weapons + 1 Active + 2 Passive per slot.
/// All strings via localization table.
class LoadoutScreen {
public:
    struct LoadoutSlot {
        skyfire::domain::WeaponClass primary = skyfire::domain::WeaponClass::AR;
        skyfire::domain::WeaponClass secondary = skyfire::domain::WeaponClass::Pistol;
        skyfire::domain::ActiveSkill active = skyfire::domain::ActiveSkill::DeployBarrier;
        skyfire::domain::PassiveSkill passive1 = skyfire::domain::PassiveSkill::ArmorMaster;
        skyfire::domain::PassiveSkill passive2 = skyfire::domain::PassiveSkill::QuickDraw;
        skyfire::domain::ThrowableType throwable = skyfire::domain::ThrowableType::Frag;
        int8_t throwableCount = 3;
    };

    LoadoutScreen();
    ~LoadoutScreen();

    void update(float dt);
    void draw(int screenW, int screenH);

    const std::vector<LoadoutSlot>& loadouts() const { return m_slots; }
    std::size_t activeSlot() const { return m_activeSlot; }

private:
    void drawSlot(int x, int y, int w, int h, std::size_t idx, bool isActive);

    std::vector<LoadoutSlot> m_slots;
    std::size_t m_activeSlot = 0;
    bool m_dirty = false;
};

} // namespace skyfire::presentation
#endif
