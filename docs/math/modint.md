# modint
`mod` ($=998244353$, `constexpr int`) で自動的に剰余をとる整数型 `mint`。

## 使い方
- `mint a(long long v)` : 負の値も可。値は `a.x` ($0 \le x < \mathrm{mod}$)
- `+ - * /` と `+= -= *= /=`、単項 `-`、`==` — $O(1)$ (`/` は $O(\log \mathrm{mod})$)
- `a.pow(long long b)` : $a^b$ ($b \ge 0$) — $O(\log b)$
- `a.inv()` : 逆元 (Fermat) — $O(\log \mathrm{mod})$

## 注意
- `mod` は素数であること (`inv`, `/`)。法を変えるときは `mod` を書き換える
- 入出力演算子は無い。出力は `a.x` で行う (`!=` は C++20 なら `==` から自動生成)

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- のいみさんのライブラリから持ってきて修正: https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- https://atcoder.jp/contests/abc275/submissions/59125315
- https://atcoder.jp/contests/abc282/submissions/59125809
