#ifndef KYOPRO_MF_GRAPH_HPP
#define KYOPRO_MF_GRAPH_HPP

#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <vector>

namespace kyopro {

template <class Cap>
class mf_graph {
public:
    struct edge {
        int from, to;
        Cap cap, flow;
    };

private:
    std::vector<edge> edges_;
    std::vector<std::vector<int>> adj_;

    int target(int arc) const {
        const auto& e = edges_[arc / 2];
        return arc & 1 ? e.from : e.to;
    }

    Cap residual(int arc) const {
        const auto& e = edges_[arc / 2];
        return arc & 1 ? e.flow : e.cap - e.flow;
    }

    std::vector<int> levels(int s) const {
        std::vector<int> d(adj_.size(), -1);
        std::queue<int> q;
        d[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int arc : adj_[u]) {
                int v = target(arc);
                if (residual(arc) == 0 || d[v] >= 0) continue;
                d[v] = d[u] + 1;
                q.push(v);
            }
        }
        return d;
    }

public:
    mf_graph() = default;
    explicit mf_graph(int n) {
        assert(n >= 0);
        adj_.resize(n);
    }

    int add_edge(int from, int to, Cap cap) {
        assert(0 <= from && from < int(adj_.size()));
        assert(0 <= to && to < int(adj_.size()));
        assert(cap >= 0);
        int id = int(edges_.size());
        edges_.push_back({from, to, cap, 0});
        adj_[from].push_back(2 * id);
        adj_[to].push_back(2 * id + 1);
        return id;
    }

    edge get_edge(int i) const {
        assert(0 <= i && i < int(edges_.size()));
        return edges_[i];
    }

    std::vector<edge> edges() const { return edges_; }

    void change_edge(int i, Cap cap, Cap flow) {
        assert(0 <= i && i < int(edges_.size()));
        assert(0 <= flow && flow <= cap);
        edges_[i].cap = cap;
        edges_[i].flow = flow;
    }

    Cap flow(int s, int t) { return flow(s, t, std::numeric_limits<Cap>::max()); }

    Cap flow(int s, int t, Cap limit) {
        assert(0 <= s && s < int(adj_.size()));
        assert(0 <= t && t < int(adj_.size()) && s != t && limit >= 0);
        Cap total = 0;
        std::vector<int> path;
        while (total < limit) {
            auto d = levels(s);
            if (d[t] < 0) break;
            std::vector<std::size_t> next(adj_.size());
            int u = s;
            while (total < limit) {
                if (u == t) {
                    Cap amount = limit - total;
                    for (int arc : path) amount = std::min(amount, residual(arc));
                    for (int arc : path) {
                        auto& e = edges_[arc / 2];
                        if (arc & 1) e.flow -= amount;
                        else e.flow += amount;
                    }
                    total += amount;
                    path.clear();
                    u = s;
                    continue;
                }
                auto& i = next[u];
                while (i < adj_[u].size()) {
                    int arc = adj_[u][i];
                    if (residual(arc) > 0 && d[target(arc)] == d[u] + 1) break;
                    ++i;
                }
                if (i == adj_[u].size()) {
                    if (path.empty()) break;
                    u = target(path.back() ^ 1);
                    path.pop_back();
                    ++next[u];
                } else {
                    path.push_back(adj_[u][i]);
                    u = target(path.back());
                }
            }
        }
        return total;
    }

    std::vector<bool> min_cut(int s) const {
        assert(0 <= s && s < int(adj_.size()));
        auto d = levels(s);
        std::vector<bool> reachable(d.size());
        for (std::size_t i = 0; i < d.size(); ++i) reachable[i] = d[i] >= 0;
        return reachable;
    }
};

}  // namespace kyopro

#endif  // KYOPRO_MF_GRAPH_HPP
