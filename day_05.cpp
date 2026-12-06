
#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>
using I = long long;
I oct(I x) { return x ? 10 * oct(x / 8) + x % 8 : 0; }
I press(I x, const std::string& b) {
    if (b == "oct") return oct(x);
    if (b == "bksp") return x / 10;
    if (b[0] == '*') return x * std::stoll(b.substr(1));
    if (b[0] == '/') return x / std::stoll(b.substr(1));
    auto s = std::to_string(x);
    if (b.size() == 4 && b[1] == '-') std::replace(s.begin(), s.end(), b[0], b.back());
    else s += b;
    return std::stoll(s);
}
int main() {
    std::vector<std::string> buttons;
    for (std::string b; std::cin >> b;) buttons.push_back(b.substr(1, b.size() - 2));
    for (bool bounded : {false, true}) {
        std::unordered_set<I> seen{0}; std::vector<I> q{0}; I sum = 0;
        for (int d = 0; !q.empty() && (bounded || d < 3); ++d)
            for (I x : std::exchange(q, {}))
                for (const auto& b : buttons)
                    if (I y = press(x, b); (!bounded || y < 10000) && seen.insert(y).second)
                        q.push_back(y), sum += y;
        std::cout << sum << '\n';
    }
}
