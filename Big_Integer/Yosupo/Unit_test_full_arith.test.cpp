#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../BigInt_full.h"

// Kiểm tra + - * / %, phép tính với int64, ++ / --, so sánh với số nguyên, phép gán của BigInt_full.h
// bằng số học trên xâu (độc lập với BigInt), cho D = 9, 4, 1
// (Unit_test_math.test.cpp kiểm tra các hàm toán: pow, sqrt, gcd, ...)

// ---------- Số học trên xâu thập phân, độc lập với BigInt, dùng để đối chiếu ----------
// Xâu có dạng "123", "-45", "0" (không có số 0 thừa ở đầu)
int cmpAbs(const string &a, const string &b) {          // a, b không dấu
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    return a < b ? -1 : (a > b ? 1 : 0);
}

string addAbs(const string &a, const string &b) {
    string r;
    int c = 0;
    for (int i = (int)a.size() - 1, j = (int)b.size() - 1; i >= 0 || j >= 0 || c; i--, j--) {
        int s = c + (i >= 0 ? a[i] - '0' : 0) + (j >= 0 ? b[j] - '0' : 0);
        r += char('0' + s % 10);
        c = s / 10;
    }
    reverse(all(r));
    return r;
}

string subAbs(const string &a, const string &b) {       // a >= b
    string r;
    int c = 0;
    for (int i = (int)a.size() - 1, j = (int)b.size() - 1; i >= 0; i--, j--) {
        int s = (a[i] - '0') - c - (j >= 0 ? b[j] - '0' : 0);
        c = s < 0;
        r += char('0' + (s + 10) % 10);
    }
    while (r.size() > 1 && r.back() == '0') r.pop_back();
    reverse(all(r));
    return r;
}

string mulAbs(const string &a, const string &b) {
    vector<ll> c(a.size() + b.size(), 0);
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = 0; j < (int)b.size(); j++) c[i + j + 1] += (a[i] - '0') * (b[j] - '0');
    for (int k = (int)c.size() - 1; k > 0; k--) c[k - 1] += c[k] / 10, c[k] %= 10;
    string r;
    for (ll x : c) if (!r.empty() || x) r += char('0' + x);
    return r.empty() ? "0" : r;
}

pair<bool, string> splitSign(const string &x) {
    return x[0] == '-' ? make_pair(true, x.substr(1)) : make_pair(false, x);
}
string withSign(bool neg, const string &m) { return (neg && m != "0" ? "-" : "") + m; }

string refNeg(const string &x) { return x == "0" ? x : (x[0] == '-' ? x.substr(1) : "-" + x); }
string refAdd(const string &x, const string &y) {
    auto [nx, a] = splitSign(x);
    auto [ny, b] = splitSign(y);
    if (nx == ny) return withSign(nx, addAbs(a, b));
    int c = cmpAbs(a, b);
    if (c == 0) return "0";
    return c > 0 ? withSign(nx, subAbs(a, b)) : withSign(ny, subAbs(b, a));
}
string refSub(const string &x, const string &y) { return refAdd(x, refNeg(y)); }
string refMul(const string &x, const string &y) {
    auto [nx, a] = splitSign(x);
    auto [ny, b] = splitSign(y);
    return withSign(nx != ny, mulAbs(a, b));
}

string rndNum(int len, mt19937 &g, bool canNeg = true) {   // len chữ số, không có số 0 thừa
    string s(1, char('1' + g() % 9));
    for (int i = 1; i < len; i++) s += char('0' + g() % 10);
    return canNeg && g() % 2 ? "-" + s : s;
}

// Số có dạng đặc biệt theo limb: 10^k, 10^k - 1, limb đầu nhỏ / lớn, nhiều limb bằng 0
string specialNum(int D, mt19937 &g) {
    int k = 1 + g() % (6 * D);
    string s;
    switch (g() % 5) {
        case 0: s = "1" + string(k, '0'); break;
        case 1: s = string(k, '9'); break;
        case 2: s = "1" + string(D * (1 + g() % 5), '0') + rndNum(D, g, false); break;
        case 3: s = string(D, '9') + string(D * (1 + g() % 5), '0'); break;
        default: s = rndNum(k, g, false);
    }
    s.erase(0, min(s.find_first_not_of('0'), s.size() - 1));
    return g() % 2 ? withSign(true, s) : s;
}

// q, r là kết quả chia a cho b (chặt về 0, giống C++) <=> a = q*b + r, |r| < |b|, r = 0 hoặc r cùng dấu a
bool isDivMod(const string &a, const string &b, const string &q, const string &r) {
    if (refAdd(refMul(q, b), r) != a) return false;
    if (cmpAbs(splitSign(r).se, splitSign(b).se) >= 0) return false;
    return r == "0" || splitSign(r).fi == splitSign(a).fi;
}

int refCmp(const string &x, const string &y) {          // so sánh 2 số có dấu
    auto [nx, a] = splitSign(x);
    auto [ny, b] = splitSign(y);
    if (nx != ny) return nx ? -1 : 1;
    int c = cmpAbs(a, b);
    return nx ? -c : c;
}

