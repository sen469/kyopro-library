# 競プロライブラリ

C++ 用ライブラリの API・制約・計算量・使用例。

## 利用ガイド

[配置・ランテス・提出用展開](usage.md)

ライブラリの置き場所とセットアップから、ランダムテストの実行、
提出用の1ファイルへの展開までを説明しています。

[実装の解説一覧](explanations/index.md)

[デバッグ出力](debug.md)

各ライブラリの基本原理、内部データ、不変条件、計算量の根拠と、
コンテスト中に実装を変更するときの注意点を説明しています。

## データ構造

| ライブラリ | 用途 |
| --- | --- |
| [Convex Hull Trick](convex_hull_trick.md) | 直線追加・指定座標での最小値／最大値 |
| [DSU](dsu.md) | 辺を保存しない Union-Find |
| [Union Find](union_find.md) | 連結判定・成分ごとの辺数・連結成分数 |
| [Dynamic Union Find](dynamic_union_find.md) | 任意のキーを使った連結管理 |
| [Weighted Union Find](weighted_union_find.md) | 重み付きの連結管理 |
| [Persistent Union Find](persistent_union_find.md) | 過去の版を保持する連結管理 |
| [Dynamic Segtree](dynamic_segtree.md) | 大きな座標範囲の点更新・区間集約 |
| [Segtree](segtree.md) | ACL 互換 API の点更新・区間積・境界探索、全要素取得 |
| [Fenwick Tree](fenwick_tree.md) | 点加算・区間和 |
| [Lazy Segtree](lazy_segtree.md) | ACL 互換 API の区間更新・区間積・境界探索、全要素取得 |
| [Persistent Segtree](persistent_segtree.md) | 過去の版を保持する点更新・区間集約 |
| [Segtree ND](segtree_nd.md) | 多次元の点更新・区間集約 |
| [Implicit Treap](implicit_treap.md) | 列への挿入・削除・反転・区間操作 |
| [Balanced Binary Search Tree](balanced_binary_search_tree.md) | 順序付き集合 |
| [Sparse Table](sparse_table.md) | 静的な区間クエリ |
| [Wavelet Matrix](wavelet_matrix.md) | 区間内の順位・頻度クエリ |
| [Dynamic Wavelet Matrix](dynamic_wavelet_matrix.md) | 列の挿入・削除・点更新とオンライン区間 Kth |
| [Dynamic Range Kth](dynamic_range_kth.md) | 点更新・オンライン区間 Kth・頻度クエリ |
| [Cumulative Sum](cumulative_sum.md) | 多次元累積和 |
| [Interval Set](interval_set.md) | 整数区間の集合管理 |
| [Interval Heap](interval_heap.md) | 両端優先度付きキュー |
| [Binary Trie](binary_trie.md) | 整数をビット単位で管理 |

## グラフ・木

| ライブラリ | 用途 |
| --- | --- |
| [Dijkstra](dijkstra.md) | 非負辺重みの最短経路 |
| [Minimum Spanning Tree](minimum_spanning_tree.md) | 最小全域木・最小全域森 |
| [Directed MST](directed_mst.md) | 根を指定した最小全域有向木 |
| [Topological Sort](topological_sort.md) | 有向グラフのトポロジカル順序 |
| [SCC Graph](scc_graph.md) | 有向グラフの強連結成分分解 |
| [2-SAT](two_sat.md) | 2-CNF の充足可能性判定と解の復元 |
| [Max Flow](mf_graph.md) | 最大流と最小カット |
| [Min Cost Flow](mcf_graph.md) | 最小費用流と費用曲線 |
| [Cycle Detection](cycle_detection.md) | 閉路検出 |
| [Hamiltonian Path / Cycle](hamiltonian.md) | ハミルトン路・閉路の探索と復元 |
| [Eulerian Path / Cycle](eulerian.md) | オイラー路・閉路の頂点列と辺 ID 列 |
| [Bipartite Graph](bipartite_graph.md) | 二部グラフ判定 |
| [Euler Tour](euler_tour.md) | 部分木を連続区間に変換 |
| [Heavy Light Decomposition](heavy_light_decomposition.md) | 重軽分解・パス区間・LCA |
| [Lowest Common Ancestor](lowest_common_ancestor.md) | 最小共通祖先 |
| [Tree Diameter](tree_diameter.md) | 木の直径 |
| [Tree Centroid](tree_centroid.md) | 木の重心をすべて列挙（頂点重み付き対応） |
| [Rerooting DP](rerooting_dp.md) | 全方位木 DP |
| [Doubling](doubling.md) | 遷移の繰り返し |

## 文字列

| ライブラリ | 用途 |
| --- | --- |
| [Aho–Corasick](aho_corasick.md) | 複数パターンの同時検索・出現回数 |
| [Rolling Hash](rolling_hash.md) | 部分文字列のハッシュ |
| [String](string.md) | 接尾辞配列・LCP 配列・Z アルゴリズム |
| [KMP](kmp.md) | パターン検索 |
| [Manacher](manacher.md) | 回文の検出 |
| [Trie](trie.md) | 接頭辞を共有する文字列集合 |
| [Run Length Encoding](run_length_encoding.md) | 連続する同一要素の圧縮 |

## 数学

| ライブラリ | 用途 |
| --- | --- |
| [Sieve](sieve.md) | 素数・素因数分解 |
| [Math](math.md) | 整数の累乗・逆元・中国剰余定理・床関数の和 |
| [Modint](modint.md) | 固定・動的な法での剰余演算 |
| [Convolution](convolution.md) | NTT による畳み込み |
| [Binomial](binomial.md) | 二項係数 |
| [Factorial Mod](factorial_mod.md) | 素数を法とする階乗 |
| [Arbitrary Mod Convolution](arbitrary_mod_convolution.md) | 任意の法での畳み込み |
| [Matrix](matrix.md) | 行列演算・行列式・逆行列・ランク・連立方程式 |
| [Bigint](bigint.md) | 多倍長整数 |
| [Geometry](geometry.md) | 幾何演算 |
| [Angular Sort](angular_sort.md) | 偏角ソート |

## その他

| ライブラリ | 用途 |
| --- | --- |
| [Bisect](bisect.md) | 二分探索 |
| [Ternary Search](ternary_search.md) | 三分探索 |
| [Coordinate Compression](compress.md) | 座標圧縮 |
| [Mo](mo.md) | オフライン区間クエリ |
| [LIS](lis.md) | 最長増加部分列の長さ・復元（狭義／広義） |
| [Random Test Generator](random_test_generator.md) | ランダムテスト生成 |

## ACL（同梱版）

[ACL 一覧](atcoder/index.md) / [DSU](atcoder/dsu.md) /
[Fenwick Tree](atcoder/fenwicktree.md) / [Segtree](atcoder/segtree.md) /
[Lazy Segtree](atcoder/lazysegtree.md) / [Max Flow](atcoder/maxflow.md) /
[Min Cost Flow](atcoder/mincostflow.md) / [SCC](atcoder/scc.md) /
[Two SAT](atcoder/twosat.md) / [Math](atcoder/math.md) /
[Modint](atcoder/modint.md) / [Convolution](atcoder/convolution.md) /
[String](atcoder/string.md) / [Appendix](atcoder/appendix.md)
