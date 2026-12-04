# z_algorithm (Z-algorithm)
`z[i]` $=$ LCP(`s`, `s[i:]`)。0-indexed。

## 使い方
- `z_algorithm(s)` : `vector<int>` を返す。`z[0]` $= |s|$ — $O(|S|)$

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::z_algorithm` と書く (書かないと曖昧でコンパイルエラー)。
- パターン検索は `z_algorithm(P + '$' + T)` ($P, T$ に出ない区切り文字)。型 `ll` を使う。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- https://judge.yosupo.jp/submission/250374
