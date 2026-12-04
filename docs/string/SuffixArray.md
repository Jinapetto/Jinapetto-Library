# SA (接尾辞配列)
巡回シフトのソート (ダブリング + 基数ソート) による接尾辞配列。0-indexed。

## 使い方
- `SA(s)` : `vector<int>` を返す。`s[sa[0]:] < s[sa[1]:] < ...` (長さ $|s|$、空接尾辞は含まない) — $O(|S|\log|S|)$

## 注意
- `s` に `'\0'` を含めない (非 ASCII の文字は可)。マクロ `ALL` を使う。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://x.com/noimi_kyopro/status/1834880895200719196 (noimi さんのものを改変)
- https://wk1080id.hatenablog.com/entry/2018/12/25/005926

## verify
- https://judge.yosupo.jp/submission/248639
