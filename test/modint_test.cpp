#include <cassert>
#include <numeric>
#include <random>
#include "kyopro/modint.hpp"
#include "atcoder/modint"

template <class T, class U>
void check() {
    std::mt19937_64 rng(469);
    for (int i = 0; i < 1000; ++i) {
        long long x = rng(), y = rng();
        T a = x, b = y;
        U c = x, d = y;
        assert(a.val() == c.val());
        assert((a + b).val() == (c + d).val());
        assert((a - b).val() == (c - d).val());
        assert((a * b).val() == (c * d).val());
        if (std::gcd(b.val(), T::mod()) == 1)
            assert((a / b).val() == (c / d).val());
        assert(a.pow(i).val() == c.pow(i).val());
        assert(-a + a == 0 && T::raw(a.val()) == a);
        assert((a++).val() == c.val());
        assert(a == 1 + T(x));
        assert(--a == x);
        assert((a--).val() == c.val());
        assert(++a == x);
    }
}

int main() {
    static_assert(kyopro::modint998244353::mod() == 998244353);
    check<kyopro::modint998244353, atcoder::modint998244353>();
    for (int m : {1, 2, 12, 17, 1000000007, 2000000000}) {
        kyopro::modint::set_mod(m);
        atcoder::modint::set_mod(m);
        check<kyopro::modint, atcoder::modint>();
        assert(kyopro::dynamic_modint<0>::mod() == 998244353);
    }
    using mint = kyopro::modint1000000007;
    assert(mint(-(__int128(1) << 100)) == -mint(2).pow(100));
}
