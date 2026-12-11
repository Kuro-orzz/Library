#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../BigInt_full.h"

using B  = BigInt<>;      // D = 9
using B4 = BigInt<4>;     // cung logic, khac limb -> doi chieu cheo
using B1 = BigInt<1>;

string i128str(__int128 v) {
    if (v == 0) return "0";
    bool neg = v < 0; if (neg) v = -v;
    string s;
    while (v) { s += char('0' + int(v % 10)); v /= 10; }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

// so sanh hai so nguyen dang chuoi, doc lap hoan toan voi BigInt
int refCmp(string x, string y) {
    int sx = 1, sy = 1;
    if (x[0] == '-') { sx = -1; x = x.substr(1); }
    if (y[0] == '-') { sy = -1; y = y.substr(1); }
    x.erase(0, min(x.find_first_not_of('0'), x.size() - 1));
    y.erase(0, min(y.find_first_not_of('0'), y.size() - 1));
    if (x == "0") sx = 0;
    if (y == "0") sy = 0;
    if (sx != sy) return sx < sy ? -1 : 1;
    int c = x.size() != y.size() ? (x.size() < y.size() ? -1 : 1)
                                 : (x == y ? 0 : (x < y ? -1 : 1));
    return sx >= 0 ? c : -c;
}

string rndDigits(int n, mt19937 &g, bool neg = false) {
    string s;
    if (neg) s += '-';
    s += char('1' + g() % 9);
    for (int i = 1; i < n; i++) s += char('0' + g() % 10);
    return s;
}

// ---------- luy thua modulo bang __int128, doc lap voi BigInt (dung cho muc 13, 14) ----------
ll mulmod(ll a, ll b, ll m) { return (ll)((__int128)a * b % m); }
ll powmod(ll x, ll e, ll m) {
    ll r = 1 % m;
    for (x %= m; e; e >>= 1, x = mulmod(x, x, m)) if (e & 1) r = mulmod(r, x, m);
    return r;
}
ll strMod(const string &s, ll m) {                  // s >= 0 dang xau thap phan
    ll r = 0;
    for (char c : s) r = (ll)(((__int128)r * 10 + (c - '0')) % m);
    return r;
}
// x^e mod m voi e la xau thap phan: x^(10q + d) = (x^q)^10 * x^d
ll refPow(ll x, const string &e, ll m) {
    ll r = 1 % m;
    for (char c : e) r = mulmod(powmod(r, 10, m), powmod(x, c - '0', m), m);
    return r;
}

void solve() {
    mt19937 g(20260726);

    // ---------- 1. khoi tao va in ra ----------
    assert(B().toString() == "0");
    assert(B(0).toString() == "0");
    assert(B("0").toString() == "0");
    assert(B("-0").toString() == "0");
    assert(B("0000123").toString() == "123");
    assert(B("-0000123").toString() == "-123");
    assert(B(LLONG_MAX).toString() == "9223372036854775807");
    assert(B(LLONG_MIN + 1).toString() == "-9223372036854775807");

    for (int t = 0; t < 300; t++) {
        string s = rndDigits(1 + g() % 60, g, g() & 1);
        assert(B(s).toString() == s);
        assert(B4(s).toString() == s);
        assert(B1(s).toString() == s);
    }

    // ---------- 2. so 0 chi co MOT bieu dien ----------
    vector<B> zeros = {B(), B(0), B("0"), B("-0"), B(5) - B(5), B(0) * B(-7)};
    { B t(-10); t %= 5LL; zeros.push_back(t); }
    { B t(-10); t /= 3LL; t /= 4LL; zeros.push_back(t); }
    for (const B &z : zeros) {
        assert(z.isZero() && z.sign == 1 && z.toString() == "0");
        for (const B &w : zeros)
            assert(z == w && !(z < w) && !(z > w) && z <= w && z >= w);
    }

    // ---------- 3. so hoc doi chieu long long ----------
    vector<ll> smalls;
    for (ll x = -40; x <= 40; x++) smalls.push_back(x);
    for (ll x : {999999998LL, 999999999LL, 1000000000LL, 1000000001LL,
                 -1000000000LL, 123456789012345LL, -987654321098765LL}) smalls.push_back(x);
    for (ll a : smalls) for (ll b : smalls) {
        B A(a), B_(b);
        assert((A + B_) == B(a + b));
        assert((A - B_) == B(a - b));
        assert((A * B_).toString() == i128str((__int128)a * b));
        assert((A < B_) == (a < b) && (A > B_) == (a > b) && (A == B_) == (a == b));
        assert((A <= B_) == (a <= b) && (A >= B_) == (a >= b) && (A != B_) == (a != b));
        assert((A < b) == (a < b) && (A == b) == (a == b) && (A >= b) == (a >= b));
        if (b != 0) {
            assert((A / B_) == B(a / b));           // chat ve 0, giong C++
            assert((A % B_) == B(a % b));
            assert(A / B_ * B_ + A % B_ == A);      // bat bien
        }
        if (b != 0 && llabs(b) <= 1000000000LL) {
            B q = A, r = A;
            q /= b; r %= b;
            assert(q == B(a / b) && r == B(a % b));
        }
    }

    // ---------- 3b. so sanh ky: nhieu limb, co limb bang 0 ----------
    {
        vector<string> v = {"0", "-0", "1", "-1", "999999999", "-999999999",
            "1000000000", "-1000000000", "1000000005", "-1000000005",
            "1000000000000000000", "-1000000000000000000",
            "1000000000000000001", "-1000000000000000001",
            "2000000000", "-2000000000", "999999999999999999", "-999999999999999999",
            "1000000000000000000000000000", "-1000000000000000000000000000",
            "1000000000000000000000000001", "-1000000000000000000000000001"};
        for (int t = 0; t < 200; t++) {
            string s;
            int limbs = 1 + g() % 4;
            for (int i = 0; i < limbs; i++) {
                int d = (g() % 3 == 0) ? 0 : (int)(g() % 1000000000);
                string p = to_string(d);
                s += string(9 - p.size(), '0') + p;
            }
            s.erase(0, min(s.find_first_not_of('0'), s.size() - 1));
            v.push_back(s);
            v.push_back("-" + s);
        }
        for (const string &x : v) for (const string &y : v) {
            int c = refCmp(x, y);
            B a(x), b(y);
            assert((a < b) == (c < 0));
            assert((a > b) == (c > 0));
            assert((a == b) == (c == 0));
            assert((a <= b) == (c <= 0));
            assert((a >= b) == (c >= 0));
            assert((a != b) == (c != 0));
        }
    }

    // ---------- 4. don nguyen, tang giam ----------
    for (ll x : {-7LL, -1LL, 0LL, 1LL, 9LL}) {
        B a(x);
        assert((-a) == B(-x) && (+a) == B(x) && (-(-a)) == a);
        B b = a; assert((++b) == B(x + 1) && b == B(x + 1));
        B c = a; assert((c++) == B(x) && c == B(x + 1));
        B d = a; assert((--d) == B(x - 1));
        B e = a; assert((e--) == B(x) && e == B(x - 1));
    }
    assert((-B(0)).sign == 1 && (-B(0)).toString() == "0");

    // ---------- 5. int op BigInt (friend) ----------
    assert((100LL + B(23)) == B(123));
    assert((100LL - B(23)) == B(77));
    assert((100LL * B(23)) == B(2300));
    assert((100LL / B(23)) == B(4));
    assert((100LL % B(23)) == B(8));

    // ---------- 6. so lon: doi chieu cheo D=9 / D=4 / D=1 ----------
    for (int t = 0; t < 40; t++) {
        int la = 50 + g() % 700, lb = 50 + g() % 700;   // vuot nguong karatsuba
        string sa = rndDigits(la, g, g() & 1), sb = rndDigits(lb, g, false);
        B a(sa), b(sb);
        B4 a4(sa), b4(sb);
        B1 a1(sa), b1(sb);
        assert((a + b).toString() == (a4 + b4).toString());
        assert((a - b).toString() == (a4 - b4).toString());
        assert((a * b).toString() == (a4 * b4).toString());
        assert((a / b).toString() == (a4 / b4).toString());
        assert((a % b).toString() == (a4 % b4).toString());
        assert((a * b).toString() == (a1 * b1).toString());
        assert(a / b * b + a % b == a);
    }

    // ---------- 7. dong nhat thuc so lon ----------
    for (int k : {1, 5, 20, 100, 400}) {
        B p = pow(B(10), B(k));
        assert(p.toString() == "1" + string(k, '0'));
        assert((p - 1) * (p + 1) == pow(B(10), B(2 * k)) - 1);
        B a = p - 1, b = p + 7;
        assert((a + b) * (a + b) == a * a + 2 * (a * b) + b * b);
        assert((a - b) * (a + b) == a * a - b * b);
    }
    B f1(1); for (int i = 1; i <= 100; i++) f1 *= i;
    B f2(1); for (int i = 100; i >= 1; i--) f2 = f2 * i;
    assert(f1 == f2);
    assert(f1.toString().size() == 158);        // 100! co 158 chu so
    assert(f1 % 101 == B(100));                 // wilson: 100! = -1 (mod 101)

    // ---------- 8. sqrt ----------
    for (ll x = 0; x <= 400; x++) {
        assert(sqrt(B(x * x)) == B(x));
        if (x) assert(sqrt(B(x * x + x)) == B(x));
        if (x) assert(sqrt(B(x * x - 1)) == B(x - 1));
    }
    for (int t = 0; t < 30; t++) {
        B a(rndDigits(1 + g() % 60, g)), r = sqrt(a);
        assert(r * r <= a && (r + 1) * (r + 1) > a);
    }

    // ---------- 9. pow ----------
    for (ll a = 2; a <= 12; a++) for (ll e = 0; e <= 15; e++) {
        ll p = 1; for (ll i = 0; i < e; i++) p *= a;
        assert(pow(B(a), B(e)) == B(p));
        assert(pow(B(a), B(e), 1000000007LL) == B(p % 1000000007));
    }
    assert(pow(B(7), B(0)) == B(1));
    assert(pow(B(0), B(5)) == B(0));
    for (ll a : {2LL, 3LL, 123456LL})           // fermat
        assert(pow(B(a), B(1000000006LL), 1000000007LL) == B(1));

    // ---------- 10. gcd / lcm ----------
    for (ll a = -30; a <= 30; a++) for (ll b = -30; b <= 30; b++) {
        B G = __gcd(B(a), B(b));
        assert(G == B(__gcd(llabs(a), llabs(b))) && G >= B(0));
        B L = __lcm(B(a), B(b));
        if (a == 0 || b == 0) assert(L == B(0));
        else assert(L == B(llabs(a) / __gcd(llabs(a), llabs(b)) * llabs(b)));
    }
    {
        B gg = pow(B(10), B(30)) + 7;
        assert(__gcd(B(999983) * gg, B(1000003) * gg) == gg);
    }

    // ---------- 11. abs / isZero / size ----------
    assert(B(-123).abs() == B(123) && B(0).abs().sign == 1);
    assert(B(0).isZero() && !B(1).isZero());
    assert(B(0).size() == 0 && B("999999999").size() == 1 && B("1000000000").size() == 2);

    // ---------- 12. stream khong bi ban ----------
    { ostringstream os; os << B("1000000000000000000") << setw(5) << 42;
      assert(os.str() == "1000000000000000000   42"); }
    { istringstream is("-123456789012345678901234567890"); B a; is >> a;
      assert(a.toString() == "-123456789012345678901234567890"); }

    // ---------- 13. pow(a, b, ll mod): mod hop so, co so khong nguyen to cung nhau voi mod ----------
    // b < 64: tinh truc tiep; b >= 64: rut gon so mu theo phi(mod) (dinh ly Euler mo rong)
    // co so am; mod > 3e9 (x * x phai nhan bang __int128)
    for (ll m : {1LL, 2LL, 12LL, 1000000LL, 1LL << 31, 998244353LL * 3, 1000000007LL, 10000000019LL, 1LL << 40}) {
        for (ll a : {0LL, 1LL, 2LL, 6LL, 10LL, 12LL, 999983LL, 123456789012LL, -1LL, -7LL, -12LL, -999983LL}) {
            vector<string> exps = {"0", "1", "2", "3", "30", "31", "32", "33", "63", "64", "65", "100"};
            for (int t = 0; t < 4; t++) exps.push_back(rndDigits(1 + g() % 40, g));
            for (const string &e : exps)
                assert(pow(B(a), B(e), m) == B(refPow((a % m + m) % m, e, m)));
        }
    }
    // D = 1 (BASE = 10 < 64) va D = 4: nguong so mu phai tinh theo gia tri b, khong theo so limb
    for (ll m : {1LL << 31, 12LL, 1000000LL}) {
        for (ll a : {2LL, 6LL, -10LL}) {
            for (int e = 0; e <= 100; e++) {
                ll want = refPow((a % m + m) % m, to_string(e), m);
                assert(pow(B1(a), B1(e), m) == B1(want) && pow(B4(a), B4(e), m) == B4(want));
            }
        }
    }
    assert(pow(B1(2), B1(10), 1LL << 31) == B1(1024));
    assert(pow(B(3), B(100), 10000000019LL) == B(4637437921LL));

    // ---------- 14. pow(a, b, BigInt mod) ----------
    // 14a. mod vua long long: doi chieu __int128
    for (ll m : {1LL, 7LL, 1000000007LL, 998244353LL * 3, 999999999999999989LL, 1000000000000000003LL, 4000000000000000000LL}) {
        for (int t = 0; t < 10; t++) {
            string a = rndDigits(1 + g() % 30, g), e = t < 3 ? to_string(t) : rndDigits(1 + g() % 25, g);
            bool neg = t % 2;                                               // co so am
            ll am = strMod(a, m);
            if (neg) am = (m - am) % m;
            B A = neg ? -B(a) : B(a);
            B r = pow(A, B(e), B(m));
            assert(r == B(refPow(am, e, m)) && r >= 0 && r < B(m));
            if (m <= 1000000000000LL) assert(r == pow(A, B(e), m));         // khop ban ll mod (phi(mod) can O(sqrt(mod)))
        }
    }
    // 14b. mod lon: P = 2^127 - 1 la so nguyen to => a^(P-1) = 1, a^P = a (mod P)
    {
        B P = pow(B(2), B(127)) - 1;
        assert(P.toString() == "170141183460469231731687303715884105727");
        for (int t = 0; t < 4; t++) {
            B a(rndDigits(1 + g() % 35, g));
            assert(pow(a, P - 1, P) == 1 && pow(a, P, P) == a);
        }
        // a^(e1 + e2) = a^e1 * a^e2 (mod M) voi M bat ky
        for (int t = 0; t < 4; t++) {
            B M(rndDigits(20 + g() % 50, g)), a(rndDigits(1 + g() % 80, g));
            B e1(rndDigits(1 + g() % 30, g)), e2(rndDigits(1 + g() % 30, g));
            assert(pow(a, e1 + e2, M) == pow(a, e1, M) * pow(a, e2, M) % M);
            assert(pow(a, B(0), M) == 1 && pow(a, B(1), M) == a % M);
        }
    }
    // 14c. co so am, so mu chan va le: ket qua nam trong [0, mod)
    for (ll m : {1000000007LL, 998244353LL * 3}) {
        for (ll a : {-2LL, -12LL, -999983LL}) {
            for (const string &e : {string("0"), string("1"), string("2"), string("3"), string("64"), string("65"),
                                    string("100000000000000000000"), string("100000000000000000001")}) {
                ll want = refPow((a % m + m) % m, e, m);
                assert(pow(B(a), B(e), m) == B(want) && pow(B(a), B(e), B(m)) == B(want));
            }
        }
    }

    // ---------- 15. sqrt: so lon (nhieu limb) va D = 4, D = 1 ----------
    auto checkSqrt = [](auto a) {                   // r = floor(sqrt(a)) <=> r^2 <= a < (r + 1)^2
        auto r = sqrt(a);
        assert(r >= 0 && r * r <= a && (r + 1) * (r + 1) > a);
    };
    for (int t = 0; t < 30; t++) {
        string s = rndDigits(1 + g() % 400, g);
        checkSqrt(B(s));
        checkSqrt(B4(s.substr(0, 1 + g() % 200)));
        checkSqrt(B1(s.substr(0, 1 + g() % 80)));
        B x(rndDigits(1 + g() % 200, g));
        assert(sqrt(x * x) == x && sqrt(x * x - 1) == x - 1 && sqrt(x * x + 2 * x) == x);
        B4 x4(rndDigits(1 + g() % 100, g));
        assert(sqrt(x4 * x4) == x4 && sqrt(x4 * x4 - 1) == x4 - 1);
        B1 x1(rndDigits(1 + g() % 40, g));
        assert(sqrt(x1 * x1) == x1 && sqrt(x1 * x1 - 1) == x1 - 1);
    }
    for (int k : {1, 8, 9, 10, 18, 50, 100}) {      // 10^(2k) va 10^(2k) - 1
        B p = pow(B(10), B(k)), p2 = p * p;
        assert(sqrt(p2) == p && sqrt(p2 - 1) == p - 1);
        assert(sqrt(B4(p2.toString())) == B4(p.toString()) && sqrt(B1(p2.toString())) == B1(p.toString()));
    }
    // so bat dau bang nhieu chu so 9: double lam tron len => firstDigit = BASE (chia cho 0),
    // uoc luong chu so co the thap hon chu so dung
    assert(sqrt(B("999999999999999999")) == B(999999999));
    assert(sqrt(B("9999999999999999800000000000000001")) == B("99999999999999999"));
    for (int k = 1; k <= 40; k++) {
        for (int dx = 1; dx <= 3; dx++) {
            B x = pow(B(10), B(k)) - dx;
            assert(sqrt(x * x) == x && sqrt(x * x - 1) == x - 1 && sqrt(x * x + 2 * x) == x);
        }
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}