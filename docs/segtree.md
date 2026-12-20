# Segtree

[実装の解説](explanations/segtree.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/segtree.hpp) / [ACL 日本語版](atcoder/segtree.md)

```cpp
#include "kyopro/segtree.hpp"
using namespace kyopro;
```

[モノイド](https://ja.wikipedia.org/wiki/%E3%83%A2%E3%83%8E%E3%82%A4%E3%83%89) $(S, \cdot: S \times S \to S, e \in S)$、つまり

- 結合律: $(a \cdot b) \cdot c$ = $a \cdot (b \cdot c)$ for all $a, b, c \in S$
- 単位元の存在: $a \cdot e$ = $e \cdot a$ = $a$ for all $a \in S$

を満たす代数構造に対し使用できるデータ構造です。

長さ $n$ の $S$ の配列に対し、

- 要素の $1$ 点変更
- 区間の要素の総積の取得

を $O(\log n)$ で行うことが出来ます。詳細な要件は [Appendix](atcoder/appendix.md) を参照してください。

また、このライブラリはオラクルとして`op, e`の2種類を使用しますが、これらが定数時間で動くものと仮定したときの計算量を記述します。オラクル内部の計算量が $O(f(n))$ である場合はすべての計算量が $O(f(n))$ 倍となります。

## コンストラクタ

引数なしで構築すると `n = 0` になります。

```cpp
(1) segtree<S, op, e> seg(int n)
(2) segtree<S, op, e> seg(vector<S> v)
```

- 型 `S`
- 二項演算 `S op(S a, S b)`
- 単位元 `S e()`

を定義する必要があります。例として、Range Min Queryならば

```cpp
int op(int a, int b) {
    return std::min(a, b);
}

int e() {
    return (int)(1e9);
}

segtree<int, op, e> seg(10);
```

のようになります。

- (1): 長さ `n` の数列 `a` を作ります。初期値は全部`e()`です。
- (2): 長さ `n = v.size()` の数列 `a` を作ります。`v` の内容が初期値となります。

詳しくは、使用例や [こちら](https://atcoder.jp/contests/practice2/editorial) も参照してください。

**制約**

- $0 \leq n \leq 10^8$

**計算量**

- $O(n)$

## set

```cpp
void seg.set(int p, S x)
```

`a[p]` に `x` を代入します。

**制約**

- $0 \leq p < n$

**計算量**

- $O(\log n)$

## get

```cpp
S seg.get(int p)
```

`a[p]` を返します。

**制約**

- $0 \leq p < n$

**計算量**

- $O(1)$

## prod

```cpp
S seg.prod(int l, int r)
```

`op(a[l], ..., a[r - 1])` を、モノイドの性質を満たしていると仮定して計算します。$l = r$ のときは `e()` を返します。

**制約**

- $0 \leq l \leq r \leq n$

**計算量**

- $O(\log n)$

## all_prod

```cpp
S seg.all_prod()
```

`op(a[0], ..., a[n - 1])` を計算します。$n = 0$ のときは `e()` を返します。

**計算量**

- $O(1)$

## max_right

```cpp
(1) int seg.max_right<f>(int l)
(2) int seg.max_right<F>(int l, F f)
```

- (1): 関数 `bool f(S x)` を定義する必要があります。segtreeの上で二分探索をします。
- (2): `S`を引数にとり`bool`を返す関数オブジェクトを渡して使用します。

以下の条件を両方満たす `r` を(いずれか一つ)返します。

- `r = l` もしくは `f(op(a[l], a[l + 1], ..., a[r - 1])) = true`
- `r = n` もしくは `f(op(a[l], a[l + 1], ..., a[r])) = false`

`f`が単調だとすれば、`f(op(a[l], a[l + 1], ..., a[r - 1])) = true` となる最大の `r`、と解釈することが可能です。

**制約**

- `f`を同じ引数で呼んだ時、返り値は等しい(=副作用はない)
- `f(e()) = true`
- $0 \leq l \leq n$

**計算量**

- $O(\log n)$

## min_left

```cpp
(1) int seg.min_left<f>(int r)
(2) int seg.min_left<F>(int r, F f)
```

- (1): 関数 `bool f(S x)` を定義する必要があります。segtreeの上で二分探索をします。
- (2): `S`を引数にとり`bool`を返す関数オブジェクトを渡して使用します。

以下の条件を両方満たす `l` を(いずれか一つ)返します。

- `l = r` もしくは `f(op(a[l], a[l + 1], ..., a[r - 1])) = true`
- `l = 0` もしくは `f(op(a[l - 1], a[l], ..., a[r - 1])) = false`

`f`が単調だとすれば、`f(op(a[l], a[l + 1], ..., a[r - 1])) = true` となる最小の `l`、と解釈することが可能です。

**制約**

- `f`を同じ引数で呼んだ時、返り値は等しい(=副作用はない)
- `f(e()) = true`
- $0 \leq r \leq n$

**計算量**

- $O(\log n)$

## size / to_vec

```cpp
int seg.size() const;
vector<S> seg.to_vec() const;
vector<S> seg.to_vec(int l, int r) const;
```

- `size()`: 論理的な列の長さ `n` を返す。木の内部容量ではない
- `to_vec()`: 現在の全要素を添字順にコピーして返す。内部の埋め草は含まない
- `to_vec(l, r)`: 半開区間 `[l, r)` の要素を添字順にコピーして返す（`0 <= l <= r <= n`）

`to_vec()` の返り値を変更しても、セグ木には影響しません。
いずれも `const` オブジェクトから呼び出せます。

**計算量**

- `size`: $O(1)$
- `to_vec()`: 時間・追加空間ともに $O(n)$
- `to_vec(l, r)`: 時間・追加空間ともに $O(r-l)$

各計算量は `op`・`e`・`f` と `S` のコピーが $O(1)$ としたものです。
添字や範囲などの事前条件違反は `assert` で検出します。
`using namespace atcoder;` と `using namespace kyopro;` を併用する場合、
`segtree` が曖昧になるため `kyopro::segtree` と明示してください。

## 使用例

```cpp
#include "kyopro/segtree.hpp"
#include <iostream>

long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }

int main() {
    std::vector<long long> a = {1, 2, 3, 4, 5};
    kyopro::segtree<long long, op, e> seg(a);
    seg.set(2, 10);
    std::cout << seg.prod(1, 4) << '\n'; // 16
    std::cout << seg.all_prod() << '\n'; // 22
    std::cout << seg.size() << '\n';     // 5
    auto values = seg.to_vec();     // {1, 2, 10, 4, 5}
    // debug/debug.hpp を include していれば dg(seg.to_vec()) と書けます。
    int r = seg.max_right(0, [](long long sum) { return sum <= 12; }); // 2
    std::cout << r << '\n';
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/segtree.html)
