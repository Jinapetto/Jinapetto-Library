# 上位 k 個の和 (PrioritySumStructure)
多重集合に対し、大きい方 (または小さい方) から $k$ 個の和を管理する。挿入・削除は自由。

## 使い方
- `MaximumSum<T> s(k)` / `MinimumSum<T> s(k)` : 大きい方 / 小さい方から $k$ 個の和を持つ
- `s.insert(x)` : $x$ を追加 — ならし $O(\log N)$
- `s.erase(x)` : $x$ を 1 個削除 (存在すること) — ならし $O(\log N)$
- `s.query()` : 上位 $k$ 個の和 (要素数 $< k$ なら全体の和) — $O(1)$
- `s.set_k(k)` / `s.get_k()` : $k$ の変更 (変化量に比例) / 取得
- `s.size()` : 要素数

## 注意
- 和も `T` 型で持つので `int` だとオーバーフローに注意 (`ll` 推奨)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- うしさんのライブラリ: https://ei1333.github.io/luzhiled/snippets/structure/priority-sum-structure.html
