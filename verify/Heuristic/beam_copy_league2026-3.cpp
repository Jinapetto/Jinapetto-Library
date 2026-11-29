//problem https://atcoder.jp/contests/c-league2026-3-open
//submission https://atcoder.jp/contests/c-league2026-3-open/submissions/81183562
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#pragma GCC target("avx2")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<long long>;
using vs = vector<string>;
using vc = vector<char>;
using vb = vector<bool>;
using vvi = vector<vector<int>>;
using vvvi = vector<vector<vector<int>>>;
using vvvvi = vector<vector<vector<vector<int>>>>;
using vvl = vector<vector<long long>>;
using vvvl = vector<vector<vector<long long>>>;
using vvvvl = vector<vector<vector<vector<long long>>>>;
using vvc = vector<vector<char>>;
using vvb = vector<vector<bool>>;
using vvvb = vector<vector<vector<bool>>>;
using vvvvb = vector<vector<vector<vector<bool>>>>;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define ALL(obj) (obj).begin(),(obj).end()

struct Timer{
    chrono::steady_clock::time_point st;
    Timer(){
        st = chrono::steady_clock::now();
    }
    // 2sec -> 7e7 times
    inline double get(){
        return chrono::duration<double>(chrono::steady_clock::now() - st).count();
    }
} tim;

struct XorShift{
    using result_type = uint32_t;
    uint64_t x = 2003082720030827ull;
    inline uint32_t operator()(){
        x^=x<<7;
        x^=x>>9;
        return (uint32_t)x; 
    }
    // [0, m)
    inline uint32_t i(uint32_t m){
        return m ? (uint32_t)((uint64_t)(*this)()*m >> 32) : (*this)();
    }
    // [0.0, 1.0)
    inline double d(){
        return (double)((*this)() & 0xFFFFFF) / 16777216.0;
    }
    static constexpr uint32_t min() { return 0; }
    static constexpr uint32_t max() { return UINT32_MAX; }
} rnd;

// 2sec -> 1e9 times
inline bool ac(double start_time, double cur_time, double end_time, double score_dist, double start_temp, double end_temp){
    double temp = start_temp + (end_temp - start_temp) * (cur_time - start_time) / (end_time - start_time);
    // double temp = start_temp * pow(end_temp / start_temp, (cur_time - start_time) / (end_time - start_time)); // end_temp = 0 とすると常に temp = 0
    if(score_dist >= 0.0) return true;
    if(score_dist <= -8.0 * temp) return false;
    return rnd.d() < exp(score_dist/temp);
}

// 2sec -> 7e8 times
inline double mn_ac(double start_time, double cur_time, double end_time, double start_temp, double end_temp){
    double temp = start_temp + (end_temp - start_temp) * (cur_time - start_time) / (end_time - start_time);
    // double temp = start_temp * pow(end_temp / start_temp, (cur_time - start_time) / (end_time - start_time)); // end_temp = 0 とすると常に temp = 0
    return log(rnd.d()) * temp;
}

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

const uint32_t mask6 = 0b111111, mask2 = 0b11;
const int n = 40, nn = n * n;
const int k = 5;
int a[n][n];
int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};
char dc[4] = {'D', 'R', 'U', 'L'};
uint32_t z[k][n][n];

struct State{
    uint8_t cur[n][n] = {};
    int x = -1, y = -1, dir = -1, col = -1;
    int score = 0;
    uint32_t hash = 0U;
    int node = 0;
};

struct Act{
    // x | (y << 6) | (dir << 12) | (col << 14)
    uint32_t state = 0U;
    // int x = -1, y = -1, dir = -1, col = -1;
};

void input(){
    int tmp;
    cin >> tmp >> tmp;
    rep(i,n){
        string s;
        cin >> s;
        rep(j,n) a[i][j] = s[j] - '0';
    }
    rep(i,k)rep(x,n)rep(y,n) z[i][x][y] = rnd();
}

void add_ans(int x, int y, int dir, int col, vector<tuple<int, int, int, int>>& ans, int (&cur)[n][n]){
    ans.push_back({x, y, dir, col});
    int pre = cur[x][y];
    while(0 <= x && x < n && 0 <= y && y < n && pre == cur[x][y]){
        cur[x][y] = col;
        x += dx[dir];
        y += dy[dir];
    }
}

void renew(int x, int y, int dir, int col, int (&cur)[n][n]){
    int pre = cur[x][y];
    while(0 <= x && x < n && 0 <= y && y < n && pre == cur[x][y]){
        cur[x][y] = col;
        x += dx[dir];
        y += dy[dir];
    }
}

