# RH (ローリングハッシュ)
法 $2^{61}-1$、基数固定のローリングハッシュ。0-indexed、半開区間。

## 使い方
- `RH h(s)` : 構築 — $O(|S|)$
- `h.get(l, r)` : $s[l, r)$ のハッシュ — $O(1)$
- 連結: `RH::add(RH::mul(h1, h.pw[len2]), h2)` が (長さ `len2` の文字列のハッシュ `h2` を後ろにつなげた) ハッシュ

## 注意
- 別の文字列から作った `RH` 同士も比較できる (基数共通)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://x.com/noimi_kyopro/status/1834880895200719196 (のいみさんのライブラリ)

## verify
- https://atcoder.jp/contests/tessoku-book/submissions/59486284
