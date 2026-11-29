## 説明
ビームサーチの履歴木。各ノードが「親のノード番号」と「手」を持ち、根まで遡ると手順が戻る。
参照カウントで、子孫の葉がビームに残っていない枝を自動で回収して番号を再利用する。

- `History<Action> hist` : `Action` は 1 手ぶんの情報
- `root()` : 根(初期状態)を作ってノード番号を返す
- `add(parent, act)` : `parent` の子を作ってノード番号を返す
- `release(id)` : ビームから外す。参照が 0 になったノードを回収して親へ遡る
- `path(id)` : 根から `id` までの手順の `vector<Action>`
- `alive()` : 生きているノード数
- `clear()`

参照の数え方は「子 1 つにつき +1、ビームが持っているぶん +1」。`root()` と `add()` はビームが持つぶんの 1 を付けて返すので、
ビームの State が入れ替わったら古い State のノードを全部 `release` する。

```cpp
for (auto& c : sel) { State s = beam[c.parent]; s.apply(c); s.node = hist.add(beam[c.parent].node, c.act); nxt.push_back(s); }
for (auto& s : beam) hist.release(s.node);
swap(beam, nxt);
```
## 計算量
- `add` : O(1)
- `release` : ならし O(1)(回収したノード数ぶん)
- `path` : O(深さ)
- メモリ : 今生きているノード数ぶん。ビームの枝はすぐ 1 本の幹に合流するので、ターン数×幅よりずっと小さい
## 注意
- ノード番号は今生きているノードの中では一意。回収した番号は再利用するので、全期間では一意でない
- `release` し忘れると回収されず、メモリがターン数×幅まで伸びる(手順は正しいまま)
