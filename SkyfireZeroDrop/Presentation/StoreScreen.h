#pragma once
#ifndef SKYFIRE_PRESENTATION_STORE_SCREEN_H
#define SKYFIRE_PRESENTATION_STORE_SCREEN_H

#include <cstdint>
#include <string>
#include <vector>

namespace skyfire::presentation {

/// Diamond Shop — direct purchase only, no loot boxes.
/// 6 tabs: Featured, Bundles, Season 1, Credits, Fragments, Daily Deals.
/// All prices visible, no "reveal" / "surprise" mechanics.
class StoreScreen {
public:
    enum class Tab { Featured, Bundles, Season, Credits, Fragments, DailyDeals };

    struct Item {
        std::string id;
        std::string name;
        std::string description;
        std::uint32_t priceCrystals = 0;
        std::uint32_t priceCredits = 0;
        std::uint32_t priceFragments = 0;
        bool isBundle = false;
        std::vector<std::string> bundleContents;
    };

    StoreScreen();
    ~StoreScreen();

    void update(float dt);
    void draw(int screenW, int screenH);

    Tab currentTab() const { return m_tab; }

private:
    void drawTabBar(int screenW, int screenH);
    void drawTabContent(int screenW, int screenH);

    Tab m_tab = Tab::Featured;
    float m_animTime = 0.f;
};

} // namespace skyfire::presentation
#endif
