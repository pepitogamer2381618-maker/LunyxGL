#pragma once

namespace LunyxGL {

// Requires an active OpenGL ES 3.x context on the calling thread.
class Renderer final {
public:
    void clear(float red, float green, float blue, float alpha) const noexcept;
};

} // namespace LunyxGL
