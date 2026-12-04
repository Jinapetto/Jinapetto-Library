# mcf_graph (最小費用流)
ACL の `mcf_graph` とほぼ同じ (Primal-Dual + Dijkstra)。0-indexed、有向辺。

## 使い方
- `mcf_graph<Cap, Cost> g(n)` : $n$ 頂点で初期化
- `g.add_edge(from, to, cap, cost)` : 辺を追加し、辺番号を返す — $O(1)$
- `g.flow(s, t, limit = ∞)` : 流量 `limit` まで流し、`{流量, コスト}` を返す
- `g.slope(s, t, limit = ∞)` : 流量–最小コストの折れ線の頂点列 (`{0,0}` から始まる)
- `g.get_edge(i)` / `g.edges()` : `{from, to, cap, flow, cost}`
- 計算量 $O(F (N+M)\log(N+M))$ ($F$ は流量)

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::mcf_graph` と書く (書かないと曖昧でコンパイルエラー)。
- `cost` は非負であること (Dijkstra)。負辺は頂点ポテンシャル等で非負にしておく。
- `flow` / `slope` は 1 インスタンスにつき 1 回だけ呼ぶ (ポテンシャルを 0 から作り直すため、2 回目は残余グラフの負辺で壊れる)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://atcoder.github.io/ac-library/production/document_ja/mincostflow.html

## verify
- https://onlinejudge.u-aizu.ac.jp/status/users/Jinapetto/submissions/1/GRL_6_B/judge/9759850/C++17
- https://judge.yosupo.jp/submission/243301 (旧 docs のリンク表示テキスト)
