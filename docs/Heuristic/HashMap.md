## 説明
開番地法(線形探索)の固定容量 HashMap。ビームサーチの重複除去用。

- `HashMap<Key, T> mp(n)` : 入れる個数の上限 `n` を渡す。容量は `2n` 以上の 2 冪で固定(rehash しない)
- `get_index(key)` : `key` の index。無ければ `-1`
- `get(i)` : `get_index` で得た index の値の参照
- `set(key, val)` : 入れる。既にあれば上書き
- `clear()` : O(1)。世代番号を進めるだけなので毎ターン呼んでよい

```cpp
HashMap<uint64_t, int> seen(beam_width * branching);
for (auto& c : cands) if (seen.get_index(c.hash) < 0) { seen.set(c.hash, 1); next.push_back(c); }
seen.clear();
```
## 計算量
- 1 操作 : 期待 O(1)(負荷率 0.5 以下)
- `clear` : O(1)(2^32 回に 1 回だけ O(容量))

## 注意
- キーは Zobrist hash のような一様乱数を想定(下位ビットをそのまま添字に使う)。座標や連番をそのままキーにすると衝突が増えて遅い
- `n` を超えて入れると遅くなり、満杯だと無限ループする
- 削除は非対応
- キー・世代・値を 1 スロットに置くので、`T` が大きいとキャッシュ効率が落ちる。大きいなら値は別配列に置いて index を持たせる

## 参考文献
test.cpp(ビームサーチ)の HashMap と beam_search.hpp の HashMap をまとめたもの
