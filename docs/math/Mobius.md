# メビウス関数 (篩)
$N$ 以下のメビウス関数 $\mu(i)$ を篩で求める。

## 使い方
- `Eratosthenes er(int max_n)` : $[0, \mathrm{max\_n}]$ を篩う — $O(N\log\log N)$
- `er.mobius[i]` : $\mu(i) \in \{-1, 0, 1\}$, `er.isprime[i]` : 素数判定 — $O(1)$

## 注意
- `minfactor` は宣言のみで空。`isprime[0]` は `true` のまま
- `Eratosthenes_factorize_divisors.hpp` と同名クラス (あちらが上位互換)。片方だけ貼る

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://qiita.com/drken/items/3beb679e54266f20ab63

## verify
- https://atcoder.jp/contests/abc304/submissions/58856381
