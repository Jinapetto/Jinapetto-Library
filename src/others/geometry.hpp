using Real = double;
using Point = complex<Real>;
const Real EPS = 1e-8, PI = acos(-1);

// 誤差を考慮した等価判定
inline bool eq(Real a, Real b) { return fabs(b - a) < EPS; }

Point operator*(const Point &p, const Real &d) {
    return Point(real(p) * d, imag(p) * d);
}

istream &operator>>(istream &is, Point &p) {
    Real a, b;
    is >> a >> b;
    p = Point(a, b);
    return is;
}

ostream &operator<<(ostream &os, const Point &p) {
    return os << fixed << setprecision(10) << p.real() << " " << p.imag();
}

// 点 p を原点中心に反時計回りに theta 回転
Point rotate(Real theta, const Point &p) {
    return Point(cos(theta) * p.real() - sin(theta) * p.imag(), sin(theta) * p.real() + cos(theta) * p.imag());
}

Real radian_to_degree(Real r) { return (r * 180.0 / PI); }
Real degree_to_radian(Real d) { return (d * PI / 180.0); }

// a-b-c がなす角度の小さい方 [0, PI]
Real get_angle(const Point &a, const Point &b, const Point &c) {
    const Point v(a - b), w(c - b);
    Real alpha = atan2(v.imag(), v.real()), beta = atan2(w.imag(), w.real());
    if(alpha > beta) swap(alpha, beta);
    Real theta = (beta - alpha);
    return min(theta, 2 * acos(-1) - theta);
}

namespace std {
    // 点の辞書式比較（X優先）
    bool operator<(const Point &a, const Point &b) {
        return a.real() != b.real() ? a.real() < b.real() : a.imag() < b.imag();
    }
}

struct Line {
    Point a, b;
    Line() = default;
    Line(Point a, Point b) : a(a), b(b) {}
    // 一般形 Ax + By = C から構築
    Line(Real A, Real B, Real C) {
        if(eq(A, 0)) a = Point(0, C / B), b = Point(1, C / B);
        else if(eq(B, 0)) a = Point(C / A, 0), b = Point(C / A, 1);
        else a = Point(0, C / B), b = a + Point(B, -A);
    }
    friend ostream &operator<<(ostream &os, const Line &p) { return os << p.a << " to " << p.b; }
    friend istream &operator>>(istream &is, Line &a) { return is >> a.a >> a.b; }
};

struct Segment : Line {
    Segment() = default;
    Segment(Point a, Point b) : Line(a, b) {}
};

struct Circle {
    Point p;
    Real r;
    Circle() = default;
    Circle(Point p, Real r) : p(p), r(r) {}
};

using Points = vector<Point>;
using Polygon = vector<Point>;
using Segments = vector<Segment>;
using Lines = vector<Line>;
using Circles = vector<Circle>;

Real cross(const Point &a, const Point &b) { return real(a) * imag(b) - imag(a) * real(b); }
Real dot(const Point &a, const Point &b) { return real(a) * real(b) + imag(a) * imag(b); }

// 線分 ab に対する点 c の位置: +1反時計, -1時計, +2後方, -2前方, 0線分上
int ccw(const Point &a, Point b, Point c) {
    b = b - a, c = c - a;
    if(cross(b, c) > EPS) return +1;
    if(cross(b, c) < -EPS) return -1;
    if(dot(b, c) < 0) return +2;
    if(norm(b) < norm(c)) return -2;
    return 0;
}

bool parallel(const Line &a, const Line &b) { return eq(cross(a.b - a.a, b.b - b.a), 0.0); }
bool orthogonal(const Line &a, const Line &b) { return eq(dot(a.a - a.b, b.a - b.b), 0.0); }

// 直線/線分 l に点 p から垂線を引いた交点
Point projection(const Line &l, const Point &p) {
    double t = dot(p - l.a, l.a - l.b) / norm(l.a - l.b);
    return l.a + (l.a - l.b) * t;
}
Point projection(const Segment &l, const Point &p) {
    double t = dot(p - l.a, l.a - l.b) / norm(l.a - l.b);
    return l.a + (l.a - l.b) * t;
}

// 直線 l を対称軸として点 p の線対称点
Point reflection(const Line &l, const Point &p) { return p + (projection(l, p) - p) * 2.0; }

Real distance(const Line &l, const Point &p);

