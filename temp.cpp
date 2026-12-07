// Template codes are in https://github.com/nettou03/AtCoder-Template
//
// ================================ 早見表 ================================
//  [入力]        LL(n, m); STR(s); VEC(ll, a, n);  … 宣言と読み込みを1行で
//               vec<pll> e(m); cin >> e;        … pair の vector もそのまま読める
//  [出力]        cout << v << '\n';              … vector は空白区切り（改行は自分で）
//               cout << grid;                   … 二次元 vector は1行ずつ改行して出力
//               YesNo(cond) / Yes / No
//  [配列生成]    auto dp = make_vec2<ll>(h, w, INF);  make_vec3<ll>(a, b, c, 0)
//  [最大・最小]  chmax(a, b) / chmin(a, b)      … 型が違ってもOK (ll a に int b など)
//               Max(a, b, c, ...) / Min(...)    … 型混在・個数自由 (int, ll, double 混ぜてOK)
//               vmax(v) / vmin(v)               … vector の最大・最小
//  [bit全探索]   rep_bit(mask, n) { if (has_bit(mask, i)) ... }
//               for (int i : bits_of(mask, n))  … 立っているビット番号を列挙
//               rep_subset(sub, mask)           … mask の部分集合を全列挙
//               popcnt(mask)                    … 立っているビット数
//  [数学]        gcd / lcm (負数OK) / ipow(a, n) / power(a, n, mod) / modinv(a, mod)
//               floor_div / ceil_div (負数OK) / isqrt
//               is_prime / prime_factorize / divisors / sieve
//  [配列]        vsum(v) / cumsum(v) / CumSum2D / compress(v) / rle(v)
//               lb_idx(v, x) / ub_idx(v, x)     … lower_bound / upper_bound の添字
//  [二分探索]    bin_search(ok, ng, [&](ll x){ return 条件; })
//  [組合せ]      Comb cb(N); cb.C(n, k) / cb.P(n, k) / cb.H(n, k)
//  [UnionFind]   UnionFind uf(n); uf.unite(a, b) / uf.same(a, b) / uf.size(a)
//  [セグ木]      auto seg = seg_sum(a);  / seg_min(a) / seg_max(a)   … a は vector か要素数 n
//               seg.set(i, x) / seg.add(i, x) / seg.get(i) / seg.query(l, r)  … [l, r)
//               SegTree seg(n, [](ll a, ll b){ return 演算; }, 単位元);   … 自作の演算
//  [グラフ]      read_graph / read_wgraph / bfs / dfs / grid_bfs / dijkstra / in_grid
//               auto [k, comp] = connected_components(g);
//               dfs_rec(g, s, 行きがけ, 帰りがけ)  … 再帰DFS（部分木サイズ・深さなど）
//  [巨大頂点]    MGraph g = read_mgraph(m);  … 頂点番号が 1e9 などでも OK（map で持つ）
//               bfs_m(g, s) / dfs_m(g, s) / get_or(dist, v, -1)
//  [デバッグ]    dbg(a, b, v);   … -DLOCAL 付きでコンパイルしたときだけ出力
// ========================================================================

#include <bits/stdc++.h>
using namespace std;

// ===== [1] typedef =====
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
template<class T> using vec = vector<T>;
template<class T> using vec2 = vector<vector<T>>;

// ===== [2] macros =====
#define rep(i,n) for (ll i = 0; i < (ll)(n); ++i)
#define rep2(i,a,b) for (ll i = (ll)(a); i < (ll)(b); ++i)
#define repr(i,n) for (ll i = (ll)(n) - 1; i >= 0; --i)
#define repr2(i,a,b) for (ll i = (ll)(b) - 1; i >= (ll)(a); --i)  // [a, b) を b-1 から a へ
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define sz(x) ((ll)(x).size())

// ===== [3] constants =====
constexpr ll INF = 4e18;
constexpr int IINF = 1 << 30;
constexpr ll MOD  = 1000000007;
constexpr ll MOD9 = 998244353;
constexpr double EPS = 1e-9;
constexpr int dx[4] = {1, -1, 0, 0};
constexpr int dy[4] = {0, 0, 1, -1};
constexpr int dx8[8] = {1, 1, 0, -1, -1, -1, 0, 1};
constexpr int dy8[8] = {0, 1, 1, 1, 0, -1, -1, -1};

