# Pollard's rho 素因数分解
64bit 整数を高速に素因数分解する。`Miller_rabin.hpp` (`is_prime`) に依存。

## 使い方
- `vector<pair<ll,int>> factorize(ll n)` : {素因数, 指数} を素因数の昇順で返す ($n=1$ なら空) — 期待 $O(n^{1/4})$
- `vector<ll> divisors(ll n)` : 約数を昇順に列挙 — $O(d(n)\log d(n))$ + 分解
- `ll pollard_rho(ll n)` : 合成数 $n$ の非自明な約数 1 つ (素数を渡すと無限ループ)

## 注意
- $1 \le n < 2^{63}$
- `Eratosthenes_factorize_divisors` のメンバ関数と同名だが衝突はしない

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://noya2ruler.github.io/noya2_Library/math/factorize.hpp

## verify
- https://judge.yosupo.jp/submission/263881
- https://judge.yosupo.jp/submission/263884
- https://atcoder.jp/contests/abc212/submissions/62472353
