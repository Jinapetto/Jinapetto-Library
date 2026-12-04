# RerootingDP (全方位木 DP)
全頂点を根としたときの木 DP の値を求める。0-indexed。演算は関数ポインタでテンプレートに渡す。

## 使い方
- `RerootingDP<E, V, merge, e, put_edge, put_vertex> dp(n)` : $n \ge 1$ 頂点で初期化
  - `E merge(E, E)` (可換モノイド), `E e()` (単位元), `E put_edge(V x, int idx)` : 子の値 `x` に辺 `idx` を付ける, `V put_vertex(E x, int v)` : 子たちの merge 結果 `x` に頂点 `v` を付ける
- `dp.add_edge(u, v, idx, xdi)` : 辺 $u$–$v$ を追加。$v$ が $u$ の子のとき `idx`、逆向きは `xdi` が `put_edge` に渡る。ちょうど $n-1$ 回呼ぶ
- `dp.build(root = 0)` : 各頂点の部分木 DP 値 (`vector<V>`) — $O(N)$
- `dp.reroot()` : `build` の後に呼ぶ。各頂点を根としたときの値 (`vector<V>`) — $O(N)$

```cpp
// 各頂点から最も遠い頂点までの距離
ll merge(ll a, ll b) { return max(a, b); }  ll e() { return 0; }
ll put_e(ll x, int i) { return x + w[i]; }  ll put_v(ll x, int v) { return x; }
RerootingDP<ll, ll, merge, e, put_e, put_v> dp(n);  // 辺ごとに dp.add_edge(u, v, i, i);
dp.build(); vector<ll> ans = dp.reroot();
```

## 注意
- 演算はグローバル関数で定義する (状態はグローバル変数で持つ)。
- 再帰 DFS (深さ最大 $N$)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://trap.jp/post/1702/ (traP の全方位木 DP を C++20 対応に改変)

## verify
- https://judge.yosupo.jp/submission/245286
