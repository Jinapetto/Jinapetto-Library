# Baby-step Giant-step
全単射 $f$ について $f^t(s) = g$ となる最小の $t \ge 0$ を探す。探索範囲は $t < m\lceil n/m \rceil$ ($n$ 以上)。

## 使い方
- `ll bsgs<T>(T s, T g, ll n, ll m, const function<T(T)> &f, const function<T(T)> &fm)` : 最小の $t$、無ければ `-1` — $O((m + n/m)\log m)$
  - `f` は $f$、`fm` は $f^m$ ($f$ を $m$ 回合成したもの)。$m = \lceil\sqrt{n}\rceil$ とする

## 注意
- $f$ が全単射でないと誤答する ($f^{mi}(s)=f^j(g) \Rightarrow f^{mi-j}(s)=g$ を使う)
- $m \ge 1$。`T` は `map` のキーになれる (`operator<`) こと
- `bsgs<ll>(...)` のようにテンプレート引数を明示する (ラムダから推論できない)

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://atcoder.jp/contests/abc270/editorial/4965

## verify
- https://atcoder.jp/contests/abc270/submissions/58147313
- https://atcoder.jp/contests/abc186/submissions/68508018
