#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../BigInt.h"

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

string S(const BigInt &x) { ostringstream os; os << x; return os.str(); }

string i128(__int128 v) {
    if (v == 0) return "0";
    bool neg = v < 0;
    string s;
    for (; v; v /= 10) s += char('0' + int(neg ? -(v % 10) : v % 10));
    if (neg) s += '-';
    reverse(all(s));
    return s;
}

void solve() {
    mt19937 g(20261211);

    // ---------- 1. Kiểm tra lại bộ đối chiếu với __int128 ----------
    for (int it = 0; it < 2000; it++) {
        ll a = (ll)(g() % 2000000001) - 1000000000, b = (ll)((uint64_t)g() << 20 ^ g()) * (g() % 2 ? 1 : -1);
        assert(refAdd(i128(a), i128(b)) == i128((__int128)a + b));
        assert(refSub(i128(a), i128(b)) == i128((__int128)a - b));
        assert(refMul(i128(a), i128(b)) == i128((__int128)a * b));
    }

    // ---------- 2. Khởi tạo và in ra ----------
    assert(S(BigInt()) == "0");
    assert(S(BigInt(0)) == "0");
    assert(S(BigInt("0")) == "0");
    assert(S(BigInt("-0")) == "0");
    assert(S(BigInt("000")) == "0");
    assert(S(BigInt("0000123")) == "123");
    assert(S(BigInt("-0000123")) == "-123");
    assert(S(BigInt(LLONG_MAX)) == "9223372036854775807");
    assert(S(BigInt(LLONG_MIN + 1)) == "-9223372036854775807");
    assert(S(BigInt(LLONG_MIN)) == "-9223372036854775808");     // -LLONG_MIN không vừa int64
    for (int it = 0; it < 500; it++) {
        string s = rndNum(1 + g() % 80, g);
        assert(S(BigInt(s)) == s);
        ll v = (ll)(((uint64_t)g() << 32) | g());
        assert(S(BigInt(v)) == to_string(v));
    }
    {
        BigInt x("12345");
        assert(x.size() == 5 && x.getDigit(0) == 5 && x.getDigit(4) == 1);
        assert(BigInt(0).size() == 0 && BigInt(0).isZero() && !x.isZero());
    }

    // ---------- 3. Số 0 chỉ có MỘT biểu diễn: không có digit, neg = false ----------
    {
        BigInt a("-98765432109876543210123456789012345678901234567890");
        vector<BigInt> zeros = {BigInt(), BigInt(0), BigInt("-0"), BigInt("-000"), a - a, -BigInt(0),
                                a * BigInt(0), BigInt(0) * a, (-a) * BigInt("-0"), a + (-a)};
        for (const BigInt &z : zeros) assert(z.isZero() && !z.neg && S(z) == "0");
    }

    // ---------- 4. Số nhỏ: đối chiếu __int128 ----------
    vector<ll> smalls;
    for (ll x = -60; x <= 60; x++) smalls.push_back(x);
    for (ll x : {99LL, 100LL, 101LL, 999999999LL, 1000000000LL, 123456789012345LL, LLONG_MAX, LLONG_MIN + 1})
        smalls.push_back(x), smalls.push_back(-x);
    smalls.push_back(LLONG_MIN);
    for (ll a : smalls) for (ll b : smalls) {
        BigInt A(a), B(b);
        assert(S(A + B) == i128((__int128)a + b));
        assert(S(A - B) == i128((__int128)a - b));
        assert(S(A * B) == i128((__int128)a * b));
        int c = A.compare(B);                           // so sánh TRỊ TUYỆT ĐỐI
        __int128 ua = a < 0 ? -(__int128)a : a, ub = b < 0 ? -(__int128)b : b;
        assert(c == (ua < ub ? -1 : (ua > ub ? 1 : 0)));
    }
    for (ll x : {-7LL, 0LL, 5LL}) assert(S(-BigInt(x)) == to_string(-x) && S(-(-BigInt(x))) == to_string(x));

    // ---------- 5. Số lớn: đối chiếu số học trên xâu ----------
    // Karatsuba bắt đầu khi cả 2 số có >= 32 chữ số: thử quanh ngưỡng 32, 64, 128 và lệch độ dài
    vector<int> lens = {1, 2, 9, 31, 32, 33, 47, 63, 64, 65, 100, 127, 128, 129, 300, 700};
    for (int it = 0; it < 400; it++) {
        int la = lens[g() % lens.size()], lb = lens[g() % lens.size()];
        string x = rndNum(la, g), y = rndNum(lb, g);
        BigInt a(x), b(y);
        assert(S(a + b) == refAdd(x, y));
        assert(S(a - b) == refSub(x, y));
        assert(S(a * b) == refMul(x, y));
        assert(a.compare(b) == cmpAbs(splitSign(x).se, splitSign(y).se));
    }
    for (auto [la, lb] : vector<pii>{ {1500, 33}, {33, 1500}, {2000, 1}, {1000, 999}, {640, 320} }) {
        string x = rndNum(la, g), y = rndNum(lb, g);
        assert(S(BigInt(x) * BigInt(y)) == refMul(x, y));
    }

    // ---------- 6. Số có nhiều chữ số 0 / 9: nhớ và mượn qua cả dãy ----------
    for (int k : {1, 5, 31, 32, 33, 100, 500}) {
        string p = "1" + string(k, '0'), n9 = string(k, '9');   // 10^k và 10^k - 1
        assert(S(BigInt(n9) + BigInt(1)) == p);
        assert(S(BigInt(p) - BigInt(1)) == n9);
        assert(S(BigInt(1) - BigInt(p)) == "-" + n9);
        assert(S(BigInt(n9) * BigInt(n9)) == string(k - 1, '9') + "8" + string(k - 1, '0') + "1");
        assert(S(BigInt(p) * BigInt(p)) == "1" + string(2 * k, '0'));
        assert(S(BigInt("-" + p) + BigInt(n9)) == "-1");
    }

    // ---------- 7. Đồng nhất thức với số rất lớn (karatsuba đệ quy nhiều tầng) ----------
    for (int it = 0; it < 3; it++) {
        BigInt a(rndNum(3000, g)), b(rndNum(2500, g)), c(rndNum(1200, g));
        assert(S((a + b) * (a - b)) == S(a * a - b * b));
        assert(S((a * b) * c) == S(a * (b * c)));
        assert(S(a * (b + c)) == S(a * b + a * c));
        assert(S(a * b) == S(b * a));
    }

    // ---------- 8. Gán lại cho biến đang có giá trị, đọc xâu rỗng ----------
    {
        BigInt x(rndNum(500, g));
        x = int64_t(7);
        assert(S(x) == "7" && x.size() == 1);
        x = int64_t(-98765);
        assert(S(x) == "-98765" && x.neg);
        x = int64_t(0);
        assert(x.isZero() && !x.neg);
        x = BigInt("-" + string(400, '9'));
        x = int64_t(1);
        assert(S(x) == "1" && !x.neg);
        string s = rndNum(300, g);
        x = s;
        assert(S(x) == s);
        x = "-000";
        assert(x.isZero() && !x.neg);
        x = "-0000123";
        assert(S(x) == "-123");
        assert(BigInt("").isZero() && BigInt("-").isZero() && !BigInt("-").neg);
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}
