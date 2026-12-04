---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp
    title: Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"Graph/Flow/MaxFlowDinic.h\"\n// // vnoi version\n// struct\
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
    \ -1; }\n};\n"
  code: "// // vnoi version\n// struct Dinic {\n//     int n;\n//     vector<vector<int>>\
    \ adj;\n//     vector<vector<ll>> c, f;\n//     vector<int> d, ptr;\n\n//    \
    \ Dinic(int n) : n(n), adj(n + 1), c(n + 1, vector<ll>(n + 1, 0)), f(n + 1, vector<ll>(n\
    \ + 1, 0)) {}\n\n//     void addEdge(int u, int v, ll w) {\n//         adj[u].push_back(v);\n\
    //         adj[v].push_back(u);\n//         c[u][v] += w;\n//     }\n\n//    \
    \ bool bfs(int s, int t) {\n//         d.assign(n + 1, -1);\n//         d[s] =\
    \ 0;\n//         queue<int> q; q.push(s);\n//         while (!q.empty()) {\n//\
    \             int u = q.front(); q.pop();\n//             for (int v : adj[u])\
    \ {\n//                 if (d[v] != -1 || c[u][v] - f[u][v] == 0) continue;\n\
    //                 d[v] = d[u] + 1;\n//                 q.push(v);\n//       \
    \      }\n//         }\n//         return d[t] != -1;\n//     }\n\n//     ll dfs(int\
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
    \ -1; }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Graph/Flow/MaxFlowDinic.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Graph/Aizu/aizu_grl_6_a_maximum_flow.test.cpp
documentation_of: Graph/Flow/MaxFlowDinic.h
layout: document
redirect_from:
- /library/Graph/Flow/MaxFlowDinic.h
- /library/Graph/Flow/MaxFlowDinic.h.html
title: Graph/Flow/MaxFlowDinic.h
---
