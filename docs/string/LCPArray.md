# LCP (LCP 配列)
Kasai 法。接尾辞配列から隣接接尾辞の最長共通接頭辞を求める。0-indexed。

## 使い方
- `LCP(s, sa)` : `s` と `sa = SA(s)` から長さ $n-1$ の配列を返す。`lcp[i]` $=$ LCP(`s[sa[i]:]`, `s[sa[i+1]:]`) — $O(N)$

## 注意
- `s[sa[i]:]` と `s[sa[j]:]` ($i<j$) の LCP は `lcp[i..j-1]` の最小値 (Sparse Table と組む)。

<!-- ここから下は PDF に印刷されない -->
## 参考文献
- https://ei1333.github.io/luzhiled/snippets/string/suffix-array.html

## verify
- https://atcoder.jp/contests/ABC213/submissions/59927362
