# セグメント木
ACL の segtree とほぼ同じ (C++20 必須)。0-indexed、半開区間。`S op(S, S)` は結合的、`S e()` は単位元。

## 使い方
- `segtree<S, op, e> seg(n)` / `seg(vector<S> v)` : `e()` / `v` で初期化 — $O(N)$
- `seg.set(p, x)` : $a_p = x$ — $O(\log N)$
- `seg.get(p)` : $a_p$ — $O(1)$
- `seg.prod(l, r)` : $[l, r)$ の積 — $O(\log N)$
- `seg.all_prod()` : 全体の積 — $O(1)$
- `seg.max_right(l, f)` : `f(prod(l, r))` が `true` となる最大の $r$ — $O(\log N)$
- `seg.min_left(r, f)` : `f(prod(l, r))` が `true` となる最小の $l$ — $O(\log N)$
```cpp
ll op(ll a, ll b) { return min(a, b); }
ll e() { return LLONG_MAX; }
segtree<ll, op, e> seg(v);
```

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::segtree` と書く (書かないと曖昧でコンパイルエラー)。
- `max_right`/`min_left` は `f(e()) == true` かつ `f` 単調であること (assert なし)。未 verify。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- ACL: https://atcoder.github.io/ac-library/production/document_ja/segtree.html
- のいみさんのライブラリを改変: https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- Library Checker Point Add Range Sum: https://judge.yosupo.jp/submission/239279
