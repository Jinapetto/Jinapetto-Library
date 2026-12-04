# 二項係数 (パスカルの三角形)
${}_nC_r \bmod$ `MOD` を DP で前計算する。`MOD` は素数でなくてよい。

## 使い方
- `init_com()` : テーブルを構築 (必ず最初に呼ぶ) — $O(\mathrm{mx\_n}\cdot\mathrm{mx\_c})$
- `com[n][r]` : ${}_nC_r$ ($0 \le n <$ `mx_n`, $0 \le r <$ `mx_c`, $r>n$ なら 0) — $O(1)$

## 注意
- 既定 $5010^2$ 個の `ll` で約 200 MB。サイズを必要最小限にする
- グローバル `MOD` を定義する。`Combination_mod` と衝突

<!-- ここから下は PDF に印刷されない -->
## verify
- https://atcoder.jp/contests/abc425/submissions/69784529
