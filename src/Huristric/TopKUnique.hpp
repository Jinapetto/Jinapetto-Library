#pragma once
#include <bits/stdc++.h>
using namespace std;
// HashMap.hpp が必要

// score 上位 bw 件だけ持つ。同じ hash は score の良い方だけ残す
template <class Action, class Score = int, class Hash = uint64_t>
struct TopKUnique{
    struct Entry{ Score score; Hash hash; int par; Action act; };
    int bw;
    vector<Entry> buf;
    HashMap<Hash, int> pos;
    Score thr{};
    bool has_thr = false;

    explicit TopKUnique(int bw) : bw(bw), pos(2 * bw){ buf.reserve(2 * bw); }

    inline bool can_enter(const Score& s) const{ return !has_thr || thr < s; }
    inline bool push(const Score& score, Hash hash, int par, const Action& act){
        if(!can_enter(score)) return false;
        int i = pos.get_index(hash);
        if(i >= 0){
            Entry& o = buf[pos.get(i)];
            if(!(o.score < score)) return false;
            o = {score, hash, par, act};
            return true;
        }
        pos.set(hash, (int)buf.size());
        buf.push_back({score, hash, par, act});
        if((int)buf.size() == 2 * bw) shrink();
        return true;
    }
    // 上位 bw 件（順不同）
    vector<Entry>& finish(){
        if((int)buf.size() > bw) shrink();
        return buf;
    }
    inline int size() const{ return (int)buf.size(); }
    inline void clear(){ buf.clear(); pos.clear(); has_thr = false; }

    void shrink(){
        nth_element(buf.begin(), buf.begin() + (bw - 1), buf.end(), [](const Entry& a, const Entry& b){ return b.score < a.score; });
        buf.resize(bw);
        thr = buf[bw - 1].score, has_thr = true;
        pos.clear();
        for(int i = 0; i < bw; i++) pos.set(buf[i].hash, i);
    }
};
