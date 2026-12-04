# IntervalSet (区間を set で管理)
互いに重ならない半開区間 $[l, r)$ と各区間の値 `val` を `set` で管理する。`update` で隣接かつ同じ値の区間は自動で 1 つにまとまる。値を使わないなら `insert`/`erase` だけで普通の区間集合になる。

## 使い方
- `IntervalSet<T, VAL = long long> s(identity = VAL())` : 空集合
- `IntervalSet<T, VAL> s(vector<VAL> v, identity = VAL())` : `v` の同じ値が続く部分ごとに区間を作る (`identity` と同じ値の部分も区間になる) — $O(N \log N)$
- `s.get(p)` : $p$ を含む区間のイテレータ (なければ `s.end()`) — $O(\log N)$
- `s.covered(p)` / `s.covered(l, r)` : 点 $p$ / $[l, r)$ 全体が 1 つの区間に含まれるか ($l = r$ なら `true`) — $O(\log N)$
- `s.get_val(p)` : $p$ を含む区間の値 (なければ `identity`) — $O(\log N)$
- `s.get_mex(p = 0)` : $p$ 以上でどの区間にも含まれない最小の点 — $O(\log N)$
- `s.update(l, r, val)` : $[l, r)$ を `val` で上書き — ならし $O(\log N)$
- `s.insert(l, r)` : `update(l, r, VAL())` と同じ — ならし $O(\log N)$
- `s.erase(l, r)` : $[l, r)$ を取り除く (はみ出た区間は切り詰め) — ならし $O(\log N)$
- `for (auto& [l, r, val] : s)` : 全区間を $l$ 昇順に走査
- `update`/`insert`/`erase` は末尾に `add, del` を渡せる。区間を作るたびに `add(l, r, val)`、消すたびに `del(l, r, val)` が呼ばれる。
```cpp
ll len = 0; // 覆われている長さの合計
s.insert(l, r, [&](ll l, ll r, ll){ len += r - l; }, [&](ll l, ll r, ll){ len -= r - l; });
```

## 注意
- 1 回の操作で区間が一時的に消えて作り直されることがあるので、`add` と `del` は互いにちょうど逆の処理にする。
- `get_mex` は値の違う区間が接していると誤る (`[0,3)=1, [3,5)=2` で `get_mex(0) = 3`)。`insert` だけなら正しい。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- けんちょんさんのライブラリ https://github.com/drken1215/algorithm
- 元コードから `operator[]`, `same`, `lower_bound`, `operator<<` を削除
- 元コードの不具合を 2 つ修正: 負の座標で長さ 0 の区間が残る (`Node(l, 0, ...)` → `numeric_limits<T>::lowest()`)、`l == r` の `erase` で区間が割れる / `update` で長さ 0 の区間が入る (先頭で `l >= r` なら return)

## verify
- https://atcoder.jp/contests/abc478/submissions/79806340
