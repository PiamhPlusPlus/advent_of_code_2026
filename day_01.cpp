#include <array>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <utility>

using u64 = std::uint64_t;
using Histogram = std::unordered_map<u64, u64>;
using Entry = Histogram::value_type;
using Podium = std::array<const Entry*, 3>;

void offer(Podium& podium, const Entry* candidate, bool most) {
    for (auto& slot : podium) {
        if (!slot || (candidate->second == slot->second
            ? candidate->first < slot->first
            : (most ? candidate->second > slot->second
                    : candidate->second < slot->second)))
            std::swap(candidate, slot);

        if (!candidate)
            break;
    }
}

u64 product(const Podium& podium) {
    return podium[2]
        ? podium[0]->first * podium[1]->first * podium[2]->first
        : 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Histogram frequency;
    for (u64 id; std::cin >> id;)
        ++frequency[id];

    Podium common{}, rare{};
    for (const auto& entry : frequency) {
        offer(common, &entry, true);
        offer(rare, &entry, false);
    }

    std::cout << product(common) << '\n'
              << product(rare) << '\n';
}
