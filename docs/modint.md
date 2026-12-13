# Modint

[実装の解説](explanations/modint.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/modint.hpp)

固定・動的な法での剰余演算。

```cpp
#include "kyopro/modint.hpp"
using mint = kyopro::modint998244353;
mint a = -2;
int x = a.pow(4).val(); // 16
kyopro::modint::set_mod(17);
```

- `static_modint<M>`: 固定の正整数 M。別名は `modint998244353`, `modint1000000007`。
- `dynamic_modint<Id>`: ID ごとに `set_mod(m)` で正の法を設定。初期値は 998244353。`modint` は ID −1。法を変更したら値を作り直します。
- `mod()` は法、`val()` は最小非負剰余。`raw(x)` は 0 ≤ x < mod() の値から生成します。
- 四則演算・複合代入・単項符号・増減・等値比較に対応。`pow(n)` は非負整数乗、`inv()` は逆元。除数や逆元を取る値は法と互いに素にしてください。

累乗は O(log(n+2))、除算と逆元は O(log(m+1))、他は O(1)。
