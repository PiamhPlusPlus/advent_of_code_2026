
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::map<int, std::set<int>> g;
    for (std::string s; std::cin >> s;) {
        for (char& c : s) if (c == '-' || c == ',') c = ' ';
        std::istringstream in(s);
        int u, v;
        in >> u;
        while (in >> v) g[u].insert(v), g[v].insert(u);
    }
    auto bfs = [&](int start) {
        std::map<int, int> d{{start, 0}};
        std::vector<int> q{start};
        for (std::size_t i = 0; i < q.size(); ++i)
            for (int v : g.at(q[i]))
                if (d.emplace(v, d.at(q[i]) + 1).second) q.push_back(v);
        return d;
    };
    std::vector<int> c;
    for (const auto& [u, adj] : g)
        if (adj.size() == 2) c.push_back(u);
    auto a = bfs(c[0]);
    int k = c[1];
    for (int u : c) if (u != c[0] && a.at(u) < a.at(k)) k = u;
    auto b = bfs(k);
    for (const auto& [u, d] : a)
        if (d == a.at(k) && b.at(u) == d) std::cout << u << '\n';

    auto delta = [&](int u) { return std::pair{a.at(u) - a.at(1), b.at(u) - b.at(1)}; };
    auto cross = [](auto u, auto v) { return 1LL * u.first * v.second - 1LL * u.second * v.first; };
    auto u = delta(2), v = delta(3), w = delta(2026);
    auto D = cross(u, v), P = cross(w, v), Q = cross(u, w);
    auto coord = [&](int x, int y, int z) { return x + ((y - x) * P + (z - x) * Q) / D; };
    std::cout << coord(47, 29, 56) << ',' << coord(30, 59, 35) << '\n';
}
