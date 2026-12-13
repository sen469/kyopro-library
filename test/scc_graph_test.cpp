#include <cassert>
#include <random>
#include "kyopro/scc_graph.hpp"

int main() {
    assert(kyopro::scc_graph().scc().empty());
    std::mt19937 rng(469);
    for (int n = 1; n <= 16; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            kyopro::scc_graph g(n);
            bool reach[16][16] = {};
            for (int i = 0; i < n; ++i) reach[i][i] = true;
            for (int m = rng() % (4 * n); m; --m) {
                int u = rng() % n, v = rng() % n;
                g.add_edge(u, v);
                reach[u][v] = true;
            }
            for (int k = 0; k < n; ++k)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        reach[i][j] |= reach[i][k] && reach[k][j];
            auto groups = g.scc();
            assert(groups == g.scc());
            std::vector<int> id(n, -1);
            for (int i = 0; i < int(groups.size()); ++i) {
                assert(!groups[i].empty());
                for (int v : groups[i]) {
                    assert(id[v] == -1);
                    id[v] = i;
                }
            }
            for (int i = 0; i < n; ++i) {
                assert(id[i] >= 0);
                for (int j = 0; j < n; ++j) {
                    assert((id[i] == id[j]) == (reach[i][j] && reach[j][i]));
                    if (reach[i][j]) assert(id[i] <= id[j]);
                }
            }
        }
    }
    kyopro::scc_graph chain(200000);
    for (int i = 1; i < 200000; ++i) chain.add_edge(i - 1, i);
    assert(chain.scc().size() == 200000);
    chain.add_edge(199999, 0);
    assert(chain.scc().size() == 1);
}
