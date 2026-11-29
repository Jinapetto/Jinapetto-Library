#pragma once
#include <bits/stdc++.h>
using namespace std;
// HashMap.hpp が必要

// 評価値の上位 bw 件だけを持ち、hash で重複除去する候補置き場（ビームサーチの 1 ターンぶん）
//   - Cand は score（大きいほど良い。operator< があれば pair なども可）と hash（uint64_t）を持つ
//   - 同じ hash が来たら score の良い方だけ残す（評価値が経路にもよる場合でも正しい）
//   - 結果は「hash ごとの最大 score」の上位 bw 件（同点の選び方は不定）
//   - 2bw 件たまったら nth_element で bw 件に絞り、その最下位を閾値にする
//     → 閾値以下は push の先頭で O(1) で弾かれる。push はならし O(1)
//   - 絞るたびに HashMap を作り直すので、追い出した候補の hash は自然に消える（削除操作が要らない）
template <class Cand>
struct TopKUnique {
    using Score = decltype(Cand::score);
    int bw;
    vector<Cand> buf;
    HashMap<uint64_t, int> pos; // hash → buf の位置
    Score thr{};
    bool has_thr = false;

    explicit TopKUnique(int bw) : bw(bw), pos(2 * bw) { assert(bw >= 1); buf.reserve(2 * bw); }

    // score がビームに入る見込みがあるか。重い計算（hash など）の前に枝刈りしたい時用
    inline bool can_enter(const Score& s) const { return !has_thr || thr < s; }

    // 入れられたら true（後で追い出されることはある）
    inline bool push(const Cand& c) {
        if (!can_enter(c.score)) return false;
        int i = pos.get_index(c.hash);
        if (i >= 0) {
            Cand& o = buf[pos.get(i)];
            if (!(o.score < c.score)) return false;
            o = c;
            return true;
        }
        pos.set(c.hash, (int)buf.size());
        buf.push_back(c);
        if ((int)buf.size() == 2 * bw) shrink();
        return true;
    }

    // ターン終わりに呼ぶ。上位 bw 件（sorted なら score の降順）
    vector<Cand>& finish(bool sorted = true) {
        if ((int)buf.size() > bw) shrink();
        if (sorted) sort(buf.begin(), buf.end(), [](const Cand& a, const Cand& b) { return b.score < a.score; });
        return buf;
    }
    inline int size() const { return (int)buf.size(); }
    inline void clear() { buf.clear(); pos.clear(); has_thr = false; }

    void shrink() {
        nth_element(buf.begin(), buf.begin() + (bw - 1), buf.end(), [](const Cand& a, const Cand& b) { return b.score < a.score; });
        buf.resize(bw);
        thr = buf[bw - 1].score; has_thr = true;
        pos.clear();
        for (int i = 0; i < bw; i++) pos.set(buf[i].hash, i);
    }
};
