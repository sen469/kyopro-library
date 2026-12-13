#ifndef KYOPRO_MCF_GRAPH_HPP
#define KYOPRO_MCF_GRAPH_HPP

#include <algorithm>
#include <cassert>
#include <limits>
#include <functional>
#include <utility>
#include <queue>
#include <vector>

namespace kyopro {

template <class Cap, class Cost>
class mcf_graph {
public:
    struct edge {
        int from, to;
        Cap cap, flow;
        Cost cost;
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

public:
    mcf_graph() = default;
    explicit mcf_graph(int n) {
        assert(n >= 0);
        adj_.resize(n);
    }

    int add_edge(int from, int to, Cap cap, Cost cost) {
        assert(0 <= from && from < int(adj_.size()));
        assert(0 <= to && to < int(adj_.size()));
        assert(cap >= 0 && cost >= 0);
        int id = int(edges_.size());
        edges_.push_back({from, to, cap, 0, cost});
        adj_[from].push_back(2 * id);
        adj_[to].push_back(2 * id + 1);
        return id;
    }

    edge get_edge(int i) const {
        assert(0 <= i && i < int(edges_.size()));
        return edges_[i];
    }

    std::vector<edge> edges() const { return edges_; }

    std::pair<Cap, Cost> flow(int s, int t) { return slope(s, t).back(); }
    std::pair<Cap, Cost> flow(int s, int t, Cap limit) { return slope(s, t, limit).back(); }

    std::vector<std::pair<Cap, Cost>> slope(int s, int t) {
        return slope(s, t, std::numeric_limits<Cap>::max());
    }

    std::vector<std::pair<Cap, Cost>> slope(int s, int t, Cap limit) {
        int n = int(adj_.size());
        assert(0 <= s && s < n && 0 <= t && t < n && s != t && limit >= 0);
        using Wide = __int128;
        using Item = std::pair<Wide, int>;
        constexpr Wide inf = Wide(1) << 120;
        std::vector<Wide> potential(n), dist(n);
        std::vector<int> prev(n);
        std::vector<std::pair<Cap, Cost>> result{{0, 0}};
        Cap sent = 0;
        Wide total = 0, last = -1;
        while (sent < limit) {
            std::fill(dist.begin(), dist.end(), inf);
            std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
            dist[s] = 0;
            q.emplace(0, s);
            while (!q.empty()) {
                auto [d, u] = q.top();
                q.pop();
                if (d != dist[u]) continue;
                for (int arc : adj_[u]) {
                    if (!residual(arc)) continue;
                    int v = target(arc);
                    Wide cost = edges_[arc / 2].cost;
                    if (arc & 1) cost = -cost;
                    Wide next = d + cost + potential[u] - potential[v];
                    if (next >= dist[v]) continue;
                    dist[v] = next;
                    prev[v] = arc;
                    q.emplace(next, v);
                }
            }
            if (dist[t] == inf) break;
            for (int v = 0; v < n; ++v)
                if (dist[v] != inf) potential[v] += dist[v];

            Cap amount = limit - sent;
            for (int v = t; v != s; v = target(prev[v] ^ 1))
                amount = std::min(amount, residual(prev[v]));
            for (int v = t; v != s; v = target(prev[v] ^ 1)) {
                auto& e = edges_[prev[v] / 2];
                if (prev[v] & 1) e.flow -= amount;
                else e.flow += amount;
            }
            Wide unit = potential[t] - potential[s];
            sent += amount;
            total += unit * amount;
            if (unit == last) result.pop_back();
            result.emplace_back(sent, Cost(total));
            last = unit;
        }
        return result;
    }
};

}  // namespace kyopro

#endif  // KYOPRO_MCF_GRAPH_HPP
