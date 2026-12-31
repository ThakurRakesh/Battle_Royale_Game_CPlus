#pragma once
#ifndef SKYFIRE_DOMAIN_AUDIO_MIXER_CORE_H
#define SKYFIRE_DOMAIN_AUDIO_MIXER_CORE_H

#include <cstdint>
#include "Domain/Types.h"

namespace skyfire::domain {

/// 8-voice audio core. Attenuation + pan. Per-shot pitch/gain. Skill event IDs.
/// Pure domain: no platform audio calls. Presentation mixes into backend.
struct IAudioMixerCore {
    virtual ~IAudioMixerCore() = default;
    virtual void playEvent(std::uint32_t eventId, Vec3 pos, float volume) = 0;
    virtual void Tick(float dt) = 0;
    virtual void setListener(Vec3 pos, Vec3 dir) = 0;
};

/// Domain audio event IDs (skill, weapon, throwable, vehicle, storm).
enum class AudioEvent : std::uint32_t {
    Footstep = 1,
    Gunshot_Pistol,
    Gunshot_SMG,
    Gunshot_Shotgun,
    Gunshot_AR,
    Gunshot_DMR,
    Gunshot_Sniper,
    Reload,
    Throw_Frag,
    Throw_Smoke,
    Throw_Flashbang,
    Explode_Frag,
    Deploy_Barrier,
    Dash,
    Recon_Pulse,
    Nano_Repair,
    Revive,
    Vehicle_Engine,
    Vehicle_Explode,
    Storm_Tick,
    Parachute_Open,
    Land_HitStop,
    Max
};

} // namespace skyfire::domain
#endif
