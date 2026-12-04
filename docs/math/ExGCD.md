# 拡張ユークリッドの互除法
$ax + by = \gcd(a, b)$ の整数解を 1 つ求める。

## 使い方
- `ll extGCD(ll a, ll b, ll& x, ll& y)` : $\gcd(a,b)$ を返し、`x`, `y` に解を格納 — $O(\log\max(a,b))$
  - 一般解: $x_0 + t\,b/g,\ y_0 - t\,a/g$ ($g = \gcd(a,b)$)

## 注意
- $a, b \ge 0$ で使う (負だと戻り値の gcd が負になりうる)。$|x| \le b$, $|y| \le a$ 程度

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://qiita.com/drken/items/b97ff231e43bce50199a

## verify
- https://atcoder.jp/contests/abc340/submissions/50185724
