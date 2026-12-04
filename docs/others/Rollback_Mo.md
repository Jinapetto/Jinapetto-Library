# Mo (Rollback Mo / 追加のみ Mo)
削除ができず追加と巻き戻しができる場合の Mo。0-indexed、半開区間。

## 使い方
- `Mo<T, add_l, add_r, out, snapshot, rollback, reset> mo(n, q)` : 長さ $n$、クエリ $q$ 個
  - `void add_l(int i)` / `add_r(i)` : 要素 $i$ を左端 / 右端に追加
  - `T out(int l, int r)` : 現在の区間 $[l, r)$ の答え
  - `void snapshot()` : 現在の状態を保存 (履歴を捨てて記録し直す)
  - `void rollback()` : 直前の `snapshot` の状態に戻す
  - `void reset()` : 空の状態に戻す (履歴も消す)
- `mo.add_q(l, r)` : クエリ $[l, r)$ を追加。ちょうど $q$ 回呼ぶ
- `mo.run()` : 答えを追加順に `vector<T>` で返す — $O(N\sqrt{Q})$ 回の add

```cpp
vector<pair<int*, int>> hist;  // 書き換え前の (場所, 値)
void snapshot() { hist.clear(); }
void rollback() { while (!hist.empty()) { auto [p, v] = hist.back(); *p = v; hist.pop_back(); } }
```

## 注意
- `snapshot` と `rollback` は 1 対 1 に対応する (`rollback` が 2 連続で呼ばれることはない)。
- 関数はグローバルに定義。Mo.hpp とクラス名が同じなので同時に貼らない。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://snuke.hatenablog.com/entry/2016/07/01/000000
- https://ei1333.github.io/luzhiled/snippets/other/mo.html

## verify
- https://www.acmicpc.net/source/85353567
