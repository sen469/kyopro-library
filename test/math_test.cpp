#include <cassert>
#include <numeric>
#include <random>
#include "atcoder/math"
#include "kyopro/math.hpp"

int main() {
    std::mt19937_64 gen(469);
    assert(kyopro::crt({}, {}) == std::make_pair(0LL, 1LL));
    for (int i = 0; i < 10000; ++i) {
        long long a = gen(), b = gen(), n = gen() >> 1;
        int m = 1 + gen() % 2000000000;
        assert(kyopro::pow_mod(a, n, m) == atcoder::pow_mod(a, n, m));
        if (std::gcd(a, m) == 1)
            assert(kyopro::inv_mod(a, m) == atcoder::inv_mod(a, m));
        std::vector<long long> mods{m, 1 + b % 1000000000};
        if (mods.back() <= 0) mods.back() = 1;
        assert(kyopro::crt({a, b}, mods) == atcoder::crt({a, b}, mods));
        n >>= 31;
        assert(kyopro::floor_sum(n, m, a, b) == atcoder::floor_sum(n, m, a, b));
    }
}