// ===== [4] 入出力 =====
template<class T1, class T2> istream& operator>>(istream &is, pair<T1,T2> &p) {
    return is >> p.first >> p.second;
}
template<class T> istream& operator>>(istream &is, vector<T> &v) {
    for (auto &x : v) is >> x;
    return is;
}
template<class T1, class T2> ostream& operator<<(ostream &os, const pair<T1,T2> &p) {
    return os << p.first << ' ' << p.second;
}
// vector: 空白区切り、末尾に改行なし → cout << v << '\n';
template<class T> ostream& operator<<(ostream &os, const vector<T> &v) {
    for (size_t i = 0; i < v.size(); ++i) os << (i ? " " : "") << v[i];
    return os;
}
// 二次元 vector: 1行ずつ改行して出力（最後の行にも改行あり）→ cout << grid;
template<class T> ostream& operator<<(ostream &os, const vector<vector<T>> &v) {
    for (auto &row : v) os << row << '\n';
    return os;
}

// まとめて読み込み: LL(n, m); STR(s, t); VEC(ll, a, n); VEC2(char, g, h, w);
template<class... Ts> void read(Ts&... xs) { (cin >> ... >> xs); }
#define INT(...) int __VA_ARGS__; read(__VA_ARGS__)
#define LL(...) ll __VA_ARGS__; read(__VA_ARGS__)
#define STR(...) string __VA_ARGS__; read(__VA_ARGS__)
#define DBL(...) double __VA_ARGS__; read(__VA_ARGS__)
#define VEC(type, name, n) vec<type> name(n); cin >> name
#define VEC2(type, name, h, w) vec2<type> name(h, vec<type>(w)); cin >> name

// '\n' を使う（endl は毎回フラッシュするので大量出力で遅い）
#define Yes cout << "Yes" << '\n'
#define No cout << "No" << '\n'
#define YES cout << "YES" << '\n'
#define NO cout << "NO" << '\n'
void YesNo(bool b) { cout << (b ? "Yes" : "No") << '\n'; }   // YesNo(a < b);

// 多次元 vector の生成: auto dp = make_vec2<ll>(h, w, INF);
template<class T> vec2<T> make_vec2(size_t h, size_t w, T init = T()) {
    return vec2<T>(h, vec<T>(w, init));
}
template<class T> vec<vec2<T>> make_vec3(size_t a, size_t b, size_t c, T init = T()) {
    return vec<vec2<T>>(a, make_vec2<T>(b, c, init));
}

// ===== [5] 最大・最小 =====
// chmax / chmin: a を更新したら true。a と b の型が違ってもOK (例: ll a, int b)
template<class T, class U> bool chmax(T &a, const U &b) { if (a < b) { a = b; return true; } return false; }
template<class T, class U> bool chmin(T &a, const U &b) { if (b < a) { a = b; return true; } return false; }

// Max / Min: 型混在・可変長。戻り値は共通の型 (int と ll → ll、ll と double → double)
//   例: Max(3, 5LL, 2.5) == 5.0,  Min(a, b, c, d)
//   ※ 符号付きと unsigned (ll と ull, int と size_t) を混ぜると負数が壊れるので注意
template<class T> T Max(T a) { return a; }
template<class T, class U, class... R> auto Max(T a, U b, R... r) {
    using C = common_type_t<T, U>;
    return Max(C(a) < C(b) ? C(b) : C(a), r...);
}
template<class T> T Min(T a) { return a; }
template<class T, class U, class... R> auto Min(T a, U b, R... r) {
    using C = common_type_t<T, U>;
    return Min(C(b) < C(a) ? C(b) : C(a), r...);
}

// vmax / vmin: コンテナの最大・最小（空でないこと）
template<class C> auto vmax(const C &v) { return *max_element(v.begin(), v.end()); }
template<class C> auto vmin(const C &v) { return *min_element(v.begin(), v.end()); }

