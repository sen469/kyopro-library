# String

[実装の解説](explanations/string.md) / [実装](https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/string.hpp)

接尾辞配列・LCP 配列・Z アルゴリズム。

```cpp
#include "kyopro/string.hpp"
std::string s = "banana";
auto sa = kyopro::suffix_array(s);  // {5, 3, 1, 0, 4, 2}
auto lcp = kyopro::lcp_array(s, sa); // {1, 3, 0, 0, 2}
auto z = kyopro::z_algorithm(s);
```

入力は `string` または `vector<T>`、戻り値は `vector<int>` です。

- `suffix_array(s)`: 空でない接尾辞の開始位置を辞書順で返す。文字列は O(n)、一般の列は座標圧縮を含め O(n log(n+1))。
- `suffix_array(s, upper)`: 0 以上 upper 以下の整数列 `vector<int>` を指定。O(n + upper)。
- `lcp_array(s, sa)`: 空でない列とその接尾辞配列から、辞書順で隣り合う接尾辞の最長共通接頭辞長を返す。O(n)。
- `z_algorithm(s)`: 各位置 i について s と s[i:] の最長共通接頭辞長を返す。O(n)。
