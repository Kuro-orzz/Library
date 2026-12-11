---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/Fenwick/Fenwick.h
    title: DataStructure/Fenwick/Fenwick.h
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_E
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_E
  bundledCode: "#line 1 \"DataStructure/Aizu/aizu_dsl_2_e_fenwick_range_add.test.cpp\"\
    \n#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_E\"\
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
    \ 0;\n}\n#line 2 \"DataStructure/Fenwick/Fenwick.h\"\n\ntemplate <typename T>\n\
    struct Fenwick{\n    int n;\n    vector<T> fen;\n\n    Fenwick() {}\n    Fenwick(int\
    \ _n): n(_n), fen(_n+1) {}\n\n    void update(int pos, T val) {\n        for (;\
    \ pos <= n; pos += pos & -pos) {\n            fen[pos] += val;\n        }\n  \
    \  }\n\n    T get(int pos) {\n        T ans = 0;\n        for (; pos > 0; pos\
    \ -= pos & -pos) {\n            ans += fen[pos];\n        }\n        return ans;\n\
    \    }\n\n    T get(int l, int r) {\n        return get(r) - get(l - 1);\n   \
    \ }\n\n    void update_range(int l, int r, T val){\n        update(l, val);\n\
    \        update(r+1, -val);\n    }\n\n    void reset() {\n        fill(all(fen),\
    \ T(0));\n    }\n};\n#line 5 \"DataStructure/Aizu/aizu_dsl_2_e_fenwick_range_add.test.cpp\"\
    \n\n// Range Add Query: c\u1ED9ng x v\xE0o a[s..t], h\u1ECFi a[i] => update_range\
    \ + get(i)\n\nvoid solve() {\n    int n, q; cin >> n >> q;\n    Fenwick<ll> BIT(n);\n\
    \    while (q--) {\n        int type; cin >> type;\n        if (type == 0) {\n\
    \            int s, t, x; cin >> s >> t >> x;\n            BIT.update_range(s,\
    \ t, x);\n        } else {\n            int i; cin >> i;\n            cout <<\
    \ BIT.get(i) << '\\n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_E\"\
    \n\n#include \"../../template.h\"\n#include \"../Fenwick/Fenwick.h\"\n\n// Range\
    \ Add Query: c\u1ED9ng x v\xE0o a[s..t], h\u1ECFi a[i] => update_range + get(i)\n\
    \nvoid solve() {\n    int n, q; cin >> n >> q;\n    Fenwick<ll> BIT(n);\n    while\
    \ (q--) {\n        int type; cin >> type;\n        if (type == 0) {\n        \
    \    int s, t, x; cin >> s >> t >> x;\n            BIT.update_range(s, t, x);\n\
    \        } else {\n            int i; cin >> i;\n            cout << BIT.get(i)\
    \ << '\\n';\n        }\n    }\n}\n"
  dependsOn:
  - template.h
  - DataStructure/Fenwick/Fenwick.h
  isVerificationFile: true
  path: DataStructure/Aizu/aizu_dsl_2_e_fenwick_range_add.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Aizu/aizu_dsl_2_e_fenwick_range_add.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Aizu/aizu_dsl_2_e_fenwick_range_add.test.cpp
- /verify/DataStructure/Aizu/aizu_dsl_2_e_fenwick_range_add.test.cpp.html
title: DataStructure/Aizu/aizu_dsl_2_e_fenwick_range_add.test.cpp
---
