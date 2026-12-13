# SCC Graph

[実装の解説](explanations/scc_graph.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/scc_graph.hpp)

有向グラフの強連結成分分解。

```cpp
#include "kyopro/scc_graph.hpp"
kyopro::scc_graph g(3);
g.add_edge(0, 1);
g.add_edge(1, 0);
g.add_edge(1, 2);
auto groups = g.scc(); // {{0, 1}, {2}}
```

- `scc_graph(int n)`: 頂点番号は 0 以上 n 未満。引数なしなら 0 頂点。
- `add_edge(from, to)`: 有向辺を追加。償却 O(1)。
- `scc()`: 各成分の頂点列を縮約グラフのトポロジカル順で返す。時間・空間 O(n + m)（m は辺数）。
