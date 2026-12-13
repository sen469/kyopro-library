# Fenwick Tree

[実装の解説](explanations/fenwick_tree.md)

実装: [lib/kyopro/fenwick_tree.hpp](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/fenwick_tree.hpp)

点加算と区間和を扱うデータ構造です。ACL と同じ `add`・`sum` を持ちます。

```cpp
#include "kyopro/fenwick_tree.hpp"

kyopro::fenwick_tree<long long> fw(5);
fw.add(0, 3);
fw.add(4, 7);
fw.add(0, -1);
cout << fw.sum(0, 5) << '\n'; // 9
cout << fw.sum(4, 5) << '\n'; // 7
cout << fw.get(0) << '\n';    // 2
auto a = fw.to_vec();         // {2, 0, 0, 0, 7}
```

## コンストラクタ

```cpp
kyopro::fenwick_tree<T> fw;
kyopro::fenwick_tree<T> fw(int n);
```

長さ `n` のゼロ列を作ります。引数なしでは空の列です。
`0 <= n` とし、必要な領域を確保できるものとします。
`T` は `int`・`unsigned int`・`long long`・`unsigned long long`・ACL の `modint` などを使えます。
GCC / Clang の128ビット整数にも対応します。

**計算量**: 時間・空間ともに $O(n)$。

## 配列の取得

| 関数 | 戻り値 | 計算量 |
| --- | --- | --- |
| `int size() const` | 配列の長さ | $O(1)$ |
| `T get(int p) const` | `a[p]`（`0 <= p < n`） | $O(\log(n+1))$ |
| `std::vector<T> to_vec() const` | 現在の配列のコピー | $O(n)$ |
| `std::vector<T> to_vec(int l, int r) const` | 半開区間 `[l, r)` のコピー（`0 <= l <= r <= n`） | $O(r-l+\log(n+1))$ |

## add

```cpp
void fw.add(int p, T x);
```

`a[p] += x` を行います。添字は 0-indexed、`0 <= p < n` とします。

**計算量**: $O(\log(n+1))$。

## sum

```cpp
T fw.sum(int l, int r) const;
```

半開区間 `[l, r)` の和を返します。`0 <= l <= r <= n` とします。
空区間の和は `0` です。
整数型の結果が範囲を超えた場合は、ACL と同様にビット幅に応じた
$2^{\mathrm{bit}}$ を法とする値になります。

**計算量**: $O(\log(n+1))$（空の列では $O(1)$）。
