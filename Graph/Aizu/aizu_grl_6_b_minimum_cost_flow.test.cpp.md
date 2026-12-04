---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Graph/Flow/MinCostFlow.h
    title: Graph/Flow/MinCostFlow.h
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B
  bundledCode: "#line 1 \"Graph/Aizu/aizu_grl_6_b_minimum_cost_flow.test.cpp\"\n#define\
    \ PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B\"\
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
    \ 0;\n}\n#line 1 \"Graph/Flow/MinCostFlow.h\"\n// // spfa version\n// struct MinCostFlow\
    \ {\n//     struct Edge {\n//         int v, rev;\n//         ll cap, flow, cost;\n\
    //     };\n//     const ll INF = LLONG_MAX / 4;\n//     int n;\n//     vector<vector<Edge>>\
    \ g;\n//     vector<ll> d;\n//     vector<int> trace, id;\n//     vector<bool>\
    \ inq;\n\n//     MinCostFlow(int n) : n(n), g(n + 1) {}\n\n//     void addEdge(int\
    \ u, int v, ll cap, ll cost) {\n//         int iu = g[u].size(), iv = g[v].size()\
    \ + (u == v);\n//         g[u].push_back({v, iv, cap, 0, cost});\n//         g[v].push_back({u,\
    \ iu, 0, 0, -cost});\n//     }\n\n//     bool spfa(int s, int t) {\n//       \
    \  d.assign(n + 1, INF);\n//         trace.assign(n + 1, -1), id.assign(n + 1,\
    \ -1), inq.assign(n + 1, false);\n//         queue<int> q;\n//         d[s] =\
    \ 0, q.push(s), inq[s] = true;\n//         while (!q.empty()) {\n//          \
    \   int u = q.front(); q.pop();\n//             inq[u] = false;\n//          \
    \   for (int i = 0; i < (int)g[u].size(); i++) {\n//                 Edge &e =\
    \ g[u][i];\n//                 if (e.cap - e.flow == 0 || d[u] + e.cost >= d[e.v])\
    \ continue;\n//                 d[e.v] = d[u] + e.cost;\n//                 trace[e.v]\
    \ = u, id[e.v] = i;\n//                 if (!inq[e.v]) inq[e.v] = true, q.push(e.v);\n\
    //             }\n//         }\n//         return d[t] < INF;\n//     }\n\n//\
    \     pair<ll, ll> minCostFlow(int s, int t, ll k = LLONG_MAX) {\n//         ll\
    \ flow = 0, cost = 0;\n//         while (flow < k && spfa(s, t)) {\n//       \
    \      ll delta = k - flow;\n//             for (int v = t; v != s; v = trace[v])\
    \ {\n//                 Edge &e = g[trace[v]][id[v]];\n//                 delta\
    \ = min(delta, e.cap - e.flow);\n//             }\n//             for (int v =\
    \ t; v != s; v = trace[v]) {\n//                 Edge &e = g[trace[v]][id[v]];\n\
    //                 e.flow += delta;\n//                 g[v][e.rev].flow -= delta;\n\
    //             }\n//             flow += delta;\n//             cost += delta\
    \ * d[t];\n//         }\n//         return {flow, cost};\n//     }\n// };\n\n\
    // vnoi version (dijkstra + potential)\nstruct MinCostFlow {\n    struct Edge\
    \ {\n        int v, rev;\n        ll cap, flow, cost;\n    };\n    const ll INF\
    \ = LLONG_MAX / 4;\n    int n;\n    bool negCost = false;\n    vector<vector<Edge>>\
    \ g;\n    vector<ll> pi, d;\n    vector<int> trace, id;\n\n    MinCostFlow(int\
    \ n) : n(n), g(n + 1) {}\n\n    void addEdge(int u, int v, ll cap, ll cost) {\n\
    \        int iu = g[u].size(), iv = g[v].size() + (u == v);\n        g[u].push_back({v,\
    \ iv, cap, 0, cost});\n        g[v].push_back({u, iu, 0, 0, -cost});\n       \
    \ negCost |= cost < 0;\n    }\n\n    void bellmanFord(int s) {\n        pi.assign(n\
    \ + 1, INF);\n        pi[s] = 0;\n        for (int it = 0; it < n; it++) {\n \
    \           bool upd = false;\n            for (int u = 0; u <= n; u++) {\n  \
    \              if (pi[u] == INF) continue;\n                for (Edge &e : g[u])\n\
    \                    if (e.cap - e.flow > 0 && pi[u] + e.cost < pi[e.v]) pi[e.v]\
    \ = pi[u] + e.cost, upd = true;\n            }\n            if (!upd) break;\n\
    \        }\n    }\n\n    bool dijkstra(int s, int t) {\n        d.assign(n + 1,\
    \ INF);\n        trace.assign(n + 1, -1), id.assign(n + 1, -1);\n        priority_queue<pair<ll,\
    \ int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;\n        d[s] = 0,\
    \ pq.push({0, s});\n        while (!pq.empty()) {\n            auto [du, u] =\
    \ pq.top(); pq.pop();\n            if (du != d[u]) continue;\n            for\
    \ (int i = 0; i < (int)g[u].size(); i++) {\n                Edge &e = g[u][i];\n\
    \                if (e.cap - e.flow == 0) continue;\n                ll w = e.cost\
    \ + pi[u] - pi[e.v];\n                if (d[u] + w >= d[e.v]) continue;\n    \
    \            d[e.v] = d[u] + w;\n                trace[e.v] = u, id[e.v] = i;\n\
    \                pq.push({d[e.v], e.v});\n            }\n        }\n        for\
    \ (int u = 0; u <= n; u++)\n            if (d[u] < INF) pi[u] += d[u];\n     \
    \   return d[t] < INF;\n    }\n\n    pair<ll, ll> minCostFlow(int s, int t, ll\
    \ k = LLONG_MAX) {\n        pi.assign(n + 1, 0);\n        if (negCost) bellmanFord(s);\n\
    \        ll flow = 0, cost = 0;\n        while (flow < k && dijkstra(s, t)) {\n\
    \            ll delta = k - flow, pathCost = 0;\n            for (int v = t; v\
    \ != s; v = trace[v]) {\n                Edge &e = g[trace[v]][id[v]];\n     \
    \           delta = min(delta, e.cap - e.flow);\n                pathCost += e.cost;\n\
    \            }\n            for (int v = t; v != s; v = trace[v]) {\n        \
    \        Edge &e = g[trace[v]][id[v]];\n                e.flow += delta;\n   \
    \             g[v][e.rev].flow -= delta;\n            }\n            flow += delta;\n\
    \            cost += delta * pathCost;\n        }\n        return {flow, cost};\n\
    \    }\n};\n#line 5 \"Graph/Aizu/aizu_grl_6_b_minimum_cost_flow.test.cpp\"\n\n\
    void solve() {\n    int n, m; ll F; cin >> n >> m >> F;\n    MinCostFlow mcf(n);\n\
    \    for (int i = 0; i < m; i++) {\n        int u, v; ll c, d; cin >> u >> v >>\
    \ c >> d;\n        mcf.addEdge(u, v, c, d);\n    }\n    auto [flow, cost] = mcf.minCostFlow(0,\
    \ n-1, F);\n    cout << (flow < F ? -1 : cost) << '\\n';\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_B\"\
    \n\n#include \"../../template.h\"\n#include \"../Flow/MinCostFlow.h\"\n\nvoid\
    \ solve() {\n    int n, m; ll F; cin >> n >> m >> F;\n    MinCostFlow mcf(n);\n\
    \    for (int i = 0; i < m; i++) {\n        int u, v; ll c, d; cin >> u >> v >>\
    \ c >> d;\n        mcf.addEdge(u, v, c, d);\n    }\n    auto [flow, cost] = mcf.minCostFlow(0,\
    \ n-1, F);\n    cout << (flow < F ? -1 : cost) << '\\n';\n}"
  dependsOn:
  - template.h
  - Graph/Flow/MinCostFlow.h
  isVerificationFile: true
  path: Graph/Aizu/aizu_grl_6_b_minimum_cost_flow.test.cpp
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Graph/Aizu/aizu_grl_6_b_minimum_cost_flow.test.cpp
layout: document
redirect_from:
- /verify/Graph/Aizu/aizu_grl_6_b_minimum_cost_flow.test.cpp
- /verify/Graph/Aizu/aizu_grl_6_b_minimum_cost_flow.test.cpp.html
title: Graph/Aizu/aizu_grl_6_b_minimum_cost_flow.test.cpp
---
