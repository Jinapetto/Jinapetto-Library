# DSU (Union-Find)
ACL の dsu とほぼ同じ。0-indexed。

## 使い方
- `dsu uf(n)` : $n$ 頂点で初期化 — $O(N)$
- `uf.merge(a, b)` : 併合し、新しい代表元を返す — $O(\alpha(N))$
- `uf.same(a, b)` / `uf.leader(a)` / `uf.size(a)` — $O(\alpha(N))$
- `uf.groups()` : 連結成分ごとの頂点リスト — $O(N)$

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::dsu` と書く (書かないと曖昧でコンパイルエラー)。
- `groups()` は未 verify。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://atcoder.github.io/ac-library/master/document_ja/dsu.html

## verify
- https://judge.yosupo.jp/submission/242893
