#pragma once
#include <bits/stdc++.h>
using namespace std;

// ビームサーチの履歴木。各ノードが「親のノード番号」と「手」を持ち、根まで遡ると手順が戻る
//   - 参照カウントで、子孫の葉がビームに残っていない枝を自動で回収し、番号を再利用する
//     → メモリは「今生きている枝の総数」ぶんだけ（ターン数×幅にはならない）
//   - ノード番号は今生きているノードの中では一意。回収後の番号は再利用されるので全期間では一意でない
//   - 参照の数え方: 子 1 つにつき +1、ビーム(State)が持っているぶん +1
//     add() は「ビームが持つぶん」の 1 を付けて返す。ビームから外したら release() する
template <class Action>
struct History {
    struct Node { int parent, ref; Action act; };
    vector<Node> pool;
    vector<int> free_ids;

    explicit History(int reserve = 1 << 16) { pool.reserve(reserve); }

    // 根（初期状態）。parent = -1
    int root() { return alloc({-1, 1, Action()}); }

    // parent の子を作る
    inline int add(int parent, const Action& a) {
        pool[parent].ref++;
        return alloc({parent, 1, a});
    }
    // ビームから外す。参照が 0 になったノードは回収して親へ遡る
    inline void release(int id) {
        while (id >= 0 && --pool[id].ref == 0) {
            free_ids.push_back(id);
            id = pool[id].parent;
        }
    }
    // 根から id までの手順（根の Action() は含まない）
    vector<Action> path(int id) const {
        vector<Action> ret;
        for (; pool[id].parent >= 0; id = pool[id].parent) ret.push_back(pool[id].act);
        reverse(ret.begin(), ret.end());
        return ret;
    }
    inline int alive() const { return (int)(pool.size() - free_ids.size()); }
    void clear() { pool.clear(); free_ids.clear(); }

private:
    inline int alloc(const Node& nd) {
        if (!free_ids.empty()) { int id = free_ids.back(); free_ids.pop_back(); pool[id] = nd; return id; }
        pool.push_back(nd);
        return (int)pool.size() - 1;
    }
};
