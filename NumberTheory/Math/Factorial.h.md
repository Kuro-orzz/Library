---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Unit_test_math.test.cpp
    title: NumberTheory/Yosupo/Unit_test_math.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://wiki.vnoi.info/translate/he/Wilsons-theorem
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/Factorial.h\"\n\n\n// https://wiki.vnoi.info/translate/he/Wilsons-theorem\n\
    // Wilson theorem\n// n > 1 is prime <=> (n-1)! \u2261 -1 (mod n)\n//\n// Proof:\n\
    //    a^(n-2) \u2261 a^(-1) (mod n) (Fermat's little theorem)\n// => a^(n-2) *\
    \ a \u2261 1 (mod n)\n// Set b = a^(n-2)\n// => ab \u2261 1 (mod n)\n//\n// Have\
    \ a = b <=> a^2 \u2261 1 (mod n) <=> a = 1 or a = n-1\n//\n// So if a = 2,3,...,n-2\
    \ then a != b\n// => we have (n-3)/2 distinct pairs (because with each a, b is\
    \ unique)\n// so we multiple all paris\n// => 2.3...(n-2) \u2261 1 (mod n)\n//\
    \ => (n-1)! \u2261 n-1 (mod n)\n\n// Proof by contradiction:\n// if n is not prime\
    \ => n have divisors in range [2, n)\n//                   => gcd((n-1)!, n) >\
    \ 1\n//                   => gcd(n-1, n) > 1 (contradiction)\n\n\n// use for small\
    \ prime p <= 46341\n// slow version\nint factmod0(int n, int p) {\n    vector<int>\
    \ f(p);\n    f[0] = 1;\n    for (int i = 1; i < p; i++) {\n        f[i] = f[i-1]\
    \ * i % p;\n    }\n    int res = 1;\n    while (n > 1) {\n        if ((n/p) %\
    \ 2) res = p - res;\n        res = res * f[n % p] % p;\n        n /= p;\n    }\n\
    \    return res;\n}\n\n\n// Optimize version using static to cache, can work with\
    \ multiple calling\nll factmod(ll n, ll p) {\n    static ll lastp = -1;\n    static\
    \ vector<ll> f;\n    if (p != lastp) {\n        lastp = p;\n        f.assign(p,\
    \ 1);\n        for (ll i = 1; i < p; i++) f[i] = f[i-1] * i % p;\n    }\n    ll\
    \ res = 1;\n    while (n > 1) {\n        if ((n/p) % 2) res = p - res;\n     \
    \   res = res * f[n % p] % p;\n        n /= p;\n    }\n    return res;\n}\n"
  code: "#include \"../../template.h\"\n\n\n// https://wiki.vnoi.info/translate/he/Wilsons-theorem\n\
    // Wilson theorem\n// n > 1 is prime <=> (n-1)! \u2261 -1 (mod n)\n//\n// Proof:\n\
    //    a^(n-2) \u2261 a^(-1) (mod n) (Fermat's little theorem)\n// => a^(n-2) *\
    \ a \u2261 1 (mod n)\n// Set b = a^(n-2)\n// => ab \u2261 1 (mod n)\n//\n// Have\
    \ a = b <=> a^2 \u2261 1 (mod n) <=> a = 1 or a = n-1\n//\n// So if a = 2,3,...,n-2\
    \ then a != b\n// => we have (n-3)/2 distinct pairs (because with each a, b is\
    \ unique)\n// so we multiple all paris\n// => 2.3...(n-2) \u2261 1 (mod n)\n//\
    \ => (n-1)! \u2261 n-1 (mod n)\n\n// Proof by contradiction:\n// if n is not prime\
    \ => n have divisors in range [2, n)\n//                   => gcd((n-1)!, n) >\
    \ 1\n//                   => gcd(n-1, n) > 1 (contradiction)\n\n\n// use for small\
    \ prime p <= 46341\n// slow version\nint factmod0(int n, int p) {\n    vector<int>\
    \ f(p);\n    f[0] = 1;\n    for (int i = 1; i < p; i++) {\n        f[i] = f[i-1]\
    \ * i % p;\n    }\n    int res = 1;\n    while (n > 1) {\n        if ((n/p) %\
    \ 2) res = p - res;\n        res = res * f[n % p] % p;\n        n /= p;\n    }\n\
    \    return res;\n}\n\n\n// Optimize version using static to cache, can work with\
    \ multiple calling\nll factmod(ll n, ll p) {\n    static ll lastp = -1;\n    static\
    \ vector<ll> f;\n    if (p != lastp) {\n        lastp = p;\n        f.assign(p,\
    \ 1);\n        for (ll i = 1; i < p; i++) f[i] = f[i-1] * i % p;\n    }\n    ll\
    \ res = 1;\n    while (n > 1) {\n        if ((n/p) % 2) res = p - res;\n     \
    \   res = res * f[n % p] % p;\n        n /= p;\n    }\n    return res;\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: NumberTheory/Math/Factorial.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Unit_test_math.test.cpp
documentation_of: NumberTheory/Math/Factorial.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Factorial.h
- /library/NumberTheory/Math/Factorial.h.html
title: NumberTheory/Math/Factorial.h
---
