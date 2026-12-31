#pragma once
#ifndef SKYFIRE_PRESENTATION_RENDERER_H
#define SKYFIRE_PRESENTATION_RENDERER_H

namespace skyfire::presentation {

class Renderer {
public:
    Renderer() = default;
    ~Renderer() = default;
    void beginFrame();
    void endFrame();
    void drawWorldGrid();
};

} // namespace skyfire::presentation
#endif
