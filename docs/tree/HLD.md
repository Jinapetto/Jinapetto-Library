# HLD (重軽分解)
木をパス分解し、頂点を列 `vid` に並べる。パス・部分木クエリを $[l, r)$ の区間クエリ $O(\log N)$ 個に帰着。0-indexed、半開区間。

## 使い方
- `HLD hld(n)` / `hld.add_edge(u, v)` / `hld.build(root = 0)` : 構築 — $O(N)$
- `hld.vid[v]` : 頂点 → 列の位置、`hld.inv[i]` : 位置 → 頂点、`hld.par[v]` : 親 (根は $-1$)
- `hld.lca(u, v)` — $O(\log N)$
- `hld.for_each(u, v, f)` : $u$–$v$ パス上の頂点 (両端含む) を覆う区間ごとに `f(l, r)` — $O(\log N)$ 回
- `hld.for_each_edge(u, v, f)` : パス上の辺で同様 (辺は子側の頂点の位置。LCA の位置は含まない) — $O(\log N)$ 回
- `hld.for_subtree(u, f)` : $u$ の部分木 = `f(vid[u], vid[u] + sub[u])` を 1 回

```cpp
for (int i = 0; i < n; i++) seg.set(hld.vid[i], a[i]);
ll s = 0; hld.for_each(u, v, [&](int l, int r) { s += seg.prod(l, r); });
// 辺 (a,b) の重みは子側に置く
if (hld.par[a] != b) swap(a, b);  seg.set(hld.vid[a], w);
```

## 注意
- `f` が呼ばれる順はパス順ではない。非可換な演算は向きを自分で管理する。
- `build` は 1 回だけ (隣接リスト `G` から親への辺を消す)。再帰 DFS (深さ最大 $N$)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://ei1333.github.io/luzhiled/snippets/tree/heavy-light-decomposition.html

## verify
- https://judge.yosupo.jp/submission/247157
- https://atcoder.jp/contests/ABC294/submissions/51537719
- https://atcoder.jp/contests/abc406/submissions/65922881
