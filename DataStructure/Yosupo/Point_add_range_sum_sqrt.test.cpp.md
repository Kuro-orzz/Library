---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/SqrtDecomposition/Sqrt.h
    title: DataStructure/SqrtDecomposition/Sqrt.h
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
    PROBLEM: https://judge.yosupo.jp/problem/point_add_range_sum
    links:
    - https://judge.yosupo.jp/problem/point_add_range_sum
  bundledCode: "#line 1 \"DataStructure/Yosupo/Point_add_range_sum_sqrt.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_add_range_sum\"\n\n\
    #line 2 \"template.h\"\n\n#include <bits/stdc++.h>\nusing namespace std;\n \n\
    #define ll long long\n#define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n\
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
    \ 0;\n}\n#line 2 \"DataStructure/SqrtDecomposition/Sqrt.h\"\n\nclass SimpleSqrt\
    \ {\npublic:\n    int n, block_sz;\n    vector<ll> a, block;\n\n    SimpleSqrt()\
    \ {}\n\n    SimpleSqrt(int _n): n(_n), a(_n, 0) {\n        block_sz = sqrt(_n);\n\
    \        block.resize(n / block_sz + 1);\n    }\n\n    SimpleSqrt(int _n, vector<ll>\
    \ &arr): n(_n), a(arr) {\n        block_sz = sqrt(n);\n        block.resize(n\
    \ / block_sz + 1);\n        int cnt = -1;\n        for(int i = 0; i < n; i++)\
    \ {\n            if(i % block_sz == 0) cnt++;\n            block[cnt] += arr[i];\n\
    \        }\n    }\n\n    ll query(int l, int r) {\n        ll sum = 0;\n     \
    \   for(int i = l; i <= r;) {\n            if(i % block_sz == 0 && i+block_sz-1\
    \ <= r) {\n                sum += block[i/block_sz];\n                i += block_sz;\n\
    \            } else {\n                sum += a[i];\n                i++;\n  \
    \          }\n        }\n        return sum;\n    }\n\n    void add(int pos, int\
    \ val) {\n        int idx = pos / block_sz;\n        block[idx] += val;\n    \
    \    a[pos] += val;\n    }\n};\n#line 5 \"DataStructure/Yosupo/Point_add_range_sum_sqrt.test.cpp\"\
    \n\nvoid solve() {\n    int n, q; cin >> n >> q;\n    vector<ll> a(n);\n    for\
    \ (auto &x : a) cin >> x;\n    SimpleSqrt s(n, a);                     // ch\u1EC9\
    \ s\u1ED1 t\u1EEB 0\n    while (q--) {\n        int type; cin >> type;\n     \
    \   if (type == 0) {\n            int p, x; cin >> p >> x;\n            s.add(p,\
    \ x);\n        } else {\n            int l, r; cin >> l >> r;\n            cout\
    \ << s.query(l, r - 1) << '\\n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_add_range_sum\"\n\
    \n#include \"../../template.h\"\n#include \"../SqrtDecomposition/Sqrt.h\"\n\n\
    void solve() {\n    int n, q; cin >> n >> q;\n    vector<ll> a(n);\n    for (auto\
    \ &x : a) cin >> x;\n    SimpleSqrt s(n, a);                     // ch\u1EC9 s\u1ED1\
    \ t\u1EEB 0\n    while (q--) {\n        int type; cin >> type;\n        if (type\
    \ == 0) {\n            int p, x; cin >> p >> x;\n            s.add(p, x);\n  \
    \      } else {\n            int l, r; cin >> l >> r;\n            cout << s.query(l,\
    \ r - 1) << '\\n';\n        }\n    }\n}\n"
  dependsOn:
  - template.h
  - DataStructure/SqrtDecomposition/Sqrt.h
  isVerificationFile: true
  path: DataStructure/Yosupo/Point_add_range_sum_sqrt.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Yosupo/Point_add_range_sum_sqrt.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Yosupo/Point_add_range_sum_sqrt.test.cpp
- /verify/DataStructure/Yosupo/Point_add_range_sum_sqrt.test.cpp.html
title: DataStructure/Yosupo/Point_add_range_sum_sqrt.test.cpp
---
