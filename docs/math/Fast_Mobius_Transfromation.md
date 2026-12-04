# 高速メビウス変換
高速ゼータ変換の逆変換 (包除原理)。

## 使い方
- `FMT_sup(n, g)` : $g(S) = \sum_{T \supseteq S} f(T)$ から $f$ を復元 ($|g| = 2^n$) — $O(n2^n)$
- `FMT_sub(n, g)` : $g(S) = \sum_{T \subseteq S} f(T)$ から $f$ を復元 — $O(n2^n)$

```cpp
auto f = FMT_sub(n, g);  // FZT_sub の逆
```

## 注意
- `FMT_sup` は未 verify (ランダムテストのみ)

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://kopricky.github.io/code/Computation_Advanced/fast_mobius_transform.html

## verify
- https://atcoder.jp/contests/abc349/submissions/61532456
