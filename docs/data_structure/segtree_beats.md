# Segment Tree Beats
ACL lazy_segtree を改造した Segment Tree Beats。インターフェースは遅延セグ木と同じ (`segtree_beats<S, op, e, F, mp, cp, id>`、`cp(f, g)` は $f \circ g$)。0-indexed、半開区間。

`S` は `bool fail` を持つ。`mp(f, x)` が `x` に直接作用できないときは `x.fail = 1` を立てて返すと、子に降りて計算し直す。葉 (要素数 1) では `fail` を立てないこと。

## 使い方
- `segtree_beats<S, op, e, F, mp, cp, id> seg(n)` / `seg(vector<S> v)` — $O(N)$
- `seg.set(p, x)`, `seg.get(p)`, `seg.prod(l, r)`, `seg.all_prod()`, `seg.apply(p, f)`, `seg.apply(l, r, f)`, `seg.max_right(l, g)`, `seg.min_left(r, g)` : lazy_segtree と同じ
- 計算量: chmin/chmax/add・区間和ならならし $O(\log^2 N)$
- ファイル末尾のコメントアウトを外すと range chmin/chmax/add・range min/max/sum になる:
```cpp
vector<S> v(n); for (int i = 0; i < n; i++) v[i] = S(a[i]);
segtree_beats<S, op, e, F, mp, cp, id> seg(v);
seg.apply(l, r, F::chmin(x));  // F::chmax(x), F::add(x)
S s = seg.prod(l, r);          // s.lo (最小), s.hi (最大), s.sum (和)
```

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://rsm9.hatenablog.com/entry/2021/02/01/220408

## verify
- https://judge.yosupo.jp/submission/246574
