struct RH {
    static constexpr ll mod = (1LL << 61) - 1, B = 7954398468495;
    static ll add(ll a, ll b) { return (a += b) >= mod ? a - mod : a; }
    static ll mul(ll a, ll b) {
        __int128_t c = (__int128_t)a * b;
        return add(c >> 61, c & mod);
    }
    ll n;
    vector<ll> hs, pw;
    RH(const string& s) : n(s.size()), hs(n + 1), pw(n + 1, 1) {
        for(int i = 0; i < n; i++) {
            pw[i + 1] = mul(pw[i], B);
            hs[i + 1] = add(mul(hs[i], B), s[i]);
        }
    }
    // s[l, r) のハッシュ
    ll get(ll l, ll r) const { return add(hs[r], mod - mul(hs[l], pw[r - l])); }
};
