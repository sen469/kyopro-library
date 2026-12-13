#ifndef KYOPRO_TWO_SAT_HPP
#define KYOPRO_TWO_SAT_HPP

#include <cassert>
#include <limits>
#include <vector>
#include "kyopro/scc_graph.hpp"

namespace kyopro {

class two_sat {
    scc_graph graph_;
    std::vector<bool> answer_;

    static int vertices(int n) {
        assert(0 <= n && n <= std::numeric_limits<int>::max() / 2);
        return 2 * n;
    }

public:
    two_sat() = default;
    explicit two_sat(int n) : graph_(vertices(n)), answer_(n) {}

    void add_clause(int i, bool f, int j, bool g) {
        assert(0 <= i && i < int(answer_.size()));
        assert(0 <= j && j < int(answer_.size()));
        int a = 2 * i + f, b = 2 * j + g;
        graph_.add_edge(a ^ 1, b);
        graph_.add_edge(b ^ 1, a);
    }

    bool satisfiable() {
        auto groups = graph_.scc();
        std::vector<int> id(2 * answer_.size());
        for (int k = 0; k < int(groups.size()); ++k)
            for (int v : groups[k]) id[v] = k;
        for (int i = 0; i < int(answer_.size()); ++i) {
            int no = id[2 * i], yes = id[2 * i + 1];
            if (no == yes) return false;
            answer_[i] = yes > no;
        }
        return true;
    }

    std::vector<bool> answer() const { return answer_; }
};

}  // namespace kyopro

#endif  // KYOPRO_TWO_SAT_HPP
