#pragma once
#include <bits/stdc++.h>
using namespace std;
// HashMap.hpp が必要

// 評価値の上位 bw 件だけを持ち、hash で重複除去する候補置き場（ビームサーチの 1 ターンぶん）
//   - push(score, hash, par, act) で入れる。score は大きいほど良い（operator< があれば pair なども可）
//     Hash は整数型（uint64_t, uint32_t など）。一様乱数（Zobrist hash など）を想定
//   - 同じ hash が来たら score の良い方だけ残す（評価値が経路にもよる場合でも正しい）
//   - 結果は「hash ごとの最大 score」の上位 bw 件（同点の選び方は不定）
//   - 2bw 件たまったら nth_element で bw 件に絞り、その最下位を閾値にする
//     → 閾値以下は push の先頭で O(1) で弾かれる。push はならし O(1)
//   - 絞るたびに HashMap を作り直すので、追い出した候補の hash は自然に消える（削除操作が要らない）
template <class Action, class Score = int, class Hash = uint64_t>
struct TopKUnique {
    struct Entry { Score score; Hash hash; int par; Action act; };
    int bw;
    vector<Entry> buf;
    HashMap<Hash, int> pos; // hash → buf の位置
    Score thr{};
    bool has_thr = false;

    explicit TopKUnique(int bw) : bw(bw), pos(2 * bw) { assert(bw >= 1); buf.reserve(2 * bw); }

    // score がビームに入る見込みがあるか。重い計算（hash など）の前に枝刈りしたい時用
    inline bool can_enter(const Score& s) const { return !has_thr || thr < s; }

    // 入れられたら true（後で追い出されることはある）
    inline bool push(const Score& score, Hash hash, int par, const Action& act) {
        if (!can_enter(score)) return false;
        int i = pos.get_index(hash);
        if (i >= 0) {
            Entry& o = buf[pos.get(i)];
            if (!(o.score < score)) return false;
            o = {score, hash, par, act};
            return true;
        }
        pos.set(hash, (int)buf.size());
        buf.push_back({score, hash, par, act});
        if ((int)buf.size() == 2 * bw) shrink();
        return true;
    }

    // ターン終わりに呼ぶ。上位 bw 件（sorted なら score の降順）
    //   for (auto& [score, hash, par, act] : top.finish()) ... で受け取れる
    vector<Entry>& finish(bool sorted = true) {
        if ((int)buf.size() > bw) shrink();
        if (sorted) sort(buf.begin(), buf.end(), [](const Entry& a, const Entry& b) { return b.score < a.score; });
        return buf;
    }
    inline int size() const { return (int)buf.size(); }
    inline void clear() { buf.clear(); pos.clear(); has_thr = false; }

    void shrink() {
        nth_element(buf.begin(), buf.begin() + (bw - 1), buf.end(), [](const Entry& a, const Entry& b) { return b.score < a.score; });
        buf.resize(bw);
        thr = buf[bw - 1].score; has_thr = true;
        pos.clear();
        for (int i = 0; i < bw; i++) pos.set(buf[i].hash, i);
    }
};
