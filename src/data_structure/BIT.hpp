struct BIT {
    vector<ll> a;
    BIT(ll n) : a(n + 1) {}
    void add(ll i, ll x) {
        i++;
        while(i < a.size()) a[i] += x, i += i & -i;
    }
    ll sum(ll r) {
        ll s = 0;
        while(r) s += a[r], r -= r & -r;
        return s;
    }
    ll sum(ll l, ll r) { return sum(r) - sum(l); }
    // sum(p) < w <= sum(p + 1) となる p を返す (0-indexed の要素位置, 総和 < w なら n). a[i] >= 0 が前提
    int lower_bound(ll w) {
        if(w <= 0) return 0;
        int x = 0, N = a.size();
        for(int k = 1 << __lg(N); k; k >>= 1) {
            if(x + k < N && a[x + k] < w) {
                w -= a[x + k];
                x += k;
            }
        }
        return x;
    }
};
