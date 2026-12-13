#ifndef KYOPRO_MF_GRAPH_HPP
#define KYOPRO_MF_GRAPH_HPP

#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace kyopro {

template <class Cap>
class mf_graph {
    // Residual adjacency and reverse Dinic search adapted from AtCoder Library (CC0).
  public:
    mf_graph() : _n(0) {}
    explicit mf_graph(int n) : _n(n), g(n) {}

    int add_edge(int from, int to, Cap cap) {
        assert(0 <= from && from < _n);
        assert(0 <= to && to < _n);
        assert(0 <= cap);
        int m = int(pos.size());
        pos.push_back({from, int(g[from].size())});
        int from_id = int(g[from].size());
        int to_id = int(g[to].size());
        if (from == to) to_id++;
        g[from].push_back(_edge{to, to_id, cap});
        g[to].push_back(_edge{from, from_id, 0});
        return m;
    }

    struct edge {
        int from, to;
        Cap cap, flow;
    };

    edge get_edge(int i) const {
        int m = int(pos.size());
        assert(0 <= i && i < m);
        auto _e = g[pos[i].first][pos[i].second];
        auto _re = g[_e.to][_e.rev];
        return edge{pos[i].first, _e.to, Cap(_e.cap + _re.cap), _re.cap};
    }
    std::vector<edge> edges() const {
        int m = int(pos.size());
        std::vector<edge> result;
        result.reserve(m);
        for (int i = 0; i < m; i++) {
            result.push_back(get_edge(i));
        }
        return result;
    }
    void change_edge(int i, Cap new_cap, Cap new_flow) {
        int m = int(pos.size());
        assert(0 <= i && i < m);
        assert(0 <= new_flow && new_flow <= new_cap);
        auto& _e = g[pos[i].first][pos[i].second];
        auto& _re = g[_e.to][_e.rev];
        _e.cap = new_cap - new_flow;
        _re.cap = new_flow;
    }

    Cap flow(int s, int t) {
        return flow(s, t, std::numeric_limits<Cap>::max());
    }
    Cap flow(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < _n);
        assert(0 <= t && t < _n);
        assert(s != t && flow_limit >= 0);
        std::vector<int> level(_n), next(_n), queue(_n), path;
        Cap total = 0;
        while (total < flow_limit) {
            std::fill(level.begin(), level.end(), -1);
            level[s] = 0;
            queue[0] = s;
            int end = 1;
            for (int i = 0; i < end && level[t] < 0; ++i) {
                int u = queue[i];
                for (auto& e : g[u]) {
                    if (!e.cap || level[e.to] >= 0) continue;
                    level[e.to] = level[u] + 1;
                    queue[end++] = e.to;
                    if (e.to == t) break;
                }
            }
            if (level[t] < 0) break;
            std::fill(next.begin(), next.end(), 0);
            int v = t;
            while (total < flow_limit) {
                if (v == s) {
                    Cap amount = flow_limit - total;
                    for (int u : path) {
                        auto& e = g[u][next[u]];
                        amount = std::min(amount, g[e.to][e.rev].cap);
                    }
                    for (int u : path) {
                        auto& e = g[u][next[u]];
                        e.cap += amount;
                        g[e.to][e.rev].cap -= amount;
                    }
                    total += amount;
                    path.clear();
                    v = t;
                    continue;
                }
                int& i = next[v];
                while (i < int(g[v].size())) {
                    auto& e = g[v][i];
                    if (level[e.to] == level[v] - 1 && g[e.to][e.rev].cap) break;
                    ++i;
                }
                if (i < int(g[v].size())) {
                    path.push_back(v);
                    v = g[v][i].to;
                } else {
                    level[v] = _n;
                    if (path.empty()) break;
                    v = path.back();
                    path.pop_back();
                    ++next[v];
                }
            }
        }
        return total;
    }

    std::vector<bool> min_cut(int s) const {
        assert(0 <= s && s < _n);
        std::vector<bool> visited(_n);
        std::queue<int> que;
        que.push(s);
        while (!que.empty()) {
            int p = que.front();
            que.pop();
            visited[p] = true;
            for (auto e : g[p]) {
                if (e.cap && !visited[e.to]) {
                    visited[e.to] = true;
                    que.push(e.to);
                }
            }
        }
        return visited;
    }

  private:
    int _n;
    struct _edge {
        int to, rev;
        Cap cap;
    };
    std::vector<std::pair<int, int>> pos;
    std::vector<std::vector<_edge>> g;
};

}  // namespace kyopro

#endif  // KYOPRO_MF_GRAPH_HPP
