# two_sat (2-SAT)
`scc` (SCC.hpp) に依存。変数は 0-indexed。

## 使い方
- `two_sat ts(n)` : 変数 $n$ 個で初期化
- `ts.add_clause(i, f, j, g)` : 節 $(x_i = f) \lor (x_j = g)$ を追加 — $O(1)$
- `ts.satisfiable()` : 充足可能なら `true` — $O(N+M)$
- `ts.answer()` : 充足する割当 (`vector<bool>`)。`satisfiable()` が `true` のときのみ有効

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::two_sat` と書く (書かないと曖昧でコンパイルエラー)。
- 節を追加して `satisfiable()` を再度呼んでよい。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://atcoder.github.io/ac-library/master/document_ja/twosat.html

## verify
- https://judge.yosupo.jp/submission/278757