vector<tuple<int, int, int, int>> beam_search(){
    const int bw = 1000;

    History<Act> his(bw * 100);
    TopKUnique<Act, int, uint32_t> topk(bw);
    vector<State> stas, nstas;
    stas.reserve(bw), nstas.reserve(bw);

    stas.push_back(State());
    rep(x,n)rep(y,n){
        if(a[x][y] == 0) stas[0].score++;
        stas[0].hash ^= z[a[x][y]][x][y];
    }
    stas[0].node = his.root();

    int fin_node_idx = -1;

    rep(turn,1000){
        topk.clear();
        rep(sta_idx, stas.size()){
            State& sta = stas[sta_idx];
            rep(x,n)rep(y,n)if(sta.cur[x][y] != a[x][y])rep(dir,4){
                int bx = x - dx[dir], by = y - dy[dir];
                if(!(0 <= bx && bx < n && 0 <= by && by < n)) continue;
                if(a[x][y] == a[bx][by] && sta.cur[x][y] == sta.cur[bx][by]) continue;
                int nx = x, ny = y;
                Act act;
                // act.x = x, act.y = y, act.dir = dir, act.col = a[x][y];
                act.state = x | (y << 6) | (dir << 12) | (a[x][y] << 14);
                int nscore = sta.score;
                uint32_t nhash = sta.hash;
                while(0 <= nx && nx < n && 0 <= ny && ny < n && sta.cur[nx][ny] == sta.cur[x][y]){
                    if(sta.cur[nx][ny] == a[nx][ny]) nscore--;
                    if(a[nx][ny] == a[x][y]) nscore++;
                    nhash ^= z[sta.cur[nx][ny]][nx][ny] ^ z[a[x][y]][nx][ny];
                    nx += dx[dir];
                    ny += dy[dir];
                }
                topk.push(nscore, nhash, sta_idx, act);
            }
        }
        for(auto [score, hash, sta_idx, act] : topk.finish()){
            State sta = stas[sta_idx];
            sta.x = act.state & mask6;
            sta.y = (act.state >> 6) & mask6;
            sta.dir = (act.state >> 12) & mask2;
            sta.col = (act.state >> 14);
            // sta.x = act.x, sta.y = act.y, sta.dir = act.dir, sta.col = act.col
            sta.hash = hash, sta.score = score;
            int nx = sta.x, ny = sta.y;
            int cur_col = sta.cur[sta.x][sta.y];
            while(0 <= nx && nx < n && 0 <= ny && ny < n && sta.cur[nx][ny] == cur_col){
                sta.cur[nx][ny] = sta.col;
                nx += dx[sta.dir];
                ny += dy[sta.dir];
            }
            sta.node = his.add(stas[sta_idx].node, act);
            nstas.emplace_back(sta);
        }

        for(State& sta : stas){
            his.release(sta.node);
        }
        stas.clear();

        swap(stas, nstas);

        rep(i,stas.size()){
            if(stas[i].score == n * n){
                fin_node_idx = stas[i].node;
                break;
            }
        }
        if(fin_node_idx != -1) break;
    }

    vector<Act> acts = his.path(fin_node_idx);

    vector<tuple<int, int, int, int>> ans;
    for(auto act : acts){
        ans.push_back({act.state & mask6, (act.state >> 6) & mask6, (act.state >> 12) & mask2, (act.state >> 14)});
        // ans.push_back({act.x, act.y, act.dir, act.col});
    }
    return ans;
}

vector<tuple<int, int, int, int>> greedy(){
    int cur[n][n] = {};
    vector<tuple<int, int, int, int>> ans;
    while(1){
        bool ok = true;
        rep(x,n)rep(y,n)if(cur[x][y] != a[x][y]) ok = false;
        if(ok) break;
        int best_score = -(int)1e9;
        int best_x = -1, best_y = -1, best_dir = -1;
        rep(x,n)rep(y,n)if(a[x][y] != cur[x][y])rep(dir,4){
            int cur2[n][n];
            memcpy(cur2, cur, sizeof(int) * nn);
            renew(x, y, dir, a[x][y], cur2);
            int score = 0;
            rep(i,n)rep(j,n) score += (a[i][j] == cur2[i][j] ? 1 : -1);
            if(best_score < score){
                best_score = score;
                best_x = x, best_y = y, best_dir = dir;
            }
        }
        add_ans(best_x, best_y, best_dir, a[best_x][best_y], ans, cur);
    }
    return ans;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    input();
    // auto ans = greedy();
    auto ans = beam_search();
    for(auto [x, y, dir, col] : ans){
        cout << x << ' ' << y << ' ' << dc[dir] << ' ' << col << '\n';
    }
    return 0;
}