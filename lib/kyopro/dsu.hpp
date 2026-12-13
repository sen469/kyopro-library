#ifndef KYOPRO_DSU_HPP
#define KYOPRO_DSU_HPP

#include <algorithm>
#include <cassert>
#include <vector>

namespace kyopro {

class dsu {
    std::vector<int> parent_;

public:
    dsu() = default;
    explicit dsu(int n) {
        assert(n >= 0);
        parent_.assign(n, -1);
    }

    int leader(int a) {
        assert(0 <= a && a < int(parent_.size()));
        int root = a;
        while (parent_[root] >= 0) root = parent_[root];
        while (a != root) {
            int next = parent_[a];
            parent_[a] = root;
            a = next;
        }
        return root;
    }

    int merge(int a, int b) {
        a = leader(a);
        b = leader(b);
        if (a == b) return a;
        if (parent_[a] > parent_[b]) std::swap(a, b);
        parent_[a] += parent_[b];
        parent_[b] = a;
        return a;
    }

    bool same(int a, int b) { return leader(a) == leader(b); }
    int size(int a) { return -parent_[leader(a)]; }

    std::vector<std::vector<int>> groups() {
        int n = int(parent_.size());
        std::vector<int> index(n);
        std::vector<std::vector<int>> result;
        for (int i = 0; i < n; ++i) {
            if (parent_[i] >= 0) continue;
            index[i] = int(result.size());
            result.emplace_back();
            result.back().reserve(-parent_[i]);
        }
        for (int i = 0; i < n; ++i) result[index[leader(i)]].push_back(i);
        return result;
    }
};

}  // namespace kyopro

#endif  // KYOPRO_DSU_HPP
