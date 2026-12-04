---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Graph/Topological/dfs_topo.h
    title: Graph/Topological/dfs_topo.h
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/4/GRL_4_A
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/4/GRL_4_A
  bundledCode: "#line 1 \"Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp\"\n#define\
    \ PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/4/GRL_4_A\"\
    \r\n\r\n#line 2 \"template.h\"\n\r\n#include <bits/stdc++.h>\r\nusing namespace\
    \ std;\r\n \r\n#define ll long long\r\n#define MOD (ll)(1e9+7)\r\n#define all(x)\
    \ (x).begin(),(x).end()\r\n#define unique(x) x.erase(unique(all(x)), x.end())\r\
    \n\r\n#define vi vector<int>\r\n#define pii pair<int, int>\r\n#define pll pair<ll,\
    \ ll>\r\n#define fi first\r\n#define se second\r\n\r\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\r\
    \nll get_rand(ll r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\r\n\
    \r\nconst int mod = 998244353;\r\n\r\nvoid solve();\r\n\r\nint main() {\r\n  \
    \  // if (FILE* f = fopen(TASK \".inp\", \"r\")) {\r\n    //     fclose(f);\r\n\
    \    //     freopen(TASK \".inp\", \"r\", stdin);\r\n    //     freopen(TASK \"\
    .out\", \"w\", stdout);\r\n    // }\r\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\r\
    \n    // cin.exceptions(cin.failbit);\r\n    // int t; cin >> t;\r\n    // while(t--)\r\
    \n        solve();\r\n    cerr << \"\\nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC\
    \ << \"ms\" << '\\n';\r\n    return 0;\r\n}\n#line 2 \"Graph/Topological/dfs_topo.h\"\
    \n\r\n// color[u]: 0 not visit, 1 visiting, 2 visited \r\n// return false n\u1EBF\
    u g\u1EB7p chu tr\xECnh\r\nbool topo_dfs(int u, vector<vector<int>>& adj, vector<int>&\
    \ color, vector<int>& topo) {\r\n    color[u] = 1;\r\n    for (int v : adj[u])\
    \ {\r\n        if (color[v] == 1) return false;\r\n        if (!color[v] && !topo_dfs(v,\
    \ adj, color, topo)) return false;\r\n    }\r\n    color[u] = 2;\r\n    topo.push_back(u);\r\
    \n    return true;\r\n}\r\n\r\nvector<int> dfs_topo(int n, vector<vector<int>>&\
    \ adj) {\r\n    vector<int> color(n, 0), topo;\r\n    for (int i = 0; i < n; i++)\
    \ {\r\n        if (color[i]) continue;\r\n        if (!topo_dfs(i, adj, color,\
    \ topo)) return {};\r\n    }\r\n    reverse(topo.begin(), topo.end());\r\n   \
    \ return topo;\r\n}\n#line 5 \"Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp\"\
    \n\r\nvoid solve() {\r\n    int n, m; cin >> n >> m;\r\n    vector<vector<int>>\
    \ adj(n);\r\n    for (int i = 0; i < m; i++) {\r\n        int u, v; cin >> u >>\
    \ v;\r\n        adj[u].push_back(v);\r\n    }\r\n    cout << (dfs_topo(n, adj).empty()\
    \ ? 1 : 0) << '\\n';\r\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/4/GRL_4_A\"\
    \r\n\r\n#include \"../../template.h\"\r\n#include \"../Topological/dfs_topo.h\"\
    \r\n\r\nvoid solve() {\r\n    int n, m; cin >> n >> m;\r\n    vector<vector<int>>\
    \ adj(n);\r\n    for (int i = 0; i < m; i++) {\r\n        int u, v; cin >> u >>\
    \ v;\r\n        adj[u].push_back(v);\r\n    }\r\n    cout << (dfs_topo(n, adj).empty()\
    \ ? 1 : 0) << '\\n';\r\n}"
  dependsOn:
  - template.h
  - Graph/Topological/dfs_topo.h
  isVerificationFile: true
  path: Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
  requiredBy: []
  timestamp: '2026-12-04 10:25:00+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
layout: document
redirect_from:
- /verify/Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
- /verify/Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp.html
title: Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
---
