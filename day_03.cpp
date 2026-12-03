#include <bit>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using u64 = std::uint64_t;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> grid;
    for (std::string row; std::cin >> row;)
        grid.push_back(std::move(row));

    if (grid.empty())
        return std::cout << 0 << '\n', 0;

    std::size_t H = grid.size();
    std::size_t W = grid.front().size();

    if (H > W) {
        std::vector<std::string> t(W, std::string(H, '.'));

        for (std::size_t y = 0; y < H; ++y)
            for (std::size_t x = 0; x < W; ++x)
                t[x][y] = grid[y][x];

        grid.swap(t);
        std::swap(H, W);
    }

    const std::size_t words = (W + 63) / 64;

    std::vector<std::vector<u64>> forest(
        H, std::vector<u64>(words)
    );

    for (std::size_t y = 0; y < H; ++y)
        for (std::size_t x = 0; x < W; ++x)
            forest[y][x / 64] |=
                u64(grid[y][x] == '#') << (x % 64);

    std::uint64_t answer = 0;

    for (std::size_t d = 1; d < H; ++d) {
        const std::size_t word_shift = d / 64;
        const unsigned bit_shift = d % 64;

        for (std::size_t y = 0; y + d < H; ++y) {

            auto common = [&](std::size_t w) -> u64 {
                return w < words
                    ? forest[y][w] & forest[y + d][w]
                    : 0;
            };

            for (std::size_t w = 0; w < words; ++w) {
                const std::size_t s = w + word_shift;

                u64 shifted = common(s) >> bit_shift;

                if (bit_shift)
                    shifted |= common(s + 1) << (64 - bit_shift);

                answer += std::popcount(common(w) & shifted);
            }
        }
    }

    std::cout << answer << '\n';
}
