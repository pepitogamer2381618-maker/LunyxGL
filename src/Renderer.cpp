#include <LunyxGL/Renderer.hpp>
#include <LunyxGL/World.hpp>

#include <GLES3/gl3.h>
#include <array>
#include <vector>
#include <cstddef>

namespace LunyxGL {
namespace {

struct Vertex { GLfloat x, y, z, r, g, b; };
GLuint program = 0;
GLuint vertexBuffer = 0;
GLsizei vertexCount = 0;
GLint angleUniform = -1;
GLint aspectUniform = -1;
bool meshReady = false;

void addQuad(std::vector<Vertex>& out,
             const std::array<float, 3>& a,
             const std::array<float, 3>& b,
             const std::array<float, 3>& c,
             const std::array<float, 3>& d,
             const std::array<float, 3>& color) {
    const Vertex v[6] = {
        {a[0],a[1],a[2],color[0],color[1],color[2]},
        {b[0],b[1],b[2],color[0],color[1],color[2]},
        {c[0],c[1],c[2],color[0],color[1],color[2]},
        {a[0],a[1],a[2],color[0],color[1],color[2]},
        {c[0],c[1],c[2],color[0],color[1],color[2]},
        {d[0],d[1],d[2],color[0],color[1],color[2]}
    };
    out.insert(out.end(), v, v + 6);
}

std::array<float, 3> blockColor(std::uint8_t id) {
    if (id == 2) return {0.20f, 0.72f, 0.28f}; // grass
    if (id == 3) return {0.48f, 0.50f, 0.54f}; // stone
    return {0.48f, 0.29f, 0.14f};              // dirt
}

void buildMesh() {
    World world;
    world.generateTestTerrain();
    const Chunk& chunk = world.chunk();
    std::vector<Vertex> vertices;
    vertices.reserve(12000);

    for (int y = 0; y < Chunk::Size; ++y) {
        for (int z = 0; z < Chunk::Size; ++z) {
            for (int x = 0; x < Chunk::Size; ++x) {
                const std::uint8_t id = chunk.getBlock(x, y, z);
                if (id == 0) continue;
                const float x0 = static_cast<float>(x), x1 = x0 + 1.0f;
                const float y0 = static_cast<float>(y), y1 = y0 + 1.0f;
                const float z0 = static_cast<float>(z), z1 = z0 + 1.0f;
                const auto color = blockColor(id);

                if (chunk.getBlock(x, y + 1, z) == 0)
                    addQuad(vertices,{x0,y1,z0},{x0,y1,z1},{x1,y1,z1},{x1,y1,z0},color);
                if (chunk.getBlock(x, y - 1, z) == 0)
                    addQuad(vertices,{x0,y0,z1},{x0,y0,z0},{x1,y0,z0},{x1,y0,z1},{color[0]*0.55f,color[1]*0.55f,color[2]*0.55f});
                if (chunk.getBlock(x - 1, y, z) == 0)
                    addQuad(vertices,{x0,y0,z0},{x0,y0,z1},{x0,y1,z1},{x0,y1,z0},{color[0]*0.72f,color[1]*0.72f,color[2]*0.72f});
                if (chunk.getBlock(x + 1, y, z) == 0)
                    addQuad(vertices,{x1,y0,z1},{x1,y0,z0},{x1,y1,z0},{x1,y1,z1},{color[0]*0.78f,color[1]*0.78f,color[2]*0.78f});
                if (chunk.getBlock(x, y, z - 1) == 0)
                    addQuad(vertices,{x1,y0,z0},{x0,y0,z0},{x0,y1,z0},{x1,y1,z0},{color[0]*0.68f,color[1]*0.68f,color[2]*0.68f});
                if (chunk.getBlock(x, y, z + 1) == 0)
                    addQuad(vertices,{x0,y0,z1},{x1,y0,z1},{x1,y1,z1},{x0,y1,z1},{color[0]*0.85f,color[1]*0.85f,color[2]*0.85f});
            }
        }
    }

    glGenBuffers(1, &vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
                 vertices.data(), GL_STATIC_DRAW);
    vertexCount = static_cast<GLsizei>(vertices.size());
    meshReady = true;
}

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok != GL_TRUE) {
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool initialize() {
    const char* vsSource = R"(#version 300 es
        layout(location=0) in vec3 aPosition;
        layout(location=1) in vec3 aColor;
        uniform float uAngle;
        uniform float uAspect;
        out vec3 vColor;
        void main() {
            float c = cos(uAngle), s = sin(uAngle);
            float x = aPosition.x - 8.0;
            float y = aPosition.y - 2.0;
            float z = aPosition.z - 8.0;
            float rx = x*c - z*s;
            float rz = x*s + z*c;
            float cy = y*0.86 - rz*0.51;
            float cz = y*0.51 + rz*0.86 - 25.0;
            float w = max(2.0, -cz);
            gl_Position = vec4(rx*1.65/max(0.5,uAspect), cy*1.65, (cz+25.0)*0.02, w);
            vColor = aColor;
        })";
    const char* fsSource = R"(#version 300 es
        precision mediump float;
        in vec3 vColor;
        out vec4 outColor;
        void main() { outColor = vec4(vColor, 1.0); }
    )";
    const GLuint vs = compileShader(GL_VERTEX_SHADER, vsSource);
    const GLuint fs = compileShader(GL_FRAGMENT_SHADER, fsSource);
    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return false;
    }
    program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (linked != GL_TRUE) {
        glDeleteProgram(program);
        program = 0;
        return false;
    }
    angleUniform = glGetUniformLocation(program, "uAngle");
    aspectUniform = glGetUniformLocation(program, "uAspect");
    buildMesh();
    return true;
}

} // namespace

void Renderer::clear(float red, float green, float blue, float alpha) const noexcept {
    glClearColor(red, green, blue, alpha);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::drawWorld(float angleRadians, float aspectRatio) const noexcept {
    if (program == 0 && !initialize()) {
        clear(0.18f, 0.02f, 0.08f, 1.0f);
        return;
    }
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClearColor(0.035f, 0.075f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(program);
    glUniform1f(angleUniform, angleRadians);
    glUniform1f(aspectUniform, aspectRatio > 0.0f ? aspectRatio : 1.0f);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(3 * sizeof(GLfloat)));
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
}

} // namespace LunyxGL
