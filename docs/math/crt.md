# 中国剰余定理 (CRT)
連立合同式 $x \equiv b_i \pmod{c_i}$ ($0 \le i < n$) を解く。`ExGCD.hpp` (`extGCD`) に依存。

## 使い方
- `pair<ll,ll> crt(const vector<ll>& b, const vector<ll>& c)` : $\{r, \mathrm{lcm}(c_i)\}$ ($0 \le r < \mathrm{lcm}$, 解は $x \equiv r$) — $O(n\log\max c_i)$
  - 解なしなら `{0, -1}`、$n = 0$ なら `{0, 1}`

## 注意
- ACL と同名。`using namespace atcoder;` と併用するときは `::crt` と書く (書かないと曖昧でコンパイルエラー)。
- $c_i \ge 1$。法が互いに素でなくてよい
- $\mathrm{lcm}(c_i)$ が `ll` に収まること。解なしの戻り値は ACL (`{0, 0}`) と違う

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- のいみさんのライブラリを改変: https://x.com/noimi_kyopro/status/1834880895200719196

## verify
- https://atcoder.jp/contests/abc186/submissions/me
