# AhoCora (Aho-Corasick)
複数パターンのトライ + 失敗リンク。テキスト中のパターン出現回数の合計などを数える。

## 使い方
- `AhoCora ac(char_sz, margin)` : 各文字 `c` は $0 \le$ `c - margin` $<$ `char_sz` であること。例 `AhoCora ac(26, 'a')`
- `ac.add(s)` : パターン `s` を追加 — $O(|s|)$
- `ac.build()` : 全パターン追加後に 1 回呼ぶ — $O(\sigma \sum |P_i|)$ ($\sigma$ = `char_sz`)
- `ac.g[v][c]` : 状態遷移 (`build` 後は全遷移が埋まる。根は 0)
- `ac.match[v]` : 状態 $v$ の文字列の接尾辞になっているパターンの個数 (重複込み)

```cpp
int v = 0; ll cnt = 0;  // T 中の全パターンの出現回数の合計
for (char c : T) { v = ac.g[v][c - 'a']; cnt += ac.match[v]; }
```

## 注意
- パターンごとの出現回数は直接は取れない (`add` はノード番号を返さない)。
- `add` は再帰 (深さ $|s|$)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://ei1333.github.io/library/string/aho-corasick.hpp.html

## verify
- https://atcoder.jp/contests/abc458/submissions/76110713 (問題: https://atcoder.jp/contests/abc458/tasks/abc458_f)
