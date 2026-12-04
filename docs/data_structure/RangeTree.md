# RangeTree (座圧不要の 2D セグ木)
事前に与えた点集合上で、一点更新・長方形内の積を求める。座標は疎でよい (`ll`)。`segtree.hpp` と `ALL` マクロに依存。

## 使い方
- `RangeTree<T, op, e> rt(cand, val)` : `vector<pair<ll,ll>> cand` が点 $(x, y)$ 、`vector<T> val` がその初期値。`T op(T, T)`, `T e()` は segtree と同じ — $O(N \log N)$
- `rt.update(x, y, v)` : 点 $(x, y)$ の値を $v$ にする — $O(\log^2 N)$
- `rt.query(lx, ly, rx, ry)` : $lx \le x < rx$, $ly \le y < ry$ の点の積 — $O(\log^2 N)$

## 注意
- 中で `segtree<T, op, e>` を使う。ACL の `segtree` でもそのまま動く (自前の segtree.hpp と ACL を同時に使うなら `segtree` を `::segtree` に書き換える)。
- 更新する点はすべて `cand` に入れておく (クエリ先読み)。`cand` にない点を `update` すると壊れる。点は重複させない。
- 空間 $O(N \log N)$。`cand`, `val` は非 const 参照で受け取る (一時オブジェクト不可)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://kopricky.github.io/code/SegmentTrees/rangetree_pointupdate.html をのいみさんが改変したもの (https://x.com/noimi_kyopro/status/1834880895200719196) をさらに改変

## verify
- https://judge.yosupo.jp/submission/246654
