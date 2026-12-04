---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':warning:'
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
    \ 0;\n}\n#line 2 \"Graph/Shortest_path/Bfs_0-1.h\"\n\n// Graph\nint bfs01(int\
    \ s, int n, vector<vector<pii>> &g) {\n    vector<int> d(n+1, INT_MAX);\n    deque<int>\
    \ q; \n    q.push_front(s); \n    d[s] = 0;\n    while (!q.empty()){\n       \
    \ int u = q.front(); q.pop_front();\n        for (pii edge : g[u]){\n        \
    \    int v = edge.fi;\n            int w = edge.se;\n            if (w + d[u]\
    \ < d[v]){\n                d[v] = w + d[u];\n                if (!w) {\n    \
    \                q.push_front(v);\n                } else {\n                \
    \    q.push_back(v);\n                }\n            }\n        }\n    }\n   \
    \ return d[n];\n}\n\n\n// Matrix 0-1\nint dx[4] = {-1, 0, 0, 1};\nint dy[4] =\
    \ {0, -1, 1, 0};\n\nbool isValid(pii u, int n, int m) { return u.fi >= 0 && u.fi\
    \ < n && u.se >= 0 && u.se < m; }\n\nint bfs01(vector<vector<int>> &grid, int\
    \ n, int m) {\n    vector<vector<int>> d(n, vector<int>(m, INT_MAX));\n    deque<pii>\
    \ q;\n    q.push_front({0, 0});\n    d[0][0] = grid[0][0];\n    while (!q.empty())\
    \ {\n        pii u = q.front(); q.pop_front();\n        for (int i = 0; i < 4;\
    \ i++) {\n            pii v = {u.fi + dx[i] ,u.se + dy[i]};\n            if (!isValid(v,\
    \ n, m)) continue;\n            int w = grid[v.fi][v.se];\n            if (w +\
    \ d[u.fi][u.se] < d[v.fi][v.se]) {\n                d[v.fi][v.se] = w + d[u.fi][u.se];\n\
    \                if (!w) q.push_front(v);\n                else q.push_back(v);\n\
    \            }\n        }\n    }\n    return d[n-1][m-1];\n}\n"
  code: "#include \"../../template.h\"\n\n// Graph\nint bfs01(int s, int n, vector<vector<pii>>\
    \ &g) {\n    vector<int> d(n+1, INT_MAX);\n    deque<int> q; \n    q.push_front(s);\
    \ \n    d[s] = 0;\n    while (!q.empty()){\n        int u = q.front(); q.pop_front();\n\
    \        for (pii edge : g[u]){\n            int v = edge.fi;\n            int\
    \ w = edge.se;\n            if (w + d[u] < d[v]){\n                d[v] = w +\
    \ d[u];\n                if (!w) {\n                    q.push_front(v);\n   \
    \             } else {\n                    q.push_back(v);\n                }\n\
    \            }\n        }\n    }\n    return d[n];\n}\n\n\n// Matrix 0-1\nint\
    \ dx[4] = {-1, 0, 0, 1};\nint dy[4] = {0, -1, 1, 0};\n\nbool isValid(pii u, int\
    \ n, int m) { return u.fi >= 0 && u.fi < n && u.se >= 0 && u.se < m; }\n\nint\
    \ bfs01(vector<vector<int>> &grid, int n, int m) {\n    vector<vector<int>> d(n,\
    \ vector<int>(m, INT_MAX));\n    deque<pii> q;\n    q.push_front({0, 0});\n  \
    \  d[0][0] = grid[0][0];\n    while (!q.empty()) {\n        pii u = q.front();\
    \ q.pop_front();\n        for (int i = 0; i < 4; i++) {\n            pii v = {u.fi\
    \ + dx[i] ,u.se + dy[i]};\n            if (!isValid(v, n, m)) continue;\n    \
    \        int w = grid[v.fi][v.se];\n            if (w + d[u.fi][u.se] < d[v.fi][v.se])\
    \ {\n                d[v.fi][v.se] = w + d[u.fi][u.se];\n                if (!w)\
    \ q.push_front(v);\n                else q.push_back(v);\n            }\n    \
    \    }\n    }\n    return d[n-1][m-1];\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: Graph/Shortest_path/Bfs_0-1.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Graph/Shortest_path/Bfs_0-1.h
layout: document
redirect_from:
- /library/Graph/Shortest_path/Bfs_0-1.h
- /library/Graph/Shortest_path/Bfs_0-1.h.html
title: Graph/Shortest_path/Bfs_0-1.h
---