bool intersect(const Line &l, const Point &p) { return abs(ccw(l.a, l.b, p)) != 1; }
bool intersect(const Line &l, const Line &m) {
    return abs(cross(l.b - l.a, m.b - m.a)) > EPS || abs(cross(l.b - l.a, m.b - l.a)) < EPS;
}
bool intersect(const Segment &s, const Point &p) { return ccw(s.a, s.b, p) == 0; }
bool intersect(const Line &l, const Segment &s) {
    return cross(l.b - l.a, s.a - l.a) * cross(l.b - l.a, s.b - l.a) < EPS;
}
bool intersect(const Circle &c, const Line &l) { return distance(l, c.p) <= c.r + EPS; }
bool intersect(const Circle &c, const Point &p) { return abs(abs(p - c.p) - c.r) < EPS; }
bool intersect(const Segment &s, const Segment &t) {
    return ccw(s.a, s.b, t.a) * ccw(s.a, s.b, t.b) <= 0 && ccw(t.a, t.b, s.a) * ccw(t.a, t.b, s.b) <= 0;
}

pair<Point, Point> crosspoint(const Circle &c, const Line l);
// 直線 l 上にある点 p が線分 l 上にあるか (座標のスケールによらない判定)
bool on_seg_line(const Segment &l, const Point &p) { return dot(l.a - p, l.b - p) <= EPS * abs(l.b - l.a); }
// 円周と線分の共有点の個数 (0/1/2, 接する場合は 1)
int intersect(const Circle &c, const Segment &l) {
    if(abs(projection(Line(l.a, l.b), c.p) - c.p) > c.r + EPS) return 0;
    auto [p, q] = crosspoint(c, Line(l.a, l.b));
    if(eq(abs(p - q), 0)) return on_seg_line(l, p);
    return on_seg_line(l, p) + on_seg_line(l, q);
}

// 円と円の関係: 4=離れている, 3=外接, 2=交わる, 1=内接, 0=包含
int intersect(Circle c1, Circle c2) {
    if(c1.r < c2.r) swap(c1, c2);
    Real d = abs(c1.p - c2.p);
    if(eq(c1.r + c2.r, d)) return 3;
    if(c1.r + c2.r < d) return 4;
    if(eq(c1.r - c2.r, d)) return 1;
    if(c1.r - c2.r < d) return 2;
    return 0;
}

Real distance(const Point &a, const Point &b) { return abs(a - b); }
Real distance(const Line &l, const Point &p) { return abs(p - projection(l, p)); }
Real distance(const Line &l, const Line &m) { return intersect(l, m) ? 0 : distance(l, m.a); }
Real distance(const Segment &s, const Point &p) {
    Point r = projection(s, p);
    if(intersect(s, r)) return abs(r - p);
    return min(abs(s.a - p), abs(s.b - p));
}
Real distance(const Segment &a, const Segment &b) {
    if(intersect(a, b)) return 0;
    return min({distance(a, b.a), distance(a, b.b), distance(b, a.a), distance(b, a.b)});
}
Real distance(const Line &l, const Segment &s) {
    if(intersect(l, s)) return 0;
    return min(distance(l, s.a), distance(l, s.b));
}

Point crosspoint(const Line &l, const Line &m) {
    Real A = cross(l.b - l.a, m.b - m.a);
    Real B = cross(l.b - l.a, l.b - m.a);
    if(eq(abs(A), 0.0) && eq(abs(B), 0.0)) return m.a;
    return m.a + (m.b - m.a) * B / A;
}
Point crosspoint(const Segment &l, const Segment &m) {
    if(eq(cross(l.b - l.a, m.b - m.a), 0)) { // 平行 (重なっている場合は共有点の 1 つ)
        for(Point p : {m.a, m.b, l.a})
            if(intersect(l, p) && intersect(m, p)) return p;
    }
    return crosspoint(Line(l), Line(m));
}

pair<Point, Point> crosspoint(const Circle &c, const Line l) {
    Point pr = projection(l, c.p);
    Point e = (l.b - l.a) / abs(l.b - l.a);
    if(eq(distance(l, c.p), c.r)) return {pr, pr};
    Real base = sqrt(max(Real(0), c.r * c.r - norm(pr - c.p)));
    return {pr - e * base, pr + e * base};
}
pair<Point, Point> crosspoint(const Circle &c, const Segment &l) {
    // 共有点が 1 つなら 2 つとも同じ点 (first が l.a 側)
    auto [p, q] = crosspoint(c, Line(l.a, l.b));
    if(!on_seg_line(l, p)) p = q;
    if(!on_seg_line(l, q)) q = p;
    return {p, q};
}
pair<Point, Point> crosspoint(const Circle &c1, const Circle &c2) {
    Real d = abs(c1.p - c2.p);
    Real a = acos(clamp((c1.r * c1.r + d * d - c2.r * c2.r) / (2 * c1.r * d), Real(-1), Real(1)));
    Real t = atan2(c2.p.imag() - c1.p.imag(), c2.p.real() - c1.p.real());
    Point p1 = c1.p + Point(cos(t + a) * c1.r, sin(t + a) * c1.r);
    Point p2 = c1.p + Point(cos(t - a) * c1.r, sin(t - a) * c1.r);
    return {p1, p2};
}

