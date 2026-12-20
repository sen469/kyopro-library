# SCC Graph

[実装の解説](explanations/scc_graph.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/scc_graph.hpp) / [ACL 日本語版](atcoder/scc.md)

```cpp
#include "kyopro/scc_graph.hpp"
using namespace kyopro;
```

有向グラフを強連結成分分解します。

## コンストラクタ

引数なしで構築すると `n = 0` になります。

```cpp
scc_graph graph(int n)
```

$n$ 頂点 $0$ 辺の有向グラフを作る。

**制約**

- $0 \leq n \leq 10^8$

**計算量**

- $O(1)$

## add_edge

```cpp
void graph.add_edge(int from, int to)
```

頂点 `from` から頂点 `to` へ有向辺を足す。

**制約**

- $0 \leq \mathrm{from} \lt n$
- $0 \leq \mathrm{to} \lt n$

**計算量**

- ならし $O(1)$

## scc

```cpp
vector<vector<int>> graph.scc()
```

以下の条件を満たすような、「頂点のリスト」のリストを返します。

- 全ての頂点がちょうど1つずつ、どれかのリストに含まれます。
- 内側のリストと強連結成分が一対一に対応します。リスト内での頂点の順序は未定義です。
- リストはトポロジカルソートされています。異なる強連結成分の頂点 $u, v$ について、$u$ から $v$ に到達できる時、$u$ の属するリストは $v$ の属するリストよりも前です。

**計算量**

追加した辺の本数を $m$ として

- $O(n + m)$

## 使用例

```cpp
#include "kyopro/scc_graph.hpp"

int main() {
    kyopro::scc_graph g(3);
    g.add_edge(0, 1);
    g.add_edge(1, 0);
    g.add_edge(1, 2);
    auto groups = g.scc(); // {{0, 1}, {2}}
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/scc.html)
