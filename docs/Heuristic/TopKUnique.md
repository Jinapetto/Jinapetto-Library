## 説明
評価値の上位 `bw` 件だけを持ち、hash で重複除去する候補置き場。ビームサーチの 1 ターンぶんの候補を入れる。
`HashMap.hpp` が必要。

- `TopKUnique<Action, Score = int, Hash = uint64_t> top(bw)` : `Action` は 1 手ぶんの情報。`Score` は大きいほど良い(`operator<` があれば `pair` なども可)。`Hash` は整数型(`uint32_t` なども可。Zobrist hash のような一様乱数を想定)
- `push(score, hash, par, act)` : 入れられたら `true`(後で追い出されることはある)。`hash` は遷移後の盤面の hash、`par` は親のビーム番号。同じ hash が既にあれば、`score` が良い時だけ置き換える
- `can_enter(score)` : その `score` がビームに入る見込みがあるか。hash などの重い計算の前に打ち切りたい時用
- `finish(sorted = true)` : ターン終わりに呼ぶ。上位 `bw` 件の `vector<Entry>&`(`sorted` なら `score` の降順)。`Entry` は `{score, hash, par, act}`
- `clear()` : 次のターンの前に呼ぶ。O(1)
- `size()`

結果は「hash ごとの最大 `score`」の上位 `bw` 件。同点のどれが残るかは不定(順位を決めたいなら `score` を `pair` にする)。
評価値が盤面だけで決まらない(経路にもよる)場合でも正しい。

```cpp
top.clear();
for (int i = 0; i < (int)beam.size(); i++) for (各手) {
    int sc = ...;
    if (!top.can_enter(sc)) continue;
    top.push(sc, hash, i, act);
}
for (auto& [score, hash, par, act] : top.finish()) ...
```
## 仕組み
- 2bw 件たまったら `nth_element` で `bw` 件に絞り、その最下位の `score` を閾値にする。閾値以下は `push` の先頭で弾く
- 絞るたびに HashMap を clear して残った `bw` 件を入れ直す。追い出した候補の hash は自然に消えるので、HashMap に削除操作が要らない
## 計算量
- `push` : ならし O(1)
- `finish` : O(bw log bw)(`sorted = false` なら O(bw))
## 備考
- ターンをまたいだ重複除去はしない(毎ターン `clear`)。またぐと表がキャッシュに乗らず、1 操作 7.5ns → 18ns 程度に遅くなる
