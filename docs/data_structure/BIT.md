# BIT (Fenwick Tree)
`ll` の一点加算・区間和。0-indexed、区間は半開 $[l, r)$。

## 使い方
- `BIT bit(n)` : 長さ $n$ を 0 で初期化 — $O(N)$
- `bit.add(i, x)` : $a_i \mathrel{+}= x$ — $O(\log N)$
- `bit.sum(r)` : $a_0 + \dots + a_{r-1}$ — $O(\log N)$
- `bit.sum(l, r)` : $[l, r)$ の和 — $O(\log N)$
- `bit.lower_bound(w)` : $a_0 + \dots + a_x \ge w$ となる最小の $x$ ($w \le 0$ なら 0、総和 $< w$ なら $n$) — $O(\log N)$

## 注意
- `lower_bound` は全要素非負が前提。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- のいみさんのライブラリを改変: https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- https://judge.yosupo.jp/submission/247187
