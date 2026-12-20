# Min Cost Flow

[実装の解説](explanations/mcf_graph.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/mcf_graph.hpp) / [ACL 日本語版](atcoder/mincostflow.md)

```cpp
#include "kyopro/mcf_graph.hpp"
using namespace kyopro;
```

以下の `ll` は `long long` の略記です。

[Minimum-cost flow problem](https://en.wikipedia.org/wiki/Minimum-cost_flow_problem)を扱うライブラリです。

## コンストラクタ

引数なしで構築すると `n = 0` になります。

```cpp
mcf_graph<Cap, Cost> graph(int n);
```

$n$ 頂点 $0$ 辺のグラフを作る。`Cap`は容量の型、`Cost`はコストの型

**制約**

- $0 \leq n \leq 10^8$
- `Cap, Cost` は `int, ll`

**計算量**

- $O(1)$

## add_edge

```cpp
int graph.add_edge(int from, int to, Cap cap, Cost cost);
```

`from`から`to`へ最大容量`cap`, コスト`cost`の辺を追加する。追加順の辺番号（0 始まり）を返す。

**制約**

- $0 \leq \mathrm{from}, \mathrm{to} \lt n$
- $0 \leq \mathrm{cap}, \mathrm{cost}$

**計算量**

- ならし $O(1)$

## flow

```cpp
(1) pair<Cap, Cost> graph.flow(int s, int t);
(2) pair<Cap, Cost> graph.flow(int s, int t, Cap flow_limit);
```

$s$ から $t$ へ流せるだけ流し、その流量とコストを返す。

- (1) $s$ から $t$ へ流せるだけ流す
- (2) $s$ から $t$ へ流量`flow_limit`まで流せるだけ流す

**制約**

- `slope`と同じ

**計算量**

- `slope`と同じ

## slope

```cpp
(1) vector<pair<Cap, Cost>> graph.slope(int s, int t);
(2) vector<pair<Cap, Cost>> graph.slope(int s, int t, Cap flow_limit);
```

返り値に流量とコストの関係の折れ線が入る。全ての $x$ について、流量 $x$ の時の最小コストを $g(x)$ とすると、$(x, g(x))$ は返り値を折れ線として見たものに含まれる。

- 返り値の最初の要素は $(0, 0)$
- 返り値の`.first` は狭義単調増加、`.second`は広義単調増加
- 3点が同一線上にあることはない
- (1) 返り値の最後の要素は最大流量 $x$ として $(x, g(x))$
- (2) 返り値の最後の要素は $y = \min(x, \mathrm{flow\_limit})$ として $(y, g(y))$

**制約**

辺のコストの最大を $x$ とします。

- $s \neq t$
- 上限を指定するときは `flow_limit >= 0`
- $0 \leq s, t \lt n$
- `slope`や`flow`を合わせて複数回呼んだときの挙動は未定義
- `s`から`t`へ流したフローの流量が `Cap` に収まる。
- 流したフローのコストの総和が `Cost` に収まる。

ACL が示す $nx$ の範囲は次のとおりです。`kyopro` 版は必要に応じて内部計算を128ビットに拡張します。

- (Cost : `int`): $0 \leq nx \leq 2 \times 10^9 + 1000$
- (Cost : `ll`): $0 \leq nx \leq 8 \times 10^{18} + 1000$

**計算量**

$F$ を流量、$m$ を追加した辺の本数として

- $O(F (n + m) \log (n + m))$

## get_edge / edges

```cpp
struct mcf_graph<Cap, Cost>::edge {
    int from, to;
    Cap cap, flow;
    Cost cost;
};

(1) mcf_graph<Cap, Cost>::edge graph.get_edge(int i);
(2) vector<mcf_graph<Cap, Cost>::edge> graph.edges();
```

- 今の内部の辺の状態を返す
- 辺の順番はadd_edgeで追加された順番と同一

$m$ を追加された辺数として

**制約**

- (1): $0 \leq i \lt m$

**計算量**

- (1): $O(1)$
- (2): $O(m)$

## 使用例

```cpp
#include "kyopro/mcf_graph.hpp"
#include <iostream>

int main() {
    kyopro::mcf_graph<int, long long> g(2);
    g.add_edge(0, 1, 5, 3);
    auto [flow, cost] = g.flow(0, 1, 2); // 2, 6
    std::cout << flow << ' ' << cost << '\n';
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/mincostflow.html)
