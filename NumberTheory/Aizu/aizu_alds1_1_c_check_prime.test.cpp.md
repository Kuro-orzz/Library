---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/CheckPrime.h
    title: NumberTheory/Math/CheckPrime.h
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/1/ALDS1_1_C
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/1/ALDS1_1_C
  bundledCode: "#line 1 \"NumberTheory/Aizu/aizu_alds1_1_c_check_prime.test.cpp\"\n\
    #define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/1/ALDS1_1_C\"\
    \n\n#line 2 \"template.h\"\n\n#include <bits/stdc++.h>\nusing namespace std;\n\
    \ \n#define ll long long\n#define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n\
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/CheckPrime.h\"\n\n\nbool BruteForce(ll n)\
    \ {\n    if (n == 2 || n == 3) return true;\n    if (n <= 1 || n % 2 == 0 || n\
    \ % 3 == 0) return false;\n    ll lim = sqrtl(n);\n    while (lim > 0 && lim >\
    \ n / lim) lim--;\n    for (ll i = 5; i <= lim; i += 6) {\n        if (n % i ==\
    \ 0 || n % (i+2) == 0) return false;\n    }\n    return true;\n}\n\n// https://codeforces.com/blog/entry/91632\n\
    ll Meissel(ll n) {\n    vector<ll> v;\n    for (ll i = 1; i*i <= n; i++) {\n \
    \       v.push_back(i);\n        v.push_back(n / i);\n    }\n    sort(all(v));\n\
    \    unique(v);\n    ll sq = sqrt(n);\n    auto geti = [&](ll x) {\n        if\
    \ (x <= sq) return x-1;\n        return (int)v.size() - n / x;\n    };\n    vector<ll>\
    \ dp = v;\n    ll a = 0;\n    for (ll p = 2; p*p <= n; p++) {\n        if (dp[geti(p)]\
    \ == dp[geti(p-1)]) continue;\n        a++;\n        for (int i = (int)v.size()-1;\
    \ i >= 0; i--) {\n            if (v[i] < p * p) break;\n            dp[i] -= dp[geti(v[i]\
    \ / p)] - a;\n        }\n    }\n    return dp[geti(n)] - 1;\n}\n#line 5 \"NumberTheory/Aizu/aizu_alds1_1_c_check_prime.test.cpp\"\
    \n\nvoid solve() {\n    int n; cin >> n;\n    int cnt = 0;\n    while (n--) {\n\
    \        ll x; cin >> x;\n        cnt += BruteForce(x);\n    }\n    cout << cnt\
    \ << '\\n';\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ALDS1/1/ALDS1_1_C\"\
    \n\n#include \"../../template.h\"\n#include \"../Math/CheckPrime.h\"\n\nvoid solve()\
    \ {\n    int n; cin >> n;\n    int cnt = 0;\n    while (n--) {\n        ll x;\
    \ cin >> x;\n        cnt += BruteForce(x);\n    }\n    cout << cnt << '\\n';\n\
    }"
  dependsOn:
  - template.h
  - NumberTheory/Math/CheckPrime.h
  isVerificationFile: true
  path: NumberTheory/Aizu/aizu_alds1_1_c_check_prime.test.cpp
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: NumberTheory/Aizu/aizu_alds1_1_c_check_prime.test.cpp
layout: document
redirect_from:
- /verify/NumberTheory/Aizu/aizu_alds1_1_c_check_prime.test.cpp
- /verify/NumberTheory/Aizu/aizu_alds1_1_c_check_prime.test.cpp.html
title: NumberTheory/Aizu/aizu_alds1_1_c_check_prime.test.cpp
---
