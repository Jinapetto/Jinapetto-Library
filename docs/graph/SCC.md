# scc (強連結成分分解)
Kosaraju 法。0-indexed、有向グラフ。

## 使い方
- `scc g(n)` : $n$ 頂点で初期化
- `g.add_e(from, to)` : 有向辺を追加 — $O(1)$
- `g.build()` : 強連結成分のリスト (`vector<vector<int>>`) を返す。成分はトポロジカル順 (辺 $u \to v$ なら $u$ の成分が先) — $O(N+M)$
- `g.comp[v]` : $v$ の成分番号 (トポロジカル順)

## 注意
- 辺を足して `build()` し直してよい。
- 再帰 DFS (深さ最大 $N$)。マクロ `ALL` を使う。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://ei1333.github.io/luzhiled/snippets/graph/strongly-connected-components.html

## verify
- https://judge.yosupo.jp/submission/252371
