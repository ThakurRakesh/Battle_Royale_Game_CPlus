#pragma once
#ifndef SKYFIRE_PRESENTATION_INPUT_H
#define SKYFIRE_PRESENTATION_INPUT_H

namespace skyfire::presentation {

/// Desktop input reader (presentation only). No Core calls here directly.
struct InputState {
    float moveX = 0.f, moveY = 0.f;
    float lookX = 0.f, lookY = 0.f;
    bool fire = false, ads = false, reload = false;
    bool jump = false, crouch = false, prone = false;
    bool parachute = false, vehicleInteract = false;
    unsigned int activeSkill = 0;
};

class Input {
public:
    Input() = default;
    ~Input() = default;
    InputState read();
};

} // namespace skyfire::presentation
#endif
