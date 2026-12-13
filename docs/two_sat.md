# 2-SAT

[実装の解説](explanations/two_sat.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/two_sat.hpp)

2-CNF の充足可能性判定と解の復元。

成分分解には [SCC Graph](scc_graph.md) を使います。

```cpp
#include "kyopro/two_sat.hpp"
kyopro::two_sat sat(2);
sat.add_clause(0, true, 1, false);
if (sat.satisfiable()) {
    auto x = sat.answer();
}
```

- `two_sat(int n)`: n 変数で初期化。引数なしなら 0 変数。
- `add_clause(i, f, j, g)`: 条件 `(x[i] == f) || (x[j] == g)` を追加。添字は 0 以上 n 未満。償却 O(1)。
- `satisfiable()`: 全ての条件を満たせるか判定。節数 m に対して時間・空間 O(n + m)。
- `answer()`: 判定が真だった直後に解を `vector<bool>` で取得。O(n)。
