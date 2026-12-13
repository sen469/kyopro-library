#ifndef KYOPRO_MODINT_HPP
#define KYOPRO_MODINT_HPP

#include <cassert>
#include <type_traits>
#include "kyopro/math.hpp"

namespace kyopro {
namespace internal {

template <int M>
struct fixed_modulus {
    static_assert(M > 0);
    static constexpr int mod() { return M; }
protected:
    static unsigned reduce(unsigned long long x) { return x % M; }
};

template <int Id>
struct variable_modulus {
private:
    inline static int modulus = 998244353;
    inline static unsigned long long reciprocal = ~0ULL / 998244353 + 1;

protected:
    static unsigned reduce(unsigned long long x) {
        // Barrett: the estimated quotient is exact or one too large.
        unsigned long long q = (static_cast<unsigned __int128>(x) * reciprocal) >> 64;
        unsigned long long product = q * modulus;
        return static_cast<unsigned>(x - product + (x < product ? modulus : 0));
    }

public:
    static int mod() { return modulus; }
    static void set_mod(int m) {
        assert(m > 0);
        modulus = m;
        reciprocal = ~0ULL / m + 1;
    }
};

template <class Policy>
class modular_integer : public Policy {
    using mint = modular_integer;
    unsigned value_ = 0;

public:
    using Policy::mod;
    modular_integer() = default;

    template <class T, std::enable_if_t<std::is_integral_v<T> ||
              std::is_same_v<T, __int128> || std::is_same_v<T, unsigned __int128>, int> = 0>
    modular_integer(T x) {
        long long r = x % mod();
        value_ = r < 0 ? r + mod() : r;
    }

    static mint raw(int x) {
        assert(0 <= x && x < mod());
        mint a;
        a.value_ = x;
        return a;
    }

    int val() const { return int(value_); }

    mint& operator+=(mint b) {
        value_ += b.value_;
        if (value_ >= unsigned(mod())) value_ -= mod();
        return *this;
    }
    mint& operator-=(mint b) {
        if (value_ < b.value_) value_ += mod();
        value_ -= b.value_;
        return *this;
    }
    mint& operator*=(mint b) {
        value_ = Policy::reduce(1ULL * value_ * b.value_);
        return *this;
    }
    mint& operator/=(mint b) { return *this *= b.inv(); }

    mint& operator++() { return *this += 1; }
    mint& operator--() { return *this -= 1; }
    mint operator++(int) {
        mint old = *this;
        ++*this;
        return old;
    }
    mint operator--(int) {
        mint old = *this;
        --*this;
        return old;
    }

    mint operator+() const { return *this; }
    mint operator-() const { return raw(value_ ? mod() - val() : 0); }
    mint pow(long long n) const { return raw(kyopro::pow_mod(val(), n, mod())); }
    mint inv() const { return raw(kyopro::inv_mod(val(), mod())); }

    friend mint operator+(mint a, mint b) { return a += b; }
    friend mint operator-(mint a, mint b) { return a -= b; }
    friend mint operator*(mint a, mint b) { return a *= b; }
    friend mint operator/(mint a, mint b) { return a /= b; }
    friend bool operator==(mint a, mint b) { return a.value_ == b.value_; }
    friend bool operator!=(mint a, mint b) { return !(a == b); }
};

}  // namespace internal

template <int M>
using static_modint = internal::modular_integer<internal::fixed_modulus<M>>;
template <int Id>
using dynamic_modint = internal::modular_integer<internal::variable_modulus<Id>>;

using modint998244353 = static_modint<998244353>;
using modint1000000007 = static_modint<1000000007>;
using modint = dynamic_modint<-1>;

}  // namespace kyopro

#endif  // KYOPRO_MODINT_HPP
