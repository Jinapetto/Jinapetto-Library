## 説明
State をビーム幅ぶん持つ(コピーする)ビームサーチの雛形。`HashMap` / `TopKUnique` / `History` も中に入っているので、このファイルを貼るだけで動く(`rep` マクロを使う)。
オイラーツアー版(`beam_search.hpp`)と違って `revert` が要らないので、短期コンテストで書きやすい。

書き換えるのは次の場所だけ。
- `State` : 盤面。`score`, `hash`, `node` は消さない
- `Act` : 1 手ぶんの情報
- `bw`, `max_turn` と初期状態
- 候補を作るところ : 手 `act` ごとに遷移後の `nscore`, `nhash` を計算して `topk.push(nscore, nhash, sta_idx, act)`。`topk.can_enter(nscore)` が false なら先に打ち切ってよい
- 遷移するところ : `act` を `sta` に適用する(`score` と `hash` は push した値が入れてある)
- ゴール判定

ゴールに着いたらそのターンで打ち切る。`max_turn` まで着かなければ `score` 最大の State の手順を返す。

## 注意
- 毎ターン State を `bw` 個コピーするので、State が大きいと遅い。その場合はオイラーツアー版を使う
- 時間でビーム幅を調整する仕組みはない

## verify
https://atcoder.jp/contests/c-league2026-3-open/submissions/81183562

AtCoder League 2026 #3(40×40 の盤面を塗る問題)。bw 1000 で、元のビームサーチ(全体を自分で書いたもの)と公式入力 seed 0〜99 を pahcer で比べて、スコア +0.044%(差はほぼなし)、時間は中央値 0.84 倍
