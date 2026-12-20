# Fenwick Tree

[実装の解説](explanations/fenwick_tree.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/fenwick_tree.hpp) / [ACL 日本語版](atcoder/fenwicktree.md)

```cpp
#include "kyopro/fenwick_tree.hpp"
using namespace kyopro;
```

以下の `ll`、`uint`、`ull` はそれぞれ `long long`、`unsigned int`、`unsigned long long` の略記です。

長さ $n$ の配列に対し、

- 要素の $1$ 点変更
- 区間の要素の総和

を $O(\log n)$ で求めることが出来るデータ構造です。

## コンストラクタ

引数なしで構築すると `n = 0` になります。

```cpp
fenwick_tree<T> fw(int n)
```

- 長さ $n$ の配列 $a_0, a_1, \cdots, a_{n-1}$ を作ります。初期値はすべて $0$ です。

**制約**

- $T$ は `int / uint / ll / ull / modint`。GCC・Clang の128ビット整数にも対応します。
- $0 \leq n \leq 10^8$

**計算量**

- $O(n)$

## add

```cpp
void fw.add(int p, T x)
```

`a[p] += x` を行います。

**制約**

- $0 \leq p < n$

**計算量**

- $O(\log n)$

## sum

```cpp
T fw.sum(int l, int r) const
```

`a[l] + a[l + 1] + ... + a[r - 1]` を返します。
`T` が整数型(`int / uint / ll / ull`)の場合、答えがオーバーフローしたならば $\bmod 2^{\mathrm{bit}}$ で等しい値を返します。

**制約**

- $0 \leq l \leq r \leq n$

**計算量**

- $O(\log n)$

## size / get / to_vec

| 関数 | 戻り値 | 計算量 |
| --- | --- | --- |
| `int size() const` | 配列の長さ | $O(1)$ |
| `T get(int p) const` | `a[p]`（`0 <= p < n`） | $O(\log(n+1))$ |
| `std::vector<T> to_vec() const` | 現在の配列のコピー | $O(n)$ |
| `std::vector<T> to_vec(int l, int r) const` | 半開区間 `[l, r)` のコピー（`0 <= l <= r <= n`） | $O(r-l+\log(n+1))$ |

## 使用例

```cpp
#include "kyopro/fenwick_tree.hpp"
#include <iostream>

int main() {
    kyopro::fenwick_tree<long long> fw(5);
    fw.add(0, 3);
    fw.add(4, 7);
    fw.add(0, -1);
    std::cout << fw.sum(0, 5) << '\n'; // 9
    std::cout << fw.sum(4, 5) << '\n'; // 7
    std::cout << fw.get(0) << '\n';    // 2
    auto a = fw.to_vec();         // {2, 0, 0, 0, 7}
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/fenwicktree.html)
