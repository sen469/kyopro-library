# Min Cost Flow

[実装の解説](explanations/mcf_graph.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/mcf_graph.hpp)

最小費用流と費用曲線。

```cpp
#include "kyopro/mcf_graph.hpp"
kyopro::mcf_graph<int, long long> g(2);
g.add_edge(0, 1, 5, 3);
auto [flow, cost] = g.flow(0, 1, 2); // 2, 6
```

- `mcf_graph<Cap, Cost>(n)`: 0 始まりの n 頂点。引数なしなら空。流量と総費用を表せる整数型を使う。
- `add_edge(from, to, cap, cost)`: 非負容量・非負単価の辺を追加し 0 始まりの辺番号を返す。
- `get_edge(i)`, `edges()`: 辺 i または追加順の全辺を取得。辺は `{from, to, cap, flow, cost}`。
- `flow(s, t[, limit])`: 上限まで流せる最大量とその最小費用を返す。
- `slope(s, t[, limit])`: (0,0) から始まる流量・最小費用の折れ点列を返す。

s と t は異なる頂点。上限は非負で省略可。`flow` と `slope` は合わせて一度だけ呼べます。
辺操作は償却 O(1)、全辺取得は O(m)。流量 F に対して時間 O((F+1)(n+m log(m+2)))。