// 点 p2 を通る円 c1 の接線（の接点）
pair<Point, Point> tangent(const Circle &c1, const Point &p2) {
    return crosspoint(c1, Circle(p2, sqrt(max(Real(0), norm(c1.p - p2) - c1.r * c1.r))));
}

// 円 c1, c2 の共通接線
Lines tangent(Circle c1, Circle c2) {
    Lines ret;
    if(c1.r < c2.r) swap(c1, c2);
    Real g = norm(c1.p - c2.p);
    if(eq(g, 0)) return ret;
    Point u = (c2.p - c1.p) / sqrt(g);
    Point v = rotate(PI * 0.5, u);
    for(int s : {-1, 1}) {
        Real h = (c1.r + s * c2.r) / sqrt(g);
        if(eq(1 - h * h, 0)) {
            ret.emplace_back(c1.p + u * c1.r, c1.p + (u + v) * c1.r);
        } else if(1 - h * h > 0) {
            Point uu = u * h, vv = v * sqrt(1 - h * h);
            ret.emplace_back(c1.p + (uu + vv) * c1.r, c2.p - (uu + vv) * c2.r * s);
            ret.emplace_back(c1.p + (uu - vv) * c1.r, c2.p - (uu - vv) * c2.r * s);
        }
    }
    return ret;
}

// 凸性判定
bool is_convex(const Polygon &p) {
    int n = (int)p.size();
    for(int i = 0; i < n; i++) {
        if(ccw(p[(i + n - 1) % n], p[i], p[(i + 1) % n]) == -1) return false;
    }
    return true;
}

// 凸包（Monotone Chain）
Polygon convex_hull(Polygon &p) {
    int n = (int)p.size(), k = 0;
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end(), [](const Point &a, const Point &b) { return eq(a.real(), b.real()) && eq(a.imag(), b.imag()); }), p.end());
    n = p.size();
    if(n <= 2) return p;
    vector<Point> ch(2 * n);
    for(int i = 0; i < n; ch[k++] = p[i++]) {
        while(k >= 2 && cross(ch[k - 1] - ch[k - 2], p[i] - ch[k - 1]) < EPS) --k;
    }
    for(int i = n - 2, t = k + 1; i >= 0; ch[k++] = p[i--]) {
        while(k >= t && cross(ch[k - 1] - ch[k - 2], p[i] - ch[k - 1]) < EPS) --k;
    }
    ch.resize(k - 1);
    return ch;
}

enum { OUT, ON, IN };

// 多角形と点の包含判定: IN(2), ON(1), OUT(0)
int contains(const Polygon &Q, const Point &p) {
    bool in = false;
    for(int i = 0; i < (int)Q.size(); i++) {
        Point a = Q[i] - p, b = Q[(i + 1) % Q.size()] - p;
        if(a.imag() > b.imag()) swap(a, b);
        if(a.imag() <= 0 && 0 < b.imag() && cross(a, b) < 0) in = !in;
        if(cross(a, b) == 0 && dot(a, b) <= 0) return ON;
    }
    return in ? IN : OUT;
}

// 凸多角形を直線 l で切断し左側を返す
Polygon convex_cut(const Polygon &U, Line l) {
    Polygon ret;
    for(int i = 0; i < (int)U.size(); i++) {
        Point now = U[i], nxt = U[(i + 1) % U.size()];
        if(ccw(l.a, l.b, now) != -1) ret.push_back(now);
        if(ccw(l.a, l.b, now) * ccw(l.a, l.b, nxt) < 0) {
            ret.push_back(crosspoint(Line(now, nxt), l));
        }
    }
    return ret;
}

// 多角形の面積
Real area(const Polygon &p) {
    Real A = 0;
    for(int i = 0; i < (int)p.size(); ++i) A += cross(p[i], p[(i + 1) % p.size()]);
    return A * 0.5;
}

// 円と多角形の共通部分の面積
Real area(const Polygon &p, const Circle &c) {
    if(p.size() < 3) return 0.0;
    function<Real(Circle, Point, Point)> cross_area = [&](const Circle &c, const Point &a, const Point &b) {
        Point va = c.p - a, vb = c.p - b;
        Real f = cross(va, vb), ret = 0.0;
        if(eq(f, 0.0)) return ret;
        if(max(abs(va), abs(vb)) < c.r + EPS) return f;
        if(distance(Segment(a, b), c.p) > c.r - EPS) return c.r * c.r * arg(vb * conj(va));
        auto u = crosspoint(c, Segment(a, b));
        vector<Point> tot{a, u.first, u.second, b};
        for(int i = 0; i + 1 < (int)tot.size(); i++) ret += cross_area(c, tot[i], tot[i + 1]);
        return ret;
    };
    Real A = 0;
    for(int i = 0; i < (int)p.size(); i++) A += cross_area(c, p[i], p[(i + 1) % p.size()]);
    return A * 0.5; // 符号付き (時計回りなら負)
}

