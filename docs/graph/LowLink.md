# LowLink (関節点・橋)
無向グラフの関節点と橋を列挙する。0-indexed。非連結でもよい。

## 使い方
- `LowLink low(g)` : `vector<vector<int>>& g` (隣接リスト) を参照で保持 (変数名を `ll` にすると型 `ll` が隠れる)
- `low.build()` : 構築 — $O(V+E)$
- `low.arti` : 関節点のリスト (`vector<int>`)
- `low.bridge` : 橋のリスト (`vector<pair<int,int>>`, 各 pair は (小, 大))
- `low.ord[v]`, `low.low[v]` : DFS 順と lowlink。DFS 木の辺 $(u \to v)$ が橋 $\iff$ `ord[u] < low[v]`

## 注意
- 多重辺・自己ループ可 (親への辺は 1 本だけ無視)。
- 再帰 DFS (深さ最大 $V$)。`g` は参照なので一時オブジェクトを渡せない。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://ei1333.github.io/luzhiled/snippets/graph/lowlink.html

## verify
- https://judge.yosupo.jp/submission/248075 (多重辺の対応を雑にしたため計算量が悪化)
- ICPC2019 Yokohama One-Way Conveyors: https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9840931#1
- DFS 木を復元するために改造したもの: https://atcoder.jp/contests/abc334/submissions/61112922
