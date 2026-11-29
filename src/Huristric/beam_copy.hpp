#pragma once
#include <bits/stdc++.h>
using namespace std;
// HashMap.hpp, TopKUnique.hpp, History.hpp が必要

// State をビーム幅ぶん持つ（コピーする）ビームサーチの雛形
//   書くのは State::expand（候補を作る）と State::apply（候補を盤面に当てる）だけ
//   オイラーツアー版(beam_search.hpp)と違い revert が要らない。State のコピーが重い問題では遅い

struct Action {
    // 1 手ぶんの情報
};

struct Cand {
    int score;      // 大きいほど良い（盤面だけで決まらなくてよい）
    uint64_t hash;  // 遷移後の盤面の hash
    int parent;     // 親のビーム番号（前のターンの beam の添字）
    Action act;
};

struct State {
    int node;       // History のノード番号
    // 盤面など

    // 次の手を全部 out.push する。eval が閾値に届かないなら out.can_enter(score) で先に打ち切ってよい
    void expand(int self, TopKUnique<Cand>& out) const {
        // out.push({score, hash, self, act});
    }
    // 候補 c の手を当てる（score や hash は c に入っているものをそのまま使ってよい）
    void apply(const Cand& c) {
    }
    bool is_goal() const { return false; }
};

// 初期状態から max_turn 手まで進めて、一番良い State までの手順を返す
//   goal に着いたらそのターンで打ち切る（同じターンの goal の中では score が最大のもの）
vector<Action> beam_copy(State init, int bw, int max_turn) {
    History<Action> hist;
    TopKUnique<Cand> top(bw);
    vector<State> beam, nxt;
    init.node = hist.root();
    beam.push_back(init);
    for (int turn = 0; turn < max_turn; turn++) {
        top.clear();
        for (int i = 0; i < (int)beam.size(); i++) beam[i].expand(i, top);
        auto& sel = top.finish();
        if (sel.empty()) break;
        nxt.clear();
        for (auto& c : sel) {
            State s = beam[c.parent];
            s.apply(c);
            s.node = hist.add(beam[c.parent].node, c.act);
            nxt.push_back(move(s));
        }
        for (auto& s : beam) hist.release(s.node);
        swap(beam, nxt);
        for (auto& s : beam) if (s.is_goal()) return hist.path(s.node); // sel は降順なので最初の goal が最良
    }
    return hist.path(beam[0].node); // beam は sel の順 = score の降順
}
