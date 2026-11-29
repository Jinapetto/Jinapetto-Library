## 説明
State をビーム幅ぶん持つ(コピーする)ビームサーチの雛形。`HashMap.hpp`, `TopKUnique.hpp`, `History.hpp` が必要。
オイラーツアー版(`beam_search.hpp`)と違って `revert` が要らないので、短期コンテストで書きやすい。

書くのは次の 3 つだけ。先頭の `using Score = int; using Hash = uint64_t;` で評価値と hash の型を選ぶ。
- `Action` : 1 手ぶんの情報
- `State::expand(self, out)` : 次の手を全部 `out.push(score, hash, self, act)` する。重い計算の前に `out.can_enter(score)` で打ち切ってよい
- `State::apply(act, score, hash)` : 手 `act` を盤面に当てる。`score` と `hash` は push したときの値なので、そのまま使ってよい
- (`State::is_goal()` : ゴールならそのターンで打ち切る)

`beam_copy(init, bw, max_turn)` が手順の `vector<Action>` を返す。

## 注意
- 毎ターン State を `bw` 個コピーするので、State が大きいと遅い。その場合はオイラーツアー版を使う
- 時間でビーム幅を調整する仕組みはない。時間制限がある問題では `bw` を調整するか、ループに時間判定を足す

## verify
AtCoder League 2026 #3(40×40 の盤面を塗る問題)のビームサーチ(幅 1000)を移植し、公式入力 seed 0〜99 を pahcer(8 並列)で元のコードと比べた
- スコア: 平均 1515.9 → 1516.1(対応比較 +0.013%, t=0.65。差なし)
- 時間: 中央値 1.42s → 1.15s(1 ケースあたり中央値 1.21 倍速い)。最大 2.05s → 1.74s
