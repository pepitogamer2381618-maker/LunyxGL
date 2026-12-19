#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
namespace LunyxGL {
class Chunk final {
public:
    static constexpr int Size = 16;
    Chunk() noexcept;
    void setBlock(int x, int y, int z, std::uint8_t blockId) noexcept;
    [[nodiscard]] std::uint8_t getBlock(int x, int y, int z) const noexcept;
    [[nodiscard]] std::size_t countSolidBlocks() const noexcept;
private:
    [[nodiscard]] static constexpr std::size_t index(int x, int y, int z) noexcept {
        return static_cast<std::size_t>(x + Size * (z + Size * y));
    }
    std::array<std::uint8_t, Size * Size * Size> blocks_{};
};
class World final {
public:
    World() noexcept;
    void generateTestTerrain() noexcept;
    [[nodiscard]] const Chunk& chunk() const noexcept;
    [[nodiscard]] std::size_t countSolidBlocks() const noexcept;
private:
    Chunk chunk_{};
};
} // namespace LunyxGL
