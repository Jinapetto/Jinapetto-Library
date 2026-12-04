# Miller–Rabin 素数判定
64bit 整数の決定的素数判定。

## 使い方
- `bool is_prime(ll n)` : $n$ が素数か — $O(\log n)$ (底 3 個 or 7 個)
- `ll mod_pow(ll x, ll y, ll mod)` : $x^y \bmod \mathrm{mod}$ (`__uint128_t` 使用) — $O(\log y)$

## 注意
- $n < 2$ は `false`
- `mod_pow` は $x \ge 0$ で使う。`Pollard_rho`, `primtive_root` から使われる

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://noya2ruler.github.io/noya2_Library/math/factorize.hpp

## verify
- https://judge.yosupo.jp/submission/263881
- https://judge.yosupo.jp/submission/263884
