#include <LunyxGL/Renderer.hpp>

#include <GLES3/gl3.h>

namespace LunyxGL {

void Renderer::clear(
    const float red,
    const float green,
    const float blue,
    const float alpha
) const noexcept {
    glClearColor(red, green, blue, alpha);
    glClear(GL_COLOR_BUFFER_BIT);
}

} // namespace LunyxGL
