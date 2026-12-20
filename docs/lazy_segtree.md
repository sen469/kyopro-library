# Lazy Segtree

[実装の解説](explanations/lazy_segtree.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/lazy_segtree.hpp) / [ACL 日本語版](atcoder/lazysegtree.md)

```cpp
#include "kyopro/lazy_segtree.hpp"
using namespace kyopro;
```

[モノイド](https://ja.wikipedia.org/wiki/%E3%83%A2%E3%83%8E%E3%82%A4%E3%83%89) $(S, \cdot: S \times S \to S, e \in S)$と、$S$ から $S$ への写像の集合 $F$ であって、以下の条件を満たすようなものについて使用できるデータ構造です。

- $F$ は恒等写像 $\mathrm{id}$ を含む。つまり、任意の $x \in S$ に対し $\mathrm{id}(x) = x$ をみたす。
- $F$ は写像の合成について閉じている。つまり、任意の $f, g \in F$ に対し $f \circ g \in F$ である。
- 任意の $f \in F, x, y \in S$ に対し $f(x \cdot y) = f(x) \cdot f(y)$ をみたす。

長さ $N$ の $S$ の配列に対し、

- 区間の要素に一括で $F$ の要素 $f$ を作用($x = f(x)$ )
- 区間の要素の総積の取得

を $O(\log N)$ で行うことが出来ます。詳細な要件は [Appendix](atcoder/appendix.md) を参照してください。

また、このライブラリはオラクルとして`op, e, mapping, composition, id`を使用しますが、これらが定数時間で動くものと仮定したときの計算量を記述します。オラクル内部の計算量が $O(f(n))$ である場合はすべての計算量が $O(f(n))$ 倍となります。

## コンストラクタ

引数なしで構築すると `n = 0` になります。

```cpp
(1) lazy_segtree<S, op, e, F, mapping, composition, id> seg(int n);
(2) lazy_segtree<S, op, e, F, mapping, composition, id> seg(vector<S> v);
```

- モノイドの型 `S`
- $\cdot: S \times S \to S$ を計算する関数 `S op(S a, S b)`
- $e$ を返す関数 `S e()`
- 写像の型 `F`
- $f(x)$ を返す関数 `S mapping(F f, S x)`
- $f \circ g$ を返す関数 `F composition(F f, F g)`
    - 写像が非可換のとき、新しい写像が $f$ , 古い方の写像が $g$
- $id$ を返す関数 `F id()`

を定義する必要があります。

`composition(f, g)` は `g` を適用した後に `f` を適用する写像です。
`mapping(composition(f, g), x) == mapping(f, mapping(g, x))` を満たすようにします。

詳しくは、使用例や [こちら](https://atcoder.jp/contests/practice2/editorial) も参照してください。

- (1): 長さ `n` の数列 `a` を作ります。初期値は全部`e()`です。
- (2): 長さ `n = v.size()` の数列 `a` を作ります。`v` の内容が初期値となります。

**制約**

- $0 \leq n \leq 10^8$

**計算量**

- $O(n)$

## set

```cpp
void seg.set(int p, S x)
```

`a[p] = x`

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

- $O(\log n)$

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

`op(a[0], ..., a[n-1])` を計算します。$n = 0$ のときは `e()` を返します。

**計算量**

- $O(1)$

## apply

```cpp
(1) void seg.apply(int p, F f)
(2) void seg.apply(int l, int r, F f)
```

- (1) `a[p] = f(a[p])`
- (2) `i = l..r-1`について`a[i] = f(a[i])`

**制約**

- (1) $0 \leq p < n$
- (2) $0 \leq l \leq r \leq n$

**計算量**

- $O(\log n)$

## max_right

```cpp
(1) int seg.max_right<g>(int l)
(2) int seg.max_right<G>(int l, G g)
```

- (1): 関数 `bool g(S x)` を定義する必要があります。segtreeの上で二分探索をします。
- (2): `S`を引数にとり`bool`を返す関数オブジェクトを渡して使用します。

以下の条件を両方満たす `r` を(いずれか一つ)返します。

- `r = l` もしくは `g(op(a[l], a[l + 1], ..., a[r - 1])) = true`
- `r = n` もしくは `g(op(a[l], a[l + 1], ..., a[r])) = false`

`g`が単調だとすれば、`g(op(a[l], a[l + 1], ..., a[r - 1])) = true` となる最大の `r`、と解釈することが可能です。

**制約**

- `g`を同じ引数で呼んだ時、返り値は等しい(=副作用はない)
- `g(e()) = true`
- $0 \leq l \leq n$

**計算量**

- $O(\log n)$

## min_left

```cpp
(1) int seg.min_left<g>(int r)
(2) int seg.min_left<G>(int r, G g)
```

- (1): 関数 `bool g(S x)` を定義する必要があります。segtreeの上で二分探索をします。
- (2): `S`を引数にとり`bool`を返す関数オブジェクトを渡して使用します。

以下の条件を両方満たす `l` を(いずれか一つ)返します。

- `l = r` もしくは `g(op(a[l], a[l + 1], ..., a[r - 1])) = true`
- `l = 0` もしくは `g(op(a[l - 1], a[l], ..., a[r - 1])) = false`

`g`が単調だとすれば、`g(op(a[l], a[l + 1], ..., a[r - 1])) = true` となる最小の `l`、と解釈することが可能です。

**制約**

- `g`を同じ引数で呼んだ時、返り値は等しい(=副作用はない)
- `g(e()) = true`
- $0 \leq r \leq n$

**計算量**

- $O(\log n)$

## size / to_vec

```cpp
int seg.size() const;
vector<S> seg.to_vec();
vector<S> seg.to_vec(int l, int r);
```

`size` は列の長さを返します。
`to_vec()` は全要素、`to_vec(l, r)` は半開区間 `[l, r)` の要素を添字順にコピーして返します。
範囲は `0 <= l <= r <= n` とします。
内部の埋め草は含みません。返り値を変更しても元の木には影響しません。

`to_vec` は内部の遅延状態を整理しますが、論理的な値や集約結果は変えません。
取得後も更新・クエリを続けられます。
`get`・`prod`・境界探索と同様に、遅延伝播を伴うため非 `const` 関数です。
`size`・`all_prod` は `const` 対応です。

**計算量**

- `size`: $O(1)$
- `to_vec()`: 時間・追加空間ともに $O(n)$
- `to_vec(l, r)`: 時間 $O(r-l+\log(n+1))$、追加空間 $O(r-l)$

`to_vec` は `vector<S>` を返します。`dg(seg.to_vec())` を使うには、
`S` 自体が `debug.hpp` で出力可能である必要があります。
使用例のような独自構造体の場合は、`operator<<` などの出力処理を用意してください。

各計算量は `op`・`e`・`mapping`・`composition`・`id`・述語と、値のコピーが
$O(1)$ としたものです。添字や範囲などの事前条件違反は `assert` で検出します。
ACL と併用して名前が曖昧になる場合は `kyopro::lazy_segtree` と明示してください。

## 使用例

```cpp
#include "kyopro/lazy_segtree.hpp"
#include <iostream>

struct S { long long sum; int length; };
S op(S a, S b) { return {a.sum + b.sum, a.length + b.length}; }
S e() { return {0, 0}; }

using F = long long;
S mapping(F f, S x) { return {x.sum + f * x.length, x.length}; }
F composition(F f, F g) { return f + g; }
F id() { return 0; }

int main() {
    std::vector<S> a = {{1, 1}, {2, 1}, {3, 1}};
    kyopro::lazy_segtree<S, op, e, F, mapping, composition, id> seg(a);
    seg.apply(0, 2, 5);              // {6, 7, 3}
    std::cout << seg.prod(0, 3).sum << '\n'; // 16
    std::cout << seg.size() << '\n'; // 3
    auto values = seg.to_vec();      // {{6, 1}, {7, 1}, {3, 1}}
    seg.apply(2, 10);                // 位置 2 に加算。全要素取得後も操作できる
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/lazysegtree.html)
