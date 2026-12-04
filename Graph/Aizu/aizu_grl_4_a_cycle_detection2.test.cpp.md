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
    \ 0;\n}\n#line 2 \"Graph/Topological/dfs_topo.h\"\n\n// color[u]: 0 not visit,\
    \ 1 visiting, 2 visited \n// return false n\u1EBFu g\u1EB7p chu tr\xECnh\nbool\
    \ topo_dfs(int u, vector<vector<int>>& adj, vector<int>& color, vector<int>& topo)\
    \ {\n    color[u] = 1;\n    for (int v : adj[u]) {\n        if (color[v] == 1)\
    \ return false;\n        if (!color[v] && !topo_dfs(v, adj, color, topo)) return\
    \ false;\n    }\n    color[u] = 2;\n    topo.push_back(u);\n    return true;\n\
    }\n\nvector<int> dfs_topo(int n, vector<vector<int>>& adj) {\n    vector<int>\
    \ color(n, 0), topo;\n    for (int i = 0; i < n; i++) {\n        if (color[i])\
    \ continue;\n        if (!topo_dfs(i, adj, color, topo)) return {};\n    }\n \
    \   reverse(topo.begin(), topo.end());\n    return topo;\n}\n#line 5 \"Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp\"\
    \n\nvoid solve() {\n    int n, m; cin >> n >> m;\n    vector<vector<int>> adj(n);\n\
    \    for (int i = 0; i < m; i++) {\n        int u, v; cin >> u >> v;\n       \
    \ adj[u].push_back(v);\n    }\n    cout << (dfs_topo(n, adj).empty() ? 1 : 0)\
    \ << '\\n';\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/4/GRL_4_A\"\
    \n\n#include \"../../template.h\"\n#include \"../Topological/dfs_topo.h\"\n\n\
    void solve() {\n    int n, m; cin >> n >> m;\n    vector<vector<int>> adj(n);\n\
    \    for (int i = 0; i < m; i++) {\n        int u, v; cin >> u >> v;\n       \
    \ adj[u].push_back(v);\n    }\n    cout << (dfs_topo(n, adj).empty() ? 1 : 0)\
    \ << '\\n';\n}"
  dependsOn:
  - template.h
  - Graph/Topological/dfs_topo.h
  isVerificationFile: true
  path: Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
layout: document
redirect_from:
- /verify/Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
- /verify/Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp.html
title: Graph/Aizu/aizu_grl_4_a_cycle_detection2.test.cpp
---
