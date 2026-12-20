#include <LunyxGL/World.hpp>

namespace LunyxGL {

World::World() noexcept = default;

void World::generateTestTerrain() noexcept {
    for (int z = 0; z < Chunk::Size; ++z) {
        for (int x = 0; x < Chunk::Size; ++x) {
            const int height = 3 + ((x * 7 + z * 11 + (x * z) % 7) % 5);
            for (int y = 0; y < height; ++y) {
                chunk_.setBlock(x, y, z, y == height - 1 ? 2 : 1);
            }
            // A few stone patches add visual variation to the terrain.
            if ((x + 2 * z) % 9 == 0 && height > 3) {
                chunk_.setBlock(x, height - 2, z, 3);
            }
        }
    }
}

const Chunk& World::chunk() const noexcept { return chunk_; }
std::size_t World::countSolidBlocks() const noexcept { return chunk_.countSolidBlocks(); }

} // namespace LunyxGL
