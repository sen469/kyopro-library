# Math

[実装の解説](explanations/math.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/math.hpp)

整数の累乗・逆元・中国剰余定理・床関数の和。

```cpp
#include "kyopro/math.hpp"
auto p = kyopro::ipow(2, 10);         // 1024
auto x = kyopro::pow_mod(2, 10, 1000); // 24
auto y = kyopro::inv_mod(3, 7);        // 5
auto [r, m] = kyopro::crt({2, 3}, {3, 5}); // 8, 15
auto s = kyopro::floor_sum(4, 3, 2, 1); // 4
```

- `ipow(x, n)`: 剰余を取らずに x の n 乗を `long long` で返す。n ≥ 0 かつ結果が `long long` に収まること。0 の 0 乗は 1。O(log(n+2))。
- `pow_mod(x, n, m)`: n ≥ 0、正の int 型の法 m で x の n 乗を返す。O(log(n+2))。
- `inv_mod(x, m)`: 正の法 m と互いに素な x の逆元を返す。O(log(m+1))。
- `crt(r, m)`: 同じ長さの `vector<long long>` を渡す。各正整数 m[i] での余りが r[i] と合同な最小非負解と周期を返す。解なしは (0,0)、空なら (0,1)。最小公倍数は long long に収まること。各式 O(log(m[i]+1))。
- `floor_sum(n, m, a, b)`: $\sum_{i=0}^{n-1}\lfloor(ai+b)/m\rfloor$。$0\le n<2^{32}, 1\le m<2^{32}$。結果は下位64ビットを返す。O(log(m+1))。
