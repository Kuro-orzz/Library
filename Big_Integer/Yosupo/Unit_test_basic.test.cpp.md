---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Big_Integer/BigInt.h
    title: Big_Integer/BigInt.h
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"Big_Integer/Yosupo/Unit_test_basic.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 2 \"template.h\"\n\n#include\
    \ <bits/stdc++.h>\nusing namespace std;\n \n#define ll long long\n#define MOD\
    \ (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n#define unique(x) x.erase(unique(all(x)),\
    \ x.end())\n\n#define vi vector<int>\n#define pii pair<int, int>\n#define pll\
    \ pair<ll, ll>\n#define fi first\n#define se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll get_rand(ll r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\n\
    const int mod = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE*\
    \ f = fopen(TASK \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK\
    \ \".inp\", \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n\
    \    // }\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
    \    // int t; cin >> t;\n    // while(t--)\n        solve();\n    cerr << \"\\\
    nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" << '\\n';\n    return\
    \ 0;\n}\n#line 2 \"Big_Integer/BigInt.h\"\n\nclass BigInt {\npublic:\n    static\
    \ const int BASE = 10;\n    vector<uint32_t> digit;\n    bool neg = false;\n\n\
    \    BigInt() {}\n\n    BigInt(int64_t val) {*this = val;}\n\n    BigInt(const\
    \ string &s) {*this = s;}\n\n    uint32_t getDigit(const uint32_t i) const {return\
    \ digit[i];}\n\n    uint32_t size() const {return digit.size();}\n\n    bool isZero()\
    \ const {return digit.empty();}\n\n    int compare(const BigInt &b) const {\n\
    \        if (size() != b.size()) return size() > b.size() ? 1 : -1;\n        for\
    \ (int i = (int)size()-1; i >= 0; i--) {\n            if (digit[i] != b.getDigit(i))\n\
    \                return digit[i] > b.getDigit(i) ? 1 : -1;\n        }\n      \
    \  return 0;\n    }\n\n    void trim() {\n        while (!digit.empty() && digit.back()\
    \ == 0)\n            digit.pop_back();\n        if (digit.empty()) neg = false;\n\
    \    }\n\n    BigInt &operator=(int64_t val) {\n        digit.clear();\n     \
    \   neg = val < 0;\n        uint64_t u = neg ? -(uint64_t)val : (uint64_t)val;\
    \  // -LLONG_MIN tr\xE0n int64 => \u0111\u1ED5i sang unsigned tr\u01B0\u1EDBc\n\
    \        while (u) {\n            digit.push_back(u % BASE);\n            u /=\
    \ BASE;\n        }\n        return *this;\n    }\n\n    BigInt &operator=(const\
    \ string &s) {\n        digit.clear();\n        int32_t pos = 0;\n        if (s[0]\
    \ == '-') {\n            neg = true;\n            pos = 1;\n        } else neg\
    \ = false;\n        for (int i = (int)s.size()-1; i >= pos; i--) {\n         \
    \   digit.push_back(s[i]-'0');\n        }\n        trim();\n        return *this;\n\
    \    }\n\n    friend ostream &operator<<(ostream &out, const BigInt &b) {\n  \
    \      if (b.isZero()) return out << \"0\";\n        if (b.neg) out << \"-\";\n\
    \        for (int i = (int)b.size()-1; i >= 0; i--)\n            out << b.getDigit(i);\n\
    \        return out;\n    }\n\n    BigInt operator+(const BigInt &b) const {\n\
    \        BigInt res;\n        if (neg == b.neg) {\n            res.neg = neg;\n\
    \            int carry = 0;\n            size_t len = max(size(), b.size());\n\
    \            for (size_t i = 0; i < len; i++) {\n                int sum = carry;\n\
    \                if (i < size()) sum += digit[i];\n                if (i < b.size())\
    \ sum += b.getDigit(i);\n                res.digit.push_back(sum % BASE);\n  \
    \              carry = sum / BASE;\n            }\n            if (carry) res.digit.push_back(carry);\n\
    \            res.trim();\n            return res;\n        } else {\n        \
    \    return *this - (-b);\n        }\n    }\n\n    BigInt operator-(const BigInt\
    \ &b) const {\n        if (!neg && b.neg)\n            return *this + (-b);\n\
    \        if (neg && !b.neg)\n            return -((-*this) + b);\n        if (compare(b)\
    \ == -1) \n            return -(b - *this);\n        BigInt res;\n        res.neg\
    \ = neg;\n        int borrow = 0;\n        for (size_t i = 0; i < digit.size();\
    \ i++) {\n            int sub = digit[i]-borrow;\n            if (i < b.size())\
    \ sub -= b.getDigit(i);\n            if (sub < 0) sub += BASE, borrow = 1;\n \
    \           else borrow = 0;\n            res.digit.push_back(sub);\n        }\n\
    \        res.trim();\n        return res;\n    }\n\n    BigInt operator-() const\
    \ {\n        BigInt res = *this;\n        if (!res.isZero())\n            res.neg\
    \ = !neg;\n        return res;\n    }\n\n    BigInt mul(const BigInt &a, const\
    \ BigInt &b) const {\n        BigInt x = a, y = b;\n        x.trim(); y.trim();\n\
    \        BigInt res;\n        if (x.neg != y.neg)\n            res.neg = true;\n\
    \        res.digit.resize(x.size()+y.size());\n        for (size_t i = 0; i <\
    \ x.size(); i++) {\n            int carry = 0;\n            for (size_t j = 0;\
    \ j < y.size(); j++) {\n                int64_t cur = res.getDigit(i+j) + carry;\n\
    \                cur += x.digit[i] * y.getDigit(j);\n                res.digit[i+j]\
    \ = cur % BASE;\n                carry = cur / BASE;\n            }\n        \
    \    if (carry) res.digit[i+y.size()] += carry;\n        }\n        res.trim();\n\
    \        if (res.isZero()) res.neg = false;\n        return res;\n    }\n\n  \
    \  //---------------------karatsuba----------------------\n    BigInt shifted(size_t\
    \ k) const {\n        if (isZero()) return *this;\n        BigInt r = *this;\n\
    \        r.digit.insert(r.digit.begin(), k, 0);\n        return r;\n    }    \n\
    \n    BigInt karatsuba(const BigInt &a, const BigInt &b) const {\n        if (a.size()\
    \ < 32 || b.size() < 32)\n            return mul(a, b);\n        size_t n = max(a.size(),\
    \ b.size());\n        uint32_t k = n / 2;\n\n        BigInt a_low, a_high;\n \
    \       a_low.digit.assign(a.digit.begin(), a.digit.begin() + min(k, a.size()));\n\
    \        a_high.digit.assign(a.digit.begin() + min(k, a.size()), a.digit.end());\n\
    \        a_low.neg = a_high.neg = false;\n        a_low.trim();\n        a_high.trim();\n\
    \n        BigInt b_low, b_high;\n        b_low.digit.assign(b.digit.begin(), b.digit.begin()\
    \ + min(k, b.size()));\n        b_high.digit.assign(b.digit.begin() + min(k, b.size()),\
    \ b.digit.end());\n        b_low.neg = b_high.neg = false;\n        b_low.trim();\n\
    \        b_high.trim();\n\n        BigInt z0 = karatsuba(a_low, b_low);\n    \
    \    BigInt z2 = karatsuba(a_high, b_high);\n        BigInt z1 = karatsuba(a_low\
    \ + a_high, b_low + b_high) - z0 - z2;\n\n        BigInt res = z2.shifted(2*k)\
    \ + z1.shifted(k) + z0;\n        res.neg = (a.neg != b.neg);\n        res.trim();\n\
    \        return res;\n    }\n\n    BigInt operator*(const BigInt &b) const {\n\
    \        return karatsuba(*this, b);\n    }\n};\n#line 5 \"Big_Integer/Yosupo/Unit_test_basic.test.cpp\"\
    \n\n// ---------- S\u1ED1 h\u1ECDc tr\xEAn x\xE2u th\u1EADp ph\xE2n, \u0111\u1ED9\
    c l\u1EADp v\u1EDBi BigInt, d\xF9ng \u0111\u1EC3 \u0111\u1ED1i chi\u1EBFu ----------\n\
    // X\xE2u c\xF3 d\u1EA1ng \"123\", \"-45\", \"0\" (kh\xF4ng c\xF3 s\u1ED1 0 th\u1EEB\
    a \u1EDF \u0111\u1EA7u)\nint cmpAbs(const string &a, const string &b) {      \
    \    // a, b kh\xF4ng d\u1EA5u\n    if (a.size() != b.size()) return a.size()\
    \ < b.size() ? -1 : 1;\n    return a < b ? -1 : (a > b ? 1 : 0);\n}\n\nstring\
    \ addAbs(const string &a, const string &b) {\n    string r;\n    int c = 0;\n\
    \    for (int i = (int)a.size() - 1, j = (int)b.size() - 1; i >= 0 || j >= 0 ||\
    \ c; i--, j--) {\n        int s = c + (i >= 0 ? a[i] - '0' : 0) + (j >= 0 ? b[j]\
    \ - '0' : 0);\n        r += char('0' + s % 10);\n        c = s / 10;\n    }\n\
    \    reverse(all(r));\n    return r;\n}\n\nstring subAbs(const string &a, const\
    \ string &b) {       // a >= b\n    string r;\n    int c = 0;\n    for (int i\
    \ = (int)a.size() - 1, j = (int)b.size() - 1; i >= 0; i--, j--) {\n        int\
    \ s = (a[i] - '0') - c - (j >= 0 ? b[j] - '0' : 0);\n        c = s < 0;\n    \
    \    r += char('0' + (s + 10) % 10);\n    }\n    while (r.size() > 1 && r.back()\
    \ == '0') r.pop_back();\n    reverse(all(r));\n    return r;\n}\n\nstring mulAbs(const\
    \ string &a, const string &b) {\n    vector<ll> c(a.size() + b.size(), 0);\n \
    \   for (int i = 0; i < (int)a.size(); i++)\n        for (int j = 0; j < (int)b.size();\
    \ j++) c[i + j + 1] += (a[i] - '0') * (b[j] - '0');\n    for (int k = (int)c.size()\
    \ - 1; k > 0; k--) c[k - 1] += c[k] / 10, c[k] %= 10;\n    string r;\n    for\
    \ (ll x : c) if (!r.empty() || x) r += char('0' + x);\n    return r.empty() ?\
    \ \"0\" : r;\n}\n\npair<bool, string> splitSign(const string &x) {\n    return\
    \ x[0] == '-' ? make_pair(true, x.substr(1)) : make_pair(false, x);\n}\nstring\
    \ withSign(bool neg, const string &m) { return (neg && m != \"0\" ? \"-\" : \"\
    \") + m; }\n\nstring refNeg(const string &x) { return x == \"0\" ? x : (x[0] ==\
    \ '-' ? x.substr(1) : \"-\" + x); }\nstring refAdd(const string &x, const string\
    \ &y) {\n    auto [nx, a] = splitSign(x);\n    auto [ny, b] = splitSign(y);\n\
    \    if (nx == ny) return withSign(nx, addAbs(a, b));\n    int c = cmpAbs(a, b);\n\
    \    if (c == 0) return \"0\";\n    return c > 0 ? withSign(nx, subAbs(a, b))\
    \ : withSign(ny, subAbs(b, a));\n}\nstring refSub(const string &x, const string\
    \ &y) { return refAdd(x, refNeg(y)); }\nstring refMul(const string &x, const string\
    \ &y) {\n    auto [nx, a] = splitSign(x);\n    auto [ny, b] = splitSign(y);\n\
    \    return withSign(nx != ny, mulAbs(a, b));\n}\n\nstring rndNum(int len, mt19937\
    \ &g, bool canNeg = true) {   // len ch\u1EEF s\u1ED1, kh\xF4ng c\xF3 s\u1ED1\
    \ 0 th\u1EEBa\n    string s(1, char('1' + g() % 9));\n    for (int i = 1; i <\
    \ len; i++) s += char('0' + g() % 10);\n    return canNeg && g() % 2 ? \"-\" +\
    \ s : s;\n}\n\nstring S(const BigInt &x) { ostringstream os; os << x; return os.str();\
    \ }\n\nstring i128(__int128 v) {\n    if (v == 0) return \"0\";\n    bool neg\
    \ = v < 0;\n    string s;\n    for (; v; v /= 10) s += char('0' + int(neg ? -(v\
    \ % 10) : v % 10));\n    if (neg) s += '-';\n    reverse(all(s));\n    return\
    \ s;\n}\n\nvoid solve() {\n    mt19937 g(20261211);\n\n    // ---------- 1. Ki\u1EC3\
    m tra l\u1EA1i b\u1ED9 \u0111\u1ED1i chi\u1EBFu v\u1EDBi __int128 ----------\n\
    \    for (int it = 0; it < 2000; it++) {\n        ll a = (ll)(g() % 2000000001)\
    \ - 1000000000, b = (ll)((uint64_t)g() << 20 ^ g()) * (g() % 2 ? 1 : -1);\n  \
    \      assert(refAdd(i128(a), i128(b)) == i128((__int128)a + b));\n        assert(refSub(i128(a),\
    \ i128(b)) == i128((__int128)a - b));\n        assert(refMul(i128(a), i128(b))\
    \ == i128((__int128)a * b));\n    }\n\n    // ---------- 2. Kh\u1EDFi t\u1EA1\
    o v\xE0 in ra ----------\n    assert(S(BigInt()) == \"0\");\n    assert(S(BigInt(0))\
    \ == \"0\");\n    assert(S(BigInt(\"0\")) == \"0\");\n    assert(S(BigInt(\"-0\"\
    )) == \"0\");\n    assert(S(BigInt(\"000\")) == \"0\");\n    assert(S(BigInt(\"\
    0000123\")) == \"123\");\n    assert(S(BigInt(\"-0000123\")) == \"-123\");\n \
    \   assert(S(BigInt(LLONG_MAX)) == \"9223372036854775807\");\n    assert(S(BigInt(LLONG_MIN\
    \ + 1)) == \"-9223372036854775807\");\n    assert(S(BigInt(LLONG_MIN)) == \"-9223372036854775808\"\
    );     // -LLONG_MIN kh\xF4ng v\u1EEBa int64\n    for (int it = 0; it < 500; it++)\
    \ {\n        string s = rndNum(1 + g() % 80, g);\n        assert(S(BigInt(s))\
    \ == s);\n        ll v = (ll)(((uint64_t)g() << 32) | g());\n        assert(S(BigInt(v))\
    \ == to_string(v));\n    }\n    {\n        BigInt x(\"12345\");\n        assert(x.size()\
    \ == 5 && x.getDigit(0) == 5 && x.getDigit(4) == 1);\n        assert(BigInt(0).size()\
    \ == 0 && BigInt(0).isZero() && !x.isZero());\n    }\n\n    // ---------- 3. S\u1ED1\
    \ 0 ch\u1EC9 c\xF3 M\u1ED8T bi\u1EC3u di\u1EC5n: kh\xF4ng c\xF3 digit, neg = false\
    \ ----------\n    {\n        BigInt a(\"-98765432109876543210123456789012345678901234567890\"\
    );\n        vector<BigInt> zeros = {BigInt(), BigInt(0), BigInt(\"-0\"), BigInt(\"\
    -000\"), a - a, -BigInt(0),\n                                a * BigInt(0), BigInt(0)\
    \ * a, (-a) * BigInt(\"-0\"), a + (-a)};\n        for (const BigInt &z : zeros)\
    \ assert(z.isZero() && !z.neg && S(z) == \"0\");\n    }\n\n    // ---------- 4.\
    \ S\u1ED1 nh\u1ECF: \u0111\u1ED1i chi\u1EBFu __int128 ----------\n    vector<ll>\
    \ smalls;\n    for (ll x = -60; x <= 60; x++) smalls.push_back(x);\n    for (ll\
    \ x : {99LL, 100LL, 101LL, 999999999LL, 1000000000LL, 123456789012345LL, LLONG_MAX,\
    \ LLONG_MIN + 1})\n        smalls.push_back(x), smalls.push_back(-x);\n    smalls.push_back(LLONG_MIN);\n\
    \    for (ll a : smalls) for (ll b : smalls) {\n        BigInt A(a), B(b);\n \
    \       assert(S(A + B) == i128((__int128)a + b));\n        assert(S(A - B) ==\
    \ i128((__int128)a - b));\n        assert(S(A * B) == i128((__int128)a * b));\n\
    \        int c = A.compare(B);                           // so s\xE1nh TR\u1ECA\
    \ TUY\u1EC6T \u0110\u1ED0I\n        __int128 ua = a < 0 ? -(__int128)a : a, ub\
    \ = b < 0 ? -(__int128)b : b;\n        assert(c == (ua < ub ? -1 : (ua > ub ?\
    \ 1 : 0)));\n    }\n    for (ll x : {-7LL, 0LL, 5LL}) assert(S(-BigInt(x)) ==\
    \ to_string(-x) && S(-(-BigInt(x))) == to_string(x));\n\n    // ---------- 5.\
    \ S\u1ED1 l\u1EDBn: \u0111\u1ED1i chi\u1EBFu s\u1ED1 h\u1ECDc tr\xEAn x\xE2u ----------\n\
    \    // Karatsuba b\u1EAFt \u0111\u1EA7u khi c\u1EA3 2 s\u1ED1 c\xF3 >= 32 ch\u1EEF\
    \ s\u1ED1: th\u1EED quanh ng\u01B0\u1EE1ng 32, 64, 128 v\xE0 l\u1EC7ch \u0111\u1ED9\
    \ d\xE0i\n    vector<int> lens = {1, 2, 9, 31, 32, 33, 47, 63, 64, 65, 100, 127,\
    \ 128, 129, 300, 700};\n    for (int it = 0; it < 400; it++) {\n        int la\
    \ = lens[g() % lens.size()], lb = lens[g() % lens.size()];\n        string x =\
    \ rndNum(la, g), y = rndNum(lb, g);\n        BigInt a(x), b(y);\n        assert(S(a\
    \ + b) == refAdd(x, y));\n        assert(S(a - b) == refSub(x, y));\n        assert(S(a\
    \ * b) == refMul(x, y));\n        assert(a.compare(b) == cmpAbs(splitSign(x).se,\
    \ splitSign(y).se));\n    }\n    for (auto [la, lb] : vector<pii>{ {1500, 33},\
    \ {33, 1500}, {2000, 1}, {1000, 999}, {640, 320} }) {\n        string x = rndNum(la,\
    \ g), y = rndNum(lb, g);\n        assert(S(BigInt(x) * BigInt(y)) == refMul(x,\
    \ y));\n    }\n\n    // ---------- 6. S\u1ED1 c\xF3 nhi\u1EC1u ch\u1EEF s\u1ED1\
    \ 0 / 9: nh\u1EDB v\xE0 m\u01B0\u1EE3n qua c\u1EA3 d\xE3y ----------\n    for\
    \ (int k : {1, 5, 31, 32, 33, 100, 500}) {\n        string p = \"1\" + string(k,\
    \ '0'), n9 = string(k, '9');   // 10^k v\xE0 10^k - 1\n        assert(S(BigInt(n9)\
    \ + BigInt(1)) == p);\n        assert(S(BigInt(p) - BigInt(1)) == n9);\n     \
    \   assert(S(BigInt(1) - BigInt(p)) == \"-\" + n9);\n        assert(S(BigInt(n9)\
    \ * BigInt(n9)) == string(k - 1, '9') + \"8\" + string(k - 1, '0') + \"1\");\n\
    \        assert(S(BigInt(p) * BigInt(p)) == \"1\" + string(2 * k, '0'));\n   \
    \     assert(S(BigInt(\"-\" + p) + BigInt(n9)) == \"-1\");\n    }\n\n    // ----------\
    \ 7. \u0110\u1ED3ng nh\u1EA5t th\u1EE9c v\u1EDBi s\u1ED1 r\u1EA5t l\u1EDBn (karatsuba\
    \ \u0111\u1EC7 quy nhi\u1EC1u t\u1EA7ng) ----------\n    for (int it = 0; it <\
    \ 3; it++) {\n        BigInt a(rndNum(3000, g)), b(rndNum(2500, g)), c(rndNum(1200,\
    \ g));\n        assert(S((a + b) * (a - b)) == S(a * a - b * b));\n        assert(S((a\
    \ * b) * c) == S(a * (b * c)));\n        assert(S(a * (b + c)) == S(a * b + a\
    \ * c));\n        assert(S(a * b) == S(b * a));\n    }\n\n    // ---------- 8.\
    \ G\xE1n l\u1EA1i cho bi\u1EBFn \u0111ang c\xF3 gi\xE1 tr\u1ECB, \u0111\u1ECD\
    c x\xE2u r\u1ED7ng ----------\n    {\n        BigInt x(rndNum(500, g));\n    \
    \    x = int64_t(7);\n        assert(S(x) == \"7\" && x.size() == 1);\n      \
    \  x = int64_t(-98765);\n        assert(S(x) == \"-98765\" && x.neg);\n      \
    \  x = int64_t(0);\n        assert(x.isZero() && !x.neg);\n        x = BigInt(\"\
    -\" + string(400, '9'));\n        x = int64_t(1);\n        assert(S(x) == \"1\"\
    \ && !x.neg);\n        string s = rndNum(300, g);\n        x = s;\n        assert(S(x)\
    \ == s);\n        x = \"-000\";\n        assert(x.isZero() && !x.neg);\n     \
    \   x = \"-0000123\";\n        assert(S(x) == \"-123\");\n        assert(BigInt(\"\
    \").isZero() && BigInt(\"-\").isZero() && !BigInt(\"-\").neg);\n    }\n\n    ll\
    \ a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../BigInt.h\"\n\n// ---------- S\u1ED1 h\u1ECD\
    c tr\xEAn x\xE2u th\u1EADp ph\xE2n, \u0111\u1ED9c l\u1EADp v\u1EDBi BigInt, d\xF9\
    ng \u0111\u1EC3 \u0111\u1ED1i chi\u1EBFu ----------\n// X\xE2u c\xF3 d\u1EA1ng\
    \ \"123\", \"-45\", \"0\" (kh\xF4ng c\xF3 s\u1ED1 0 th\u1EEBa \u1EDF \u0111\u1EA7\
    u)\nint cmpAbs(const string &a, const string &b) {          // a, b kh\xF4ng d\u1EA5\
    u\n    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;\n    return\
    \ a < b ? -1 : (a > b ? 1 : 0);\n}\n\nstring addAbs(const string &a, const string\
    \ &b) {\n    string r;\n    int c = 0;\n    for (int i = (int)a.size() - 1, j\
    \ = (int)b.size() - 1; i >= 0 || j >= 0 || c; i--, j--) {\n        int s = c +\
    \ (i >= 0 ? a[i] - '0' : 0) + (j >= 0 ? b[j] - '0' : 0);\n        r += char('0'\
    \ + s % 10);\n        c = s / 10;\n    }\n    reverse(all(r));\n    return r;\n\
    }\n\nstring subAbs(const string &a, const string &b) {       // a >= b\n    string\
    \ r;\n    int c = 0;\n    for (int i = (int)a.size() - 1, j = (int)b.size() -\
    \ 1; i >= 0; i--, j--) {\n        int s = (a[i] - '0') - c - (j >= 0 ? b[j] -\
    \ '0' : 0);\n        c = s < 0;\n        r += char('0' + (s + 10) % 10);\n   \
    \ }\n    while (r.size() > 1 && r.back() == '0') r.pop_back();\n    reverse(all(r));\n\
    \    return r;\n}\n\nstring mulAbs(const string &a, const string &b) {\n    vector<ll>\
    \ c(a.size() + b.size(), 0);\n    for (int i = 0; i < (int)a.size(); i++)\n  \
    \      for (int j = 0; j < (int)b.size(); j++) c[i + j + 1] += (a[i] - '0') *\
    \ (b[j] - '0');\n    for (int k = (int)c.size() - 1; k > 0; k--) c[k - 1] += c[k]\
    \ / 10, c[k] %= 10;\n    string r;\n    for (ll x : c) if (!r.empty() || x) r\
    \ += char('0' + x);\n    return r.empty() ? \"0\" : r;\n}\n\npair<bool, string>\
    \ splitSign(const string &x) {\n    return x[0] == '-' ? make_pair(true, x.substr(1))\
    \ : make_pair(false, x);\n}\nstring withSign(bool neg, const string &m) { return\
    \ (neg && m != \"0\" ? \"-\" : \"\") + m; }\n\nstring refNeg(const string &x)\
    \ { return x == \"0\" ? x : (x[0] == '-' ? x.substr(1) : \"-\" + x); }\nstring\
    \ refAdd(const string &x, const string &y) {\n    auto [nx, a] = splitSign(x);\n\
    \    auto [ny, b] = splitSign(y);\n    if (nx == ny) return withSign(nx, addAbs(a,\
    \ b));\n    int c = cmpAbs(a, b);\n    if (c == 0) return \"0\";\n    return c\
    \ > 0 ? withSign(nx, subAbs(a, b)) : withSign(ny, subAbs(b, a));\n}\nstring refSub(const\
    \ string &x, const string &y) { return refAdd(x, refNeg(y)); }\nstring refMul(const\
    \ string &x, const string &y) {\n    auto [nx, a] = splitSign(x);\n    auto [ny,\
    \ b] = splitSign(y);\n    return withSign(nx != ny, mulAbs(a, b));\n}\n\nstring\
    \ rndNum(int len, mt19937 &g, bool canNeg = true) {   // len ch\u1EEF s\u1ED1\
    , kh\xF4ng c\xF3 s\u1ED1 0 th\u1EEBa\n    string s(1, char('1' + g() % 9));\n\
    \    for (int i = 1; i < len; i++) s += char('0' + g() % 10);\n    return canNeg\
    \ && g() % 2 ? \"-\" + s : s;\n}\n\nstring S(const BigInt &x) { ostringstream\
    \ os; os << x; return os.str(); }\n\nstring i128(__int128 v) {\n    if (v == 0)\
    \ return \"0\";\n    bool neg = v < 0;\n    string s;\n    for (; v; v /= 10)\
    \ s += char('0' + int(neg ? -(v % 10) : v % 10));\n    if (neg) s += '-';\n  \
    \  reverse(all(s));\n    return s;\n}\n\nvoid solve() {\n    mt19937 g(20261211);\n\
    \n    // ---------- 1. Ki\u1EC3m tra l\u1EA1i b\u1ED9 \u0111\u1ED1i chi\u1EBF\
    u v\u1EDBi __int128 ----------\n    for (int it = 0; it < 2000; it++) {\n    \
    \    ll a = (ll)(g() % 2000000001) - 1000000000, b = (ll)((uint64_t)g() << 20\
    \ ^ g()) * (g() % 2 ? 1 : -1);\n        assert(refAdd(i128(a), i128(b)) == i128((__int128)a\
    \ + b));\n        assert(refSub(i128(a), i128(b)) == i128((__int128)a - b));\n\
    \        assert(refMul(i128(a), i128(b)) == i128((__int128)a * b));\n    }\n\n\
    \    // ---------- 2. Kh\u1EDFi t\u1EA1o v\xE0 in ra ----------\n    assert(S(BigInt())\
    \ == \"0\");\n    assert(S(BigInt(0)) == \"0\");\n    assert(S(BigInt(\"0\"))\
    \ == \"0\");\n    assert(S(BigInt(\"-0\")) == \"0\");\n    assert(S(BigInt(\"\
    000\")) == \"0\");\n    assert(S(BigInt(\"0000123\")) == \"123\");\n    assert(S(BigInt(\"\
    -0000123\")) == \"-123\");\n    assert(S(BigInt(LLONG_MAX)) == \"9223372036854775807\"\
    );\n    assert(S(BigInt(LLONG_MIN + 1)) == \"-9223372036854775807\");\n    assert(S(BigInt(LLONG_MIN))\
    \ == \"-9223372036854775808\");     // -LLONG_MIN kh\xF4ng v\u1EEBa int64\n  \
    \  for (int it = 0; it < 500; it++) {\n        string s = rndNum(1 + g() % 80,\
    \ g);\n        assert(S(BigInt(s)) == s);\n        ll v = (ll)(((uint64_t)g()\
    \ << 32) | g());\n        assert(S(BigInt(v)) == to_string(v));\n    }\n    {\n\
    \        BigInt x(\"12345\");\n        assert(x.size() == 5 && x.getDigit(0) ==\
    \ 5 && x.getDigit(4) == 1);\n        assert(BigInt(0).size() == 0 && BigInt(0).isZero()\
    \ && !x.isZero());\n    }\n\n    // ---------- 3. S\u1ED1 0 ch\u1EC9 c\xF3 M\u1ED8\
    T bi\u1EC3u di\u1EC5n: kh\xF4ng c\xF3 digit, neg = false ----------\n    {\n \
    \       BigInt a(\"-98765432109876543210123456789012345678901234567890\");\n \
    \       vector<BigInt> zeros = {BigInt(), BigInt(0), BigInt(\"-0\"), BigInt(\"\
    -000\"), a - a, -BigInt(0),\n                                a * BigInt(0), BigInt(0)\
    \ * a, (-a) * BigInt(\"-0\"), a + (-a)};\n        for (const BigInt &z : zeros)\
    \ assert(z.isZero() && !z.neg && S(z) == \"0\");\n    }\n\n    // ---------- 4.\
    \ S\u1ED1 nh\u1ECF: \u0111\u1ED1i chi\u1EBFu __int128 ----------\n    vector<ll>\
    \ smalls;\n    for (ll x = -60; x <= 60; x++) smalls.push_back(x);\n    for (ll\
    \ x : {99LL, 100LL, 101LL, 999999999LL, 1000000000LL, 123456789012345LL, LLONG_MAX,\
    \ LLONG_MIN + 1})\n        smalls.push_back(x), smalls.push_back(-x);\n    smalls.push_back(LLONG_MIN);\n\
    \    for (ll a : smalls) for (ll b : smalls) {\n        BigInt A(a), B(b);\n \
    \       assert(S(A + B) == i128((__int128)a + b));\n        assert(S(A - B) ==\
    \ i128((__int128)a - b));\n        assert(S(A * B) == i128((__int128)a * b));\n\
    \        int c = A.compare(B);                           // so s\xE1nh TR\u1ECA\
    \ TUY\u1EC6T \u0110\u1ED0I\n        __int128 ua = a < 0 ? -(__int128)a : a, ub\
    \ = b < 0 ? -(__int128)b : b;\n        assert(c == (ua < ub ? -1 : (ua > ub ?\
    \ 1 : 0)));\n    }\n    for (ll x : {-7LL, 0LL, 5LL}) assert(S(-BigInt(x)) ==\
    \ to_string(-x) && S(-(-BigInt(x))) == to_string(x));\n\n    // ---------- 5.\
    \ S\u1ED1 l\u1EDBn: \u0111\u1ED1i chi\u1EBFu s\u1ED1 h\u1ECDc tr\xEAn x\xE2u ----------\n\
    \    // Karatsuba b\u1EAFt \u0111\u1EA7u khi c\u1EA3 2 s\u1ED1 c\xF3 >= 32 ch\u1EEF\
    \ s\u1ED1: th\u1EED quanh ng\u01B0\u1EE1ng 32, 64, 128 v\xE0 l\u1EC7ch \u0111\u1ED9\
    \ d\xE0i\n    vector<int> lens = {1, 2, 9, 31, 32, 33, 47, 63, 64, 65, 100, 127,\
    \ 128, 129, 300, 700};\n    for (int it = 0; it < 400; it++) {\n        int la\
    \ = lens[g() % lens.size()], lb = lens[g() % lens.size()];\n        string x =\
    \ rndNum(la, g), y = rndNum(lb, g);\n        BigInt a(x), b(y);\n        assert(S(a\
    \ + b) == refAdd(x, y));\n        assert(S(a - b) == refSub(x, y));\n        assert(S(a\
    \ * b) == refMul(x, y));\n        assert(a.compare(b) == cmpAbs(splitSign(x).se,\
    \ splitSign(y).se));\n    }\n    for (auto [la, lb] : vector<pii>{ {1500, 33},\
    \ {33, 1500}, {2000, 1}, {1000, 999}, {640, 320} }) {\n        string x = rndNum(la,\
    \ g), y = rndNum(lb, g);\n        assert(S(BigInt(x) * BigInt(y)) == refMul(x,\
    \ y));\n    }\n\n    // ---------- 6. S\u1ED1 c\xF3 nhi\u1EC1u ch\u1EEF s\u1ED1\
    \ 0 / 9: nh\u1EDB v\xE0 m\u01B0\u1EE3n qua c\u1EA3 d\xE3y ----------\n    for\
    \ (int k : {1, 5, 31, 32, 33, 100, 500}) {\n        string p = \"1\" + string(k,\
    \ '0'), n9 = string(k, '9');   // 10^k v\xE0 10^k - 1\n        assert(S(BigInt(n9)\
    \ + BigInt(1)) == p);\n        assert(S(BigInt(p) - BigInt(1)) == n9);\n     \
    \   assert(S(BigInt(1) - BigInt(p)) == \"-\" + n9);\n        assert(S(BigInt(n9)\
    \ * BigInt(n9)) == string(k - 1, '9') + \"8\" + string(k - 1, '0') + \"1\");\n\
    \        assert(S(BigInt(p) * BigInt(p)) == \"1\" + string(2 * k, '0'));\n   \
    \     assert(S(BigInt(\"-\" + p) + BigInt(n9)) == \"-1\");\n    }\n\n    // ----------\
    \ 7. \u0110\u1ED3ng nh\u1EA5t th\u1EE9c v\u1EDBi s\u1ED1 r\u1EA5t l\u1EDBn (karatsuba\
    \ \u0111\u1EC7 quy nhi\u1EC1u t\u1EA7ng) ----------\n    for (int it = 0; it <\
    \ 3; it++) {\n        BigInt a(rndNum(3000, g)), b(rndNum(2500, g)), c(rndNum(1200,\
    \ g));\n        assert(S((a + b) * (a - b)) == S(a * a - b * b));\n        assert(S((a\
    \ * b) * c) == S(a * (b * c)));\n        assert(S(a * (b + c)) == S(a * b + a\
    \ * c));\n        assert(S(a * b) == S(b * a));\n    }\n\n    // ---------- 8.\
    \ G\xE1n l\u1EA1i cho bi\u1EBFn \u0111ang c\xF3 gi\xE1 tr\u1ECB, \u0111\u1ECD\
    c x\xE2u r\u1ED7ng ----------\n    {\n        BigInt x(rndNum(500, g));\n    \
    \    x = int64_t(7);\n        assert(S(x) == \"7\" && x.size() == 1);\n      \
    \  x = int64_t(-98765);\n        assert(S(x) == \"-98765\" && x.neg);\n      \
    \  x = int64_t(0);\n        assert(x.isZero() && !x.neg);\n        x = BigInt(\"\
    -\" + string(400, '9'));\n        x = int64_t(1);\n        assert(S(x) == \"1\"\
    \ && !x.neg);\n        string s = rndNum(300, g);\n        x = s;\n        assert(S(x)\
    \ == s);\n        x = \"-000\";\n        assert(x.isZero() && !x.neg);\n     \
    \   x = \"-0000123\";\n        assert(S(x) == \"-123\");\n        assert(BigInt(\"\
    \").isZero() && BigInt(\"-\").isZero() && !BigInt(\"-\").neg);\n    }\n\n    ll\
    \ a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - template.h
  - Big_Integer/BigInt.h
  isVerificationFile: true
  path: Big_Integer/Yosupo/Unit_test_basic.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 01:24:24+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Big_Integer/Yosupo/Unit_test_basic.test.cpp
layout: document
redirect_from:
- /verify/Big_Integer/Yosupo/Unit_test_basic.test.cpp
- /verify/Big_Integer/Yosupo/Unit_test_basic.test.cpp.html
title: Big_Integer/Yosupo/Unit_test_basic.test.cpp
---
