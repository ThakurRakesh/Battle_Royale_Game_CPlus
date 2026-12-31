#include "Renderer.h"
#include <raylib.h>

namespace skyfire::presentation {

void Renderer::beginFrame() { BeginDrawing(); }
void Renderer::endFrame() { EndDrawing(); }
void Renderer::drawWorldGrid() { DrawGrid(40, 10.f); }

} // namespace skyfire::presentation
