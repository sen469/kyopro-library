#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

#include "atcoder/fenwicktree.hpp"
#include "atcoder/modint.hpp"
#include "kyopro/fenwick_tree.hpp"

template <class T, class Accumulator = T>
void random_test() {
    std::mt19937 rng(469);
    for (int n : {0, 1, 2, 3, 7, 8, 9, 31, 32, 33, 73}) {
        kyopro::fenwick_tree<T> tree(n);
        atcoder::fenwick_tree<T> acl(n);
        std::vector<Accumulator> values(n, Accumulator(0));
        for (int step = 0; step < 350; step++) {
            if (n != 0) {
                int p = rng() % n;
                T delta = T(static_cast<int>(rng() % 2001) - 1000);
                tree.add(p, delta);
                acl.add(p, delta);
                values[p] += Accumulator(delta);
            }
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (r < l) std::swap(l, r);
            Accumulator expected = Accumulator(0);
            for (int i = l; i < r; i++) expected += values[i];
            const auto& view = tree;
            assert(view.size() == n);
            auto snapshot = view.to_vec();
            assert(view.to_vec(l, r) == std::vector<T>(snapshot.begin() + l, snapshot.begin() + r));
            assert(snapshot.size() == values.size());
            for (int i = 0; i < n; ++i) {
                assert(view.get(i) == T(values[i]));
                assert(snapshot[i] == T(values[i]));
            }
            assert(view.sum(l, r) == T(expected));
            assert(view.sum(l, r) == acl.sum(l, r));
            assert(view.sum(l, l) == T(0));
            expected = Accumulator(0);
            for (auto x : values) expected += x;
            assert(view.sum(0, n) == T(expected));
        }
    }
}

int main() {
    const kyopro::fenwick_tree<long long> empty;
    assert(empty.size() == 0);
    assert(empty.to_vec().empty());
    assert(empty.sum(0, 0) == 0);
    kyopro::fenwick_tree<long long> tree(5);
    assert(tree.sum(0, 5) == 0);
    tree.add(0, 3);
    tree.add(4, 7);
    tree.add(0, -1);
    assert(tree.sum(0, 5) == 9);
    assert(tree.sum(1, 4) == 0);
    assert(tree.sum(4, 5) == 7);
    auto copy = tree;
    copy.add(0, 10);
    assert(copy.sum(0, 1) == 12);
    assert(tree.sum(0, 1) == 2);

    random_test<int, unsigned int>();
    random_test<unsigned int>();
    random_test<long long, unsigned long long>();
    random_test<unsigned long long>();
    random_test<atcoder::modint998244353>();
    atcoder::modint::set_mod(17);
    random_test<atcoder::modint>();

    {
        kyopro::fenwick_tree<int> fw(3);
        atcoder::fenwick_tree<int> acl(3);
        int maximum = std::numeric_limits<int>::max();
        int minimum = std::numeric_limits<int>::min();
        fw.add(0, maximum);
        fw.add(1, maximum);
        fw.add(2, minimum);
        acl.add(0, maximum);
        acl.add(1, maximum);
        acl.add(2, minimum);
        for (int l = 0; l <= 3; l++) {
            for (int r = l; r <= 3; r++) assert(fw.sum(l, r) == acl.sum(l, r));
        }
        assert(fw.sum(0, 2) == -2);
        assert(fw.get(1) == maximum);
        assert(fw.to_vec() == std::vector<int>({maximum, maximum, minimum}));
        assert(fw.sum(0, 3) == maximum - 1);
    }
    {
        kyopro::fenwick_tree<unsigned long long> fw(2);
        fw.add(0, std::numeric_limits<unsigned long long>::max());
        fw.add(1, 1);
        assert(fw.sum(0, 2) == 0);
        assert(fw.sum(1, 2) == 1);
    }
#ifdef __SIZEOF_INT128__
    random_test<__int128_t, __uint128_t>();
    random_test<__uint128_t>();
    __int128_t large = __int128_t(1) << 100;
    __int128_t maximum = ((__int128_t(1) << 126) - 1) + (__int128_t(1) << 126);
    __int128_t minimum = -maximum - 1;
    kyopro::fenwick_tree<__int128_t> wide(3);
    wide.add(0, large);
    wide.add(1, -large);
    wide.add(2, minimum);
    assert(wide.sum(0, 2) == 0);
    assert(wide.sum(2, 3) == minimum);
    wide.add(0, maximum);
    wide.add(1, maximum);
    assert(wide.sum(0, 2) == -2);
#endif
}
