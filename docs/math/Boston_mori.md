# Bostan–Mori
有理式の $N$ 次係数 $[x^N]\frac{P(x)}{Q(x)}$ と、線形漸化式の第 $k$ 項 (0-indexed) を求める。

## 使い方
- `mint coefficient_of_rational_function(ll N, vector<mint> P, vector<mint> Q)` : $[x^N]P/Q$ — $O(L\log L\log N)$, $L=|P|+|Q|$
- `mint find_kth_term(vector<mint> a, vector<mint> c, ll k)` : $a_i=\sum_{j=1}^{d}c_j a_{i-j}$ の $a_k$ — $O(d\log d\log k)$
  - `a` = $[a_0,\dots,a_{d-1}]$, `c` = $[c_1,\dots,c_d]$ (同じ長さ)

```cpp
// フィボナッチ: a = {0, 1}, c = {1, 1}
mint f = find_kth_term({0, 1}, {1, 1}, k);
```

## 注意
- ACL 前提 (`#include <atcoder/all>`, `using mint = modint998244353;`)。自前の `modint.hpp` + `FFT.hpp` なら `convolution` → `mul`
- $Q \ne 0$

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://hitonanode.github.io/cplib-cpp/formal_power_series/coeff_of_rational_function.hpp.html
- https://qiita.com/ryuhe1/items/da5acbcce4ac1911f47a

## verify
- https://judge.yosupo.jp/submission/338678
