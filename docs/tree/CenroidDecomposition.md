# CD (重心分解)
木を重心分解する。0-indexed。処理はソースの `//処理` の位置に直接書き込む。

## 使い方
- `CD cd(n)` : $n$ 頂点で初期化
- `cd.add_edge(u, v)` : 無向辺を追加
- `cd.build()` : 頂点 0 から重心分解。各重心 $u$ について `//処理` の位置が実行される — $O(N\log N)$ (処理が部分木サイズに線形なら全体も $O(N\log N)$)
- `cd.par[u]` : 重心分解木での $u$ の親 (根は $-1$)

## 注意
- `//処理` では `used[v] == true` の頂点 (確定済みの重心、$u$ 自身を含む) に入らない DFS/BFS をする。
- 再帰 (`calcsz` は深さ最大 $N$)。木は連結であること。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://kopricky.github.io/code/GraphDecomposition/centroid_decomposition.html (kopricky さんのライブラリを改変)

## verify
- https://atcoder.jp/contests/abc291/submissions/59126881
- https://atcoder.jp/contests/abc359/submissions/61736519 (こちらのほうが使用例として参考になる)
