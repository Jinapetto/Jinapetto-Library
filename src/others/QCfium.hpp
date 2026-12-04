// ファイルの先頭 (template より前) に貼る
#pragma GCC target("avx2") // 使えないときは avx にする
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
// cin 高速化
struct FastIO { FastIO() { std::ios::sync_with_stdio(false), std::cin.tie(nullptr); } } fastio;
