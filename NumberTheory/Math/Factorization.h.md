---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Combination_any_mod.h
    title: NumberTheory/Math/Combination_any_mod.h
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Aizu/aizu_ntl_1_a_prime_factor.test.cpp
    title: NumberTheory/Aizu/aizu_ntl_1_a_prime_factor.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Binomial_coefficient.test.cpp
    title: NumberTheory/Yosupo/Binomial_coefficient.test.cpp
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/Factorization.h\"\n\n\n// Can use for n <=\
    \ 10^18\n// 360 -> [2, 2, 2, 3, 3, 5]\nvector<ll> primeFactor(ll n) {\n    vector<ll>\
    \ factor;\n    for (int i : {2, 3, 5}) {\n        while (n % i == 0) {\n     \
    \       n /= i;\n            factor.push_back(i);\n        }\n    }\n    int inc[]\
    \ = {4, 2, 4, 2, 4, 6, 2, 6};\n    int j = 0;\n    ll lim = sqrtl(n);\n    while\
    \ (lim > 0 && lim > n / lim) lim--;\n    for (ll i = 7; i <= lim; i += inc[j%8],\
    \ j++) {\n        if (n % i) continue;\n        while(n % i == 0) {\n        \
    \    n /= i;\n            factor.push_back(i);\n        }\n        lim = sqrtl(n);\n\
    \        while (lim > 0 && lim > n / lim) lim--;\n    }\n    if (n > 1) factor.push_back(n);\n\
    \    return factor;\n}\n\n// [2, 2, 2, 3, 3, 5] -> [(2,3), (3,2), (5,1)]\nvector<pll>\
    \ primeFactorPow(ll n) {\n    vector<pll> res;\n    for (ll p : primeFactor(n))\n\
    \        if (!res.empty() && res.back().fi == p) res.back().se++;\n        else\
    \ res.push_back({p, 1});\n    return res;\n}\n\n"
  code: "#include \"../../template.h\"\n\n\n// Can use for n <= 10^18\n// 360 -> [2,\
    \ 2, 2, 3, 3, 5]\nvector<ll> primeFactor(ll n) {\n    vector<ll> factor;\n   \
    \ for (int i : {2, 3, 5}) {\n        while (n % i == 0) {\n            n /= i;\n\
    \            factor.push_back(i);\n        }\n    }\n    int inc[] = {4, 2, 4,\
    \ 2, 4, 6, 2, 6};\n    int j = 0;\n    ll lim = sqrtl(n);\n    while (lim > 0\
    \ && lim > n / lim) lim--;\n    for (ll i = 7; i <= lim; i += inc[j%8], j++) {\n\
    \        if (n % i) continue;\n        while(n % i == 0) {\n            n /= i;\n\
    \            factor.push_back(i);\n        }\n        lim = sqrtl(n);\n      \
    \  while (lim > 0 && lim > n / lim) lim--;\n    }\n    if (n > 1) factor.push_back(n);\n\
    \    return factor;\n}\n\n// [2, 2, 2, 3, 3, 5] -> [(2,3), (3,2), (5,1)]\nvector<pll>\
    \ primeFactorPow(ll n) {\n    vector<pll> res;\n    for (ll p : primeFactor(n))\n\
    \        if (!res.empty() && res.back().fi == p) res.back().se++;\n        else\
    \ res.push_back({p, 1});\n    return res;\n}\n\n"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: NumberTheory/Math/Factorization.h
  requiredBy:
  - NumberTheory/Math/Combination_any_mod.h
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Binomial_coefficient.test.cpp
  - NumberTheory/Aizu/aizu_ntl_1_a_prime_factor.test.cpp
documentation_of: NumberTheory/Math/Factorization.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Factorization.h
- /library/NumberTheory/Math/Factorization.h.html
title: NumberTheory/Math/Factorization.h
---
