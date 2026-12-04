# 重み付き Union-Find
頂点 $i$ のポテンシャル $W_i$ の差を管理する。0-indexed。重みは `ll`。

## 使い方
- `WeightedUnionFind uf(n)` : $n$ 頂点で初期化 — $O(N)$
- `uf.merge(u, v, d)` : $W_v - W_u = d$ を追加。既に同じ成分なら `false` (矛盾していれば `check()` が `false` になる) — $O(\alpha(N))$
- `uf.diff(u, v)` : $W_v - W_u$。別成分なら $-4 \times 10^{18}$ — $O(\alpha(N))$
- `uf.same(u, v)` / `uf.find(u)` / `uf.size(u)` — $O(\alpha(N))$
- `uf.check()` : これまでの `merge` が無矛盾なら `true` — $O(1)$
- `uf.groups()` : 連結成分ごとの頂点リスト — $O(N)$

## 注意
- 不定かどうかは `same(u, v)` で確認する。`groups()` は未 verify。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://atcoder.github.io/ac-library/master/document_ja/dsu.html (を改変)

## verify
- https://atcoder.jp/contests/abc087/submissions/60199646
- https://judge.yosupo.jp/submission/252410
