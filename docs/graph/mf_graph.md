# mf_graph (最大流)
ACL の `mf_graph` とほぼ同じ (Dinic)。0-indexed、有向辺。

## 使い方
- `mf_graph<Cap> g(n)` : $n$ 頂点で初期化
- `g.add_edge(from, to, cap)` : 辺を追加し、辺番号を返す — $O(1)$
- `g.flow(s, t, limit = ∞)` : $s \to t$ に流せるだけ流し流量を返す。複数回呼ぶと続きから流す — $O(N^2 M)$
- `g.min_cut(s)` : `flow` 後、残余グラフで $s$ から到達可能か (`vector<bool>`) — $O(N+M)$
- `g.get_edge(i)` / `g.edges()` : `{from, to, cap, flow}`
- `g.change_edge(i, new_cap, new_flow)` : 辺 $i$ の容量・流量を変更

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::mf_graph` と書く (書かないと曖昧でコンパイルエラー)。
- 二部マッチングは $O(M\sqrt{N})$。DFS は再帰 (深さはレベル数以下)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://atcoder.github.io/ac-library/production/document_ja/maxflow.html

## verify
- https://judge.yosupo.jp/submission/243301
