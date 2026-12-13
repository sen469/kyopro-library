#include <cassert>
#include <random>
#include "kyopro/two_sat.hpp"

int main() {
    kyopro::two_sat empty;
    assert(empty.satisfiable() && empty.answer().empty());
    std::mt19937 rng(469);
    for (int n = 1; n <= 8; ++n) {
        for (int trial = 0; trial < 50; ++trial) {
            kyopro::two_sat sat(n);
            std::vector<bool> valid(1 << n, true);
            for (int m = 0; m < 24; ++m) {
                int i = rng() % n, j = rng() % n;
                bool f = rng() & 1, g = rng() & 1;
                sat.add_clause(i, f, j, g);
                bool exists = false;
                for (int x = 0; x < (1 << n); ++x) {
                    if (((x >> i) & 1) != f && ((x >> j) & 1) != g) valid[x] = false;
                    exists |= valid[x];
                }
                assert(sat.satisfiable() == exists);
                if (!exists) continue;
                auto a = sat.answer();
                assert(int(a.size()) == n);
                int mask = 0;
                for (int k = 0; k < n; ++k) mask |= int(a[k]) << k;
                assert(valid[mask]);
            }
        }
    }
}
