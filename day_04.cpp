
#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

using Word = std::uint64_t;
using Planes = std::array<Word, 4>;

std::size_t period(std::string_view s) {
    const auto n = s.size();
    std::vector<Planes> blocks((n + 63) / 64 + 1);

    for (std::size_t i = 0; i < n; ++i) {
        if (s[i] == '?') continue;
        const auto c = std::string_view("roygbv").find(s[i]);
        const Word bit = Word{1} << (i % 64);
        auto& b = blocks[i / 64];
        b[0] |= bit;
        for (unsigned k = 0; k < 3; ++k)
            if ((c >> k) & 1) b[k + 1] |= bit;
    }

    const auto conflict = [&](std::size_t d) {
        const auto q = d / 64;
        const auto r = d % 64;
        const auto count = (n - d + 63) / 64;

        for (std::size_t i = 0; i < count; ++i) {
            const auto& a = blocks[i];
            auto b = blocks[i + q];

            if (r)
                for (unsigned k = 0; k < 4; ++k)
                    b[k] = (b[k] >> r) |
                           (blocks[i + q + 1][k] << (64 - r));

            if ((a[0] & b[0]) &
                ((a[1] ^ b[1]) | (a[2] ^ b[2]) | (a[3] ^ b[3])))
                return true;
        }
        return false;
    };

    std::vector<std::int8_t> bad(n, -1);

    for (std::size_t p = 1; p < n; ++p) {
        bool valid = true;

        for (std::size_t d = p; d < n; d += p) {
            if (bad[d] < 0) bad[d] = conflict(d);
            if (bad[d]) {
                valid = false;
                break;
            }
        }

        if (valid) return p;
    }

    return n;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string joined;
    std::uint64_t part1 = 0;

    for (std::string s; std::cin >> s;) {
        part1 += period(s);
        joined += s;
    }

    std::cout << part1 << '\n' << period(joined) << '\n';
}
