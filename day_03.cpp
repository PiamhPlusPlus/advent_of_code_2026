#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using i = std::ptrdiff_t;
using u64 = std::uint64_t;

struct Point { i x, y; };

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> forest;
    std::array<std::vector<Point>, 2> trees;

    for (std::string row; std::cin >> row;) {
        const i y = static_cast<i>(forest.size());

        for (i x = 0; x < static_cast<i>(row.size()); ++x)
            if (row[x] == '#')
                trees[(x ^ y) & 1].push_back({x, y});

        forest.push_back(row);
    }

    const i width = forest.empty() ? 0
        : static_cast<i>(forest.front().size());

    u64 aligned = 0, total = 0;

    for (const auto& group : trees)
        for (auto p = group.begin(); p != group.end(); ++p)
            for (auto q = p + 1; q != group.end(); ++q) {
                const auto [x, y] = *p;
                const i dx = q->x - x, dy = q->y - y;

                if (dy < dx || dy <= -dx)
                    continue;

                const i a = (dy + dx) / 2;
                const i b = (dy - dx) / 2;

                if (x < b || x + a >= width)
                    continue;

                if (forest[y + a][x - b] == '#' &&
                    forest[y + b][x + a] == '#') {
                    ++total;
                    aligned += b == 0;
                }
            }

    std::cout << aligned << '\n' << total << '\n';
}
