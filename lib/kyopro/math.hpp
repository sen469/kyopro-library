#ifndef KYOPRO_MATH_HPP
#define KYOPRO_MATH_HPP

#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

namespace kyopro {

constexpr long long ipow(long long x, long long n) {
    assert(n >= 0);
    long long result = 1;
    while (n > 0) {
        if (n & 1) result *= x;
        n >>= 1;
        if (n) x *= x;
    }
    return result;
}

inline long long pow_mod(long long x, long long n, int m) {
    assert(n >= 0 && m >= 1);
    x %= m;
    if (x < 0) x += m;
    long long result = 1 % m;
    while (n) {
        if (n & 1) result = result * x % m;
        x = x * x % m;
        n >>= 1;
    }
    return result;
}

inline long long inv_mod(long long x, long long m) {
    assert(m >= 1);
    x %= m;
    if (x < 0) x += m;
    long long a = m, b = x, u = 0, v = 1;
    while (b) {
        long long q = a / b;
        a -= q * b;
        u -= q * v;
        std::swap(a, b);
        std::swap(u, v);
    }
    assert(a == 1);
    return u < 0 ? u + m : u;
}

inline std::pair<long long, long long> crt(const std::vector<long long>& r,
                                           const std::vector<long long>& m) {
    assert(r.size() == m.size());
    long long x = 0, period = 1;
    for (std::size_t i = 0; i < m.size(); ++i) {
        assert(m[i] > 0);
        long long y = r[i] % m[i];
        if (y < 0) y += m[i];
        long long g = std::gcd(period, m[i]);
        if ((y - x) % g != 0) return {0, 0};
        // Solve x + period * k == y (mod m[i]).
        long long mod = m[i] / g;
        if (mod == 1) continue;
        long long inv = inv_mod(period / g, mod);
        long long k = (__int128((y - x) / g) * inv) % mod;
        if (k < 0) k += mod;
        x += period * k;
        period *= mod;
    }
    return {x, period};
}

inline long long floor_sum(long long n, long long m, long long a, long long b) {
    assert(0 <= n && n < (1LL << 32) && 1 <= m && m < (1LL << 32));
    using U = unsigned long long;
    U result = 0;
    while (true) {
        long long qa = a / m - (a % m < 0);
        long long qb = b / m - (b % m < 0);
        result += U(n) * (n - 1) / 2 * qa + U(n) * qb;
        a = (a % m + m) % m;
        b = (b % m + m) % m;
        U top = U(a) * n + b;
        if (top < U(m)) break;
        n = top / m;
        b = top % m;
        std::swap(a, m);
    }
    return static_cast<long long>(result);
}

}  // namespace kyopro

#endif  // KYOPRO_MATH_HPP
