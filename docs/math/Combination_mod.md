# 二項係数 (階乗テーブル)
${}_nC_r \bmod$ `MOD` を前計算した階乗で求める。

## 使い方
- `init_fac()` : `maxnum` ($=10^7+10$) 未満の階乗・逆元を前計算 (必ず最初に呼ぶ) — $O(\mathrm{maxnum})$
- `long long combination_mod(long long n, long long r)` : ${}_nC_r$。$r<0$, $r>n$, $n<0$ なら `0` — $O(1)$

## 注意
- `MOD` は素数かつ `maxnum` より大きいこと。$n <$ `maxnum`
- 配列 3 本で約 240 MB 使う。メモリ制限に応じて `maxnum` を減らす
- グローバル `MOD`, `inv`, `fac`, `finv` を定義する。`combination_mod_dp` と衝突

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://drken1215.hatenablog.com/entry/2018/06/08/210000

## verify
- https://judge.yosupo.jp/submission/242567