// ===== [6] 数学 =====
// 負数が入っても非負の値を返す（gcd(0, 0) = 0）
ll gcd(ll a, ll b) { a = abs(a); b = abs(b); while (b) { a %= b; swap(a, b); } return a; }
ll lcm(ll a, ll b) { if (a == 0 || b == 0) return 0; return abs(a) / gcd(a, b) * abs(b); }

// a^n（mod なし。オーバーフローに注意）: ipow(10, 9) = 1000000000
ll ipow(ll a, ll n) { ll r = 1; while (n--) r *= a; return r; }

// a^n mod m
ll power(ll a, ll n, ll mod) {
    ll res = 1;
    a %= mod; if (a < 0) a += mod;
    while (n > 0) {
        if (n & 1) res = res * a % mod;
        a = a * a % mod;
        n >>= 1;
    }
    return res;
}
// 逆元（mod が素数のとき）
ll modinv(ll a, ll mod) { return power(a, mod - 2, mod); }

// 床関数・天井関数の割り算（負数でも数学的に正しい）
ll floor_div(ll a, ll b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); }
ll ceil_div(ll a, ll b)  { return a / b + ((a % b != 0) && ((a < 0) == (b < 0))); }

// floor(sqrt(n))（誤差なし, n >= 0）
ll isqrt(ll n) {
    ll r = (ll)sqrtl((ld)n);
    while (r > 0 && r > n / r) --r;
    while (r + 1 <= n / (r + 1)) ++r;
    return r;
}

// 素数判定 O(√n)
bool is_prime(ll n) {
    if (n < 2) return false;
    for (ll i = 2; i * i <= n; ++i) if (n % i == 0) return false;
    return true;
}
// 素因数分解 O(√n): 例 12 → {{2,2}, {3,1}}
vec<pll> prime_factorize(ll n) {
    vec<pll> res;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p) continue;
        ll e = 0;
        while (n % p == 0) { n /= p; ++e; }
        res.eb(p, e);
    }
    if (n != 1) res.eb(n, 1);
    return res;
}
// 約数列挙 O(√n)（昇順）
vec<ll> divisors(ll n) {
    vec<ll> res;
    for (ll i = 1; i * i <= n; ++i) {
        if (n % i) continue;
        res.pb(i);
        if (i * i != n) res.pb(n / i);
    }
    sort(all(res));
    return res;
}
// エラトステネスの篩: is_p[i] = i が素数か (0..n)
vec<bool> sieve(ll n) {
    vec<bool> is_p(n + 1, true);
    is_p[0] = false; if (n >= 1) is_p[1] = false;
    for (ll i = 2; i * i <= n; ++i) if (is_p[i])
        for (ll j = i * i; j <= n; j += i) is_p[j] = false;
    return is_p;
}

