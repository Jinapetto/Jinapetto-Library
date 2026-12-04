# range_edge_graph (区間に辺を張るグラフ)
セグ木 2 本で「区間 → 区間」の辺を張り、単一始点最短路を求める。0-indexed、半開区間。

## 使い方
- `range_edge_graph<W> g(n)` : $n$ 頂点 (内部で $4n$ 頂点) で初期化 — $O(N)$
- `g.add_edge(l1, r1, l2, r2, w)` : $[l_1, r_1)$ の各頂点から $[l_2, r_2)$ の各頂点へ重み $w$ の有向辺 — $O(\log N)$
- `g.dijkstra(s)` : 頂点 $s$ から各頂点 $0..n-1$ への最短距離。到達不能は `numeric_limits<W>::max()` — $O((N + M\log N)\log(N+M))$

## 注意
- $w \ge 0$。1 本の辺は `add_edge(u, u+1, v, v+1, w)`。

<!-- ここから下は PDF に印刷されない -->
## verify
- 問題: https://atcoder.jp/contests/nikkei2019-2-qual/tasks/nikkei2019_2_qual_d (verify/graph/Range_Edge_Graph-nikkei2019_2_qual_d.cpp)
