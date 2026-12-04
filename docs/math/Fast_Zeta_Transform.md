# 高速ゼータ変換
長さ $2^n$ の `f` について部分集合・上位集合の和をとる。

## 使い方
- `FZT_sup(n, f)` : $g(S) = \sum_{T \supseteq S} f(T)$ ($|f| = 2^n$) — $O(n2^n)$
- `FZT_sub(n, f)` : $g(S) = \sum_{T \subseteq S} f(T)$ — $O(n2^n)$
- 逆変換は `FMT_sup` / `FMT_sub`

```cpp
auto g = FZT_sub(n, f);  // |f| == 1 << n
```

## 注意
- `FZT_sup` は未 verify (ランダムテストのみ)

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://kopricky.github.io/code/Computation_Advanced/fast_zeta_transform.html

## verify
- https://atcoder.jp/contests/abc349/submissions/61532456
