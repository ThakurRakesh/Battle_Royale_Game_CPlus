#pragma once
#ifndef SKYFIRE_PRESENTATION_HUD_H
#define SKYFIRE_PRESENTATION_HUD_H

#include <cstdint>
#include <string>
#include <vector>
#include <deque>
#include "Domain/Types.h"

namespace skyfire::presentation {

/// In-match HUD (presentation only). All strings via localization table.
/// Renders inside Screen.safeArea equivalent (desktop: inset rect).
class HUD {
public:
    HUD();
    ~HUD();

    void setStats(float hp, float shield, int32_t ammoCurrent, int32_t ammoReserve);
    void setStance(skyfire::domain::Stance stance);
    void setActiveSkill(std::uint32_t skillId, float cooldownRemaining);
    void setPassiveSkills(std::uint32_t id1, std::uint32_t id2);
    void setStorm(float timeRemaining, float radius);
    void setKillFeed(std::string killer, std::string victim, std::string weapon);
    void setAwarenessThreat(bool present, float directionDeg);

    void draw(float dt, int screenW, int screenH);

private:
    void drawBar(float x, float y, float w, float h, float pct, unsigned int color);
    void drawCompass(int cx, int cy, int radius);
    void drawAwarenessRing(int cx, int cy, float radius, bool threat, float dirDeg);

    float m_hp = 100.f;
    float m_shield = 0.f;
    int32_t m_ammoCurrent = 30;
    int32_t m_ammoReserve = 120;
    skyfire::domain::Stance m_stance = skyfire::domain::Stance::Stand;
    std::uint32_t m_activeSkill = 0;
    float m_skillCooldown = 0.f;
    std::uint32_t m_passive1 = 0, m_passive2 = 0;
    float m_stormTime = 0.f;
    float m_stormRadius = 0.f;

    struct KillEntry { std::string killer, victim, weapon; float time = 0.f; };
    std::deque<KillEntry> m_killFeed;

    bool m_threat = false;
    float m_threatDir = 0.f;
};

} // namespace skyfire::presentation
#endif