ll rndLL(mt19937 &g) {                                  // int64 ngẫu nhiên đủ mọi độ lớn, thỉnh thoảng là LLONG_MIN / LLONG_MAX
    if (g() % 20 == 0) return g() % 2 ? LLONG_MIN : LLONG_MAX;
    return (ll)(((uint64_t)g() << 32) | g()) >> (g() % 63);
}

template <int D>
void checkAll(mt19937 &g, int iters, int maxLimbs) {
    using B = BigInt<D>;
    const int BASE = B::BASE;
    const ll SAFE = LLONG_MAX / BASE;       // |t| > SAFE thì rem * BASE tràn int64 (lỗi cũ của /= và %= với int64)

    // ---------- 1. Hai số BigInt ngẫu nhiên, độ dài quanh ngưỡng karatsuba (32 limb) ----------
    vector<int> limbs = {1, 2, 5, 31, 32, 33, 64, 65, maxLimbs};
    for (int it = 0; it < iters; it++) {
        int la = limbs[g() % limbs.size()] * D - (int)(g() % D), lb = limbs[g() % limbs.size()] * D - (int)(g() % D);
        string x = g() % 4 ? rndNum(la, g) : specialNum(D, g);
        string y = g() % 4 ? rndNum(lb, g) : specialNum(D, g);
        B a(x), b(y);
        assert((a + b).toString() == refAdd(x, y));
        assert((a - b).toString() == refSub(x, y));
        assert((a * b).toString() == refMul(x, y));
        assert(isDivMod(x, y, (a / b).toString(), (a % b).toString()));
        assert(isDivMod(y, x, (b / a).toString(), (b % a).toString()));
    }

    // ---------- 2. Dựng sẵn a = q*b + r rồi kiểm tra a / b == q, a % b == r ----------
    // b có limb đầu nhỏ (1) / lớn (BASE - 1) để thử bước chuẩn hoá norm, r = |b| - 1 là dư lớn nhất
    for (int it = 0; it < iters; it++) {
        string b = g() % 2 ? specialNum(D, g) : rndNum(1 + g() % (maxLimbs * D), g);
        string q = g() % 5 ? rndNum(1 + g() % (maxLimbs * D), g) : "0";
        string bAbs = splitSign(b).se, rAbs;
        switch (g() % 4) {
            case 0: rAbs = "0"; break;
            case 1: rAbs = subAbs(bAbs, "1"); break;
            default: rAbs = rndNum(1 + g() % bAbs.size(), g, false); if (cmpAbs(rAbs, bAbs) >= 0) rAbs = subAbs(bAbs, "1");
        }
        string qb = refMul(q, b);
        bool neg = qb != "0" ? splitSign(qb).fi : g() % 2;
        string r = withSign(neg, rAbs), a = refAdd(qb, r);
        assert((B(a) / B(b)).toString() == q);
        assert((B(a) % B(b)).toString() == r);
    }

    // ---------- 3. BigInt với int64 ----------
    for (int it = 0; it < iters; it++) {
        string x = g() % 4 ? rndNum(1 + g() % (maxLimbs * D), g) : specialNum(D, g);
        ll t = rndLL(g);
        string ts = to_string(t);
        B a(x);
        assert((a + t).toString() == refAdd(x, ts) && (t + a).toString() == refAdd(ts, x));
        assert((a - t).toString() == refSub(x, ts) && (t - a).toString() == refSub(ts, x));
        assert((a * t).toString() == refMul(x, ts) && (t * a).toString() == refMul(ts, x));
        ll d = t != 0 ? t : 1 + g() % 9;               // mọi int64 khác 0, kể cả |d| > SAFE và LLONG_MIN
        assert(isDivMod(x, to_string(d), (a / d).toString(), (a % d).toString()));
        assert((a / d).toString() == (a / B(d)).toString() && (a % d).toString() == (a % B(d)).toString());
        B c = a; c /= d; assert(c == a / d);
        c = a; c %= d; assert(c == a % d);
    }
    for (ll d : {1LL, -1LL, 2LL, -2LL, (ll)BASE - 1, (ll)BASE, (ll)BASE + 1, -(ll)BASE, SAFE, -SAFE,
                 SAFE + 1, -(SAFE + 1), LLONG_MAX, LLONG_MIN + 1, LLONG_MIN}) {
        string x = rndNum(maxLimbs * D, g);
        B a(x);
        assert(isDivMod(x, to_string(d), (a / d).toString(), (a % d).toString()));
    }

    // ---------- 4. Toán tử gán dùng chính nó: a += a, a -= a, ... ----------
    for (int it = 0; it < 20; it++) {
        string x = rndNum(1 + g() % (maxLimbs * D), g);
        B a(x);
        a += a; assert(a.toString() == refAdd(x, x));
        a = B(x); a -= a; assert(a.toString() == "0" && a.sign == 1);
        a = B(x); a *= a; assert(a.toString() == refMul(x, x));
        a = B(x); a /= a; assert(a.toString() == "1");
        a = B(x); a %= a; assert(a.toString() == "0" && a.sign == 1);
    }

    // ---------- 5. Đồng nhất thức với số rất lớn (karatsuba đệ quy nhiều tầng) ----------
    for (int it = 0; it < 2; it++) {
        B a(rndNum(10 * maxLimbs * D, g)), b(rndNum(8 * maxLimbs * D, g)), c(rndNum(3 * maxLimbs * D, g));
        assert((a + b) * (a - b) == a * a - b * b);
        assert((a * b) * c == a * (b * c));
        assert(a * (b + c) == a * b + a * c);
        assert((a * b) / b == a && (a * b) % b == 0);
        B n = a * b + c, q = n / b, r = n % b;          // chặt về 0: r = 0 hoặc r cùng dấu n
        assert(q * b + r == n && r.abs() < b.abs() && (r == 0 || r.sign == n.sign));
    }

    // ---------- 6. ++ / -- qua ranh giới limb: BASE - 1 -> BASE, -BASE -> -(BASE - 1), 0 <-> +-1 ----------
    string Bs = to_string(BASE), B2 = refMul(Bs, Bs);
    vector<string> edges = {"0", "1", "-1", to_string(BASE - 1), Bs, "-" + to_string(BASE - 1), "-" + Bs,
                            refSub(B2, "1"), B2, "-" + B2, refAdd("-" + B2, "1")};
    for (const string &x : edges) {
        string up = refAdd(x, "1"), down = refSub(x, "1");
        B a(x);
        B b = a; assert((++b).toString() == up && b.toString() == up);
        B c = a; assert((c++).toString() == x && c.toString() == up);
        B d = a; assert((--d).toString() == down && d.toString() == down);
        B e = a; assert((e--).toString() == x && e.toString() == down);
        assert((-a).toString() == refNeg(x) && (+a).toString() == x);
    }

    // ---------- 7. So sánh BigInt với số nguyên: đủ 6 phép < <= > >= == != ----------
    for (int it = 0; it < 3 * iters; it++) {
        ll t = g() % 5 ? rndLL(g) : 0;
        string x;
        switch (g() % 4) {
            case 0: x = to_string(t); break;                                // bằng nhau
            case 1: x = to_string(rndLL(g)); break;                         // cùng cỡ long long
            case 2: x = refAdd(to_string(t), g() % 2 ? "1" : "-1"); break;  // lệch 1
            default: x = rndNum(1 + g() % (maxLimbs * D), g);               // lớn hơn long long
        }
        int c = refCmp(x, to_string(t));
        B a(x);
        assert((a < t) == (c < 0) && (a <= t) == (c <= 0) && (a > t) == (c > 0));
        assert((a >= t) == (c >= 0) && (a == t) == (c == 0) && (a != t) == (c != 0));
    }

    // ---------- 8. Gán lại cho biến đang có giá trị, đọc xâu rỗng ----------
    {
        B a(rndNum(maxLimbs * D, g));
        a = int64_t(5);
        assert(a.toString() == "5" && a.size() == 1 && a.sign == 1);
        a = int64_t(-123456789012345LL);
        assert(a.toString() == "-123456789012345" && a.sign == -1);
        a = int64_t(0);
        assert(a.isZero() && a.sign == 1);
        a = int64_t(LLONG_MIN);
        assert(a.toString() == "-9223372036854775808" && a.sign == -1);
        a = B("-" + string(5 * D, '9'));
        a = int64_t(1);
        assert(a.toString() == "1" && a.sign == 1);
        string s = rndNum(maxLimbs * D, g);
        a = s;
        assert(a.toString() == s);
        a = "-000";
        assert(a.isZero() && a.sign == 1);
        a = "-000123";
        assert(a.toString() == "-123");
        assert(B("").isZero() && B("").sign == 1 && B("-").isZero() && B("-").sign == 1);
        istringstream is("0 -0 00012 -00012");
        B p, q, r, t;
        is >> p >> q >> r >> t;
        assert(p.toString() == "0" && q.toString() == "0" && r.toString() == "12" && t.toString() == "-12");
    }
}

void solve() {
    mt19937 g(20261211);

    // Bộ đối chiếu đúng với __int128
    for (int it = 0; it < 2000; it++) {
        ll a = (ll)(((uint64_t)g() << 32) | g()) >> (g() % 63), b = (ll)(((uint64_t)g() << 32) | g()) >> (g() % 63);
        auto str = [](__int128 v) {
            if (v == 0) return string("0");
            bool neg = v < 0;
            string s;
            for (; v; v /= 10) s += char('0' + int(neg ? -(v % 10) : v % 10));
            if (neg) s += '-';
            reverse(all(s));
            return s;
        };
        assert(refAdd(str(a), str(b)) == str((__int128)a + b));
        assert(refSub(str(a), str(b)) == str((__int128)a - b));
        assert(refMul(str(a), str(b)) == str((__int128)a * b));
        if (b != 0 && !(a == LLONG_MIN && b == -1)) assert(isDivMod(str(a), str(b), str(a / b), str(a % b)));
    }

    checkAll<9>(g, 150, 40);
    checkAll<4>(g, 150, 60);
    checkAll<1>(g, 100, 70);

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}
