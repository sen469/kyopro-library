#include <cassert>
#include <random>
#include <climits>
#include "kyopro/convolution.hpp"

int main() {
    // A small NTT prime, using all 256 available roots.
    std::vector<int> ones(128, 1);
    auto triangle = kyopro::convolution<257>(ones, ones);
    for (int i = 0; i < 255; ++i) assert(triangle[i] == std::min(i + 1, 255 - i));
    using mint = kyopro::modint998244353;
    std::mt19937 rng(469);
    for (int n : {0, 1, 31, 32, 33, 64, 65, 257}) {
        for (int m : {1, 33, 64, 101}) {
            std::vector<long long> a(n), b(m), c(n ? n + m - 1 : 0);
            for (auto& x : a) x = int(rng() % 20001) - 10000;
            for (auto& x : b) x = int(rng() % 20001) - 10000;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < m; ++j) c[i + j] += a[i] * b[j];
            assert(kyopro::convolution_ll(a, b) == c);
            std::vector<mint> x(a.begin(), a.end()), y(b.begin(), b.end());
            assert(kyopro::convolution(x, y) == std::vector<mint>(c.begin(), c.end()));
            for (auto& v : c) v = mint(v).val();
            assert(kyopro::convolution(a, b) == c);
        }
    }
    std::vector<long long> limits{LLONG_MIN, LLONG_MAX};
    assert(kyopro::convolution_ll(limits, {1}) == limits);
}
