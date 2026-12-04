# Wavelet Matrix
静的な非負整数列に対する区間 $k$ 番目・区間頻度クエリ。0-indexed、半開区間。$A$ を最大値として各クエリ $O(\log A)$。

## 使い方
- `WaveletMatrix<T> wm(a)` : `vector<T> a` (非負) で構築 — $O(N \log A)$
- `wm.access(k)` : $a_k$
- `wm.kth_smallest(l, r, k)` / `wm.kth_largest(l, r, k)` : $[l, r)$ で $k$ 番目 (0-indexed) に小さい / 大きい値
- `wm.range_freq(l, r, upper)` : $[l, r)$ で `upper` 未満の個数
- `wm.range_freq(l, r, lower, upper)` : $[l, r)$ で `lower` 以上 `upper` 未満の個数
- `wm.prev_value(l, r, upper)` : $[l, r)$ で `upper` 未満の最大値 (なければ $-1$)
- `wm.next_value(l, r, lower)` : $[l, r)$ で `lower` 以上の最小値 (なければ $-1$)

## 注意
- 値は非負 (`T` は `int` / `ll`)。クエリの `upper`, `lower` は負でもよい。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://nyaannyaan.github.io/library/data-structure-2d/wavelet-matrix.hpp.html

## verify
- https://judge.yosupo.jp/submission/248194
