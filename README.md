# 競プロライブラリ

[ドキュメントサイト](https://sen469.github.io/kyopro-library/)

[配置・ランテス・提出用展開のガイド](docs/usage.md)

[各ライブラリの実装解説](docs/explanations/index.md)

[デバッグ出力の使い方](docs/debug.md)

こちらのライブラリは `Codex` を用いて作成した。

## ライセンス

本リポジトリの自作コード・ドキュメントは [CC0 1.0 Universal](LICENSE) で公開しています。
[CC0の公式文書](https://creativecommons.org/publicdomain/zero/1.0/)も参照してください。
同梱の外部ライブラリには、それぞれのライセンスが適用されます。
ドキュメント用の外部ライブラリのライセンス表記は
[docs/atcoder/lib/LICENSE.md](docs/atcoder/lib/LICENSE.md) を参照してください。

## ドキュメントの開発・公開

Python 3.12 以降を使用します。

```sh
python3 -m venv .venv-docs
source .venv-docs/bin/activate
python -m pip install -r requirements-docs.txt
python -m mkdocs serve
```

表示されたローカル URL でプレビューできます。公開用の検証は次のコマンドで実行します。

```sh
python -m mkdocs build --strict
python tool/check_docs.py
```

### ICPC などでのオフライン利用

Python 3.12 以降を事前にインストールし、以下はリポジトリのルートで実行します。
`uv` は不要です。

**ネット接続がある間の準備（当日使う PC で実行）**

```sh
python3 -m venv .venv-docs
source .venv-docs/bin/activate
python -m pip install -r requirements-docs.txt
python -m mkdocs build --strict -f mkdocs.local.yml
```

Windows の PowerShell では、仮想環境の有効化に
`.venv-docs\Scripts\Activate.ps1` を使います。

リポジトリ全体と `.venv-docs/` を当日の PC に残しておいてください。
生成された `site-local/` には本文・検索データ・数式用 JavaScript・フォント・
実装コードが含まれます。数式表示にも CDN への接続は不要です。

**ネット接続なしで再ビルド・閲覧**

```sh
source .venv-docs/bin/activate
python -m mkdocs build --strict -f mkdocs.local.yml
python -m http.server 8000 --bind 127.0.0.1 --directory site-local
```

ブラウザで <http://127.0.0.1:8000/> を開きます。
`localhost` 内の通信だけなのでインターネット接続は不要です。
8000 番ポートが使用中なら、例えば 8001 に変更してください。
終了は `Ctrl+C` です。`index.html` の直接オープンでは検索が動かないため、
上記のローカルサーバーを使ってください。

文書を編集しながら確認するときは、代わりに
`python -m mkdocs serve -f mkdocs.local.yml --dev-addr 127.0.0.1:8000` を使えます。
ビルド済みの `site-local/` を別の PC にコピーする場合は、閲覧用の Python だけでよく、
MkDocs のインストールや再ビルドは不要です。

ローカル版の「実装」リンクは同梱したコードをテキスト表示します。
問題サイト・ACL 公式の使用例などへの外部リンクはオフラインでは開けません。

**依存パッケージもオフラインで再インストールしたい場合**

接続できる間に、当日と同じ OS・CPU・Python バージョンの環境で保存します。

```sh
python -m pip download --only-binary=:all: -r requirements-docs.txt -d wheelhouse-docs
```

ネット接続のない環境で仮想環境を作成・有効化した後、次を実行します。

```sh
python -m pip install --no-index --find-links=wheelhouse-docs -r requirements-docs.txt
```

`.venv-docs/` は別 PC へ移植せず、その PC で作り直してください。
`site-local/` と `wheelhouse-docs/` は Git 管理対象外です。

### 文書の追加と GitHub Pages への公開

新しいページは `docs/` に Markdown で追加し、`mkdocs.yml` の `nav` と
`docs/index.md` の一覧に登録します。文書間リンクには `.md` の相対パスを、
実装へのリンクには GitHub 上の `main` ブランチの URL を使います。
数式には `$...$` または `$$...$$` を使えます。

ライブラリを追加・変更するときは、使用法とあわせて実装解説も更新します。
自作ライブラリの解説は `docs/explanations/<ヘッダ名>.md`、
同梱 ACL の解説は `docs/explanations/atcoder/<ヘッダ名>.md` に置き、
使用法ページと解説ページを相互リンクします。
解説は `docs/explanations/index.md` と `mkdocs.yml` の「実装の解説」にも登録してください。

初回は GitHub の **Settings > Pages > Build and deployment > Source** を
**GitHub Actions** に設定してください。`main` への push または
**Actions > Documentation > Run workflow** で公開されます。
Pull Request ではビルドとリンク検証だけを実行します。
公開先は `https://sen469.github.io/kyopro-library/` です。

## ディレクトリ構成

- `lib/kyopro/`: 提出用ヘッダを置くディレクトリ
- `lib/all`: 全ライブラリをまとめて include するヘッダ
- `docs/`: ドキュメントの Markdown
- `docs/explanations/`: 基本原理・内部実装・改造時の注意点の解説
- `test/`: ライブラリの簡易テスト

コンパイル例:

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Ilib test/implicit_treap_test.cpp
```

## Convex Hull Trick

```cpp
#include "kyopro/convex_hull_trick.hpp"
```

傾きが単調な順序で直線を追加し、任意の順序の座標に対する最小値・最大値を求めます。
`add_line` はならし O(1)、`query` は O(log N) です。
最小値では傾きを非増加、最大値では非減少の順に追加してください。

詳しい使い方は [docs/convex_hull_trick.md](docs/convex_hull_trick.md) を参照してください。

## Implicit Treap

```cpp
#include "kyopro/implicit_treap.hpp"
```

ACL の `lazy_segtree` に近い形式で、`op`, `e`, `mapping`, `composition`, `id` を渡して使います。
`insert`, `erase`, `reverse`, `apply`, `prod`, `get`, `set`, `to_vec` が使えます。

詳しい使い方は [docs/implicit_treap.md](docs/implicit_treap.md) を参照してください。

## Dynamic Range Kth

```cpp
#include "kyopro/dynamic_range_kth.hpp"
```

整数配列の点更新と区間 Kth をオンラインで処理します。
`set`, `kth_smallest`, `kth_largest`, `range_freq`, `count` が使えます。
更新先の値の事前登録は不要で、区間は半開区間、順位は 0-indexed です。

詳しい使い方は [docs/dynamic_range_kth.md](docs/dynamic_range_kth.md)、
実装の解説は [docs/explanations/dynamic_range_kth.md](docs/explanations/dynamic_range_kth.md) を参照してください。

## Fenwick Tree

```cpp
#include "kyopro/fenwick_tree.hpp"
```

ACL と同じ `add(p, x)`・`sum(l, r)` で、点加算と半開区間の和を $O(\log n)$ で求めます。
整数型と `modint` に対応します。

詳しい使い方は [docs/fenwick_tree.md](docs/fenwick_tree.md)、
実装の解説は [docs/explanations/fenwick_tree.md](docs/explanations/fenwick_tree.md) を参照してください。

## Segtree

```cpp
#include "kyopro/segtree.hpp"
```

ACL の `segtree` と同じ公開メンバ関数を持つ独立実装です。
`set`, `get`, `prod`, `all_prod`, `max_right`, `min_left` に加え、
`size()` と、全要素を添字順にコピーする `to_vec()` が使えます。

詳しい使い方は [docs/segtree.md](docs/segtree.md)、
実装の解説は [docs/explanations/segtree.md](docs/explanations/segtree.md) を参照してください。

## Lazy Segtree

```cpp
#include "kyopro/lazy_segtree.hpp"
```

ACL の `lazy_segtree` と同じ操作を持つ独立実装です。
点・区間 `apply`、区間積、境界探索に加え、`size()` と `O(n)` の `to_vec()` が使えます。
`to_vec()` は遅延更新を葉まで伝播する非 `const` 関数です。

詳しい使い方は [docs/lazy_segtree.md](docs/lazy_segtree.md)、
実装の解説は [docs/explanations/lazy_segtree.md](docs/explanations/lazy_segtree.md) を参照してください。

## Dynamic Segtree

```cpp
#include "kyopro/dynamic_segtree.hpp"
```

必要な頂点だけを作るセグメント木です。
ACL の `segtree` に近い形式で、`op`, `e` を渡して使います。
座標が大きい場合でも、点更新、1 点取得、区間取得、`max_right`, `min_left` ができます。

詳しい使い方は [docs/dynamic_segtree.md](docs/dynamic_segtree.md) を参照してください。

## DSU

`#include "kyopro/dsu.hpp"`

[辺を保存しない Union-Find](docs/dsu.md)。

## Union Find

```cpp
#include "kyopro/union_find.hpp"
```

通常の Union-Find です。
`merge` で追加された辺数を連結成分ごとに管理し、`edge_count`, `unique_edge_count`, `group_count` で取得できます。

詳しい使い方は [docs/union_find.md](docs/union_find.md) を参照してください。

## Dynamic Union Find

```cpp
#include "kyopro/dynamic_union_find.hpp"
```

出てきた要素だけを管理する Union-Find です。
`long long` や `string` などのキーをそのまま使え、未登録の要素は `merge`, `same`, `leader`, `size` で自動追加されます。

詳しい使い方は [docs/dynamic_union_find.md](docs/dynamic_union_find.md) を参照してください。

## Heavy Light Decomposition

```cpp
#include "kyopro/heavy_light_decomposition.hpp"
```

`kyopro::hld h(n)` に辺を追加し、`build(root)` で木・森を重軽分解します。
`path(u, v)` は走査方向付きのパス区間列、`subtree(v)` は部分木の半開区間を返します。
辺モード、LCA、距離、k段祖先、パス上のk番目の頂点にも対応します。
構築は再帰なしの $O(n)$、パス分解・LCAは $O(\log(n+1))$ です。

詳しい使い方は [docs/heavy_light_decomposition.md](docs/heavy_light_decomposition.md)、
実装の解説は [docs/explanations/heavy_light_decomposition.md](docs/explanations/heavy_light_decomposition.md) を参照してください。

## Euler Tour

```cpp
#include "kyopro/euler_tour.hpp"
```

木または森の Euler Tour を作ります。
`in`, `out`, `subtree`, `order`, `parent`, `depth`, `is_ancestor` が使えます。
部分木の頂点集合は `order[in[v]], ..., order[out[v] - 1]` に対応します。

詳しい使い方は [docs/euler_tour.md](docs/euler_tour.md) を参照してください。

## Persistent Segtree

```cpp
#include "kyopro/persistent_segtree.hpp"
```

各更新後の版を残せるセグメント木です。
ACL の `segtree` に近い形式で、`op`, `e` を渡して使います。
`set` は元の木を変更せず、新しい版を返します。

詳しい使い方は [docs/persistent_segtree.md](docs/persistent_segtree.md) を参照してください。

## Segtree ND

```cpp
#include "kyopro/segtree_nd.hpp"
```

任意次元配列に対する点更新・直方体領域取得ができるセグメント木です。
`segtree_nd<S, D, op, e>` として、次元数をテンプレート引数で指定して使います。

詳しい使い方は [docs/segtree_nd.md](docs/segtree_nd.md) を参照してください。

## Persistent Union Find

```cpp
#include "kyopro/persistent_union_find.hpp"
```

各併合後の版を残せる Union-Find です。
`merge` は元の版を変更せず、併合後の版と実際に併合したかを返します。

詳しい使い方は [docs/persistent_union_find.md](docs/persistent_union_find.md) を参照してください。

## Sparse Table

```cpp
#include "kyopro/sparse_table.hpp"
```

静的配列に対して、`min`, `max`, `gcd` などの冪等な区間演算を $O(1)$ で求めます。
ACL の `segtree` に近い形式で、`op`, `e` を渡して使います。

詳しい使い方は [docs/sparse_table.md](docs/sparse_table.md) を参照してください。

## Cumulative Sum

```cpp
#include "kyopro/cumulative_sum.hpp"
```

任意次元の累積和です。
`cumulative_sum_nd<T, D>` として、次元数をテンプレート引数で指定して使います。

詳しい使い方は [docs/cumulative_sum.md](docs/cumulative_sum.md) を参照してください。

## Interval Heap

```cpp
#include "kyopro/interval_heap.hpp"
```

両端優先度付きキューです。
最小値と最大値を $O(1)$ で取得し、挿入、最小値削除、最大値削除を $O(\log n)$ で行います。

詳しい使い方は [docs/interval_heap.md](docs/interval_heap.md) を参照してください。

## Interval Set

```cpp
#include "kyopro/interval_set.hpp"
```

整数上の半開区間を、互いに重ならず隣接もしない区間へ統合して管理します。
区間の追加・削除、包含判定、包含区間の取得、`mex`、区間列挙ができます。

詳しい使い方は [docs/interval_set.md](docs/interval_set.md) を参照してください。

## Geometry

```cpp
#include "kyopro/geometry.hpp"
```

2次元幾何で使う点・直線・円と、公差 `eps` 付きの判定関数集です。
直線上判定、同一直線判定、円周上判定、円同士の位置関係などが使えます。

詳しい使い方は [docs/geometry.md](docs/geometry.md) を参照してください。

## Angular Sort

```cpp
#include "kyopro/angular_sort.hpp"
```

点を正の x 軸方向から反時計回りの偏角順に $O(n \log n)$ でソートします。
第 2 引数で `angular_sort(points, {sx, sy})` のように開始方向を指定できます。
`angular_sort_options<T>` を渡すと、開始方向を先頭側／末尾側に置くか、時計回りか、原点の位置も指定できます。
同じ偏角の点は原点から近い順、原点 `(0, 0)` は先頭に並びます。
元の配列を変更せず添字列を返す `angular_sorted_indices` もあります。

詳しい使い方は [docs/angular_sort.md](docs/angular_sort.md) を参照してください。

## Arbitrary Mod Convolution

```cpp
#include "kyopro/arbitrary_mod_convolution.hpp"
```

任意 mod で畳み込みを $O(n \log n)$ で行います。
3 つの NTT friendly prime で計算し、CRT で指定した mod に復元します。

詳しい使い方は [docs/arbitrary_mod_convolution.md](docs/arbitrary_mod_convolution.md) を参照してください。

## Balanced Binary Search Tree

```cpp
#include "kyopro/balanced_binary_search_tree.hpp"
```

重複を許す平衡二分探索木です。
`insert`, `erase`, `count`, `contains`, `lower_bound`, `upper_bound`, `kth`, `order_of_key`, `to_vec` が使えます。

詳しい使い方は [docs/balanced_binary_search_tree.md](docs/balanced_binary_search_tree.md) を参照してください。

## Math

`#include "kyopro/math.hpp"`

[整数の累乗・逆元・中国剰余定理・床関数の和](docs/math.md)。

## Modint

`#include "kyopro/modint.hpp"`

[固定・動的な法での剰余演算](docs/modint.md)。

## Convolution

`#include "kyopro/convolution.hpp"`

[NTT による畳み込み](docs/convolution.md)。

## Binomial

```cpp
#include "kyopro/binomial.hpp"
```

素数 mod で `nCk` を計算します。
階乗と逆階乗を前計算し、`comb(n, k)` または `operator()(n, k)` で二項係数を返します。

詳しい使い方は [docs/binomial.md](docs/binomial.md) を参照してください。

## Bisect

```cpp
#include "kyopro/bisect.hpp"
```

整数の半開区間 `[first, last)` で、単調な判定が真になる最初の位置を二分探索します。
該当する位置がなければ `last` を返します。

詳しい使い方は [docs/bisect.md](docs/bisect.md) を参照してください。

## Ternary Search

```cpp
#include "kyopro/ternary_search.hpp"
```

整数の半開区間 `[first, last)` で、単峰な関数の最小値または最大値を取る位置を三分探索します。
同じ最適値を取る位置が複数あれば最も左を返します。

詳しい使い方は [docs/ternary_search.md](docs/ternary_search.md) を参照してください。

## BigInt

```cpp
#include "kyopro/bigint.hpp"
```

符号付き多倍長整数です。
`cin` で読み込んで `+`, `-`, `*`, 比較、`__int128` などの整数型との相互変換ができます。

詳しい使い方は [docs/bigint.md](docs/bigint.md) を参照してください。

## Run Length Encoding

```cpp
#include "kyopro/run_length_encoding.hpp"
```

連続する同じ値を `(値, 個数)` にまとめるランレングス圧縮です。
文字列、`vector`、iterator 範囲に対して使えます。

詳しい使い方は [docs/run_length_encoding.md](docs/run_length_encoding.md) を参照してください。

## Manacher

```cpp
#include "kyopro/manacher.hpp"
```

各中心の最長回文半径を $O(n)$ で求めます。
奇数長は `manacher(s)`、偶数長は `manacher_even(s)`、半開区間 `[l, r)` の回文判定は `palindrome_radii(s).is_palindrome(l, r)` が使えます。

詳しい使い方は [docs/manacher.md](docs/manacher.md) を参照してください。

## Aho–Corasick

```cpp
#include "kyopro/aho_corasick.hpp"
```

`aho_corasick<CHAR_SIZE, BASE>` に `insert()` でパターンを登録し、`build()` で構築します。
`count(text)` で各パターンの出現回数、`find_all(text)` で一致位置と登録IDを取得できます。
重複・空パターン・重なった一致に対応し、追加登録後も再構築できます。

詳しい使い方は [docs/aho_corasick.md](docs/aho_corasick.md)、
実装の解説は [docs/explanations/aho_corasick.md](docs/explanations/aho_corasick.md) を参照してください。

## String

`#include "kyopro/string.hpp"`

[接尾辞配列・LCP 配列・Z アルゴリズム](docs/string.md)。

## KMP

```cpp
#include "kyopro/kmp.hpp"
```

文字列や `vector` からパターンの出現位置を $O(n + m)$ で検索します。
重なりを含む全出現位置の取得、最初の出現位置の取得、prefix function の計算ができます。

詳しい使い方は [docs/kmp.md](docs/kmp.md) を参照してください。

## Rolling Hash

```cpp
#include "kyopro/rolling_hash.hpp"
```

$2^{61} - 1$ mod の Rolling Hash です。
文字列や整数列に対して、部分列ハッシュ、部分列一致判定、LCP を求められます。

詳しい使い方は [docs/rolling_hash.md](docs/rolling_hash.md) を参照してください。

## Sieve

```cpp
#include "kyopro/sieve.hpp"
```

エラトステネスの篩です。
素数判定、素数列挙、最小素因数、素因数分解、約数列挙ができます。
`kyopro::sieve<long long>` のように、素因数分解や約数列挙の値の型を指定できます。
`factorize(x)` は篩の上限を超える値も Miller-Rabin と Pollard Rho で分解します。
`segmented_sieve(first, last)` で大きな半開区間 `[first, last)` の区間篩も構築できます。

詳しい使い方は [docs/sieve.md](docs/sieve.md) を参照してください。

## Factorial Mod

```cpp
#include "kyopro/factorial_mod.hpp"
```

素数 mod で `n! mod p` を求めます。
`n < p` では 0 側または `p - 1` 側の近い方から計算し、`n >= p` では `0` を返します。
計算量は `n < p` で `O(min(n, p - 1 - n) + log p)` です。

詳しい使い方は [docs/factorial_mod.md](docs/factorial_mod.md) を参照してください。

## Compress

```cpp
#include "kyopro/compress.hpp"
```

座標圧縮を $O(n \log n)$ で行います。
圧縮後の配列と、圧縮後の値から元の値へ戻すための重複なし昇順配列を返します。
後から `get`, `lower_bound`, `upper_bound`, `contains` を使える `compressor` 型もあります。

詳しい使い方は [docs/compress.md](docs/compress.md) を参照してください。

## Bipartite Graph

```cpp
#include "kyopro/bipartite_graph.hpp"
```

`add_edge` で辺を登録し、`build()` を明示的に呼びます。
無向グラフが二部グラフか $O(n + m)$ で判定し、二部グラフなら各頂点の 2 彩色を取得できます。
非連結グラフ、自己ループ、多重辺を扱えます。

詳しい使い方は [docs/bipartite_graph.md](docs/bipartite_graph.md) を参照してください。

## SCC Graph

`#include "kyopro/scc_graph.hpp"`

[有向グラフの強連結成分分解](docs/scc_graph.md)。

## 2-SAT

`#include "kyopro/two_sat.hpp"`

[2-CNF の充足可能性判定と解の復元](docs/two_sat.md)。

## Max Flow

`#include "kyopro/mf_graph.hpp"`

[最大流と最小カット](docs/mf_graph.md)。

## Min Cost Flow

`#include "kyopro/mcf_graph.hpp"`

[最小費用流と費用曲線](docs/mcf_graph.md)。

## Cycle Detection

```cpp
#include "kyopro/cycle_detection.hpp"
```

`kyopro::directed_cycle` / `kyopro::undirected_cycle` に `add_edge` で辺を登録し、`build()` で計算します。
有向グラフと無向グラフのサイクルを $O(n + m)$ で検出します。
見つかったサイクルの頂点列を返し、サイクルがない場合は空の `vector<int>` を返します。
辺リスト版の無向グラフでは自己ループと多重辺も検出できます。

詳しい使い方は [docs/cycle_detection.md](docs/cycle_detection.md) を参照してください。

## Directed MST

```cpp
#include "kyopro/directed_mst.hpp"
```

`kyopro::directed_mst<T> g(n)` を作り、`g.add_edge(from, to, cost)` で有向辺を追加します。
`g.build(root)` は根から全頂点へ到達する最小全域有向木を求め、
構築可否 `exists`・合計コスト `cost`・採用辺ID `edge_ids` を返します。
返り値の `parent(v)` または `parents[v]` で親を取得できます（根は `-1`、成功時のみ）。
負の重み・多重辺に対応し、根を変えた再計算もできます。
遅延減算付きヒープと縮約木を使うChu–Liu/Edmonds法で、
時間 $O((n+m)\log(n+m+1))$、追加空間 $O(n+m)$ です。

詳しい使い方は [docs/directed_mst.md](docs/directed_mst.md)、
実装の解説は [docs/explanations/directed_mst.md](docs/explanations/directed_mst.md) を参照してください。

## Minimum Spanning Tree

```cpp
#include "kyopro/minimum_spanning_tree.hpp"
```

`kyopro::minimum_spanning_tree<T> g(n)` を作り、`g.add_edge(u, v, cost)` で辺を追加します。
`g.build()` は合計コスト・採用辺ID・連結成分数を返し、非連結の場合は最小全域森を求めます。
辺IDは追加順で、`g.get_edge(id)` で辺を取得できます。辺の追加後に再び `build()` を呼ぶこともできます。
負の重み・多重辺・自己ループに対応しています。

詳しい使い方は [docs/minimum_spanning_tree.md](docs/minimum_spanning_tree.md)、
実装の解説は [docs/explanations/minimum_spanning_tree.md](docs/explanations/minimum_spanning_tree.md) を参照してください。

## Dijkstra

```cpp
#include "kyopro/dijkstra.hpp"
```

`kyopro::dijkstra<T> g(n)` に `add_edge(from, to, cost)` で辺を登録し、`g.build(start)` で計算します。
非負重みのグラフで、始点から各頂点への最短距離を $O((n + m) \log n)$ で求めます。
隣接リストまたは `{from, to, cost}` の辺リストから使えます。
到達判定と最短経路復元もできます。

詳しい使い方は [docs/dijkstra.md](docs/dijkstra.md) を参照してください。

## Doubling

```cpp
#include "kyopro/doubling.hpp"
```

コンストラクタは遷移の登録のみです。`add_edge`（`set_next` と同義）で設定し、`build()` 後に問い合わせます。
関数グラフ上で同じ遷移を何回も適用した結果を $O(\log k)$ で求めます。
遷移先がない場合は `-1` を使えます。
辺の値を畳み込みながら移動する `doubling_monoid` もあります。

詳しい使い方は [docs/doubling.md](docs/doubling.md) を参照してください。

## Lowest Common Ancestor

```cpp
#include "kyopro/lowest_common_ancestor.hpp"
```

木の 2 頂点の最小共通祖先をダブリングで求めます。
`lca`, `dist`, `kth_ancestor` が使え、森では別成分の `lca` と `dist` は `-1` を返します。

詳しい使い方は [docs/lowest_common_ancestor.md](docs/lowest_common_ancestor.md) を参照してください。

## Matrix

```cpp
#include "kyopro/matrix.hpp"
```

行列の加算、減算、乗算、累乗を行います。
`long long` や `atcoder::modint` など、`+`, `-`, `*`, `T(0)`, `T(1)` が使える型で利用できます。
素数を法とする `modint` などの厳密な体上では、`determinant()`・`inverse()`・`rank()` も使えます。
`inverse()` は逆行列が存在しない場合に `std::nullopt` を返します。
`solve(b)` で一次連立方程式 `Ax = b` を解き、解の有無・特殊解・解空間の基底を取得できます。

詳しい使い方は [docs/matrix.md](docs/matrix.md) を参照してください。

## Mo's Algorithm

```cpp
#include "kyopro/mo.hpp"
```

静的配列に対するオフライン区間クエリを、区間の両端を移動させながら処理します。
左右共通の追加・削除処理だけでなく、左右で異なる処理も指定できます。

詳しい使い方は [docs/mo.md](docs/mo.md) を参照してください。

## Eulerian Path / Cycle

```cpp
#include "kyopro/eulerian.hpp"
```

有向・無向グラフのオイラー路・オイラー閉路を `path()`・`cycle()` で求めます。
始点指定・自己ループ・多重辺に対応し、頂点列と辺 ID 列を返します。
時間・追加空間ともに $O(n+m)$ です。

詳しい使い方は [docs/eulerian.md](docs/eulerian.md)、
実装の解説は [docs/explanations/eulerian.md](docs/explanations/eulerian.md) を参照してください。

## Hamiltonian Path / Cycle

```cpp
#include "kyopro/hamiltonian.hpp"
```

有向・無向グラフのハミルトン路・ハミルトン閉路を `path()`・`cycle()` で復元します。
路の始点・終点の指定にも対応します。最大24頂点、時間 $O(n2^n)$、追加空間 $O(2^n+n)$ です。

詳しい使い方は [docs/hamiltonian.md](docs/hamiltonian.md)、
実装の解説は [docs/explanations/hamiltonian.md](docs/explanations/hamiltonian.md) を参照してください。

## Topological Sort

```cpp
#include "kyopro/topological_sort.hpp"
```

`kyopro::topological_sort g(n)` に `add_edge(from, to)` で辺を登録し、`g.build()` で計算します。
DAG のトポロジカル順序を $O(n + m)$ で求めます。
隣接リストまたは `{from, to}` の辺リストから使えます。
閉路がある場合は空の `vector<int>` を返します。

詳しい使い方は [docs/topological_sort.md](docs/topological_sort.md) を参照してください。

## Tree Centroid

```cpp
#include "kyopro/tree_centroid.hpp"
```

無向木の重心をすべて、頂点番号の昇順で返します。
`kyopro::tree_centroid g(n)` に `add_edge(u, v)` で辺を登録し、`g.build()` で重心を求めます。
`g.build(weights)` に非負整数の頂点重み配列を渡すと、重みの合計で判定します。
時間・追加空間ともに $O(n)$ で、再帰は使用しません。

詳しい使い方は [docs/tree_centroid.md](docs/tree_centroid.md)、
実装の解説は [docs/explanations/tree_centroid.md](docs/explanations/tree_centroid.md) を参照してください。

## Tree Diameter

```cpp
#include "kyopro/tree_diameter.hpp"
```

`kyopro::tree_diameter<T> g(n)` に `add_edge(u, v, cost)` で辺を登録し、`g.build()` で計算します。
重み付き木の直径を $O(n)$ で求めます。
直径の長さ・両端・経路と、中心点または中心辺を返します。

詳しい使い方は [docs/tree_diameter.md](docs/tree_diameter.md) を参照してください。

## Rerooting DP

```cpp
#include "kyopro/rerooting_dp.hpp"
```

木の全方位 DP を $O(n)$ で行います。
ACL の `segtree` / `lazy_segtree` に近い形式で、`op`, `e`, `f_ve`, `f_ev` をテンプレート引数で渡して使います。
`kyopro::rerooting_dp<R, M, op, e, f_ve, f_ev> g(n)` を作り、`add_edge` で辺を追加します。
`g.build(root)` は部分木 DP の配列、`g.reroot()` は各頂点を根にしたときの答えを返します。
どちらも複数回呼べます。外部の重みなどを変更した場合は `build` を呼び直してください。
`add_edge(u, v, idx, xdi)` で方向別の辺 ID も指定できます。

詳しい使い方は [docs/rerooting_dp.md](docs/rerooting_dp.md) を参照してください。

## Binary Trie

```cpp
#include "kyopro/binary_trie.hpp"
```

符号なし整数の多重集合をビット Trie で管理します。
挿入・削除、XOR 最小/最大、昇順 k 番目、未満個数を $O(BIT\_SIZE)$、全要素への XOR を $O(1)$ で処理できます。

詳しい使い方は [docs/binary_trie.md](docs/binary_trie.md) を参照してください。

## Trie

```cpp
#include "kyopro/trie.hpp"
```

文字列集合を Trie 木で管理します。
`insert`, `erase`, `count`, `contains`, `starts_with`, `prefix_count` が使えます。

詳しい使い方は [docs/trie.md](docs/trie.md) を参照してください。

## Dynamic Wavelet Matrix

```cpp
#include "kyopro/dynamic_wavelet_matrix.hpp"
```

整数列の挿入・削除・点更新と区間 Kth をオンラインで処理します。
`insert`, `erase`, `set`, `kth_smallest`, `kth_largest`, `range_freq`, `count` が使えます。
値の事前登録は不要で、区間は半開区間、順位は 0-indexed です。

詳しい使い方は [docs/dynamic_wavelet_matrix.md](docs/dynamic_wavelet_matrix.md)、
実装の解説は [docs/explanations/dynamic_wavelet_matrix.md](docs/explanations/dynamic_wavelet_matrix.md) を参照してください。

## Wavelet Matrix

```cpp
#include "kyopro/wavelet_matrix.hpp"
```

静的配列に対して、区間 k 番目、区間内の値の個数、前駆・後継を $O(\log \sigma)$ で求めます。
内部で座標圧縮するため、負数や `long long` も扱えます。

詳しい使い方は [docs/wavelet_matrix.md](docs/wavelet_matrix.md) を参照してください。

## Weighted Union Find

```cpp
#include "kyopro/weighted_union_find.hpp"
```

各頂点にポテンシャルを持つ Union-Find です。
制約 `potential[b] - potential[a] = w` の追加、矛盾検出、同一連結成分内のポテンシャル差取得ができます。

詳しい使い方は [docs/weighted_union_find.md](docs/weighted_union_find.md) を参照してください。

## LIS

```cpp
#include "kyopro/lis.hpp"
```

最長増加部分列の長さを `lis_length(a)`、復元結果を `lis(a)` で取得します。
第 2 引数を `false` にすると広義増加、第 3 引数に比較関数を渡すと減少部分列などにも対応します。
時間計算量は $O(n\log n)$ です。

詳しい使い方は [docs/lis.md](docs/lis.md)、
実装の解説は [docs/explanations/lis.md](docs/explanations/lis.md) を参照してください。

## 提出用 include 展開

リポジトリ直下で、セットアップなしで実行できます。

```sh
python3 expander.py main.cpp
make expand P=main
python3 expander.py main.cpp -o submit.cpp
python3 expander.py main.cpp --full
```

`#include <all>` / `#include "all"` は使用する識別子からヘッダを選別し、依存先も展開します。
明示した個別ヘッダは常に展開します。選別を無効にするには `--full` を指定します。
詳細は [提出用の展開](docs/usage.md#提出用にライブラリを展開) を参照してください。
`#include <bits/stdc++.h>` のような通常のシステム include はそのまま残し、同梱している `atcoder/...` は展開します。
展開したヘッダの開始コメントには GitHub 上の参照 URL も出力します。
出力先を指定しない場合は標準出力に出力します。

```cpp
// begin: kyopro/binomial.hpp (https://github.com/sen469/kyopro-library/blob/main/lib/kyopro/binomial.hpp)
```

URL を変える場合は `--github-base` を指定します。
空文字を指定すると URL 出力を無効にできます。

## セットアップ

引数で配置先を指定します。省略時は環境変数 `COMPETITIVE_PROGRAMMING_DIR`、未設定なら `~/competitive-programming` を使います。

```sh
./setup.sh ~/my/kyopro
```

競プロディレクトリには `lib` へのシンボリックリンクを作り、`expander.py` と `rantes.sh` をコピーします。`generate.py` と `ans.cpp` がない場合は、ランテス用の雛形も作成します。
再実行すると両スクリプトが上書きされます。既存の Makefile や解答は変更しません。
コピーしたツールは同じ場所の `lib/` を参照します。

```sh
cd ~/my/kyopro
python3 expander.py j.cpp
make expand P=j  # 既存の Makefile に expand ターゲットがある場合
```
