# 偏角ソート
`pair<int,int>` $(x, y)$ を偏角 $[0, 2\pi)$ の昇順 ($+x$ 軸から反時計回り) に並べる比較関数。

## 使い方
- `cmp(pair<int,int> a, pair<int,int> b)` : `sort(ALL(p), cmp)` — $O(1)$
- `cmp_idx(int i, int j)` : 添字版 (`sort(ALL(idx), cmp_idx)`)。`vector<pair<int,int>> p` を参照するので `p` の後 (`main` 内) に書く

## 注意
- 上半平面 ($y>0$ または $y=0, x>0$) → 下半平面の順に分け、同じ側は外積 $x_1y_2 - y_1x_2 > 0$ で比較
- 原点 $(0,0)$ を含めない (順序が壊れる)。同じ向きの点は同順位

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://atcoder.jp/contests/abc442/editorial/15136

## verify
- https://atcoder.jp/contests/abc442/submissions/72760748
