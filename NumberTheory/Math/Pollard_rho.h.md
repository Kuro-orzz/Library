---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Binary_exponentiation.h
    title: NumberTheory/Math/Binary_exponentiation.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/MillerRabin.h
    title: NumberTheory/Math/MillerRabin.h
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Primitive_root.h
    title: NumberTheory/Math/Primitive_root.h
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Factorize.test.cpp
    title: NumberTheory/Yosupo/Factorize.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Primitive_root.test.cpp
    title: NumberTheory/Yosupo/Primitive_root.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://wiki.vnoi.info/algo/math/integer-factorization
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/Binary_exponentiation.h\"\n\nusing u128 =\
    \ __uint128_t;\nusing i128 = __int128;\n\n// require: gcc/clang 64-bit, M < 10^18\n\
    // a, b \xE2m th\xEC k\u1EBFt qu\u1EA3 c\xF3 th\u1EC3 \xE2m\nll binMul(ll a, ll\
    \ b, ll M) { return (i128)a * b % M; }\n\n// long double trick\n// require: mantissa\
    \ 64 bit, x86 gcc/clang, M < 10^18\n// d\xF9ng khi c\u1EA7n t\u1ED1c \u0111\u1ED9\
    \nll binMul2(ll a, ll b, ll M) {\n    ll q = (ll)((long double)a * b / M);\n \
    \   ll r = (ll)((unsigned ll)a * b - (unsigned ll)q * M);\n    return r < 0 ?\
    \ r + M : (r >= M ? r - M : r);\n}\n\n// nh\xE2n \u1EA4n \u0110\u1ED9\n// require:\
    \ M < 10^18, b >= 0\nll binMul3(ll a, ll b, ll M) {\n    unsigned ll ua = ((a\
    \ % M) + M) % M, ub = b, um = M, res = 0;\n    while (ub) {\n        if (ub &\
    \ 1) { res += ua; if (res >= um) res -= um; }\n        ua <<= 1; if (ua >= um)\
    \ ua -= um;\n        ub >>= 1;\n    }\n    return res;\n}\n\n// nh\xE2n \u1EA4\
    n \u0110\u1ED9 \u0111\u1EC7 quy\n// require: M < 10^18\nll binMul4(ll a, ll b,\
    \ ll M) {\n    if (!b) return 0;\n    ll x = binMul4(a, b / 2, M);\n    if (b\
    \ & 1) return (2 * x + a) % M;\n    return 2 * x % M;\n}\n\nll binPow(ll a, ll\
    \ b, ll M) {\n    a %= M;\n    ll res = 1 % M;\n    while (b) {\n        if (b\
    \ & 1) res = (i128)res * a % M;\n        a = (i128)a * a % M;\n        b /= 2;\n\
    \    }\n    return res;\n}\n#line 3 \"NumberTheory/Math/MillerRabin.h\"\n\n\n\
    bool millerTest(ll a, ll n, ll k, ll m) {\n    ll mod = binPow(a, m, n);\n   \
    \ if (mod == 1 || mod == n - 1) return true;\n    for (int l = 1; l < k; l++)\
    \ {\n        mod = (u128)mod * mod % n;\n        if (mod == n - 1) return true;\n\
    \    }\n    return false;\n}\n\n// Miller rabin\nbool MillerRabin0(ll n) {\n \
    \   if (n < 4) return n == 2 || n == 3;\n    if (n % 2 == 0) return false;\n \
    \   ll k = 0, m = n - 1;\n    while(m % 2 == 0) {\n        m /= 2;\n        k++;\n\
    \    }\n    for (int i = 0; i < 5; i++) {\n        ll a = get_rand(n-3) + 2;\n\
    \        if (!millerTest(a, n, k, m)) return false;\n    }\n    return true;\n\
    }\n\n// Miller Rabin deterministic version\nbool MillerRabin(ll n) {\n    if (n\
    \ <= 1) return false;\n    ll k = 0, m = n-1;\n    while (m % 2 == 0) {\n    \
    \    m /= 2;\n        k++;\n    }\n    for (int a : {2, 3, 5, 7, 11, 13, 17, 19,\
    \ 23, 29, 31, 37}) {\n        if (n == a) return true;\n        if (!millerTest(a,\
    \ n, k, m)) return false;\n    }\n    return true;\n}\n#line 3 \"NumberTheory/Math/Pollard_rho.h\"\
    \n\n\n\n// https://wiki.vnoi.info/algo/math/integer-factorization\n// pollard's\
    \ rho, brent variant\n// the polynomial and the start point MUST be random, a\
    \ fixed one can gets hacked\n// return one non trivial divisor, require n composite\n\
    // expected O(n^(1/4))\nll pollardRho(ll n) {\n    if (n % 2 == 0) return 2;\n\
    \    while (true) {\n        ll c = 1 + get_rand(n-1), x = get_rand(n), prod =\
    \ 2, step = 30;\n        auto f = [&](ll v) { return (ll)(((i128)v * v + c) %\
    \ n); };\n        ll y = f(x);\n        while (step % 40 || __gcd(prod, n) ==\
    \ 1) {\n            if (x == y) break;\n            ll q = binMul(prod, x > y\
    \ ? x - y : y - x, n);\n            if (q) prod = q;\n            x = f(x);\n\
    \            y = f(f(y));\n            step++;\n        }\n        ll d = __gcd(prod,\
    \ n);\n        if (d != 1 && d != n) return d;\n    }\n}\n\n// same output as\
    \ primeFactor (sorted, with multiplicity) but O(n^(1/4))\n// use for 1 <= n <=\
    \ 1e18\nvector<ll> primeFactorFast(ll n) {\n    if (n == 1) return {};\n    if\
    \ (MillerRabin(n)) return {n};\n    ll d = pollardRho(n);\n    vector<ll> l =\
    \ primeFactorFast(d), r = primeFactorFast(n / d);\n    l.insert(l.end(), all(r));\n\
    \    sort(all(l));\n    return l;\n}\n"
  code: "#include \"../../template.h\"\n#include \"MillerRabin.h\"\n\n\n\n// https://wiki.vnoi.info/algo/math/integer-factorization\n\
    // pollard's rho, brent variant\n// the polynomial and the start point MUST be\
    \ random, a fixed one can gets hacked\n// return one non trivial divisor, require\
    \ n composite\n// expected O(n^(1/4))\nll pollardRho(ll n) {\n    if (n % 2 ==\
    \ 0) return 2;\n    while (true) {\n        ll c = 1 + get_rand(n-1), x = get_rand(n),\
    \ prod = 2, step = 30;\n        auto f = [&](ll v) { return (ll)(((i128)v * v\
    \ + c) % n); };\n        ll y = f(x);\n        while (step % 40 || __gcd(prod,\
    \ n) == 1) {\n            if (x == y) break;\n            ll q = binMul(prod,\
    \ x > y ? x - y : y - x, n);\n            if (q) prod = q;\n            x = f(x);\n\
    \            y = f(f(y));\n            step++;\n        }\n        ll d = __gcd(prod,\
    \ n);\n        if (d != 1 && d != n) return d;\n    }\n}\n\n// same output as\
    \ primeFactor (sorted, with multiplicity) but O(n^(1/4))\n// use for 1 <= n <=\
    \ 1e18\nvector<ll> primeFactorFast(ll n) {\n    if (n == 1) return {};\n    if\
    \ (MillerRabin(n)) return {n};\n    ll d = pollardRho(n);\n    vector<ll> l =\
    \ primeFactorFast(d), r = primeFactorFast(n / d);\n    l.insert(l.end(), all(r));\n\
    \    sort(all(l));\n    return l;\n}"
  dependsOn:
  - template.h
  - NumberTheory/Math/MillerRabin.h
  - NumberTheory/Math/Binary_exponentiation.h
  isVerificationFile: false
  path: NumberTheory/Math/Pollard_rho.h
  requiredBy:
  - NumberTheory/Math/Primitive_root.h
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Factorize.test.cpp
  - NumberTheory/Yosupo/Primitive_root.test.cpp
documentation_of: NumberTheory/Math/Pollard_rho.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Pollard_rho.h
- /library/NumberTheory/Math/Pollard_rho.h.html
title: NumberTheory/Math/Pollard_rho.h
---
