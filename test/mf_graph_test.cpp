#include <cassert>
#include <random>
#include "kyopro/mf_graph.hpp"
#include "atcoder/maxflow"

int main() {
    std::mt19937 rng(469);
    for (int n = 2; n <= 15; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            kyopro::mf_graph<int> g(n);
            atcoder::mf_graph<int> ref(n);
            for (int i = 0; i < 50; ++i) {
                int u = rng() % n, v = rng() % n, c = rng() % 10;
                assert(g.add_edge(u, v, c) == i);
                ref.add_edge(u, v, c);
            }
            int expected = ref.flow(0, n - 1);
            int f = g.flow(0, n - 1, 3);
            assert(f == std::min(3, expected));
            assert(g.flow(0, n - 1) == expected - f);
            auto cut = g.min_cut(0);
            int cap = 0;
            std::vector<int> net(n);
            for (auto e : g.edges()) {
                assert(0 <= e.flow && e.flow <= e.cap);
                net[e.from] += e.flow;
                net[e.to] -= e.flow;
                if (cut[e.from] && !cut[e.to]) cap += e.cap;
            }
            assert(cap == expected);
            assert(net[0] == expected && net[n - 1] == -expected);
            for (int i = 1; i < n - 1; ++i) assert(net[i] == 0);
        }
    }
    kyopro::mf_graph<long long> chain(200000);
    for (int i = 1; i < 200000; ++i) chain.add_edge(i - 1, i, 2);
    chain.change_edge(0, 1, 0);
    assert(chain.flow(0, 199999) == 1);
    assert(chain.get_edge(0).flow == 1);
}
