#include <cassert>
#include <random>
#include "kyopro/mcf_graph.hpp"
#include "atcoder/mincostflow"

int main() {
    {
        kyopro::mcf_graph<int, long long> wide(3);
        auto max = std::numeric_limits<long long>::max();
        wide.add_edge(0, 1, 1, max - 1);
        wide.add_edge(1, 2, 1, 1);
        assert(wide.flow(0, 2) == std::make_pair(1, max));
    }
    std::mt19937 rng(469);
    for (int n = 2; n < 12; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            kyopro::mcf_graph<int, long long> g(n);
            atcoder::mcf_graph<int, long long> ref(n);
            for (int i = 0; i < 35; ++i) {
                int u = rng() % n, v = rng() % n, cap = rng() % 5, cost = rng() % 7;
                assert(g.add_edge(u, v, cap, cost) == i);
                ref.add_edge(u, v, cap, cost);
                assert(g.get_edge(i).cost == cost);
            }
            auto copy = g;
            int limit = rng() % 20;
            auto points = g.slope(0, n - 1, limit);
            assert(points == ref.slope(0, n - 1, limit));
            assert(copy.flow(0, n - 1, limit) == points.back());
            long long cost = 0;
            for (auto e : g.edges()) {
                assert(0 <= e.flow && e.flow <= e.cap);
                cost += e.flow * e.cost;
            }
            assert(cost == points.back().second);
        }
    }
    kyopro::mcf_graph<long long, long long> g(2);
    g.add_edge(0, 1, 2, 3);
    g.add_edge(0, 1, 4, 3);
    auto copy = g;
    assert(g.slope(0, 1).size() == 2);
    assert(copy.flow(0, 1) == std::make_pair(6LL, 18LL));
}
