#ifndef KYOPRO_STRING_HPP
#define KYOPRO_STRING_HPP

#include <algorithm>
#include <cassert>
#include <numeric>
#include <string>
#include <vector>

namespace kyopro {

inline std::vector<int> suffix_array(const std::vector<int>& s, int upper) {
    assert(upper >= 0);
    int n = int(s.size());
    if (!n) return {};
    std::vector<int> sa(n), rank(n), next(n), order(n);
    std::vector<int> count(std::size_t(upper) + 1);
    for (int x : s) {
        assert(0 <= x && x <= upper);
        ++count[x];
    }
    std::partial_sum(count.begin(), count.end(), count.begin());
    for (int i = n - 1; i >= 0; --i) sa[--count[s[i]]] = i;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (s[sa[i]] != s[sa[i - 1]]) ++classes;
        rank[sa[i]] = classes - 1;
    }
    for (int len = 1; classes < n; len *= 2) {
        // Sort by the second half first, with missing halves before real ones.
        int k = 0;
        for (int i = n - len; i < n; ++i) order[k++] = i;
        for (int i : sa) if (i >= len) order[k++] = i - len;
        count.assign(classes, 0);
        for (int x : rank) ++count[x];
        std::partial_sum(count.begin(), count.end(), count.begin());
        for (int i = n - 1; i >= 0; --i) {
            int p = order[i];
            sa[--count[rank[p]]] = p;
        }
        auto second = [&](int i) { return i < n - len ? rank[i + len] : -1; };
        classes = 1;
        next[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = sa[i - 1], b = sa[i];
            if (rank[a] != rank[b] || second(a) != second(b)) ++classes;
            next[b] = classes - 1;
        }
        rank.swap(next);
        if (len >= n - len) break;
    }
    return sa;
}

template <class T>
std::vector<int> suffix_array(const std::vector<T>& s) {
    int n = int(s.size());
    if (!n) return {};
    std::vector<int> order(n), code(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return s[a] < s[b]; });
    int upper = 0;
    for (int i = 1; i < n; ++i) {
        if (s[order[i - 1]] < s[order[i]]) ++upper;
        code[order[i]] = upper;
    }
    return suffix_array(code, upper);
}

inline std::vector<int> suffix_array(const std::string& s) {
    std::vector<int> code;
    code.reserve(s.size());
    for (unsigned char c : s) code.push_back(c);
    return suffix_array(code, 255);
}

template <class T>
std::vector<int> lcp_array(const std::vector<T>& s, const std::vector<int>& sa) {
    int n = int(s.size());
    assert(n > 0 && int(sa.size()) == n);
    std::vector<int> rank(n), lcp(n - 1);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; ++i) {
        if (rank[i] == 0) {
            h = 0;
            continue;
        }
        int j = sa[rank[i] - 1];
        while (h < n - std::max(i, j) && s[i + h] == s[j + h]) ++h;
        lcp[rank[i] - 1] = h;
        if (h) --h;
    }
    return lcp;
}

inline std::vector<int> lcp_array(const std::string& s, const std::vector<int>& sa) {
    return lcp_array(std::vector<char>(s.begin(), s.end()), sa);
}

template <class T>
std::vector<int> z_algorithm(const std::vector<T>& s) {
    int n = int(s.size());
    std::vector<int> z(n);
    if (!n) return z;
    z[0] = n;
    int l = 0, r = 0;
    for (int i = 1; i < n; ++i) {
        if (i < r) z[i] = std::min(z[i - l], r - i);
        while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

inline std::vector<int> z_algorithm(const std::string& s) {
    return z_algorithm(std::vector<char>(s.begin(), s.end()));
}

}  // namespace kyopro

#endif  // KYOPRO_STRING_HPP
