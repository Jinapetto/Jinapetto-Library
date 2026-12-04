# FFT (NTT による畳み込み)
`mint` 列の畳み込み $C_k = \sum_{i+j=k} A_i B_j \bmod p$ を数論変換で求める。`modint.hpp` に依存。

## 使い方
- `vector<mint> mul(vector<mint> a, vector<mint> b)` : 長さ $|a|+|b|-1$ の畳み込み (どちらか空なら空) — $O(N\log N)$, $N = |a|+|b|$
- `fft(vector<mint>& a, bool inv = false)` : 長さ 2 冪の NTT (逆変換は $1/n$ 倍しない)

## 注意
- `mod` は $c \cdot 2^k + 1$ 型素数、`g` はその原始根 (998244353 なら 3)。$|a|+|b|-1 \le 2^k$ (998244353 なら $2^{23}$)
- グローバル変数 `g` (原始根) を定義する。ユーザの `g` (グラフなど) と衝突するので注意。`bit_ceil` は C++20
- $\min(|a|,|b|) \le 30$ は愚直計算

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- https://judge.yosupo.jp/submission/250785
