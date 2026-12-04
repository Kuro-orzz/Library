---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Combination.h
    title: NumberTheory/Math/Combination.h
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Aizu/aizu_ntl_1_e_extended_euclid.test.cpp
    title: NumberTheory/Aizu/aizu_ntl_1_e_extended_euclid.test.cpp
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/Extended_euclid.h\"\n\n\nll extended1(ll\
    \ a, ll b, ll &x, ll &y) {\n    if (b == 0) {\n        x = 1, y = 0;\n       \
    \ return a;\n    }\n    ll x1, y1;\n    ll d = extended1(b, a%b, x1, y1);\n  \
    \  x = y1;\n    y = x1-y1*(a/b);\n    return d;\n}\n\n// Iterative version\nll\
    \ extended2(ll a, ll b, ll &x, ll &y) {\n    x = 1, y = 0;\n    ll x1 = 0, y1\
    \ = 1;\n    ll a1 = a, b1 = b;\n    while (b1) {\n        ll q = a1 / b1;\n  \
    \      tie(x, x1) = make_tuple(x1, x - q * x1);\n        tie(y, y1) = make_tuple(y1,\
    \ y - q * y1);\n        tie(a1, b1) = make_tuple(b1, a1 - q * b1);\n    }\n  \
    \  return a1;\n}\n"
  code: "#include \"../../template.h\"\n\n\nll extended1(ll a, ll b, ll &x, ll &y)\
    \ {\n    if (b == 0) {\n        x = 1, y = 0;\n        return a;\n    }\n    ll\
    \ x1, y1;\n    ll d = extended1(b, a%b, x1, y1);\n    x = y1;\n    y = x1-y1*(a/b);\n\
    \    return d;\n}\n\n// Iterative version\nll extended2(ll a, ll b, ll &x, ll\
    \ &y) {\n    x = 1, y = 0;\n    ll x1 = 0, y1 = 1;\n    ll a1 = a, b1 = b;\n \
    \   while (b1) {\n        ll q = a1 / b1;\n        tie(x, x1) = make_tuple(x1,\
    \ x - q * x1);\n        tie(y, y1) = make_tuple(y1, y - q * y1);\n        tie(a1,\
    \ b1) = make_tuple(b1, a1 - q * b1);\n    }\n    return a1;\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: NumberTheory/Math/Extended_euclid.h
  requiredBy:
  - NumberTheory/Math/Combination.h
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Binomial_coefficient_prime_mod.test.cpp
  - NumberTheory/Aizu/aizu_ntl_1_e_extended_euclid.test.cpp
documentation_of: NumberTheory/Math/Extended_euclid.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Extended_euclid.h
- /library/NumberTheory/Math/Extended_euclid.h.html
title: NumberTheory/Math/Extended_euclid.h
---