// ===== [7] bit全探索 =====
// 使い方:
//   rep_bit(mask, n) {              // mask = 0 ~ 2^n - 1
//       ll s = 0;
//       rep(i, n) if (has_bit(mask, i)) s += a[i];
//       // または for (int i : bits_of(mask, n)) s += a[i];
//   }
#define rep_bit(mask, n) for (ll mask = 0; mask < (1LL << (n)); ++mask)
// mask の部分集合 sub を全列挙（mask 自身 → … → 0 の順、空集合も含む）
#define rep_subset(sub, mask) \
    for (ll sub = (mask), _f_##sub = 1; _f_##sub; _f_##sub = (sub != 0), sub = (sub - 1) & (mask))

inline bool has_bit(ll mask, int i) { return (mask >> i) & 1; }      // i ビット目が立っているか
inline int popcnt(ll mask) { return __builtin_popcountll(mask); }    // 立っているビット数
vec<int> bits_of(ll mask, int n) {                                   // 立っているビット番号の一覧
    vec<int> res;
    rep(i, n) if (has_bit(mask, i)) res.pb(i);
    return res;
}
// 順列全探索は標準の next_permutation を使う:
//   vec<int> p(n); iota(all(p), 0);
//   do { ... } while (next_permutation(all(p)));

// ===== [8] 配列ユーティリティ =====
// 総和（int の vector でも ll で返す。double なら double）
template<class T> auto vsum(const vec<T> &v) {
    using R = common_type_t<T, ll>;
    return accumulate(all(v), R(0));
}

// 累積和: s[i] = a[0] + ... + a[i-1]（サイズ n+1）。区間 [l, r) の和 = s[r] - s[l]
template<class T> vec<ll> cumsum(const vec<T> &a) {
    vec<ll> s(a.size() + 1, 0);
    rep(i, sz(a)) s[i + 1] = s[i] + a[i];
    return s;
}

// 二次元累積和: CumSum2D cs(grid); cs.query(x1, y1, x2, y2) = [x1, x2) × [y1, y2) の和
struct CumSum2D {
    vec2<ll> s;
    template<class T> CumSum2D(const vec2<T> &a) {
        int h = a.size(), w = h ? a[0].size() : 0;
        s.assign(h + 1, vec<ll>(w + 1, 0));
        rep(i, h) rep(j, w) s[i + 1][j + 1] = s[i][j + 1] + s[i + 1][j] - s[i][j] + a[i][j];
    }
    ll query(int x1, int y1, int x2, int y2) const {
        return s[x2][y2] - s[x1][y2] - s[x2][y1] + s[x1][y1];
    }
};

// 座標圧縮: auto [idx, vals] = compress(a);
//   idx[i] = a[i] が何番目に小さいか (0-indexed), vals = ソート済みユニーク値
template<class T> pair<vec<int>, vec<T>> compress(const vec<T> &a) {
    vec<T> vals = a;
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    vec<int> idx(a.size());
    rep(i, sz(a)) idx[i] = lower_bound(all(vals), a[i]) - vals.begin();
    return {idx, vals};
}

// ランレングス圧縮: rle("aaabcc") → {{'a',3}, {'b',1}, {'c',2}}（vector にも使える）
template<class C> vec<pair<typename C::value_type, ll>> rle(const C &a) {
    vec<pair<typename C::value_type, ll>> res;
    for (auto &x : a) {
        if (res.empty() || res.back().fi != x) res.eb(x, 1);
        else ++res.back().se;
    }
    return res;
}

// ソート済み v で x 以上 / x より大 の最初の添字（v と x の型が違ってもOK）
//   x 未満の個数 = lb_idx(v, x),  [l, r) に入る個数 = lb_idx(v, r) - lb_idx(v, l)
template<class T, class U> ll lb_idx(const vec<T> &v, const U &x) { return lower_bound(all(v), (T)x) - v.begin(); }
template<class T, class U> ll ub_idx(const vec<T> &v, const U &x) { return upper_bound(all(v), (T)x) - v.begin(); }

// ===== [9] 二分探索（めぐる式） =====
// f(ok) = true, f(ng) = false となる ok, ng を渡すと、true になる境界の値を返す
//   例: x*x <= N となる最大の x → bin_search(0, 2e9, [&](ll x){ return x * x <= N; })
template<class F> ll bin_search(ll ok, ll ng, F f) {
    while (abs(ok - ng) > 1) {
        ll mid = ok + (ng - ok) / 2;
        (f(mid) ? ok : ng) = mid;
    }
    return ok;
}

// ===== [10] 組合せ（mod 付き） =====
// Comb cb(200000);            // mod は既定で 998244353。Comb cb(N, MOD) で 1e9+7
// cb.C(n, k) = nCk, cb.P(n, k) = nPk, cb.H(n, k) = nHk (重複組合せ)
struct Comb {
    ll mod;
    vec<ll> fact, ifact;
    Comb(int n, ll mod = MOD9) : mod(mod), fact(n + 1), ifact(n + 1) {
        fact[0] = 1;
        rep2(i, 1, n + 1) fact[i] = fact[i - 1] * i % mod;
        ifact[n] = modinv(fact[n], mod);
        repr(i, n) ifact[i] = ifact[i + 1] * (i + 1) % mod;
    }
    ll C(int n, int k) const {
        if (k < 0 || k > n || n < 0) return 0;
        return fact[n] * ifact[k] % mod * ifact[n - k] % mod;
    }
    ll P(int n, int k) const {
        if (k < 0 || k > n || n < 0) return 0;
        return fact[n] * ifact[n - k] % mod;
    }
    ll H(int n, int k) const { return (n == 0 && k == 0) ? 1 : C(n + k - 1, k); }
};

// ===== [11] Union-Find =====
// UnionFind uf(n); uf.unite(a, b); uf.same(a, b); uf.size(a); uf.groups()
struct UnionFind {
    vec<int> par;   // 根なら -(サイズ)、それ以外は親
    UnionFind(int n) : par(n, -1) {}
    int root(int x) { return par[x] < 0 ? x : par[x] = root(par[x]); }
    bool same(int a, int b) { return root(a) == root(b); }
    bool unite(int a, int b) {        // 新しく繋がったら true
        a = root(a); b = root(b);
        if (a == b) return false;
        if (par[a] > par[b]) swap(a, b);
        par[a] += par[b]; par[b] = a;
        return true;
    }
    int size(int x) { return -par[root(x)]; }
    int count() { int c = 0; for (int p : par) c += p < 0; return c; }   // 連結成分数
    vec2<int> groups() {
        int n = par.size();
        vec2<int> g(n);
        rep(i, n) g[root(i)].pb(i);
        g.erase(remove_if(all(g), [](const vec<int> &v){ return v.empty(); }), g.end());
        return g;
    }
};

// ===== [11.5] セグメント木 =====
// 一点更新・区間取得を O(log n) で行う。区間はすべて [l, r)（r は含まない）、0-indexed。
//   auto seg = seg_sum(a);         // a の区間和（a は vector、または要素数 n で全部 0）
//   auto seg = seg_min(n);         // 区間最小（初期値 INF）。seg_max は区間最大（初期値 -INF）
//   seg.set(i, x);                 // a[i] = x
//   seg.add(i, x);                 // a[i] += x
//   seg.get(i);                    // a[i]
//   seg.query(l, r);               // a[l] 〜 a[r-1] をまとめた値（和・最小・最大）
//   seg.query_all();               // 全体
// 自作の演算: SegTree seg(n, 演算, 単位元);
//   例) 区間 gcd:  SegTree seg(n, [](ll a, ll b){ return gcd(a, b); }, 0LL);
//   単位元 = 演算しても相手を変えない値（和なら 0、min なら INF、gcd なら 0）
template<class T, class F> struct SegTree {
    int n, size;
    F op;
    T e;
    vec<T> d;
    SegTree(int n_, F op_, T e_) : n(n_), size(1), op(op_), e(e_) {
        while (size < n) size <<= 1;
        d.assign(2 * size, e);
    }
    SegTree(const vec<T> &a, F op_, T e_) : SegTree((int)a.size(), op_, e_) {
        rep(i, n) d[size + i] = a[i];
        repr2(i, 1, size) d[i] = op(d[2 * i], d[2 * i + 1]);
    }
    void set(int i, T x) {
        i += size; d[i] = x;
        while (i >>= 1) d[i] = op(d[2 * i], d[2 * i + 1]);
    }
    void add(int i, T x) { set(i, get(i) + x); }
    T get(int i) const { return d[size + i]; }
    T query(int l, int r) const {
        T sl = e, sr = e;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) sl = op(sl, d[l++]);
            if (r & 1) sr = op(d[--r], sr);
        }
        return op(sl, sr);
    }
    T query_all() const { return d[1]; }
};
// よく使う3種類（引数は要素数 n か、初期値の vector）
auto seg_sum(int n) { return SegTree(n, [](ll a, ll b){ return a + b; }, 0LL); }
auto seg_min(int n) { return SegTree(n, [](ll a, ll b){ return min(a, b); }, INF); }
auto seg_max(int n) { return SegTree(n, [](ll a, ll b){ return max(a, b); }, -INF); }
template<class U> auto seg_sum(const vec<U> &a) { return SegTree(vec<ll>(all(a)), [](ll x, ll y){ return x + y; }, 0LL); }
template<class U> auto seg_min(const vec<U> &a) { return SegTree(vec<ll>(all(a)), [](ll x, ll y){ return min(x, y); }, INF); }
template<class U> auto seg_max(const vec<U> &a) { return SegTree(vec<ll>(all(a)), [](ll x, ll y){ return max(x, y); }, -INF); }

