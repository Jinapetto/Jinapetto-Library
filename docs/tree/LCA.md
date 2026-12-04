# EulerTour (LCA)
オイラーツアー + Sparse Table で LCA を $O(1)$ で求める。0-indexed。

## 使い方
- `EulerTour et(n)` : $n$ 頂点で初期化
- `et.add_edge(a, b)` : 無向辺を追加
- `et.build(root = 0)` : 構築 — $O(N\log N)$
- `et.lca(a, b)` : LCA — $O(1)$
- `et.in[v]` : ツアー `et.idx` で $v$ が最初に現れる位置、`et.depth` は深さ列

## 注意
- 再帰 DFS (深さ最大 $N$)。メモリ $O(N \log N)$ (Sparse Table)。
- 森なら各成分の根で `build` を呼んでよいが、呼ぶたびに Sparse Table を全体で作り直す ($O(N\log N)$/回)。成分が多いときは超頂点を足して 1 回で `build` する。別成分同士の `lca` は無意味。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://qiita.com/recuraki/items/72e37eb9be9f71bc623a
- Sparse Table: https://ei1333.github.io/luzhiled/snippets/structure/sparse-table.html

## verify
- https://judge.yosupo.jp/submission/247159
- https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9840931#1
