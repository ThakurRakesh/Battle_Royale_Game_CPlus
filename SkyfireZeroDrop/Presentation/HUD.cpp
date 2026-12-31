#include "HUD.h"
#include <raylib.h>
#include <cmath>

namespace skyfire::presentation {

namespace {
unsigned int RGBA(int r, int g, int b, int a = 255) {
    return (unsigned int)Color{(unsigned char)r, (unsigned char)g,
                               (unsigned char)b, (unsigned char)a};
}
} // namespace

HUD::HUD() = default;
HUD::~HUD() = default;

void HUD::setStats(float hp, float shield, int32_t ammoCurrent,
                   int32_t ammoReserve) {
    m_hp = hp; m_shield = shield;
    m_ammoCurrent = ammoCurrent; m_ammoReserve = ammoReserve;
}

void HUD::setStance(skyfire::domain::Stance stance) { m_stance = stance; }

void HUD::setActiveSkill(std::uint32_t skillId, float cooldownRemaining) {
    m_activeSkill = skillId; m_skillCooldown = cooldownRemaining;
}

void HUD::setPassiveSkills(std::uint32_t id1, std::uint32_t id2) {
    m_passive1 = id1; m_passive2 = id2;
}

void HUD::setStorm(float timeRemaining, float radius) {
    m_stormTime = timeRemaining; m_stormRadius = radius;
}

void HUD::setKillFeed(std::string killer, std::string victim,
                      std::string weapon) {
    KillEntry e{std::move(killer), std::move(victim), std::move(weapon), 5.f};
    m_killFeed.push_back(std::move(e));
    while (m_killFeed.size() > 8) m_killFeed.pop_front();
}

void HUD::setAwarenessThreat(bool present, float directionDeg) {
    m_threat = present; m_threatDir = directionDeg;
}

void HUD::drawBar(float x, float y, float w, float h, float pct,
                  unsigned int color) {
    pct = std::clamp(pct, 0.f, 1.f);
    DrawRectangle((int)x, (int)y, (int)w, (int)h,
                  Color{0x22, 0x22, 0x22, 0xAA});
    DrawRectangle((int)x, (int)y, (int)(w * pct), (int)h,
                  Color{(unsigned char)(color >> 16) & 0xFF,
                        (unsigned char)(color >> 8) & 0xFF,
                        (unsigned char)color & 0xFF, 0xEE});
    DrawRectangleLines((int)x, (int)y, (int)w, (int)h, WHITE);
}

void HUD::drawCompass(int cx, int cy, int radius) {
    // Simple compass ring with N/E/S/W labels.
    DrawCircleLines(cx, cy, radius, Color{0x88, 0x88, 0x88, 0x80});
    DrawLine(cx - radius, cy, cx + radius, cy,
             Color{0x88, 0x88, 0x88, 0x80});
    DrawLine(cx, cy - radius, cx, cy + radius,
             Color{0x88, 0x88, 0x88, 0x80});
    DrawText("N", cx - 6, cy - radius - 16, 16, LIGHTGRAY);
    DrawText("S", cx - 6, cy + radius + 4, 16, LIGHTGRAY);
}

void HUD::drawAwarenessRing(int cx, int cy, float radius, bool threat,
                            float dirDeg) {
    // Outer awareness ring (always).
    DrawCircleLines(cx, cy, (int)radius,
                    Color{0x44, 0x88, 0xFF, 0x90});
    if (threat) {
        // Threat indicator dot on ring at given direction.
        float rad = dirDeg * 3.14159265f / 180.f;
        int tx = (int)(cx + std::cosf(rad) * radius);
        int ty = (int)(cy - std::sinf(rad) * radius);
        DrawCircle(tx, ty, 8, RED);
        DrawCircleLines(tx, ty, 12, Color{0xFF, 0x00, 0x00, 0x80});
    }
}

void HUD::draw(float /*dt*/, int screenW, int screenH) {
    // Safe area: desktop equivalent of Screen.safeArea (inset rect).
    const int pad = 24;
    int sx = pad, sy = pad;
    int sw = screenW - pad * 2;
    int sh = screenH - pad * 2;

    // ---- Health + Armor (top-left inside safe area) ----
    float barW = 200.f, barH = 14.f;
    float hpPct = m_hp / 100.f;
    float shPct = m_shield / 100.f;

    DrawText("HP", sx, sy, 18, WHITE);
    drawBar(sx + 28, sy, barW, barH, hpPct, 0xFF4444);
    sy += barH + 6;
    DrawText("SHIELD", sx, sy, 16, Color{0xAA, 0xAA, 0xFF, 0xFF});
    drawBar(sx + 28, sy, barW, barH, shPct, 0x4444FF);
    sy += barH + 14;

    // ---- Ammo (bottom-left inside safe area) ----
    int ammoY = sh + sy - 70;
    DrawText(TextFormat("AMMO %d / %d", m_ammoCurrent, m_ammoReserve),
             sx, ammoY, 22, LIGHTGRAY);
    DrawText(TextFormat("STANCE: %s",
        m_stance == skyfire::domain::Stance::Stand   ? "STAND" :
        m_stance == skyfire::domain::Stance::Crouch  ? "CROUCH" : "PRONE"),
             sx, ammoY + 28, 16, GRAY);

    // ---- Active skill + cooldown (bottom-center) ----
    int skX = screenW / 2 - 120;
    int skY = sh + sy - 90;
    DrawCircle(screenW / 2, skY, 44,
               m_skillCooldown <= 0.f ? Color{0x00, 0xFF, 0x88, 0x90}
                                       : Color{0x88, 0x88, 0x88, 0x60});
    DrawCircleLines(screenW / 2, skY, 46, WHITE);
    DrawText(TextFormat("%.0fs", m_skillCooldown),
             screenW / 2 - 14, skY - 10, 20, WHITE);
    DrawText("SKILL", screenW / 2 - 20, skY + 50, 16, GRAY);

    // ---- Passive skills (bottom-center right) ----
    DrawText(TextFormat("P1: %u   P2: %u", m_passive1, m_passive2),
             screenW / 2 + 80, skY - 60, 16, GRAY);

    // ---- Storm timer (top-right inside safe area) ----
    int stormX = sx + sw - 180;
    DrawText(TextFormat("STORM %.0fs  R=%.0fm", m_stormTime, m_stormRadius),
             stormX, sy, 18, Color{0xFF, 0x88, 0x88, 0xFF});

    // ---- Compass (top-center) ----
    drawCompass(screenW / 2, sy + 40, 90);

    // ---- Awareness ring (center screen) ----
    drawAwarenessRing(screenW / 2, screenH / 2, 110.f, m_threat, m_threatDir);

    // ---- Crosshair ----
    int cx = screenW / 2, cy = screenH / 2;
    DrawLine(cx - 10, cy, cx - 4, cy, WHITE);
    DrawLine(cx + 4, cy, cx + 10, cy, WHITE);
    DrawLine(cx, cy - 10, cx, cy - 4, WHITE);
    DrawLine(cx, cy + 4, cx, cy + 10, WHITE);

    // ---- Kill feed (top-right below storm) ----
    int kfX = stormX;
    int kfY = sy + 34;
    float now = 0.f; // placeholder; entries carry their own decay
    (void)now;
    int i = 0;
    for (auto it = m_killFeed.rbegin(); it != m_killFeed.rend(); ++it, ++i) {
        DrawText(TextFormat("%s  >  %s  [%s]", it->killer.c_str(),
                            it->victim.c_str(), it->weapon.c_str()),
                 kfX, kfY + i * 20, 16, RAYWHITE);
    }

    // ---- Parachute / vehicle hints (center-top) ----
    DrawText("ZERO DROP — 400m AGL  |  Press P to deploy parachute",
             screenW / 2 - 200, sy + 80, 16, GRAY);
}

} // namespace skyfire::presentation
