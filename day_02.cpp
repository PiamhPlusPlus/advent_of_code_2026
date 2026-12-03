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
    std::uint64_t revolutions = 0;

    for (std::istreambuf_iterator<char> it{std::cin}, end; it != end; ++it)
        if (const auto next = spectrum.find(*it); next != spectrum.npos)
            revolutions += next <= std::exchange(phase, next);

    std::cout << revolutions * spectrum.size() + phase << '\n';
}
