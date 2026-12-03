#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <unordered_map>

using u64 = std::uint64_t;
using Histogram = std::unordered_map<u64, u64>;
using Entry = Histogram::value_type;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Histogram frequency;
    std::array<const Entry*, 4> podium{};

    auto outranks = [](const Entry* a, const Entry* b) {
        return !b || a->second > b->second ||
            (a->second == b->second && a->first < b->first);
    };

    for (u64 id; std::cin >> id;) {
        auto& entry = *frequency.try_emplace(id, 0).first;
        ++entry.second;

        if (podium[2] && entry.second < podium[2]->second)
            continue;

        auto rank = std::find(podium.begin(), podium.end() - 1, &entry);
        *rank = &entry;

        while (rank != podium.begin() && outranks(*rank, rank[-1])) {
            std::iter_swap(rank, rank - 1);
            --rank;
        }
    }

    if (!podium[2]) {
        std::cout << 0 << '\n';
        return 0;
    }

    std::cout << podium[0]->first * podium[1]->first * podium[2]->first << '\n';
}