// ===== [12] graph =====
using Graph = vec2<int>;                    // 重みなし隣接リスト
using WGraph = vector<vector<pair<int,ll>>>; // 重み付き隣接リスト {to, cost}

// 読み込み: n頂点 m辺、1-indexed 入力を 0-indexed に変換
Graph read_graph(int n, int m, bool directed = false) {
    Graph g(n);
    rep(i, m) {
        int a, b; cin >> a >> b; --a; --b;
        g[a].pb(b);
        if (!directed) g[b].pb(a);
    }
    return g;
}

// 重み付き読み込み: 各行 a b c（1-indexed）→ g[a] に {b, c}
WGraph read_wgraph(int n, int m, bool directed = false) {
    WGraph g(n);
    rep(i, m) {
        int a, b; ll c; cin >> a >> b >> c; --a; --b;
        g[a].eb(b, c);
        if (!directed) g[b].eb(a, c);
    }
    return g;
}

// グリッドの範囲内か
inline bool in_grid(ll x, ll y, ll h, ll w) { return 0 <= x && x < h && 0 <= y && y < w; }

// BFS: s からの最短距離（到達不能は -1）
vec<ll> bfs(const Graph &g, int s) {
    vec<ll> dist(g.size(), -1);
    queue<int> q;
    dist[s] = 0; q.push(s);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int to : g[v]) {
            if (dist[to] != -1) continue;
            dist[to] = dist[v] + 1;
            q.push(to);
        }
    }
    return dist;
}

