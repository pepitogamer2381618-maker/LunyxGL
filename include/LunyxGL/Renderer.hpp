#pragma once

namespace LunyxGL {

class Renderer final {
public:
    void clear(float red, float green, float blue, float alpha) const noexcept;
    void drawWorld(float angleRadians, float aspectRatio) const noexcept;
};

} // namespace LunyxGL
