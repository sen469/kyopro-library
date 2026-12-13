#include <cassert>
#include <random>
#include "kyopro/dsu.hpp"
#include "atcoder/dsu"

int main() {
    assert(kyopro::dsu().groups().empty());
    std::mt19937 rng(469);
    for (int n : {1, 2, 17, 100}) {
        kyopro::dsu a(n);
        atcoder::dsu b(n);
        assert(a.groups() == b.groups());
        for (int i = 0; i < 500; ++i) {
            int x = rng() % n, y = rng() % n;
            assert(a.same(x, y) == b.same(x, y));
            assert(a.merge(x, y) == b.merge(x, y));
            assert(a.leader(y) == b.leader(y));
            assert(a.size(x) == b.size(x));
            assert(a.groups() == b.groups());
        }
    }
}
