---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Graph/Aizu/aizu_grl_6_a_maximum_flow2.test.cpp
    title: Graph/Aizu/aizu_grl_6_a_maximum_flow2.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"Graph/Flow/MaxFlowEdmondsKarp.h\"\n// // vnoi version\n\
    // struct EdmondsKarp {\n//     int n;\n//     vector<vector<int>> adj;\n//  \
    \   vector<vector<ll>> c, f;\n//     vector<int> trace;\n\n//     EdmondsKarp(int\
    \ n) : n(n), adj(n + 1), c(n + 1, vector<ll>(n + 1, 0)), f(n + 1, vector<ll>(n\
    \ + 1, 0)) {}\n\n//     void addEdge(int u, int v, ll w) {\n//         adj[u].push_back(v);\n\
    //         adj[v].push_back(u);\n//         c[u][v] += w;\n//     }\n\n//    \
    \ bool bfs(int s, int t) {\n//         trace.assign(n + 1, 0);\n//         queue<int>\
    \ q;\n//         q.push(s);\n//         trace[s] = -1;\n//         while (!q.empty())\
    \ {\n//             int u = q.front(); q.pop();\n//             for (int v : adj[u])\
    \ {\n//                 if (trace[v] || c[u][v] - f[u][v] == 0) continue;\n//\
    \                 trace[v] = u;\n//                 q.push(v);\n//           \
    \  }\n//         }\n//         return trace[t] != 0;\n//     }\n\n//     ll maxFlow(int\
    \ s, int t) {\n//         ll res = 0;\n//         while (bfs(s, t)) {\n//    \
    \         ll delta = LLONG_MAX;\n//             for (int v = t; v != s; v = trace[v])\
    \ {\n//                 int u = trace[v];\n//                 delta = min(delta,\
    \ c[u][v] - f[u][v]);\n//             }\n//             for (int v = t; v != s;\
    \ v = trace[v]) {\n//                 int u = trace[v];\n//                 f[u][v]\
    \ += delta;\n//                 f[v][u] -= delta;\n//             }\n//      \
    \       res += delta;\n//         }\n//         return res;\n//     }\n\n//  \
    \   bool inA(int u) { return trace[u] != 0; }\n// };\n\n// optimize memory version\n\
    struct EdmondsKarp {\n    struct Edge {\n        int v, rev;\n        ll cap,\
    \ flow;\n    };\n    int n;\n    vector<vector<Edge>> g;\n    vector<int> trace,\
    \ id;\n\n    EdmondsKarp(int n) : n(n), g(n + 1) {}\n\n    void addEdge(int u,\
    \ int v, ll c) {\n        int iu = g[u].size(), iv = g[v].size() + (u == v);\n\
    \        g[u].push_back({v, iv, c, 0});\n        g[v].push_back({u, iu, 0, 0});\n\
    \    }\n\n    bool bfs(int s, int t) {\n        trace.assign(n + 1, -1);\n   \
    \     id.assign(n + 1, -1);\n        trace[s] = s;\n        queue<int> q; q.push(s);\n\
    \        while (!q.empty()) {\n            int u = q.front(); q.pop();\n     \
    \       for (int i = 0; i < (int)g[u].size(); i++) {\n                Edge &e\
    \ = g[u][i];\n                if (trace[e.v] != -1 || e.cap - e.flow == 0) continue;\n\
    \                trace[e.v] = u;\n                id[e.v] = i;\n             \
    \   q.push(e.v);\n                if (e.v == t) return true;\n            }\n\
    \        }\n        return trace[t] != -1;\n    }\n\n    ll maxFlow(int s, int\
    \ t) {\n        ll res = 0;\n        while (bfs(s, t)) {\n            ll delta\
    \ = LLONG_MAX;\n            for (int v = t; v != s; v = trace[v]) {\n        \
    \        Edge &e = g[trace[v]][id[v]];\n                delta = min(delta, e.cap\
    \ - e.flow);\n            }\n            for (int v = t; v != s; v = trace[v])\
    \ {\n                Edge &e = g[trace[v]][id[v]];\n                e.flow +=\
    \ delta;\n                g[v][e.rev].flow -= delta;\n            }\n        \
    \    res += delta;\n        }\n        return res;\n    }\n\n    bool inA(int\
    \ u) { return trace[u] != -1; }\n};\n"
  code: "// // vnoi version\n// struct EdmondsKarp {\n//     int n;\n//     vector<vector<int>>\
    \ adj;\n//     vector<vector<ll>> c, f;\n//     vector<int> trace;\n\n//     EdmondsKarp(int\
    \ n) : n(n), adj(n + 1), c(n + 1, vector<ll>(n + 1, 0)), f(n + 1, vector<ll>(n\
    \ + 1, 0)) {}\n\n//     void addEdge(int u, int v, ll w) {\n//         adj[u].push_back(v);\n\
    //         adj[v].push_back(u);\n//         c[u][v] += w;\n//     }\n\n//    \
    \ bool bfs(int s, int t) {\n//         trace.assign(n + 1, 0);\n//         queue<int>\
    \ q;\n//         q.push(s);\n//         trace[s] = -1;\n//         while (!q.empty())\
    \ {\n//             int u = q.front(); q.pop();\n//             for (int v : adj[u])\
    \ {\n//                 if (trace[v] || c[u][v] - f[u][v] == 0) continue;\n//\
    \                 trace[v] = u;\n//                 q.push(v);\n//           \
    \  }\n//         }\n//         return trace[t] != 0;\n//     }\n\n//     ll maxFlow(int\
    \ s, int t) {\n//         ll res = 0;\n//         while (bfs(s, t)) {\n//    \
    \         ll delta = LLONG_MAX;\n//             for (int v = t; v != s; v = trace[v])\
    \ {\n//                 int u = trace[v];\n//                 delta = min(delta,\
    \ c[u][v] - f[u][v]);\n//             }\n//             for (int v = t; v != s;\
    \ v = trace[v]) {\n//                 int u = trace[v];\n//                 f[u][v]\
    \ += delta;\n//                 f[v][u] -= delta;\n//             }\n//      \
    \       res += delta;\n//         }\n//         return res;\n//     }\n\n//  \
    \   bool inA(int u) { return trace[u] != 0; }\n// };\n\n// optimize memory version\n\
    struct EdmondsKarp {\n    struct Edge {\n        int v, rev;\n        ll cap,\
    \ flow;\n    };\n    int n;\n    vector<vector<Edge>> g;\n    vector<int> trace,\
    \ id;\n\n    EdmondsKarp(int n) : n(n), g(n + 1) {}\n\n    void addEdge(int u,\
    \ int v, ll c) {\n        int iu = g[u].size(), iv = g[v].size() + (u == v);\n\
    \        g[u].push_back({v, iv, c, 0});\n        g[v].push_back({u, iu, 0, 0});\n\
    \    }\n\n    bool bfs(int s, int t) {\n        trace.assign(n + 1, -1);\n   \
    \     id.assign(n + 1, -1);\n        trace[s] = s;\n        queue<int> q; q.push(s);\n\
    \        while (!q.empty()) {\n            int u = q.front(); q.pop();\n     \
    \       for (int i = 0; i < (int)g[u].size(); i++) {\n                Edge &e\
    \ = g[u][i];\n                if (trace[e.v] != -1 || e.cap - e.flow == 0) continue;\n\
    \                trace[e.v] = u;\n                id[e.v] = i;\n             \
    \   q.push(e.v);\n                if (e.v == t) return true;\n            }\n\
    \        }\n        return trace[t] != -1;\n    }\n\n    ll maxFlow(int s, int\
    \ t) {\n        ll res = 0;\n        while (bfs(s, t)) {\n            ll delta\
    \ = LLONG_MAX;\n            for (int v = t; v != s; v = trace[v]) {\n        \
    \        Edge &e = g[trace[v]][id[v]];\n                delta = min(delta, e.cap\
    \ - e.flow);\n            }\n            for (int v = t; v != s; v = trace[v])\
    \ {\n                Edge &e = g[trace[v]][id[v]];\n                e.flow +=\
    \ delta;\n                g[v][e.rev].flow -= delta;\n            }\n        \
    \    res += delta;\n        }\n        return res;\n    }\n\n    bool inA(int\
    \ u) { return trace[u] != -1; }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Graph/Flow/MaxFlowEdmondsKarp.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Graph/Aizu/aizu_grl_6_a_maximum_flow2.test.cpp
documentation_of: Graph/Flow/MaxFlowEdmondsKarp.h
layout: document
redirect_from:
- /library/Graph/Flow/MaxFlowEdmondsKarp.h
- /library/Graph/Flow/MaxFlowEdmondsKarp.h.html
title: Graph/Flow/MaxFlowEdmondsKarp.h
---
