# Math

[実装の解説](explanations/math.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/math.hpp) / [ACL 日本語版](atcoder/math.md)

```cpp
#include "kyopro/math.hpp"
using namespace kyopro;
```

以下の `ll` は `long long` の略記です。

数論的アルゴリズム詰め合わせです。

## pow_mod

```cpp
ll pow_mod(ll x, ll n, int m)
```

$x^n \bmod m$ を返します。

**制約**

- $0 \le n$
- $1 \le m$

**計算量**

- $O(\log n)$

## inv_mod

```cpp
ll inv_mod(ll x, ll m)
```

$xy \equiv 1 \pmod m$ なる $y$ のうち、$0 \le y < m$ を満たすものを返します。

**制約**

- $\gcd(x, m) = 1$
- $1 \leq m$

**計算量**

- $O(\log m)$

## crt

```cpp
pair<ll, ll> crt(vector<ll> r, vector<ll> m)
```

同じ長さの配列 $r, m$ を渡します。この配列の長さを $n$ とした時、

$$x \equiv r[i] \pmod{m[i]}, \forall i \in \lbrace 0,1,\cdots, n - 1 \rbrace$$

を解きます。答えは(存在するならば) $y, z (0 \leq y < z = \mathrm{lcm}(m[i]))$ を用いて $x \equiv y \pmod z$ の形で書けることが知られており、この $(y, z)$ をpairとして返します。答えがない場合は $(0, 0)$ を返します。$n=0$ の時は $(0, 1)$ を返します。

**制約**

- $|r| = |m|$
- $1 \le m[i]$
- $\mathrm{lcm}(m[i])$ が `ll` に収まる。

**計算量**

- $O(n \log{\mathrm{lcm}(m[i])})$

## floor_sum

```cpp
ll floor_sum(ll n, ll m, ll a, ll b)
```

$$\sum_{i = 0}^{n - 1} \left\lfloor \frac{a \times i + b}{m} \right\rfloor$$

を返します。答えがオーバーフローしたならば $\bmod 2^{\mathrm{64}}$ で等しい値を返します。

**制約**

- $0 \leq n \lt 2^{32}$
- $1 \leq m \lt 2^{32}$

**計算量**

- $O(\log m)$

## ipow

```cpp
constexpr long long ipow(long long x, long long n)
```

剰余を取らずに $x^n$ を整数演算で返します。$0^0 = 1$ とします。

**制約**

- $0 \leq n$
- $x^n$ が `long long` に収まる。

**計算量**

- $O(\log(n+2))$

## 使用例

```cpp
#include "kyopro/math.hpp"
#include <iostream>

int main() {
    auto p = kyopro::ipow(2, 10);         // 1024
    auto x = kyopro::pow_mod(2, 10, 1000); // 24
    auto y = kyopro::inv_mod(3, 7);        // 5
    auto [r, m] = kyopro::crt({2, 3}, {3, 5}); // 8, 15
    auto s = kyopro::floor_sum(4, 3, 2, 1); // 4
    std::cout << p << ' ' << x << ' ' << y << ' ' << r << ' ' << m << ' ' << s << '\n';
}
```

[公式ドキュメントの使用例](https://atcoder.github.io/ac-library/production/document_ja/math.html)
