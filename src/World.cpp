#include <LunyxGL/World.hpp>
namespace LunyxGL {
World::World() noexcept = default;
void World::generateTestTerrain() noexcept {
    for (int y = 0; y < 2; ++y)
        for (int z = 0; z < Chunk::Size; ++z)
            for (int x = 0; x < Chunk::Size; ++x)
                chunk_.setBlock(x, y, z, y == 1 ? 2 : 1);
}
const Chunk& World::chunk() const noexcept { return chunk_; }
std::size_t World::countSolidBlocks() const noexcept { return chunk_.countSolidBlocks(); }
} // namespace LunyxGL
