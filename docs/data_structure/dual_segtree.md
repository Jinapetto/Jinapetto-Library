# 双対セグメント木
区間作用・一点取得。各点は作用素 `F` そのものを値として持つ。0-indexed、半開区間。`F cp(F f, F g)` は $f \circ g$ (`f` が後から作用、ACL と同じ)、`F id()` は恒等。可換でなくてよい。

## 使い方
- `dual_segtree<F, cp, id> seg(n)` / `seg(vector<F> v)` : `id()` / `v` で初期化 — $O(N)$
- `seg.apply(l, r, f)` : $[l, r)$ の各点 $a_i$ を `cp(f, a_i)` にする — $O(\log N)$
- `seg.get(k)` / `seg[k]` : $a_k$ — $O(\log N)$
```cpp
ll cp(ll f, ll g) { return f + g; }  ll id() { return 0; }  // 区間加算
dual_segtree<ll, cp, id> seg(a);
```

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- ei1333 さんの実装を ACL 風に改造 (`F` の `!=` 不要): https://ei1333.github.io/library/structure/segment-tree/dual-segment-tree.hpp.html
- 2025/04/14 vector で初期化するときのバグ修正、2025/10/22 非可換な composition の向きを ACL と同じ g <- f に修正

## verify
- https://judge.yosupo.jp/submission/279068
- https://atcoder.jp/contests/abc342/submissions/61698053
- https://atcoder.jp/contests/abc428/submissions/70338801
