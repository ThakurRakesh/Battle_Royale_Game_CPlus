#include "Input.h"
#include <raylib.h>

namespace skyfire::presentation {

InputState Input::read() {
    InputState s;
    s.moveX = (IsKeyDown(KEY_D) ? 1.f : 0.f) - (IsKeyDown(KEY_A) ? 1.f : 0.f);
    s.moveY = (IsKeyDown(KEY_S) ? 1.f : 0.f) - (IsKeyDown(KEY_W) ? 1.f : 0.f);
    s.fire = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    s.ads = IsKeyDown(KEY_RIGHT_SHIFT);
    s.reload = IsKeyPressed(KEY_R);
    s.jump = IsKeyPressed(KEY_SPACE);
    s.crouch = IsKeyDown(KEY_LEFT_CONTROL);
    s.prone = IsKeyDown(KEY_LEFT_SHIFT);
    return s;
}

} // namespace skyfire::presentation
