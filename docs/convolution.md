# Convolution

[実装の解説](explanations/convolution.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/convolution.hpp) / [ACL 日本語版](atcoder/convolution.md)

```cpp
#include "kyopro/convolution.hpp"
using namespace kyopro;
```

以下の `ll`、`uint`、`ull` はそれぞれ `long long`、`unsigned int`、`unsigned long long` の略記です。

畳み込みを行います。数列 $a_0, a_1, \cdots, a_{N - 1}$ と数列 $b_0, b_1, \cdots, b_{M - 1}$ から、長さ $N + M - 1$ の数列

$$c_i = \sum_{j = 0}^i a_j b_{i - j}$$

を計算します。

## convolution

```cpp
(1) vector<T> convolution<unsigned int m = 998244353>(vector<T> a, vector<T> b)
(2) vector<static_modint<m>> convolution(vector<static_modint<m>> a, vector<static_modint<m>> b)
```

(2) では [static_modint](modint.md) の型から法を推論します。

畳み込みを $\bmod m$ で計算します。$a, b$ の少なくとも一方が空配列の場合は空配列を返します。

**制約**

- $2 \leq m \leq 2 \times 10^9$
- $\mathrm{m}$ は素数
- $2^c | (\mathrm{m} - 1)$ かつ $|a| + |b| - 1 \leq 2^c$ なる $c$ が存在する
- (1) `T`は`int, uint, ll, ull`

**計算量**

$n = |a| + |b|$ として

- $O(n\log{n} + \log{\mathrm{mod}})$

## convolution_ll

```cpp
vector<ll> convolution_ll(vector<ll> a, vector<ll> b)
```

畳み込みを計算します。$a, b$ の少なくとも一方が空配列の場合は空配列を返します。

**制約**

- $|a| + |b| - 1 \leq 2^{24}$
- 畳み込んだ後の配列の要素が全て`ll`に収まる

**計算量**

$n = |a| + |b|$ として

- $O(n\log{n})$

## 使用例

```cpp
#include "kyopro/convolution.hpp"

int main() {
    std::vector<long long> a{1, -2}, b{3, 4};
    auto c = kyopro::convolution(a, b); // mod 998244353
    auto d = kyopro::convolution_ll(a, b); // {3, -2, -8}
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/convolution.html)