// DFS（非再帰・スタック溢れ対策）: s から到達可能な頂点に true
vec<bool> dfs(const Graph &g, int s) {
    vec<bool> seen(g.size(), false);
    stack<int> st;
    st.push(s);
    while (!st.empty()) {
        int v = st.top(); st.pop();
        if (seen[v]) continue;
        seen[v] = true;
        for (int to : g[v]) if (!seen[to]) st.push(to);
    }
    return seen;
}

// 再帰DFS: s から辿り、各頂点で「行きがけ」「帰りがけ」の処理を呼ぶ。戻り値は到達できた頂点に true
//   pre(v, p)  … v に入ったとき（p は親、s のときは -1）
//   post(v, p) … v の子を全部見終わったとき
//   例) 深さ:       vec<ll> dep(n); dfs_rec(g, 0, [&](int v, int p){ if (p != -1) dep[v] = dep[p] + 1; });
//   例) 部分木サイズ: vec<ll> sub(n, 1); dfs_rec(g, 0, DfsNop{}, [&](int v, int p){ if (p != -1) sub[p] += sub[v]; });
//   例) 到達判定だけ: auto seen = dfs_rec(g, s);
//   ※ 処理が要らない側には DfsNop{} を渡す。頂点数 2e5 程度までの再帰なら AtCoder では問題なし
// 自分で再帰を書くときの型（ラムダ再帰）:
//   vec<bool> seen(n);
//   auto dfs = [&](auto &&self, int v) -> void {
//       seen[v] = true;
//       for (int to : g[v]) if (!seen[to]) self(self, to);
//   };
//   dfs(dfs, 0);
struct DfsNop { void operator()(int, int) const {} };
template<class Pre = DfsNop, class Post = DfsNop>
vec<bool> dfs_rec(const Graph &g, int s, Pre pre = Pre(), Post post = Post()) {
    vec<bool> seen(g.size(), false);
    auto rec = [&](auto &&self, int v, int p) -> void {
        seen[v] = true;
        pre(v, p);
        for (int to : g[v]) if (!seen[to]) self(self, to, v);
        post(v, p);
    };
    rec(rec, s, -1);
    return seen;
}

// 連結成分: auto [k, comp] = connected_components(g);  k = 成分数, comp[v] = 成分番号
pair<int, vec<int>> connected_components(const Graph &g) {
    int n = g.size(), k = 0;
    vec<int> comp(n, -1);
    rep(s, n) {
        if (comp[s] != -1) continue;
        stack<int> st; st.push(s); comp[s] = k;
        while (!st.empty()) {
            int v = st.top(); st.pop();
            for (int to : g[v]) if (comp[to] == -1) { comp[to] = k; st.push(to); }
        }
        ++k;
    }
    return {k, comp};
}

