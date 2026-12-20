# DSU

[実装の解説](explanations/dsu.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/dsu.hpp) / [ACL 日本語版](atcoder/dsu.md)

```cpp
#include "kyopro/dsu.hpp"
using namespace kyopro;
```

無向グラフに対して、

- 辺の追加
- $2$ 頂点が連結かの判定

をならし $O(\alpha(n))$ 時間で処理することが出来ます。

また、内部的に各連結成分ごとに代表となる頂点を $1$ つ持っています。辺の追加により連結成分がマージされる時、新たな代表元は元の連結成分の代表元のうちどちらかになります。

辺数も管理する場合は [Union Find](union_find.md) を使えます。

## コンストラクタ

引数なしで構築すると `n = 0` になります。

```cpp
dsu d(int n)
```

- $n$ 頂点 $0$ 辺の無向グラフを作ります。

**制約**

- $0 \leq n \leq 10^8$

**計算量**

- $O(n)$

## merge

```cpp
int d.merge(int a, int b)
```

辺 $(a, b)$ を足します。

$a, b$ が連結だった場合はその代表元、非連結だった場合は新たな代表元を返します。

**制約**

- $0 \leq a < n$
- $0 \leq b < n$

**計算量**

- ならし $O(\alpha(n))$

## same

```cpp
bool d.same(int a, int b)
```

頂点 $a, b$ が連結かどうかを返します。

**制約**

- $0 \leq a < n$
- $0 \leq b < n$

**計算量**

- ならし $O(\alpha(n))$

## leader

```cpp
int d.leader(int a)
```

頂点 $a$ の属する連結成分の代表元を返します。

**制約**

- $0 \leq a < n$

**計算量**

- ならし $O(\alpha(n))$

## size

```cpp
int d.size(int a)
```

頂点 $a$ の属する連結成分のサイズを返します。

**制約**

- $0 \leq a < n$

**計算量**

- ならし $O(\alpha(n))$

## groups

```cpp
vector<vector<int>> d.groups()
```

グラフを連結成分に分け、その情報を返します。

返り値は「「一つの連結成分の頂点番号のリスト」のリスト」です。
(内側外側限らず)vector内でどの順番で頂点が格納されているかは未定義です。

**計算量**

- $O(n)$

## 使用例

```cpp
#include "kyopro/dsu.hpp"
#include <iostream>

int main() {
    kyopro::dsu uf(5);
    uf.merge(0, 1);
    auto components = uf.groups();
    std::cout << uf.size(0) << ' ' << components.size() << '\n'; // 2 4
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/dsu.html)
