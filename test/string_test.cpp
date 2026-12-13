#include <cassert>
#include <random>
#include "atcoder/string"
#include "kyopro/string.hpp"

int main() {
    std::string bytes;
    for (int i = 0; i < 256; ++i) bytes += static_cast<char>((i * 37) % 256);
    auto indices = kyopro::suffix_array(bytes);
    for (int i = 0; i < 256; ++i)
        assert(static_cast<unsigned char>(bytes[indices[i]]) == i);
    std::mt19937 rng(469);
    for (int n = 0; n < 150; ++n) {
        for (int alphabet : {1, 2, 5, 26}) {
            std::string s(n, 'a');
            for (auto& c : s) c += rng() % alphabet;
            std::vector<int> a(s.begin(), s.end());
            auto sa = atcoder::suffix_array(s);
            assert(kyopro::suffix_array(s) == sa);
            assert(kyopro::suffix_array(a, 127) == sa);
            for (auto& x : a) x -= 100;
            assert(kyopro::suffix_array(a) == sa);
            assert(kyopro::z_algorithm(s) == atcoder::z_algorithm(s));
            assert(kyopro::z_algorithm(a) == atcoder::z_algorithm(a));
            if (!n) continue;
            assert(kyopro::lcp_array(s, sa) == atcoder::lcp_array(s, sa));
            assert(kyopro::lcp_array(a, sa) == atcoder::lcp_array(a, sa));
        }
    }
    std::string s(200000, 'a');
    auto sa = kyopro::suffix_array(s);
    for (int i = 0; i < 200000; ++i) assert(sa[i] == 199999 - i);
}
