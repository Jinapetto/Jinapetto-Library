# max_independent (最大独立集合)
半分全列挙で最大独立集合を 1 つ構成する。補グラフの最大独立集合 = 最大クリーク。0-indexed。

## 使い方
- `max_independent(n, g)` : 隣接行列 `vector<vector<bool>> g` のグラフの最大独立集合の頂点リスト (昇順) を返す — $O(N 2^{N/2})$

## 注意
- $N \le 40$ 程度 ($N=40$ で約 0.1 秒)。自己ループは無視される。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://img.atcoder.jp/code-thanks-festival-2017-open/editorial.pdf?_gl=1*1m8uhx0*_ga*Mjk1MzkxMjMuMTY2OTQ2Mzg2NA..*_ga_RC512FD18N*czE3NTEzNzczMTgkbzEzODYkZzEkdDE3NTEzNzczNTIkajI2JGwwJGgw

## verify
- https://atcoder.jp/contests/code-thanks-festival-2017-open/submissions/67223562 (集合のサイズのみ verify)
