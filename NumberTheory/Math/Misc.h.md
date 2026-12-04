---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Aizu/aizu_alds1_1_b_gcd.test.cpp
    title: NumberTheory/Aizu/aizu_alds1_1_b_gcd.test.cpp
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/Misc.h\"\n\n\n// for both negative + positive\
    \ val\nll GCD(ll a, ll b) {\n    a = llabs(a), b = llabs(b);\n    return (!b ?\
    \ a : GCD(b, a % b));\n}\n// Binary GCD (Stein's algorithm)\n// ll GCD(ll a, ll\
    \ b) {\n//     if (!a || !b) return a | b;\n//     int shift = __builtin_ctzll(a\
    \ | b);\n//     a >>= __builtin_ctzll(a);\n//     do {\n//         b >>= __builtin_ctzll(b);\n\
    //         if (a > b)\n//             swap(a, b);\n//         b -= a;\n//    \
    \ } while (b);\n//     return a << shift;\n// }\nll LCM(ll a, ll b) { return (!a\
    \ || !b) ? 0 : llabs(a / GCD(a, b) * b); }\n\n// Only positive\n// ll GCD(ll a,\
    \ ll b) { return (!b ? a : GCD(b, a % b)); }\n// ll LCM(ll a, ll b) { return a\
    \ / GCD(a, b) * b; }\n\n// logb(a)\ndouble log_base(ll a, ll b) { return log(a)\
    \ / log(b); }\n\n// use for 2 <= BASE <= 36\nstring decimal_to_base(ll n, int\
    \ BASE) {\n    if (!n) return \"0\";\n    bool neg = (n < 0 ? 1 : 0);\n    n =\
    \ llabs(n);\n    string num = \"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ\";\n    string\
    \ res;\n    while(n) {\n        res.push_back(num[n % BASE]);\n        n /= BASE;\n\
    \    }\n    if (neg) res += '-';\n    reverse(all(res));\n    return res;\n}\n\
    \n// any BASE to decimal\n// use ctype lib\nll convert_decimal(string s, int BASE)\
    \ {\n    auto val = [&](char c) { c = toupper(c); return (isdigit(c) ? c-'0' :\
    \ c-'A'+10); };\n    ll n = s.size(), p = 1, res = 0;\n    for (int i = n-1; i\
    \ >= 0; i--) {\n        res += val(s[i]) * p;\n        p = p * BASE;\n    }\n\
    \    return res;\n}\n"
  code: "#include \"../../template.h\"\n\n\n// for both negative + positive val\n\
    ll GCD(ll a, ll b) {\n    a = llabs(a), b = llabs(b);\n    return (!b ? a : GCD(b,\
    \ a % b));\n}\n// Binary GCD (Stein's algorithm)\n// ll GCD(ll a, ll b) {\n//\
    \     if (!a || !b) return a | b;\n//     int shift = __builtin_ctzll(a | b);\n\
    //     a >>= __builtin_ctzll(a);\n//     do {\n//         b >>= __builtin_ctzll(b);\n\
    //         if (a > b)\n//             swap(a, b);\n//         b -= a;\n//    \
    \ } while (b);\n//     return a << shift;\n// }\nll LCM(ll a, ll b) { return (!a\
    \ || !b) ? 0 : llabs(a / GCD(a, b) * b); }\n\n// Only positive\n// ll GCD(ll a,\
    \ ll b) { return (!b ? a : GCD(b, a % b)); }\n// ll LCM(ll a, ll b) { return a\
    \ / GCD(a, b) * b; }\n\n// logb(a)\ndouble log_base(ll a, ll b) { return log(a)\
    \ / log(b); }\n\n// use for 2 <= BASE <= 36\nstring decimal_to_base(ll n, int\
    \ BASE) {\n    if (!n) return \"0\";\n    bool neg = (n < 0 ? 1 : 0);\n    n =\
    \ llabs(n);\n    string num = \"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ\";\n    string\
    \ res;\n    while(n) {\n        res.push_back(num[n % BASE]);\n        n /= BASE;\n\
    \    }\n    if (neg) res += '-';\n    reverse(all(res));\n    return res;\n}\n\
    \n// any BASE to decimal\n// use ctype lib\nll convert_decimal(string s, int BASE)\
    \ {\n    auto val = [&](char c) { c = toupper(c); return (isdigit(c) ? c-'0' :\
    \ c-'A'+10); };\n    ll n = s.size(), p = 1, res = 0;\n    for (int i = n-1; i\
    \ >= 0; i--) {\n        res += val(s[i]) * p;\n        p = p * BASE;\n    }\n\
    \    return res;\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: NumberTheory/Math/Misc.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Unit_test_math.test.cpp
  - NumberTheory/Aizu/aizu_alds1_1_b_gcd.test.cpp
documentation_of: NumberTheory/Math/Misc.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Misc.h
- /library/NumberTheory/Math/Misc.h.html
title: NumberTheory/Math/Misc.h
---
