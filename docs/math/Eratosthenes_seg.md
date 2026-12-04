# 区間篩
区間 $[l, r)$ の各整数が素数かを求める。

## 使い方
- `Eratosthenes_seg es(ll l, ll r)` : 構築 — $O((r-l)\log\log r + \sqrt{r})$
- `es.isp[x - l]` : $x \in [l, r)$ が素数か
- `es.isp_s[i]` : $i \le \sqrt{r}$ が素数か

## 注意
- $0 \le l < r$。メモリは $O(r - l + \sqrt{r})$

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://qiita.com/pell3221/items/0d1040ac74b052ec7e44

## verify
- https://atcoder.jp/contests/abc412/submissions/67178124
