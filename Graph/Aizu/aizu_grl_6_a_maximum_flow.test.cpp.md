---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Graph/Flow/MaxFlowDinic.h
    title: Graph/Flow/MaxFlowDinic.h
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_A
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_A
  bundledCode: "#line 1 \"Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp\"\n#define\
    \ PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_A\"\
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
    \ 0;\n}\n#line 1 \"Graph/Flow/MaxFlowDinic.h\"\n// // vnoi version\n// struct\
    \ Dinic {\n//     int n;\n//     vector<vector<int>> adj;\n//     vector<vector<ll>>\
    \ c, f;\n//     vector<int> d, ptr;\n\n//     Dinic(int n) : n(n), adj(n + 1),\
    \ c(n + 1, vector<ll>(n + 1, 0)), f(n + 1, vector<ll>(n + 1, 0)) {}\n\n//    \
    \ void addEdge(int u, int v, ll w) {\n//         adj[u].push_back(v);\n//    \
    \     adj[v].push_back(u);\n//         c[u][v] += w;\n//     }\n\n//     bool\
    \ bfs(int s, int t) {\n//         d.assign(n + 1, -1);\n//         d[s] = 0;\n\
    //         queue<int> q; q.push(s);\n//         while (!q.empty()) {\n//     \
    \        int u = q.front(); q.pop();\n//             for (int v : adj[u]) {\n\
    //                 if (d[v] != -1 || c[u][v] - f[u][v] == 0) continue;\n//   \
    \              d[v] = d[u] + 1;\n//                 q.push(v);\n//           \
    \  }\n//         }\n//         return d[t] != -1;\n//     }\n\n//     ll dfs(int\
    \ u, int t, ll delta) {\n//         if (u == t) return delta;\n//         for\
    \ (; ptr[u] < (int)adj[u].size(); ptr[u]++) {\n//             int v = adj[u][ptr[u]];\n\
    //             if (d[v] != d[u] + 1 || c[u][v] - f[u][v] == 0) continue;\n// \
    \            ll got = dfs(v, t, min(delta, c[u][v] - f[u][v]));\n//          \
    \   if (got == 0) continue;\n//             f[u][v] += got;\n//             f[v][u]\
    \ -= got;\n//             return got;\n//         }\n//         return 0;\n//\
    \     }\n\n//     ll maxFlow(int s, int t) {\n//         ll res = 0;\n//     \
    \    while (bfs(s, t)) {\n//             ptr.assign(n + 1, 0);\n//           \
    \  while (ll delta = dfs(s, t, LLONG_MAX)) res += delta;\n//         }\n//   \
    \      return res;\n//     }\n\n//     bool inA(int u) { return d[u] != -1; }\n\
    // };\n\n// optimize memory version\nstruct Dinic {\n    struct Edge {\n     \
    \   int v, rev;\n        ll cap, flow;\n    };\n    int n;\n    vector<vector<Edge>>\
    \ g;\n    vector<int> d, ptr;\n\n    Dinic(int n) : n(n), g(n + 1) {}\n\n    void\
    \ addEdge(int u, int v, ll c) {\n        int iu = g[u].size(), iv = g[v].size()\
    \ + (u == v);\n        g[u].push_back({v, iv, c, 0});\n        g[v].push_back({u,\
    \ iu, 0, 0});\n    }\n\n    bool bfs(int s, int t) {\n        d.assign(n + 1,\
    \ -1);\n        d[s] = 0;\n        queue<int> q; q.push(s);\n        while (!q.empty())\
    \ {\n            int u = q.front(); q.pop();\n            for (Edge &e : g[u])\
    \ {\n                if (d[e.v] != -1 || e.cap - e.flow == 0) continue;\n    \
    \            d[e.v] = d[u] + 1;\n                q.push(e.v);\n            }\n\
    \        }\n        return d[t] != -1;\n    }\n\n    ll dfs(int u, int t, ll delta)\
    \ {\n        if (u == t) return delta;\n        for (; ptr[u] < (int)g[u].size();\
    \ ptr[u]++) {\n            Edge &e = g[u][ptr[u]];\n            if (d[e.v] !=\
    \ d[u] + 1 || e.cap - e.flow == 0) continue;\n            ll got = dfs(e.v, t,\
    \ min(delta, e.cap - e.flow));\n            if (got == 0) continue;\n        \
    \    e.flow += got;\n            g[e.v][e.rev].flow -= got;\n            return\
    \ got;\n        }\n        return 0;\n    }\n\n    ll maxFlow(int s, int t) {\n\
    \        ll res = 0;\n        while (bfs(s, t)) {\n            ptr.assign(n +\
    \ 1, 0);\n            while (ll delta = dfs(s, t, LLONG_MAX)) res += delta;\n\
    \        }\n        return res;\n    }\n\n    bool inA(int u) { return d[u] !=\
    \ -1; }\n};\n#line 5 \"Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp\"\n\nvoid\
    \ solve() {\n    int n, m; cin >> n >> m;\n    Dinic mxFlow(n);\n    for (int\
    \ i = 0; i < m; i++) {\n        int u, v, w; cin >> u >> v >> w;\n        mxFlow.addEdge(u,\
    \ v, w);\n    }\n    cout << mxFlow.maxFlow(0, n-1) << '\\n';\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_A\"\
    \n\n#include \"../../template.h\"\n#include \"../Flow/MaxFlowDinic.h\"\n\nvoid\
    \ solve() {\n    int n, m; cin >> n >> m;\n    Dinic mxFlow(n);\n    for (int\
    \ i = 0; i < m; i++) {\n        int u, v, w; cin >> u >> v >> w;\n        mxFlow.addEdge(u,\
    \ v, w);\n    }\n    cout << mxFlow.maxFlow(0, n-1) << '\\n';\n}"
  dependsOn:
  - template.h
  - Graph/Flow/MaxFlowDinic.h
  isVerificationFile: true
  path: Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp
layout: document
redirect_from:
- /verify/Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp
- /verify/Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp.html
title: Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp
---
