#pragma once
#include <bits/stdc++.h>
using namespace std;

// State をコピーするビームサーチ。これ 1 つ貼れば動く（rep マクロを使う）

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

// ビームの履歴木。親のノード番号でつなぎ、参照カウントで使わない枝を回収する
template <class Action>
struct History{
    struct Node{ int parent, ref; Action act; };
    vector<Node> pool;
    vector<int> free_ids;

    explicit History(int reserve = 1 << 16){ pool.reserve(reserve); }

    int root(){ return alloc({-1, 1, Action()}); }
    inline int add(int parent, const Action& a){
        pool[parent].ref++;
        return alloc({parent, 1, a});
    }
    // ビームから外したら呼ぶ
    inline void release(int id){
        while(id >= 0 && --pool[id].ref == 0){
            free_ids.push_back(id);
            id = pool[id].parent;
        }
    }
    vector<Action> path(int id) const{
        vector<Action> ret;
        for(; pool[id].parent >= 0; id = pool[id].parent) ret.push_back(pool[id].act);
        reverse(ret.begin(), ret.end());
        return ret;
    }
    inline int alive() const{ return (int)(pool.size() - free_ids.size()); }
    void clear(){ pool.clear(); free_ids.clear(); }

private:
    inline int alloc(const Node& nd){
        if(!free_ids.empty()){ int id = free_ids.back(); free_ids.pop_back(); pool[id] = nd; return id; }
        pool.push_back(nd);
        return (int)pool.size() - 1;
    }
};

struct State{
    // 盤面
    int score = 0;
    uint64_t hash = 0;
    int node = 0;
};

struct Act{
    // 1 手
};

vector<Act> beam_search(){
    const int bw = 100, max_turn = 1000;

    History<Act> his(bw * 100);
    TopKUnique<Act, int, uint64_t> topk(bw);
    vector<State> stas, nstas;
    stas.reserve(bw), nstas.reserve(bw);

    stas.push_back(State()); // 初期状態
    stas[0].node = his.root();

    int fin_node_idx = -1;

    rep(turn,max_turn){
        topk.clear();
        rep(sta_idx,stas.size()){
            State& sta = stas[sta_idx];
            // 手 act ごとに遷移後の nscore, nhash を計算して
            // topk.push(nscore, nhash, sta_idx, act);
        }
        auto& sel = topk.finish();
        if(sel.empty()) break;
        for(auto [score, hash, sta_idx, act] : sel){
            State sta = stas[sta_idx];
            sta.hash = hash, sta.score = score;
            // act を sta に適用
            sta.node = his.add(stas[sta_idx].node, act);
            nstas.emplace_back(sta);
        }

        for(State& sta : stas){
            his.release(sta.node);
        }
        stas.clear();

        swap(stas, nstas);

        rep(i,stas.size()){
            if(false){ // ゴール判定
                fin_node_idx = stas[i].node;
                break;
            }
        }
        if(fin_node_idx != -1) break;
    }

    if(fin_node_idx == -1){
        int best = 0;
        rep(i,stas.size()) if(stas[best].score < stas[i].score) best = i;
        fin_node_idx = stas[best].node;
    }
    return his.path(fin_node_idx);
}
