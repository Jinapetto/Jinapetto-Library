# 遅延セグメント木
ACL の lazy_segtree とほぼ同じ (C++20 必須)。0-indexed、半開区間。

テンプレート `lazy_segtree<S, op, e, F, mp, cp, id>`:
`S op(S, S)` (積)、`S e()` (単位元)、`S mp(F f, S x)` ($f(x)$)、`F cp(F f, F g)` ($f \circ g$、`f` が後から作用)、`F id()` (恒等写像)。

## 使い方
- `lazy_segtree<S, op, e, F, mp, cp, id> seg(n)` / `seg(vector<S> v)` : `e()` / `v` で初期化 — $O(N)$
- `seg.set(p, x)` / `seg.get(p)` — $O(\log N)$
- `seg.prod(l, r)` : $[l, r)$ の積 — $O(\log N)$
- `seg.all_prod()` : 全体の積 — $O(1)$
- `seg.apply(p, f)` / `seg.apply(l, r, f)` : $a_p$ / $[l, r)$ に $f$ を作用 — $O(\log N)$
- `seg.max_right(l, g)` : `g(prod(l, r))` が `true` となる最大の $r$ — $O(\log N)$
- `seg.min_left(r, g)` : `g(prod(l, r))` が `true` となる最小の $l$ — $O(\log N)$

例: 区間 affine・区間和 (`S` に区間長を持たせる)
```cpp
struct S { mint a; int sz; }; struct F { mint b, c; };  // x -> b*x + c
S op(S x, S y) { return {x.a + y.a, x.sz + y.sz}; }  S e() { return {0, 0}; }
S mp(F f, S x) { return {f.b * x.a + f.c * x.sz, x.sz}; }
F cp(F f, F g) { return {f.b * g.b, f.b * g.c + f.c}; }  F id() { return {1, 0}; }
```

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::lazy_segtree` と書く (書かないと曖昧でコンパイルエラー)。
- 葉は `S{v_i, 1}` のように区間長 1 で初期化する。`max_right`/`min_left` は `g(e()) == true`、`g` 単調。未 verify。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- ACL: https://atcoder.github.io/ac-library/production/document_ja/lazysegtree.html
- のいみさんのライブラリを改変: https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- Library Checker Range Affine Range Sum: https://judge.yosupo.jp/submission/239690
