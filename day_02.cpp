#include <algorithm>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <string_view>
#include <utility>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::string_view spectrum = "roygbv";
    auto phase = spectrum.find('r');
    auto first = spectrum.size();
    std::uint64_t revolutions = 0, instructions = 0;

    for (std::istreambuf_iterator<char> it{std::cin}, end; it != end; ++it) {
        const auto next = spectrum.find(*it);
        if (next == spectrum.npos)
            continue;

        revolutions += next <= std::exchange(phase, next);
        ++instructions;

        if (next)
            first = std::min(first, next);
    }

    std::cout << revolutions * spectrum.size() + phase << '\n'
              << instructions * spectrum.size() - (spectrum.size() - first) << '\n';
}
