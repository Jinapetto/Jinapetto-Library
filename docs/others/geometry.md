# geometry (平面幾何)
`Point` $=$ `complex<double>`。誤差 `EPS = 1e-8`。多角形は頂点列 (反時計回りを仮定する関数が多い)。

## 使い方
- 型: `Point`, `Line(a, b)` / `Line(A, B, C)` ($Ax+By=C$), `Segment(a, b)`, `Circle(p, r)`, `Polygon` $=$ `vector<Point>`。`cin >> p` で 2 実数を読む
- `eq(a, b)`, `cross(a, b)`, `dot(a, b)`, `rotate(theta, p)` (原点中心に反時計回り), `radian_to_degree` / `degree_to_radian`
- `get_angle(a, b, c)` : ∠abc $\in [0, \pi]$
- `ccw(a, b, c)` : $+1$ 反時計, $-1$ 時計, $+2$ c-a-b の順に一直線, $-2$ a-b-c の順, $0$ c が線分 ab 上
- `parallel(l, m)`, `orthogonal(l, m)`, `projection(l, p)` (直線への射影), `reflection(l, p)`
- `intersect(x, y)` : `bool` を返す組: (Line, Point), (Segment, Point), (Circle, Point: 円周上), (Line, Line: 平行でないか同一), (Line, Segment), (Segment, Segment: 端点接触含む), (Circle, Line)
  - (Circle, Segment) : 円周と線分の共有点の個数 $0/1/2$ (接する場合は $1$)
  - (Circle, Circle) : $4$ 離れる, $3$ 外接, $2$ 2 点で交わる, $1$ 内接, $0$ 内包
- `distance(x, y)` : (Point, Point), (Line, Point), (Line, Line), (Segment, Point), (Segment, Segment), (Line, Segment)
- `crosspoint(l, m)` : Line 同士 / Segment 同士の交点 (Segment が同一直線上で重なるなら共有点の 1 つ)
- `crosspoint(c, l)` : Circle と Line / Segment の交点 `pair` (`first` が `l.a` 側。1 点なら同じ点 2 つ)。`crosspoint(c1, c2)` : 円同士
- `tangent(c, p)` : 点 $p$ から円 $c$ への接線の接点 `pair`。`tangent(c1, c2)` : 共通接線 (0〜4 本の `Line`、`a` は半径が大きい方の円上の接点、`b` はもう一方)
- `area(P)` : 符号付き面積 (反時計回りで正) — $O(N)$。`area(P, c)` : 多角形と円の共通部分の面積 (符号付き) — $O(N)$
- `is_convex(P)` : 反時計回りの凸性判定 (3 点一直線は許す) — $O(N)$
- `convex_hull(P)` : 凸包を反時計回りで返す (一直線上の点・重複点は除く)。**`P` をソート・重複除去してしまう** — $O(N\log N)$
- `contains(P, p)` : `IN`(2) / `ON`(1) / `OUT`(0)。凸でなくてよい — $O(N)$
- `convex_cut(P, l)` : 凸多角形 $P$ を直線 $l$ ($a \to b$) で切った左側 — $O(N)$
- `convex_diameter(P)` : 反時計回りの凸多角形の直径 (2 点間距離の最大) — $O(N)$
- `closest_pair(ps)` : 最近点対の距離 ($|ps| \ge 2$) — $O(N\log N)$
- `merge_segments(segs)` : 同一直線上で重なる (端点で接するものも) 線分を併合 (in-place) — $O(N^3)$
- `segment_arrangement(segs, ps)` : 線分の端点・交点を `ps` に入れ、線分に沿った隣接リストを返す — $O(N^3)$

## 注意
- `crosspoint` は交わることが前提。平行な直線は NaN / inf、交わらない円同士・円と直線は誤った点 (同じ点 2 つ) を返すので先に `intersect` で確認する。長さ 0 の線分は不可。
- `intersect` / `distance` の引数順は上の通り。`(Segment, Line)` の順に書くと `Segment` が `Line` に変換され直線同士として誤判定される。
- `EPS` は絶対誤差。座標が $10^7$ を超える整数だと `cross` が $2^{53}$ を超えて誤差が出る。
- `contains` の `ON` 判定と `segment_arrangement` の重複除去は誤差なしの比較なので、整数座標以外では注意。
- `OUT`, `ON`, `IN` は無名 enum。`std` 内で `Point` の `operator<` (x 優先) を定義している。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://ei1333.github.io/luzhiled/snippets/geometry/template.html (うしさんのライブラリ)
