---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Big_Integer/BigInt_full.h
    title: Big_Integer/BigInt_full.h
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Addition_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Addition_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Difference_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Difference_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Division_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Division_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Multiplication_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Multiplication_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Multiplication_of_Big_Integers_II.test.cpp
    title: Big_Integer/Aizu/Multiplication_of_Big_Integers_II.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Remainder_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Remainder_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Yosupo/Addition_of_Big_Integers_full.test.cpp
    title: Big_Integer/Yosupo/Addition_of_Big_Integers_full.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
    title: Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Yosupo/Unit_test_math.test.cpp
    title: Big_Integer/Yosupo/Unit_test_math.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Aizu/aizu_ntl_1_d_euler_phi.test.cpp
    title: NumberTheory/Aizu/aizu_ntl_1_d_euler_phi.test.cpp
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/EulerPhi.h\"\n\n\nll eulerPhi(ll n) {\n \
    \   if (n == 0) return 0;\n    ll ans = n;\n    for (ll i = 2; i*i <= n; i++)\
    \ {\n        if (n % i == 0) {\n            ans -= ans / i;\n            while\
    \ (n % i == 0) n /= i;\n        }\n    }\n    if (n > 1) ans -= ans / n;\n   \
    \ return ans;\n}\n\n// optimize version using wheel 6k+1\nll eulerPhi2(ll n) {\n\
    \    if (n == 0) return 0;\n    ll ans = n;\n    for (ll p : {2, 3}) {\n     \
    \   if (n % p == 0) { \n            ans -= ans/p;\n            while (n % p ==\
    \ 0) n /= p;\n        }\n    }\n    for (ll i = 5; i*i <= n; i += 6) {\n     \
    \   if (n % i == 0) { \n            ans -= ans/i; \n            while (n % i ==\
    \ 0) n /= i;\n        }\n        if (n % (i+2)==0) {\n            ans -= ans/(i+2);\n\
    \            while (n % (i+2) == 0) n /= (i+2);\n        }\n    }\n    if (n >\
    \ 1) ans -= ans/n;\n    return ans;\n}\n\nvector<int> phi_from_1_to_n(int n) {\n\
    \    vector<int> phi(n + 1);\n    iota(all(phi), 0);\n    \n    for (int i = 2;\
    \ i <= n; i++) {\n        if (phi[i] == i) {\n            for (int j = i; j <=\
    \ n; j += i) {\n                phi[j] -= phi[j] / i;\n            }\n       \
    \ }\n    }\n    return phi;\n}\n\n// phi(a * b) = phi(a) * phi(b) / phi(gcd(a,\
    \ b)) * gcd(a, b)\n// int gcd = __gcd(a, b);\n// int phi[a*b] = (1ull * phi[a]\
    \ * phi[b] / phi[gcd] * gcd) % mod;\n"
  code: "#include \"../../template.h\"\n\n\nll eulerPhi(ll n) {\n    if (n == 0) return\
    \ 0;\n    ll ans = n;\n    for (ll i = 2; i*i <= n; i++) {\n        if (n % i\
    \ == 0) {\n            ans -= ans / i;\n            while (n % i == 0) n /= i;\n\
    \        }\n    }\n    if (n > 1) ans -= ans / n;\n    return ans;\n}\n\n// optimize\
    \ version using wheel 6k+1\nll eulerPhi2(ll n) {\n    if (n == 0) return 0;\n\
    \    ll ans = n;\n    for (ll p : {2, 3}) {\n        if (n % p == 0) { \n    \
    \        ans -= ans/p;\n            while (n % p == 0) n /= p;\n        }\n  \
    \  }\n    for (ll i = 5; i*i <= n; i += 6) {\n        if (n % i == 0) { \n   \
    \         ans -= ans/i; \n            while (n % i == 0) n /= i;\n        }\n\
    \        if (n % (i+2)==0) {\n            ans -= ans/(i+2);\n            while\
    \ (n % (i+2) == 0) n /= (i+2);\n        }\n    }\n    if (n > 1) ans -= ans/n;\n\
    \    return ans;\n}\n\nvector<int> phi_from_1_to_n(int n) {\n    vector<int> phi(n\
    \ + 1);\n    iota(all(phi), 0);\n    \n    for (int i = 2; i <= n; i++) {\n  \
    \      if (phi[i] == i) {\n            for (int j = i; j <= n; j += i) {\n   \
    \             phi[j] -= phi[j] / i;\n            }\n        }\n    }\n    return\
    \ phi;\n}\n\n// phi(a * b) = phi(a) * phi(b) / phi(gcd(a, b)) * gcd(a, b)\n//\
    \ int gcd = __gcd(a, b);\n// int phi[a*b] = (1ull * phi[a] * phi[b] / phi[gcd]\
    \ * gcd) % mod;"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: NumberTheory/Math/EulerPhi.h
  requiredBy:
  - Big_Integer/BigInt_full.h
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Big_Integer/Yosupo/Unit_test_math.test.cpp
  - Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
  - Big_Integer/Yosupo/Addition_of_Big_Integers_full.test.cpp
  - Big_Integer/Aizu/Remainder_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Difference_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Multiplication_of_Big_Integers_II.test.cpp
  - Big_Integer/Aizu/Addition_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Multiplication_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Division_of_Big_Integers.test.cpp
  - NumberTheory/Aizu/aizu_ntl_1_d_euler_phi.test.cpp
documentation_of: NumberTheory/Math/EulerPhi.h
layout: document
redirect_from:
- /library/NumberTheory/Math/EulerPhi.h
- /library/NumberTheory/Math/EulerPhi.h.html
title: NumberTheory/Math/EulerPhi.h
---
