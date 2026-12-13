# Max Flow

[実装の解説](explanations/mf_graph.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/mf_graph.hpp)

最大流と最小カット。

```cpp
#include "kyopro/mf_graph.hpp"
kyopro::mf_graph<long long> g(2);
int id = g.add_edge(0, 1, 5);
auto f = g.flow(0, 1);
```

- `mf_graph<Cap>(n)`: 0 始まりの n 頂点。引数なしなら空。Cap は容量と流量を表せる整数型。
- `add_edge(from, to, cap)`: 非負容量の有向辺を追加し 0 始まりの辺番号を返す。
- `get_edge(i)`, `edges()`: 辺 i または追加順の全辺を取得。辺は `{from, to, cap, flow}`。
- `change_edge(i, cap, flow)`: 容量と流量を変更。0 ≤ flow ≤ cap と流量保存を満たすように使う。
- `flow(s, t[, limit])`: 異なる頂点間で追加で流せた量を返す。非負の上限は省略可。
- `min_cut(s)`: 残余グラフで s から到達できる頂点を `vector<bool>` で返す。最大流の後なら最小カットの始点側。

辺操作は償却 O(1)、全辺取得は O(m)、最大流は O(n²m + n)、カットは O(n+m)。
