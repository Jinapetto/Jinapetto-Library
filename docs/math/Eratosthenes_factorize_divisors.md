# エラトステネスの篩 (素因数分解・約数列挙)
最小素因数テーブルで $N$ 以下の整数を高速に素因数分解する。メビウス関数も同時に求まる。

## 使い方
- `Eratosthenes er(int max_n)` : $[0, \mathrm{max\_n}]$ を篩う — $O(N\log\log N)$
- `er.isprime[i]`, `er.minfactor[i]`, `er.mobius[i]` : 素数判定・最小素因数・$\mu(i)$ — $O(1)$
- `vector<pair<int,int>> er.factorize(int n)` : {素因数, 指数} を素因数の昇順で返す ($1 \le n \le \mathrm{max\_n}$) — $O(\log n)$
- `vector<int> er.divisors(int n)` : 約数を昇順で返す — $O(d(n)\log d(n))$

## 注意
- `isprime[0]` は `true` のまま (0 は使わない)
- `Mobius.hpp` と同名クラス。こちらは上位互換なので片方だけ貼る

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://qiita.com/drken/items/3beb679e54266f20ab63

## verify
- https://yukicoder.me/submissions/1019873 (非想定)
