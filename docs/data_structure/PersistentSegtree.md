# 永続セグメント木
ACL segtree 風の永続セグ木。更新のたびに新しい version 番号を返す (初期状態は version 0)。0-indexed、半開区間。

## 使い方
- `per_segtree<S, op, e> seg(n)` / `seg(vector<S> v)` : `e()` / `v` で初期化し version 0 にする。`S op(S, S)`, `S e()` — $O(N)$
- `seg.query_reserve(q)` : 今後 $q$ 回更新する分のメモリを先に確保
- `seg.set(ver, k, x)` : `ver` の $a_k$ を $x$ にした新 version を返す — $O(\log N)$
- `seg.apply(ver, k, x)` : `ver` の $a_k$ を `op(a_k, x)` にした新 version を返す — $O(\log N)$
- `seg.get(ver, k)` : `ver` での $a_k$ — $O(\log N)$
- `seg.prod(ver, l, r)` : `ver` での $[l, r)$ の積 — $O(\log N)$
- `seg.all_prod(ver)` : `ver` での全体の積 — $O(1)$
- `seg.max_right(ver, l, f)` : `f(prod(ver, l, r))` が `true` となる最大の $r$ — $O(\log N)$
- `seg.min_left(ver, r, f)` : `f(prod(ver, l, r))` が `true` となる最小の $l$ — $O(\log N)$

## 注意
- `max_right`/`min_left` は `f(e()) == true` かつ `f` が単調であること。
- 更新 1 回でノードが $O(\log N)$ 個増える。$n = 0$ だと version 0 が存在しない。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- うしさんのライブラリを ACL 風にし、根を version で管理するよう改変: https://ei1333.github.io/library/structure/segment-tree/persistent-segment-tree.hpp.html

## verify
- ABC453 G: https://atcoder.jp/contests/abc453/submissions/74989969
- max_right (ACL Contest J): https://atcoder.jp/contests/practice2/submissions/74989932
