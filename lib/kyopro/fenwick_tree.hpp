#ifndef KYOPRO_FENWICK_TREE_HPP
#define KYOPRO_FENWICK_TREE_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

namespace kyopro {

namespace internal {

template <class T, bool SignedIntegral = std::is_integral<T>::value && std::is_signed<T>::value>
struct fenwick_storage {
    using type = T;
};

template <class T>
struct fenwick_storage<T, true> {
    using type = typename std::make_unsigned<T>::type;
};

#ifdef __SIZEOF_INT128__
// Strict C++17 mode need not recognize __int128 in the standard type traits.
template <bool SignedIntegral>
struct fenwick_storage<__int128_t, SignedIntegral> {
    using type = __uint128_t;
};
#endif

}  // namespace internal

template <class T>
class fenwick_tree {
    using U = typename internal::fenwick_storage<T>::type;
    std::vector<U> data_;

    U prefix_sum(int r) const {
        U result = U(0);
        for (std::size_t i = static_cast<std::size_t>(r); i > 0; i -= i & -i) {
            result += data_[i - 1];
        }
        return result;
    }

public:
    fenwick_tree() = default;

    explicit fenwick_tree(int n) {
        assert(0 <= n);
        data_.assign(static_cast<std::size_t>(n), U(0));
    }

    void add(int p, T x) {
        assert(0 <= p && static_cast<std::size_t>(p) < data_.size());
        for (std::size_t i = static_cast<std::size_t>(p) + 1; i <= data_.size(); i += i & -i) {
            data_[i - 1] += U(x);
        }
    }

    T sum(int l, int r) const {
        assert(0 <= l && l <= r && static_cast<std::size_t>(r) <= data_.size());
        U result = prefix_sum(r) - prefix_sum(l);
        return T(result);
    }
};

}  // namespace kyopro

#endif  // KYOPRO_FENWICK_TREE_HPP
