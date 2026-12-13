#ifndef KYOPRO_CONVOLUTION_HPP
#define KYOPRO_CONVOLUTION_HPP

#include <algorithm>
#include <cassert>
#include <type_traits>
#include <vector>
#include "kyopro/modint.hpp"

namespace kyopro {
namespace internal {

template <class Mint>
void ntt_transform(std::vector<Mint>& a, Mint root) {
    int n = int(a.size());
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j |= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int half = 1; half < n; half *= 2) {
        Mint step = root.pow(n / (2 * half));
        for (int i = 0; i < n; i += 2 * half) {
            Mint w = 1;
            for (int j = i; j < i + half; ++j) {
                Mint v = a[j + half] * w;
                a[j + half] = a[j] - v;
                a[j] += v;
                w *= step;
            }
        }
    }
}

}  // namespace internal

template <class mint, std::enable_if_t<std::is_same_v<mint, static_modint<mint::mod()>>, int> = 0>
std::vector<mint> convolution(std::vector<mint> a, std::vector<mint> b) {
    constexpr int M = mint::mod();
    if (a.empty() || b.empty()) return {};
    std::size_t len = a.size() + b.size() - 1;
    if (std::min(a.size(), b.size()) <= 32) {
        std::vector<mint> c(len);
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j) c[i + j] += a[i] * b[j];
        return c;
    }
    int n = 1;
    while (std::size_t(n) < len) n *= 2;
    assert((M - 1) % n == 0);
    // A quadratic non-residue has the full power-of-two part of the order.
    mint g = 2;
    while (g.pow((M - 1) / 2) == 1) ++g;
    mint root = g.pow((M - 1) / n);
    a.resize(n);
    b.resize(n);
    internal::ntt_transform(a, root);
    internal::ntt_transform(b, root);
    for (int i = 0; i < n; ++i) a[i] *= b[i];
    internal::ntt_transform(a, root.inv());
    a.resize(len);
    mint scale = mint(n).inv();
    for (auto& x : a) x *= scale;
    return a;
}

template <unsigned M = 998244353, class T,
          std::enable_if_t<std::is_integral_v<T> || std::is_same_v<T, __int128> ||
                           std::is_same_v<T, unsigned __int128>, int> = 0>
std::vector<T> convolution(const std::vector<T>& a, const std::vector<T>& b) {
    using vec = std::vector<static_modint<M>>;
    auto c = kyopro::convolution(vec(a.begin(), a.end()), vec(b.begin(), b.end()));
    std::vector<T> result;
    result.reserve(c.size());
    for (auto x : c) result.push_back(T(x.val()));
    return result;
}

inline std::vector<long long> convolution_ll(const std::vector<long long>& a,
                                             const std::vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= (1u << 24));
    constexpr long long p = 167772161, q = 469762049, r = 754974721;
    auto x = kyopro::convolution<p>(a, b);
    auto y = kyopro::convolution<q>(a, b);
    auto z = kyopro::convolution<r>(a, b);
    long long inv_p = kyopro::inv_mod(p, q), inv_pq = kyopro::inv_mod(p * q, r);
    constexpr __int128 period = __int128(p) * q * r;
    for (std::size_t i = 0; i < x.size(); ++i) {
        long long k = (y[i] - x[i] + q) * inv_p % q;
        long long v = x[i] + p * k;
        long long t = (z[i] - v % r + r) * inv_pq % r;
        __int128 value = v + __int128(p * q) * t;
        if (value > period / 2) value -= period;
        x[i] = static_cast<long long>(value);
    }
    return x;
}

}  // namespace kyopro

#endif  // KYOPRO_CONVOLUTION_HPP
