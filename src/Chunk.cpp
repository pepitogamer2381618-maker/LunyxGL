#include <LunyxGL/World.hpp>
namespace LunyxGL {
Chunk::Chunk() noexcept = default;
void Chunk::setBlock(int x, int y, int z, std::uint8_t blockId) noexcept {
    if (x < 0 || x >= Size || y < 0 || y >= Size || z < 0 || z >= Size) return;
    blocks_[index(x, y, z)] = blockId;
}
std::uint8_t Chunk::getBlock(int x, int y, int z) const noexcept {
    if (x < 0 || x >= Size || y < 0 || y >= Size || z < 0 || z >= Size) return 0;
    return blocks_[index(x, y, z)];
}
std::size_t Chunk::countSolidBlocks() const noexcept {
    std::size_t count = 0;
    for (const std::uint8_t blockId : blocks_) if (blockId != 0) ++count;
    return count;
}
} // namespace LunyxGL
