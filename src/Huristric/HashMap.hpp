#pragma once
#include <bits/stdc++.h>
using namespace std;

// 開番地法(線形探索)の高速 HashMap。ビームサーチの重複除去向け
//   - キーは Zobrist hash のような一様乱数を想定（下位ビットをそのまま添字に使う）
//   - 容量は 2 冪で固定（rehash しない）。入れる個数の上限 n を渡す → 容量は 2n 以上の 2 冪
//     n を超えて入れると遅くなり、満杯だと無限ループする
//   - clear() は O(1)（世代番号を進めるだけ）。毎ターン clear しても容量ぶんの memset が走らない
//   - 削除は非対応
template <class Key, class T>
struct HashMap {
    struct Slot { Key key; uint32_t gen; T val; };
    uint32_t mask, gen = 1;
    vector<Slot> slot;

    explicit HashMap(uint32_t n = 1 << 20) {
        uint32_t cap = 2;
        while (cap < 2 * n) cap <<= 1;
        mask = cap - 1;
        slot.assign(cap, Slot{Key(), 0, T()});
    }
    // key のスロットか、無ければ挿入先の空きスロット
    inline uint32_t probe(Key key) const {
        uint32_t i = (uint32_t)key & mask;
        while (slot[i].gen == gen && slot[i].key != key) i = (i + 1) & mask;
        return i;
    }
    // key の index。無ければ -1
    inline int get_index(Key key) const { uint32_t i = probe(key); return slot[i].gen == gen ? (int)i : -1; }
    // get_index で得た index の値
    inline T& get(int i) { return slot[i].val; }
    // 入れる（既にあれば上書き）
    inline void set(Key key, const T& val) { uint32_t i = probe(key); slot[i] = {key, gen, val}; }
    inline void clear() { if (++gen == 0) { for (auto& s : slot) s.gen = 0; gen = 1; } } // 2^32 回目だけ全消去
};
