# DSU

[実装の解説](explanations/dsu.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/dsu.hpp)

辺を保存しない Union-Find。

```cpp
#include "kyopro/dsu.hpp"
kyopro::dsu uf(5);
uf.merge(0, 1);
auto components = uf.groups();
```

- `dsu(int n)`: 0 以上 n 未満の頂点を初期化。引数なしなら空。
- `merge(a, b)`: 成分を併合し代表を返す。
- `same(a, b)`: 同じ成分に属するかを返す。
- `leader(a)`, `size(a)`: 代表、成分サイズを返す。
- `groups()`: 各成分の頂点列を返す。

初期化と列挙は O(n)、その他は償却 $O(\alpha(n))$。空間 O(n)。
辺数も管理する場合は [Union Find](union_find.md) を使います。
