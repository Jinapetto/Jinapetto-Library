# Mo (Mo's algorithm)
静的な区間クエリをオフラインで処理する。0-indexed、半開区間。

## 使い方
- `Mo<T, add_l, add_r, del_l, del_r, out> mo(n, q)` : 長さ $n$、クエリ $q$ 個
  - `void add_l(int i)` / `add_r(i)` : 要素 $i$ を左端 / 右端に追加、`void del_l(int i)` / `del_r(i)` : 要素 $i$ を左端 / 右端から削除、`T out(int l, int r)` : 現在の区間 $[l, r)$ の答え
- `mo.add_q(l, r)` : クエリ $[l, r)$ を追加。ちょうど $q$ 回呼ぶ
- `mo.run()` : 答えを追加順に `vector<T>` で返す — $O(N\sqrt{Q})$ 回の add/del

```cpp
int cnt[M], kinds;  // 区間の種類数
void add(int i) { if (cnt[a[i]]++ == 0) kinds++; }
void del(int i) { if (--cnt[a[i]] == 0) kinds--; }
int out(int l, int r) { return kinds; }
Mo<int, add, add, del, del, out> mo(n, q);
```

## 注意
- 関数はグローバルに定義 (状態もグローバル)。初期区間は空 $[0, 0)$。
- Rollback_Mo.hpp とクラス名が同じなので同時に貼らない。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://nyaannyaan.github.io/library/misc/mo.hpp.html

## verify
- https://atcoder.jp/contests/abc174/submissions/58876057
- https://atcoder.jp/contests/abc293/submissions/58876270
- 区間クエリではなく二次元のもの: https://atcoder.jp/contests/abc384/submissions/60814285
