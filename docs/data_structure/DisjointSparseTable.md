# Disjoint Sparse Table
静的配列の区間積をモノイド (結合的で単位元あり、可換でなくてよい) で $O(1)$ で求める。0-indexed、半開区間。

## 使い方
- `disjoint_sparse_table<S, op, e> dst(v)` : `vector<S> v` で構築。`S op(S, S)`, `S e()` は ACL segtree と同じ — $O(N \log N)$
- `dst.prod(l, r)` : $[l, r)$ の積 ($l = r$ なら `e()`) — $O(1)$
- `dst.get(p)` : $a_p$ — $O(1)$

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://noshi91.hatenablog.com/entry/2023/04/07/165310

## verify
- https://judge.yosupo.jp/submission/248196
