# Convolution

[実装の解説](explanations/convolution.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/convolution.hpp)

NTT による畳み込み。

```cpp
#include "kyopro/convolution.hpp"
std::vector<long long> a{1, -2}, b{3, 4};
auto c = kyopro::convolution(a, b); // mod 998244353
auto d = kyopro::convolution_ll(a, b); // {3, -2, -8}
```

- `convolution<M>(a, b)`: 整数列を素数 M（既定 998244353）で畳み込む。`static_modint<M>` の列なら `convolution(a, b)` で法を推論。出力長以上の最小の 2 冪が M−1 を割り切ること。
- `convolution_ll(a, b)`: long long 列の整数畳み込み。出力長は $2^{24}$ 以下、各結果は long long に収まること。

片方が空なら空列。出力長 L に対して時間 O(L log(L+1))、空間 O(L)。
