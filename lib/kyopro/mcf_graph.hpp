#ifndef KYOPRO_MCF_GRAPH_HPP
#define KYOPRO_MCF_GRAPH_HPP

#include <algorithm>
#include <cassert>
#include <limits>
#include <cstddef>
#include <utility>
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
    int n_ = 0;
    std::vector<edge> edges_;
    Cost max_cost_ = 0;

public:
    mcf_graph() = default;
    explicit mcf_graph(int n) : n_(n) { assert(n >= 0); }

    int add_edge(int from, int to, Cap cap, Cost cost) {
        assert(0 <= from && from < n_);
        assert(0 <= to && to < n_);
        assert(cap >= 0 && cost >= 0);
        int id = int(edges_.size());
        edges_.push_back({from, to, cap, 0, cost});
        max_cost_ = std::max(max_cost_, cost);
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
        assert(0 <= s && s < n_ && 0 <= t && t < n_ && s != t && limit >= 0);
        // Reduced costs are bounded by n * max_cost. Keep the infinity sentinel distinct.
        if (__int128(max_cost_) * n_ < std::numeric_limits<long long>::max())
            return solve<long long>(s, t, limit);
        return solve<__int128>(s, t, limit);
    }

private:
    // CSR residual graph and primal-dual search adapted from AtCoder Library (CC0).
    template <class Wide>
    std::vector<std::pair<Cap, Cost>> solve(int s, int t, Cap flow_limit) {
        struct Arc {
            int to, rev;
            Cap cap;
            Wide cost;
        };
        std::vector<int> start(n_ + 1);
        for (const auto& e : edges_) {
            ++start[e.from + 1];
            ++start[e.to + 1];
        }
        for (int v = 0; v < n_; ++v) start[v + 1] += start[v];
        auto cursor = start;
        std::vector<Arc> arcs(2 * edges_.size());
        std::vector<int> forward;
        forward.reserve(edges_.size());
        for (const auto& e : edges_) {
            int a = cursor[e.from]++;
            int b = cursor[e.to]++;
            forward.push_back(a);
            arcs[a] = {e.to, b, e.cap, Wide(e.cost)};
            arcs[b] = {e.from, a, 0, -Wide(e.cost)};
        }

        // variants (C = maxcost):
        // -(n-1)C <= dual[s] <= dual[i] <= dual[t] = 0
        // reduced cost (= e.cost + dual[e.from] - dual[e.to]) >= 0 for all edge

        // dual_dist[i] = (dual[i], dist[i])
        std::vector<std::pair<Wide, Wide>> dual_dist(n_);
        std::vector<int> prev_e(n_);
        std::vector<bool> vis(n_);
        struct Q {
            Wide key;
            int to;
            bool operator<(Q r) const { return key > r.key; }
        };
        std::vector<int> que_min;
        std::vector<Q> que;
        auto dual_ref = [&]() {
            for (int i = 0; i < n_; i++) {
                dual_dist[i].second = std::numeric_limits<Wide>::max();
            }
            std::fill(vis.begin(), vis.end(), false);
            que_min.clear();
            que.clear();

            // que[0..heap_r) was heapified
            std::size_t heap_r = 0;

            dual_dist[s].second = 0;
            que_min.push_back(s);
            while (!que_min.empty() || !que.empty()) {
                int v;
                if (!que_min.empty()) {
                    v = que_min.back();
                    que_min.pop_back();
                } else {
                    while (heap_r < que.size()) {
                        heap_r++;
                        std::push_heap(que.begin(), que.begin() + heap_r);
                    }
                    v = que.front().to;
                    std::pop_heap(que.begin(), que.end());
                    que.pop_back();
                    heap_r--;
                }
                if (vis[v]) continue;
                vis[v] = true;
                if (v == t) break;
                // dist[v] = shortest(s, v) + dual[s] - dual[v]
                // dist[v] >= 0 (all reduced cost are positive)
                // dist[v] <= (n-1)C
                Wide dual_v = dual_dist[v].first, dist_v = dual_dist[v].second;
                for (int i = start[v]; i < start[v + 1]; i++) {
                    auto e = arcs[i];
                    if (!e.cap) continue;
                    // |-dual[e.to] + dual[v]| <= (n-1)C
                    // cost <= C - -(n-1)C + 0 = nC
                    Wide cost = e.cost - dual_dist[e.to].first + dual_v;
                    if (dual_dist[e.to].second - dist_v > cost) {
                        Wide dist_to = dist_v + cost;
                        dual_dist[e.to].second = dist_to;
                        prev_e[e.to] = e.rev;
                        if (dist_to == dist_v) {
                            que_min.push_back(e.to);
                        } else {
                            que.push_back(Q{dist_to, e.to});
                        }
                    }
                }
            }
            if (!vis[t]) {
                return false;
            }

            for (int v = 0; v < n_; v++) {
                if (!vis[v]) continue;
                // dual[v] = dual[v] - dist[t] + dist[v]
                //         = dual[v] - (shortest(s, t) + dual[s] - dual[t]) +
                //         (shortest(s, v) + dual[s] - dual[v]) = - shortest(s,
                //         t) + dual[t] + shortest(s, v) = shortest(s, v) -
                //         shortest(s, t) >= 0 - (n-1)C
                dual_dist[v].first -= dual_dist[t].second - dual_dist[v].second;
            }
            return true;
        };
        Cap flow = 0;
        Wide cost = 0, prev_cost_per_flow = -1;
        std::vector<std::pair<Cap, Cost>> result = {{Cap(0), Wide(0)}};
        while (flow < flow_limit) {
            if (!dual_ref()) break;
            Cap c = flow_limit - flow;
            for (int v = t; v != s; v = arcs[prev_e[v]].to) {
                c = std::min(c, arcs[arcs[prev_e[v]].rev].cap);
            }
            for (int v = t; v != s; v = arcs[prev_e[v]].to) {
                auto& e = arcs[prev_e[v]];
                e.cap += c;
                arcs[e.rev].cap -= c;
            }
            Wide d = -dual_dist[s].first;
            flow += c;
            cost += c * d;
            if (prev_cost_per_flow == d) {
                result.pop_back();
            }
            result.emplace_back(flow, static_cast<Cost>(cost));
            prev_cost_per_flow = d;
        }
        for (std::size_t i = 0; i < edges_.size(); ++i)
            edges_[i].flow = edges_[i].cap - arcs[forward[i]].cap;
        return result;
    }
};

}  // namespace kyopro

#endif  // KYOPRO_MCF_GRAPH_HPP
