#pragma once
#include <bits/stdc++.h>
using namespace std;

// 開番地法の HashMap。キーは Zobrist hash など一様乱数を想定、入れるのは n 個まで
template <class Key, class T>
struct HashMap{
    struct Slot{ Key key; uint32_t gen; T val; };
    uint32_t mask, gen = 1;
    vector<Slot> slot;

    explicit HashMap(uint32_t n = 1 << 20){
        uint32_t cap = 2;
        while(cap < 2 * n) cap <<= 1;
        mask = cap - 1;
        slot.assign(cap, Slot{Key(), 0, T()});
    }
    inline uint32_t probe(Key key) const{
        uint32_t i = (uint32_t)key & mask;
        while(slot[i].gen == gen && slot[i].key != key) i = (i + 1) & mask;
        return i;
    }
    // 無ければ -1
    inline int get_index(Key key) const{ uint32_t i = probe(key); return slot[i].gen == gen ? (int)i : -1; }
    inline T& get(int i){ return slot[i].val; }
    inline void set(Key key, const T& val){ uint32_t i = probe(key); slot[i] = {key, gen, val}; }
    // O(1)
    inline void clear(){ if(++gen == 0){ for(auto& s : slot) s.gen = 0; gen = 1; } }
};
