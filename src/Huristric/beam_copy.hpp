#pragma once
#include <bits/stdc++.h>
using namespace std;
// HashMap.hpp, TopKUnique.hpp, History.hpp が必要

// State をビーム幅ぶん持つ（コピーする）ビームサーチの雛形
//   書くのは Action と State::expand（候補を作る）と State::apply（手を盤面に当てる）だけ
//   オイラーツアー版(beam_search.hpp)と違い revert が要らない。State のコピーが重い問題では遅い

using Score = int;
using Hash = uint64_t;

struct Action {
    // 1 手ぶんの情報
};

struct State {
    int node;       // History のノード番号
    // 盤面など

    // 次の手を全部 out.push(score, hash, self, act) する
    //   score: 大きいほど良い（盤面だけで決まらなくてよい） hash: 遷移後の盤面の hash
    //   self: 自分のビーム番号（そのまま渡す）。閾値に届かないなら out.can_enter(score) で先に打ち切ってよい
    void expand(int self, TopKUnique<Action, Score, Hash>& out) const {
        // out.push(score, hash, self, act);
    }
    // 手 act を当てる。score と hash は push したときの値なので、そのまま State に入れてよい
    void apply(const Action& act, Score score, Hash hash) {
    }
    bool is_goal() const { return false; }
};

// 初期状態から max_turn 手まで進めて、一番良い State までの手順を返す
//   goal に着いたらそのターンで打ち切る（同じターンの goal の中では score が最大のもの）
vector<Action> beam_copy(State init, int bw, int max_turn) {
    History<Action> hist;
    TopKUnique<Action, Score, Hash> top(bw);
    vector<State> beam, nxt;
    vector<Score> sc{Score()}, nsc; // beam の各 State の score
    init.node = hist.root();
    beam.push_back(init);
    for (int turn = 0; turn < max_turn; turn++) {
        top.clear();
        for (int i = 0; i < (int)beam.size(); i++) beam[i].expand(i, top);
        auto& sel = top.finish();
        if (sel.empty()) break;
        nxt.clear(); nsc.clear();
        for (auto& [score, hash, par, act] : sel) {
            State s = beam[par];
            s.apply(act, score, hash);
            s.node = hist.add(beam[par].node, act);
            nxt.push_back(move(s)); nsc.push_back(score);
        }
        for (auto& s : beam) hist.release(s.node);
        swap(beam, nxt); swap(sc, nsc);
        int g = -1;
        for (int k = 0; k < (int)beam.size(); k++) if (beam[k].is_goal() && (g < 0 || sc[g] < sc[k])) g = k;
        if (g >= 0) return hist.path(beam[g].node);
    }
    int b = 0;
    for (int k = 1; k < (int)beam.size(); k++) if (sc[b] < sc[k]) b = k;
    return hist.path(beam[b].node);
}
