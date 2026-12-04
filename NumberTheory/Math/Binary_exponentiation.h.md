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
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Combination_any_mod.h
    title: NumberTheory/Math/Combination_any_mod.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Divisors.h
    title: NumberTheory/Math/Divisors.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/MillerRabin.h
    title: NumberTheory/Math/MillerRabin.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Pollard_rho.h
    title: NumberTheory/Math/Pollard_rho.h
  - icon: ':warning:'
    path: NumberTheory/Math/Primality_test.h
    title: NumberTheory/Math/Primality_test.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Primitive_root.h
    title: NumberTheory/Math/Primitive_root.h
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Aizu/aizu_ntl_1_b_power_mod.test.cpp
    title: NumberTheory/Aizu/aizu_ntl_1_b_power_mod.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Binomial_coefficient.test.cpp
    title: NumberTheory/Yosupo/Binomial_coefficient.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Binomial_coefficient_prime_mod.test.cpp
    title: NumberTheory/Yosupo/Binomial_coefficient_prime_mod.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Factorize.test.cpp
    title: NumberTheory/Yosupo/Factorize.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Primality_test.test.cpp
    title: NumberTheory/Yosupo/Primality_test.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Primitive_root.test.cpp
    title: NumberTheory/Yosupo/Primitive_root.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Unit_test_math.test.cpp
    title: NumberTheory/Yosupo/Unit_test_math.test.cpp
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
    \    }\n    return res;\n}\n"
  code: "#include \"../../template.h\"\n\nusing u128 = __uint128_t;\nusing i128 =\
    \ __int128;\n\n// require: gcc/clang 64-bit, M < 10^18\n// a, b \xE2m th\xEC k\u1EBF\
    t qu\u1EA3 c\xF3 th\u1EC3 \xE2m\nll binMul(ll a, ll b, ll M) { return (i128)a\
    \ * b % M; }\n\n// long double trick\n// require: mantissa 64 bit, x86 gcc/clang,\
    \ M < 10^18\n// d\xF9ng khi c\u1EA7n t\u1ED1c \u0111\u1ED9\nll binMul2(ll a, ll\
    \ b, ll M) {\n    ll q = (ll)((long double)a * b / M);\n    ll r = (ll)((unsigned\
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
    \        a = (i128)a * a % M;\n        b /= 2;\n    }\n    return res;\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: NumberTheory/Math/Binary_exponentiation.h
  requiredBy:
  - NumberTheory/Math/Primitive_root.h
  - NumberTheory/Math/Combination_any_mod.h
  - NumberTheory/Math/Combination.h
  - NumberTheory/Math/Primality_test.h
  - NumberTheory/Math/Pollard_rho.h
  - NumberTheory/Math/MillerRabin.h
  - NumberTheory/Math/Divisors.h
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Unit_test_math.test.cpp
  - NumberTheory/Yosupo/Primality_test.test.cpp
  - NumberTheory/Yosupo/Factorize.test.cpp
  - NumberTheory/Yosupo/Primitive_root.test.cpp
  - NumberTheory/Yosupo/Binomial_coefficient.test.cpp
  - NumberTheory/Yosupo/Binomial_coefficient_prime_mod.test.cpp
  - NumberTheory/Aizu/aizu_ntl_1_b_power_mod.test.cpp
documentation_of: NumberTheory/Math/Binary_exponentiation.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Binary_exponentiation.h
- /library/NumberTheory/Math/Binary_exponentiation.h.html
title: NumberTheory/Math/Binary_exponentiation.h
---
