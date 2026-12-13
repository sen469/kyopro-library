#ifndef KYOPRO_SCC_GRAPH_HPP
#define KYOPRO_SCC_GRAPH_HPP

#include <cassert>
#include <cstddef>
#include <vector>

namespace kyopro {

class scc_graph {
    std::vector<std::vector<int>> out_, in_;

public:
    scc_graph() = default;
    explicit scc_graph(int n) {
        assert(n >= 0);
        out_.resize(n);
        in_.resize(n);
    }

    void add_edge(int from, int to) {
        assert(0 <= from && from < int(out_.size()));
        assert(0 <= to && to < int(out_.size()));
        out_[from].push_back(to);
        in_[to].push_back(from);
    }

    std::vector<std::vector<int>> scc() const {
        int n = int(out_.size());
        std::vector<std::size_t> next(n);
        std::vector<bool> seen(n);
        std::vector<int> order, stack;
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            seen[s] = true;
            stack.push_back(s);
            while (!stack.empty()) {
                int v = stack.back();
                if (next[v] == out_[v].size()) {
                    order.push_back(v);
                    stack.pop_back();
                    continue;
                }
                int u = out_[v][next[v]++];
                if (!seen[u]) {
                    seen[u] = true;
                    stack.push_back(u);
                }
            }
        }

        // In the reverse pass, seen means not yet assigned to a component.
        std::vector<int> id(n);
        int count = 0;
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            if (!seen[*it]) continue;
            seen[*it] = false;
            stack.push_back(*it);
            while (!stack.empty()) {
                int v = stack.back();
                stack.pop_back();
                id[v] = count;
                for (int u : in_[v]) {
                    if (!seen[u]) continue;
                    seen[u] = false;
                    stack.push_back(u);
                }
            }
            ++count;
        }
        std::vector<std::vector<int>> groups(count);
        for (int v = 0; v < n; ++v) groups[id[v]].push_back(v);
        return groups;
    }
};

}  // namespace kyopro

#endif  // KYOPRO_SCC_GRAPH_HPP