// 凸多角形の直径（キャリパー法 O(N)）
Real convex_diameter(const Polygon &p) {
    int N = (int)p.size();
    if(N <= 1) return 0;
    int is = 0, js = 0;
    for(int i = 1; i < N; i++) {
        if(p[i].imag() > p[is].imag()) is = i;
        if(p[i].imag() < p[js].imag()) js = i;
    }
    Real maxdis = norm(p[is] - p[js]);
    int maxi, maxj, i, j;
    i = maxi = is;
    j = maxj = js;
    for(int step = 0; step < 2 * N; step++) {
        if(cross(p[(i + 1) % N] - p[i], p[(j + 1) % N] - p[j]) >= 0) j = (j + 1) % N;
        else i = (i + 1) % N;
        if(norm(p[i] - p[j]) > maxdis) {
            maxdis = norm(p[i] - p[j]);
            maxi = i; maxj = j;
        }
    }
    return sqrt(maxdis);
}

// 線分の重複除去
void merge_segments(vector<Segment> &segs) {
    auto merge_if_able = [](Segment &s1, const Segment &s2) {
        if(abs(cross(s1.b - s1.a, s2.b - s2.a)) > EPS) return false;
        if(ccw(s1.a, s2.a, s1.b) == 1 || ccw(s1.a, s2.a, s1.b) == -1) return false;
        if(ccw(s1.a, s1.b, s2.a) == -2 || ccw(s2.a, s2.b, s1.a) == -2) return false;
        s1 = Segment(min(s1.a, s2.a), max(s1.b, s2.b));
        return true;
    };
    for(int i = 0; i < (int)segs.size(); i++) {
        if(segs[i].b < segs[i].a) swap(segs[i].a, segs[i].b);
    }
    for(int i = 0; i < (int)segs.size(); i++) {
        for(int j = i + 1; j < (int)segs.size(); j++) {
            if(merge_if_able(segs[i], segs[j])) segs[j] = segs.back(), segs.pop_back(), j = i; // 伸びたので最初から見直す
        }
    }
}

// 線分アレンジメント: 交点を頂点とした隣接リストを返す
vector<vector<int>> segment_arrangement(vector<Segment> &segs, vector<Point> &ps) {
    vector<vector<int>> g;
    int N = (int)segs.size();
    for(int i = 0; i < N; i++) {
        ps.emplace_back(segs[i].a);
        ps.emplace_back(segs[i].b);
        for(int j = i + 1; j < N; j++) {
            const Point p1 = segs[i].b - segs[i].a;
            const Point p2 = segs[j].b - segs[j].a;
            if(cross(p1, p2) == 0) continue;
            if(intersect(segs[i], segs[j])) ps.emplace_back(crosspoint(segs[i], segs[j]));
        }
    }
    sort(begin(ps), end(ps));
    ps.erase(unique(begin(ps), end(ps)), end(ps));
    int M = (int)ps.size();
    g.resize(M);
    for(int i = 0; i < N; i++) {
        vector<int> vec;
        for(int j = 0; j < M; j++) {
            if(intersect(segs[i], ps[j])) vec.emplace_back(j);
        }
        for(int j = 1; j < (int)vec.size(); j++) {
            g[vec[j - 1]].push_back(vec[j]);
            g[vec[j]].push_back(vec[j - 1]);
        }
    }
    return g;
}

// 最近点対（分割統治 O(N log N)）
Real closest_pair(Points ps) {
    if(ps.size() <= 1) throw(0);
    sort(begin(ps), end(ps));
    auto compare_y = [&](const Point &a, const Point &b) { return imag(a) < imag(b); };
    vector<Point> beet(ps.size());
    const Real INF = 1e18;
    function<Real(int, int)> rec = [&](int left, int right) {
        if(right - left <= 1) return INF;
        int mid = (left + right) >> 1;
        auto x = real(ps[mid]);
        auto ret = min(rec(left, mid), rec(mid, right));
        inplace_merge(begin(ps) + left, begin(ps) + mid, begin(ps) + right, compare_y);
        int ptr = 0;
        for(int i = left; i < right; i++) {
            if(abs(real(ps[i]) - x) >= ret) continue;
            for(int j = 0; j < ptr; j++) {
                auto luz = ps[i] - beet[ptr - j - 1];
                if(imag(luz) >= ret) break;
                ret = min(ret, abs(luz));
            }
            beet[ptr++] = ps[i];
        }
        return ret;
    };
    return rec(0, (int)ps.size());
}