// グリッドBFS: (sx, sy) からの最短距離（壁・到達不能は -1）
vec2<ll> grid_bfs(const vec<string> &grid, int sx, int sy, char wall = '#') {
    int h = grid.size(), w = grid[0].size();
    vec2<ll> dist(h, vec<ll>(w, -1));
    queue<pii> q;
    dist[sx][sy] = 0; q.push({sx, sy});
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        rep(d, 4) {
            int nx = x + dx[d], ny = y + dy[d];
            if (!in_grid(nx, ny, h, w)) continue;
            if (grid[nx][ny] == wall || dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
    return dist;
}

// Dijkstra: s からの最短距離（到達不能は INF）
vec<ll> dijkstra(const WGraph &g, int s) {
    vec<ll> dist(g.size(), INF);
    priority_queue<pll, vec<pll>, greater<pll>> pq;
    dist[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d > dist[v]) continue;
        for (auto [to, c] : g[v]) {
            if (chmin(dist[to], d + c)) pq.push({dist[to], to});
        }
    }
    return dist;
}

// ===== [12.5] 頂点番号が巨大なグラフ（map 版） =====
// 頂点番号が 1e9 や 1e18 まであって vector で持てないときに使う。
// 番号はそのまま使う（-1 しない）。辺に出てくる頂点だけがメモリを使う。
//   MGraph g = read_mgraph(m);                  // m 本の辺 "a b" を読む
//   auto dist = bfs_m(g, 1);                    // dist[v] = 1 からの距離（到達できた頂点だけ入る）
//   ll d = get_or(dist, t, -1LL);               // t に届かなければ -1
//   auto seen = dfs_m(g, 1);                    // 1 から行ける頂点の set
//   if (seen.count(t)) ...                      // t に行けるか
//   ll mx = *seen.rbegin();                     // 行ける頂点の最大番号
using MGraph = map<ll, vec<ll>>;

// 辺を追加
void add_edge(MGraph &g, ll a, ll b, bool directed = false) {
    g[a].pb(b);
    if (!directed) g[b].pb(a);
}
// m 本の辺を読み込み
MGraph read_mgraph(int m, bool directed = false) {
    MGraph g;
    rep(i, m) { ll a, b; cin >> a >> b; add_edge(g, a, b, directed); }
    return g;
}

// map から値を取り出す。キーが無ければ def を返す（map に要素は追加しない）
template<class K, class V> V get_or(const map<K, V> &m, const K &key, const V &def) {
    auto it = m.find(key);
    return it == m.end() ? def : it->second;
}

// BFS: s からの最短距離。届いた頂点だけが入る（届かない頂点はキー自体が無い）
map<ll, ll> bfs_m(const MGraph &g, ll s) {
    map<ll, ll> dist;
    queue<ll> q;
    dist[s] = 0; q.push(s);
    while (!q.empty()) {
        ll v = q.front(); q.pop();
        auto it = g.find(v);
        if (it == g.end()) continue;            // 辺が出ていない頂点
        for (ll to : it->second) {
            if (dist.count(to)) continue;
            dist[to] = dist[v] + 1;
            q.push(to);
        }
    }
    return dist;
}

// DFS（非再帰）: s から到達できる頂点の集合（s 自身も含む、昇順）
set<ll> dfs_m(const MGraph &g, ll s) {
    set<ll> seen;
    stack<ll> st;
    st.push(s);
    while (!st.empty()) {
        ll v = st.top(); st.pop();
        if (seen.count(v)) continue;
        seen.insert(v);
        auto it = g.find(v);
        if (it == g.end()) continue;
        for (ll to : it->second) if (!seen.count(to)) st.push(to);
    }
    return seen;
}

// ===== [13] debug =====
// dbg(a, b, v); → [line 42] a, b, v = 3 5 1 2 3   （複数まとめてOK）
#ifdef LOCAL
template<class... Ts> void dbg_out(const Ts&... xs) { ((cerr << ' ' << xs), ...); cerr << endl; }
#define dbg(...) (cerr << "[line " << __LINE__ << "] " << #__VA_ARGS__ << " =", dbg_out(__VA_ARGS__))
#else
#define dbg(...)
#endif

// ===== main =====
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    return 0;
}