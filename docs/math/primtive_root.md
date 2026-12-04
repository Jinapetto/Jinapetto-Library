# 原始根
素数 $p$ の原始根を 1 つ求める (乱択)。`Pollard_rho.hpp` (`factorize`) と `Miller_rabin.hpp` (`mod_pow`, `is_prime`) に依存。

## 使い方
- `ll primitive_root(ll p)` : $p$ の原始根 ($p = 2$ なら 1) — 期待 $O(p^{1/4} + \log^2 p)$

## 注意
- $p$ は素数 ($\le 10^{18}$)。合成数を渡すと停止しないことがある
- 乱数の種は `time(NULL)`

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://37zigen.com/primitive-root/

## verify
- https://judge.yosupo.jp/submission/263884
