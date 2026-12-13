#ifndef KYOPRO_SCC_GRAPH_HPP
#define KYOPRO_SCC_GRAPH_HPP

#include <cassert>
#include <algorithm>
#include <utility>
#include <vector>

namespace kyopro {

class scc_graph {
    friend class two_sat;
    int n_ = 0;
    std::vector<std::pair<int, int>> edges_;

    std::pair<int, std::vector<int>> scc_ids() const {
        std::vector<int> start(n_ + 1), to(edges_.size());
        for (auto [u, v] : edges_) ++start[u + 1];
        for (int i = 0; i < n_; ++i) start[i + 1] += start[i];
        auto next = start;
        for (auto [u, v] : edges_) to[next[u]++] = v;
        next = start;

        // Iterative Tarjan: dfs is the call stack, active holds unassigned vertices.
        std::vector<int> order(n_, -1), low(n_), id(n_), dfs, active;
        dfs.reserve(n_);
        active.reserve(n_);
        int timer = 0, count = 0;
        auto enter = [&](int v) {
            order[v] = low[v] = timer++;
            dfs.push_back(v);
            active.push_back(v);
        };
        for (int s = 0; s < n_; ++s) {
            if (order[s] != -1) continue;
            enter(s);
            while (!dfs.empty()) {
                int v = dfs.back();
                if (next[v] < start[v + 1]) {
                    int u = to[next[v]++];
                    if (order[u] == -1) enter(u);
                    else low[v] = std::min(low[v], order[u]);
                    continue;
                }
                dfs.pop_back();
                if (low[v] == order[v]) {
                    for (;;) {
                        int u = active.back();
                        active.pop_back();
                        order[u] = n_;  // Ignore edges to completed components.
                        id[u] = count;
                        if (u == v) break;
                    }
                    ++count;
                }
                if (!dfs.empty()) {
                    int p = dfs.back();
                    low[p] = std::min(low[p], low[v]);
                }
            }
        }
        for (int& x : id) x = count - 1 - x;
        return {count, std::move(id)};
    }

public:
    scc_graph() = default;
    explicit scc_graph(int n) : n_(n) { assert(n >= 0); }

    void add_edge(int from, int to) {
        assert(0 <= from && from < n_);
        assert(0 <= to && to < n_);
        edges_.emplace_back(from, to);
    }

    std::vector<std::vector<int>> scc() const {
        auto [count, id] = scc_ids();
        std::vector<std::vector<int>> groups(count);
        for (int v = 0; v < n_; ++v) groups[id[v]].push_back(v);
        return groups;
    }
};

}  // namespace kyopro

#endif  // KYOPRO_SCC_GRAPH_HPP
