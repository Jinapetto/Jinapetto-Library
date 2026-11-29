#pragma once
#include <bits/stdc++.h>
using namespace std;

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
