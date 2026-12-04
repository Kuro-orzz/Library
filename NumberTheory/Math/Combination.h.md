---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Misc/ModInt.h
    title: Misc/ModInt.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Binary_exponentiation.h
    title: NumberTheory/Math/Binary_exponentiation.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Extended_euclid.h
    title: NumberTheory/Math/Extended_euclid.h
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Binomial_coefficient_prime_mod.test.cpp
    title: NumberTheory/Yosupo/Binomial_coefficient_prime_mod.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"template.h\"\n\n#include <bits/stdc++.h>\nusing namespace\
    \ std;\n \n#define ll long long\n#define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n\
    #define unique(x) x.erase(unique(all(x)), x.end())\n\n#define vi vector<int>\n\
    #define pii pair<int, int>\n#define pll pair<ll, ll>\n#define fi first\n#define\
    \ se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll get_rand(ll r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\n\
    const int mod = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE*\
    \ f = fopen(TASK \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK\
    \ \".inp\", \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n\
    \    // }\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
    \    // int t; cin >> t;\n    // while(t--)\n        solve();\n    cerr << \"\\\
    nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" << '\\n';\n    return\
    \ 0;\n}\n#line 2 \"Misc/ModInt.h\"\n\ntemplate <int32_t mod>\nstruct ModInt {\n\
    \    int32_t x;\n\n    ModInt(): x(0) {}\n    ModInt(int32_t _x): x(_x % mod)\
    \ { x = x < 0 ? x + mod : x; }\n\n    ModInt &operator += (const ModInt &p) {\n\
    \        x += p.x;\n        if (x >= mod) x -= mod;\n        return *this;\n \
    \   }\n\n    ModInt &operator -= (const ModInt &p) {\n        x -= p.x;\n    \
    \    if (x < 0) x += mod;\n        return *this;\n    }\n\n    ModInt &operator\
    \ *= (const ModInt &p) {\n        x = (int32_t)(1ll * x * p.x % mod);\n      \
    \  return *this; \n    }\n\n    ModInt &operator /= (const ModInt &p) {\n    \
    \    *this *= p.inverse();\n        return *this;\n    }\n\n    // ModInt += Int\n\
    \    ModInt &operator += (int32_t t) { return *this += ModInt(t); }\n    ModInt\
    \ &operator -= (int32_t t) { return *this -= ModInt(t); }\n    ModInt &operator\
    \ *= (int32_t t) { return *this *= ModInt(t); }\n    ModInt &operator /= (int32_t\
    \ t) { return *this /= ModInt(t); }\n\n    ModInt operator - () const { return\
    \ ModInt(-x); } // -a;\n    ModInt operator + () const { return ModInt(*this);\
    \ } // +a;\n    ModInt &operator ++ () { *this += 1; return *this; } // ++a;\n\
    \    ModInt &operator -- () { *this -= 1; return *this; } // --a;\n    ModInt\
    \ operator ++ (int) { ModInt res = *this; *this += 1; return res; } // a++;\n\
    \    ModInt operator -- (int) { ModInt res = *this; *this -= 1; return res; }\
    \ // a--;\n\n    // ModInt = ModInt + ModInt\n    ModInt operator + (const ModInt\
    \ &p) const { return ModInt(*this) += p; }\n    ModInt operator - (const ModInt\
    \ &p) const { return ModInt(*this) -= p; }\n    ModInt operator * (const ModInt\
    \ &p) const { return ModInt(*this) *= p; }\n    ModInt operator / (const ModInt\
    \ &p) const { return ModInt(*this) /= p; }\n\n    // ModInt = ModInt + Int\n \
    \   ModInt operator + (int32_t t) const { return ModInt(*this) += t; }\n    ModInt\
    \ operator - (int32_t t) const { return ModInt(*this) -= t; }\n    ModInt operator\
    \ * (int32_t t) const { return ModInt(*this) *= t; }\n    ModInt operator / (int32_t\
    \ t) const { return ModInt(*this) /= t; }\n\n    // ModInt = Int + ModInt\n  \
    \  friend ModInt operator + (int32_t t, const ModInt &p) { ModInt res(t); res\
    \ += p; return res; }\n    friend ModInt operator - (int32_t t, const ModInt &p)\
    \ { ModInt res(t); res -= p; return res; }\n    friend ModInt operator * (int32_t\
    \ t, const ModInt &p) { ModInt res(t); res *= p; return res; }\n    friend ModInt\
    \ operator / (int32_t t, const ModInt &p) { ModInt res(t); res /= p; return res;\
    \ }\n\n    bool operator == (const ModInt &p) const { return x == p.x; }\n   \
    \ bool operator != (const ModInt &p) const { return x != p.x; }\n    bool operator\
    \ < (const ModInt &p) const { return x < p.x; }\n    bool operator <= (const ModInt\
    \ &p) const { return x <= p.x; }\n    bool operator > (const ModInt &p) const\
    \ { return x > p.x; }\n    bool operator >= (const ModInt &p) const { return x\
    \ >= p.x; }\n\n    bool operator == (int32_t t) const { return x == t; }\n   \
    \ bool operator != (int32_t t) const { return x != t; }\n    bool operator < (int32_t\
    \ t) const { return x < t; }\n    bool operator <= (int32_t t) const { return\
    \ x <= t; }\n    bool operator > (int32_t t) const { return x > t; }\n    bool\
    \ operator >= (int32_t t) const { return x >= t; }\n\n    ModInt inverse() const\
    \ { return power(mod - 2); }\n\n    ModInt power(int32_t b) const {\n        assert(b\
    \ >= 0);\n        ModInt mul(x), ret(1);\n        while (b) {\n            if\
    \ (b & 1) ret *= mul;\n            mul *= mul;\n            b /= 2;\n        }\n\
    \        return ret;\n    }\n\n    friend istream &operator >> (istream &in, ModInt\
    \ &p) { \n        int32_t t;\n        in >> t;\n        p = ModInt<mod>(t);\n\
    \        return in;\n    }\n    \n    friend ostream &operator << (ostream &out,\
    \ const ModInt &p) { return out << p.x; }\n\n    int32_t get() const { return\
    \ x; }\n    static constexpr int32_t get_mod() { return mod; }\n};\n#line 2 \"\
    NumberTheory/Math/Binary_exponentiation.h\"\n\nusing u128 = __uint128_t;\nusing\
    \ i128 = __int128;\n\n// require: gcc/clang 64-bit, M < 10^18\n// a, b \xE2m th\xEC\
    \ k\u1EBFt qu\u1EA3 c\xF3 th\u1EC3 \xE2m\nll binMul(ll a, ll b, ll M) { return\
    \ (i128)a * b % M; }\n\n// long double trick\n// require: mantissa 64 bit, x86\
    \ gcc/clang, M < 10^18\n// d\xF9ng khi c\u1EA7n t\u1ED1c \u0111\u1ED9\nll binMul2(ll\
    \ a, ll b, ll M) {\n    ll q = (ll)((long double)a * b / M);\n    ll r = (ll)((unsigned\
    \ ll)a * b - (unsigned ll)q * M);\n    return r < 0 ? r + M : (r >= M ? r - M\
    \ : r);\n}\n\n// nh\xE2n \u1EA4n \u0110\u1ED9\n// require: M < 10^18, b >= 0\n\
    ll binMul3(ll a, ll b, ll M) {\n    unsigned ll ua = ((a % M) + M) % M, ub = b,\
    \ um = M, res = 0;\n    while (ub) {\n        if (ub & 1) { res += ua; if (res\
    \ >= um) res -= um; }\n        ua <<= 1; if (ua >= um) ua -= um;\n        ub >>=\
    \ 1;\n    }\n    return res;\n}\n\n// nh\xE2n \u1EA4n \u0110\u1ED9 \u0111\u1EC7\
    \ quy\n// require: M < 10^18\nll binMul4(ll a, ll b, ll M) {\n    if (!b) return\
    \ 0;\n    ll x = binMul4(a, b / 2, M);\n    if (b & 1) return (2 * x + a) % M;\n\
    \    return 2 * x % M;\n}\n\nll binPow(ll a, ll b, ll M) {\n    a %= M;\n    ll\
    \ res = 1 % M;\n    while (b) {\n        if (b & 1) res = (i128)res * a % M;\n\
    \        a = (i128)a * a % M;\n        b /= 2;\n    }\n    return res;\n}\n#line\
    \ 2 \"NumberTheory/Math/Extended_euclid.h\"\n\n\nll extended1(ll a, ll b, ll &x,\
    \ ll &y) {\n    if (b == 0) {\n        x = 1, y = 0;\n        return a;\n    }\n\
    \    ll x1, y1;\n    ll d = extended1(b, a%b, x1, y1);\n    x = y1;\n    y = x1-y1*(a/b);\n\
    \    return d;\n}\n\n// Iterative version\nll extended2(ll a, ll b, ll &x, ll\
    \ &y) {\n    x = 1, y = 0;\n    ll x1 = 0, y1 = 1;\n    ll a1 = a, b1 = b;\n \
    \   while (b1) {\n        ll q = a1 / b1;\n        tie(x, x1) = make_tuple(x1,\
    \ x - q * x1);\n        tie(y, y1) = make_tuple(y1, y - q * y1);\n        tie(a1,\
    \ b1) = make_tuple(b1, a1 - q * b1);\n    }\n    return a1;\n}\n#line 5 \"NumberTheory/Math/Combination.h\"\
    \n\n// This modint only work for MOD is prime cuz using modulo inverse\n// using\
    \ mint = ModInt<MOD>;\n\n// vector<mint> fact;\n\n// void preprocess() {\n// \
    \    fact[0] = 1;\n//     for (int i = 1; i < (int)fact.size(); i++) {\n//   \
    \      fact[i] = fact[i-1] * i;\n//     }\n// }\n\n// mint comb(int n, int k)\
    \ {\n//     if (k < 0 || k > n) return 0; \n//     return fact[n] / (fact[n-k]\
    \ * fact[k]);\n// }\n// -----------------------------------------------------\n\
    \n// Using for n, k <= 1e6, m is prime and n < m < 2^31\nstruct Comb {\n    ll\
    \ m;\n    vector<int> fact, invFact;\n\n    Comb() {}\n    Comb(int maxn, ll _m)\
    \ : m(_m), fact(maxn+1), invFact(maxn+1) {\n        fact[0] = 1;\n        for\
    \ (int i = 1; i <= maxn; i++) fact[i] = (ll)fact[i-1] * i % m;\n        invFact[maxn]\
    \ = binPow(fact[maxn], m-2, m);\n        for (int i = maxn; i >= 1; i--) invFact[i-1]\
    \ = (ll)invFact[i] * i % m;\n    }\n\n    // C(n, k) = n! / (k! * (n-k)!)\n  \
    \  ll comb(int n, int k) {\n        if (k < 0 || k > n) return 0;\n        return\
    \ 1ll * fact[n] * invFact[k] % m * invFact[n-k] % m;\n    }\n\n    // P(n,k) =\
    \ n! / (n\u2212k)!\n    ll perm(int n, int k) {\n        if (k < 0 || k > n) return\
    \ 0;\n        return 1ll * fact[n] * invFact[n-k] % m;\n    }\n\n    // inv(i)\
    \ = (i-1)! / i! = 1/i\n    // modulo inverse of i\n    ll inv(int i) { return\
    \ i <= 0 ? 0 : 1ll * invFact[i] * fact[i-1] % m; }\n\n    // catalan(n) = C(2n,\
    \ n) / (n+1)\n    // require 2*n <= maxn\n    ll Catalan(int n) { return 1ll *\
    \ comb(2*n, n) * inv(n+1) % m; }\n};\n\n\n// Pascal triangle\n// Using for n *\
    \ k <= 1e7 or n,k <= 5000, O(1) per operation\nvector<vector<int>> preprocess(int\
    \ n, int k, int m) {\n    vector<vector<int>> C(n+1, vector<int>(k+1));\n    for\
    \ (int i = 0; i <= n; i++) {\n        C[i][0] = 1 % m;\n        for (int j = 1;\
    \ j <= min(i, k); j++) {\n            C[i][j] = (1ll * C[i-1][j-1] + C[i-1][j])\
    \ % m;\n        }\n    }\n    return C;\n}\n\n// m must be prime\n// fermat's\
    \ little theorem a^(m-2) \u2261 a^(-1)\nll inverse1(ll a, ll m) { return binPow(a,\
    \ m-2, m); }\n// m must be prime\n// base on extended euclid trick\nll inverse2(ll\
    \ a, ll m) { return a <= 1 ? a : m-m/a * inverse2(m % a, m) % m; }\n// m coprime\
    \ to a, gcd(a, m) = 1\n// extended euclid trick\nll inverse3(ll a, ll m) {\n \
    \   ll x, y;\n    extended2(a, m, x, y);\n    return (x % m + m) % m;\n}\n"
  code: "#include \"../../template.h\"\n#include \"../../Misc/ModInt.h\"\n#include\
    \ \"Binary_exponentiation.h\"\n#include \"Extended_euclid.h\"\n\n// This modint\
    \ only work for MOD is prime cuz using modulo inverse\n// using mint = ModInt<MOD>;\n\
    \n// vector<mint> fact;\n\n// void preprocess() {\n//     fact[0] = 1;\n//   \
    \  for (int i = 1; i < (int)fact.size(); i++) {\n//         fact[i] = fact[i-1]\
    \ * i;\n//     }\n// }\n\n// mint comb(int n, int k) {\n//     if (k < 0 || k\
    \ > n) return 0; \n//     return fact[n] / (fact[n-k] * fact[k]);\n// }\n// -----------------------------------------------------\n\
    \n// Using for n, k <= 1e6, m is prime and n < m < 2^31\nstruct Comb {\n    ll\
    \ m;\n    vector<int> fact, invFact;\n\n    Comb() {}\n    Comb(int maxn, ll _m)\
    \ : m(_m), fact(maxn+1), invFact(maxn+1) {\n        fact[0] = 1;\n        for\
    \ (int i = 1; i <= maxn; i++) fact[i] = (ll)fact[i-1] * i % m;\n        invFact[maxn]\
    \ = binPow(fact[maxn], m-2, m);\n        for (int i = maxn; i >= 1; i--) invFact[i-1]\
    \ = (ll)invFact[i] * i % m;\n    }\n\n    // C(n, k) = n! / (k! * (n-k)!)\n  \
    \  ll comb(int n, int k) {\n        if (k < 0 || k > n) return 0;\n        return\
    \ 1ll * fact[n] * invFact[k] % m * invFact[n-k] % m;\n    }\n\n    // P(n,k) =\
    \ n! / (n\u2212k)!\n    ll perm(int n, int k) {\n        if (k < 0 || k > n) return\
    \ 0;\n        return 1ll * fact[n] * invFact[n-k] % m;\n    }\n\n    // inv(i)\
    \ = (i-1)! / i! = 1/i\n    // modulo inverse of i\n    ll inv(int i) { return\
    \ i <= 0 ? 0 : 1ll * invFact[i] * fact[i-1] % m; }\n\n    // catalan(n) = C(2n,\
    \ n) / (n+1)\n    // require 2*n <= maxn\n    ll Catalan(int n) { return 1ll *\
    \ comb(2*n, n) * inv(n+1) % m; }\n};\n\n\n// Pascal triangle\n// Using for n *\
    \ k <= 1e7 or n,k <= 5000, O(1) per operation\nvector<vector<int>> preprocess(int\
    \ n, int k, int m) {\n    vector<vector<int>> C(n+1, vector<int>(k+1));\n    for\
    \ (int i = 0; i <= n; i++) {\n        C[i][0] = 1 % m;\n        for (int j = 1;\
    \ j <= min(i, k); j++) {\n            C[i][j] = (1ll * C[i-1][j-1] + C[i-1][j])\
    \ % m;\n        }\n    }\n    return C;\n}\n\n// m must be prime\n// fermat's\
    \ little theorem a^(m-2) \u2261 a^(-1)\nll inverse1(ll a, ll m) { return binPow(a,\
    \ m-2, m); }\n// m must be prime\n// base on extended euclid trick\nll inverse2(ll\
    \ a, ll m) { return a <= 1 ? a : m-m/a * inverse2(m % a, m) % m; }\n// m coprime\
    \ to a, gcd(a, m) = 1\n// extended euclid trick\nll inverse3(ll a, ll m) {\n \
    \   ll x, y;\n    extended2(a, m, x, y);\n    return (x % m + m) % m;\n}"
  dependsOn:
  - template.h
  - Misc/ModInt.h
  - NumberTheory/Math/Binary_exponentiation.h
  - NumberTheory/Math/Extended_euclid.h
  isVerificationFile: false
  path: NumberTheory/Math/Combination.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Binomial_coefficient_prime_mod.test.cpp
documentation_of: NumberTheory/Math/Combination.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Combination.h
- /library/NumberTheory/Math/Combination.h.html
title: NumberTheory/Math/Combination.h
---
