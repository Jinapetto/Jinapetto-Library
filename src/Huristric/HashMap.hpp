#pragma once
#include <bits/stdc++.h>
using namespace std;

// 開番地法(線形探索)の高速 HashMap。ビームサーチの重複除去向け
//   - 容量は 2 冪で固定（rehash しない）。入れる個数の上限 n を渡す → 容量は 2n 以上の 2 冪
//   - clear() は O(1)（世代番号を進めるだけ）。毎ターン clear しても容量ぶんの memset が走らない
//   - キー・世代・値を 1 つのスロットにまとめて置く（探索 1 回で触るキャッシュラインは 1 本）
//   - MIX=false : キーの下位ビットをそのまま使う。Zobrist hash のような一様乱数のキー向けで最速
//     MIX=true  : フィボナッチハッシュ（掛け算して上位ビット）。座標・連番など偏ったキー向け
//   - 削除は非対応
template <class Key, class T, bool MIX = false>
struct HashMap {
    struct Slot { Key key; uint32_t gen; T val; };
    uint32_t cap, mask, shift, gen = 1, sz = 0;
    vector<Slot> slot;

    explicit HashMap(uint32_t n = 1 << 20) {
        cap = 2;
        while (cap < 2 * n) cap <<= 1;
        mask = cap - 1;
        shift = 64 - __builtin_ctz(cap);
        slot.assign(cap, Slot{Key(), 0, T()});
    }

    inline uint32_t home(Key key) const {
        if constexpr (MIX) return (uint32_t)(((uint64_t)key * 0x9E3779B97F4A7C15ull) >> shift);
        else return (uint32_t)key & mask;
    }

    // key のスロットか、無ければ挿入先の空きスロット（内部用）
    inline uint32_t probe(Key key) const {
        uint32_t i = home(key);
        while (slot[i].gen == gen && slot[i].key != key) i = (i + 1) & mask;
        return i;
    }
    inline void occupy(uint32_t i, Key key) {
        ++sz; assert(sz < cap); // 満杯だと probe が無限ループ
        slot[i].gen = gen; slot[i].key = key;
    }

    // key の index。無ければ -1
    inline int get_index(Key key) const {
        uint32_t i = probe(key);
        return slot[i].gen == gen ? (int)i : -1;
    }
    inline T& get(int i) { return slot[i].val; }
    inline const T& get(int i) const { return slot[i].val; }

    // 入れる（既にあれば上書き）
    inline void set(Key key, const T& val) {
        uint32_t i = probe(key);
        if (slot[i].gen != gen) occupy(i, key);
        slot[i].val = val;
    }
    // 無ければ入れて true、既にあれば何もせず false（重複除去はこれ 1 本で足りる）
    inline bool insert(Key key, const T& val = T()) {
        uint32_t i = probe(key);
        if (slot[i].gen == gen) return false;
        occupy(i, key); slot[i].val = val;
        return true;
    }
    inline T* find(Key key) {
        int i = get_index(key);
        return i < 0 ? nullptr : &slot[i].val;
    }
    inline bool contains(Key key) const { return get_index(key) >= 0; }
    // 無ければ T() で作る
    inline T& operator[](Key key) {
        uint32_t i = probe(key);
        if (slot[i].gen != gen) { occupy(i, key); slot[i].val = T(); }
        return slot[i].val;
    }

    inline uint32_t size() const { return sz; }
    inline void clear() {
        sz = 0;
        if (++gen == 0) { for (auto& s : slot) s.gen = 0; gen = 1; } // 2^32 回目だけ全消去
    }
};
