---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Graph/Aizu/aizu_grl_1_b_negative_cycle.test.cpp
    title: Graph/Aizu/aizu_grl_1_b_negative_cycle.test.cpp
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
    \ 0;\n}\n#line 2 \"Graph/Shortest_path/Bellman_ford.h\"\n\n// if exist negative\
    \ cycle d[S] = 1e18\n// else return shortest path\nvector<ll> negativeCycle(int\
    \ S, int n, vector<vector<pii>> &g){\n    vector<ll> d(n+1, 1e18);\n    d[S] =\
    \ 0;\n    for (int i = 0; i < n - 1; i++) {\n        for (int u = 0; u < n; u++)\
    \ {\n            for (auto [v, w] : g[u]) {\n                if (d[u] != 1e18)\
    \ {\n                    d[v] = min(d[v], d[u]+w);\n                }\n      \
    \      }\n        }\n    }\n    for (int i = 0; i < n; i++) {\n        for (int\
    \ u = 0; u < n; u++) {\n            for (auto [v, w] : g[u]) {\n             \
    \   if (d[u] != 1e18 && d[v] > d[u] + w) {\n                    d[S] = 1e18;\n\
    \                    return d;\n                }\n            }\n        }\n\
    \    }\n    return d;\n}\n"
  code: "#include \"../../template.h\"\n\n// if exist negative cycle d[S] = 1e18\n\
    // else return shortest path\nvector<ll> negativeCycle(int S, int n, vector<vector<pii>>\
    \ &g){\n    vector<ll> d(n+1, 1e18);\n    d[S] = 0;\n    for (int i = 0; i < n\
    \ - 1; i++) {\n        for (int u = 0; u < n; u++) {\n            for (auto [v,\
    \ w] : g[u]) {\n                if (d[u] != 1e18) {\n                    d[v]\
    \ = min(d[v], d[u]+w);\n                }\n            }\n        }\n    }\n \
    \   for (int i = 0; i < n; i++) {\n        for (int u = 0; u < n; u++) {\n   \
    \         for (auto [v, w] : g[u]) {\n                if (d[u] != 1e18 && d[v]\
    \ > d[u] + w) {\n                    d[S] = 1e18;\n                    return\
    \ d;\n                }\n            }\n        }\n    }\n    return d;\n}\n"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: Graph/Shortest_path/Bellman_ford.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Graph/Aizu/aizu_grl_1_b_negative_cycle.test.cpp
documentation_of: Graph/Shortest_path/Bellman_ford.h
layout: document
redirect_from:
- /library/Graph/Shortest_path/Bellman_ford.h
- /library/Graph/Shortest_path/Bellman_ford.h.html
title: Graph/Shortest_path/Bellman_ford.h
---
