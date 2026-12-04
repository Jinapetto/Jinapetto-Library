# 行列
行列の和・差・積・累乗。要素型 `T` は `mint` など。

## 使い方
- `M<T> A(int n, int m)` : $n \times m$ 零行列、`M<T> A(int n)` : $n \times n$ 零行列 — $O(nm)$
- `M<T>::I(int n)` : 単位行列。`A[i][j]` で要素アクセス
- `A + B`, `A - B`, `A * B` (と `+=`, `-=`, `*=`) — 積は $O(nml)$
- `A ^ k`, `A ^= k` : $A^k$ ($k \ge 0$, 正方行列) — $O(n^3\log k)$

```cpp
M<mint> A(2); A[0][0] = A[0][1] = A[1][0] = 1;
auto B = A ^ k;
```

## 注意
- 構造体名 `M` は `int N, M;` などの変数と衝突する

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- https://judge.yosupo.jp/submission/250767
