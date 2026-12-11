---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Graph/Yosupo/Eulerian_trail_directed.test.cpp
    title: Graph/Yosupo/Eulerian_trail_directed.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://www.geeksforgeeks.org/dsa/hierholzers-algorithm-directed-graph/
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
    \ 0;\n}\n#line 2 \"Graph/Euler/EulerPathDirected.h\"\n\n// Hierholzer: \u0111\u01B0\
    \u1EDDng \u0111i/chu tr\xECnh Euler tr\xEAn \u0111\u1ED3 th\u1ECB c\xF3 h\u01B0\
    \u1EDBng (m\u1ED7i c\u1EA1nh \u0111i qua \u0111\xFAng 1 l\u1EA7n)\n// Complexity:\
    \ O(V + E)\n// https://www.geeksforgeeks.org/dsa/hierholzers-algorithm-directed-graph/\n\
    class EulerPathDirected {\npublic:\n    int n, m = 0;\n    vector<vector<pii>>\
    \ adj;        // adj[u] = {v, id}\n    vector<int> deg;                // out\
    \ - in\n    vector<int> path, edges;        // E+1 vertex v\xE0 danh s\xE1ch id\
    \ c\xE1c c\u1EA1nh\n\n    EulerPathDirected(int n) : n(n), adj(n), deg(n, 0) {}\n\
    \n    void addEdge(int u, int v) {\n        assert(0 <= u && u < n);\n       \
    \ assert(0 <= v && v < n);\n        adj[u].push_back({v, m++});\n        deg[u]++,\
    \ deg[v]--;\n    }\n\n    // s: \u0111\u1EC9nh b\u1EAFt \u0111\u1EA7u, s = -1\
    \ th\xEC t\u1EF1 ch\u1ECDn\n    // return false n\u1EBFu kh\xF4ng c\xF3 \u0111\
    \u01B0\u1EDDng \u0111i Euler b\u1EAFt \u0111\u1EA7u t\u1EEB s\n    pair<bool,\
    \ vector<int>> find(int s = -1) {\n        if (n == 0) return {false, {}};\n\n\
    \        // \u0110i\u1EC1u ki\u1EC7n t\u1ED3n t\u1EA1i: m\u1ECDi \u0111\u1EC9\
    nh out == in, tr\u1EEB \u0111\u1EC9nh \u0111\u1EA7u (deg == 1) v\xE0 \u0111\u1EC9\
    nh cu\u1ED1i (deg == -1)\n        int start = -1, last = -1;\n        for (int\
    \ u = 0; u < n; u++) {\n            if (abs(deg[u]) > 1) return {false, {}};\n\
    \            if (deg[u] == 1) {\n                if (start != -1) return {false,\
    \ {}};\n                start = u;\n            } else if (deg[u] == -1) {\n \
    \               if (last != -1) return {false, {}};\n                last = u;\n\
    \            }\n        }\n        if (start != -1) {\n            if (s == -1)\
    \ s = start;\n            else if (s != start) return {false, {}};\n        }\n\
    \        if (s == -1) {\n            s = 0;\n            for (int u = 0; u < n;\
    \ u++) {\n                if (!adj[u].empty()) { s = u; break; }\n           \
    \ }\n        }\n\n        vector<int> ptr(n, 0);              // ptr[u]: c\u1EA1\
    nh ti\u1EBFp theo ch\u01B0a \u0111i c\u1EE7a u (kh\xF4ng x\xF3a c\u1EA1nh kh\u1ECF\
    i adj)\n        vector<pii> curPath = {{s, -1}};    // (\u0111\u1EC9nh, c\u1EA1\
    nh v\u1EEBa \u0111i \u0111\u1EC3 t\u1EDBi \u0111\u1EC9nh \u0111\xF3)\n       \
    \ path.clear(), edges.clear();\n        while (!curPath.empty()) {\n         \
    \   auto [u, e] = curPath.back();\n            if (ptr[u] < (int)adj[u].size())\
    \ {\n                auto [v, id] = adj[u][ptr[u]++];\n                curPath.push_back({v,\
    \ id});\n            } else {\n                path.push_back(u);\n          \
    \      if (e != -1) edges.push_back(e);\n                curPath.pop_back();\n\
    \            }\n        }\n        if ((int)path.size() != m + 1) return {false,\
    \ {}};\n        reverse(path.begin(), path.end());\n        reverse(edges.begin(),\
    \ edges.end());\n        return {true, path};\n    }\n};\n"
  code: "#include \"../../template.h\"\n\n// Hierholzer: \u0111\u01B0\u1EDDng \u0111\
    i/chu tr\xECnh Euler tr\xEAn \u0111\u1ED3 th\u1ECB c\xF3 h\u01B0\u1EDBng (m\u1ED7\
    i c\u1EA1nh \u0111i qua \u0111\xFAng 1 l\u1EA7n)\n// Complexity: O(V + E)\n//\
    \ https://www.geeksforgeeks.org/dsa/hierholzers-algorithm-directed-graph/\nclass\
    \ EulerPathDirected {\npublic:\n    int n, m = 0;\n    vector<vector<pii>> adj;\
    \        // adj[u] = {v, id}\n    vector<int> deg;                // out - in\n\
    \    vector<int> path, edges;        // E+1 vertex v\xE0 danh s\xE1ch id c\xE1\
    c c\u1EA1nh\n\n    EulerPathDirected(int n) : n(n), adj(n), deg(n, 0) {}\n\n \
    \   void addEdge(int u, int v) {\n        assert(0 <= u && u < n);\n        assert(0\
    \ <= v && v < n);\n        adj[u].push_back({v, m++});\n        deg[u]++, deg[v]--;\n\
    \    }\n\n    // s: \u0111\u1EC9nh b\u1EAFt \u0111\u1EA7u, s = -1 th\xEC t\u1EF1\
    \ ch\u1ECDn\n    // return false n\u1EBFu kh\xF4ng c\xF3 \u0111\u01B0\u1EDDng\
    \ \u0111i Euler b\u1EAFt \u0111\u1EA7u t\u1EEB s\n    pair<bool, vector<int>>\
    \ find(int s = -1) {\n        if (n == 0) return {false, {}};\n\n        // \u0110\
    i\u1EC1u ki\u1EC7n t\u1ED3n t\u1EA1i: m\u1ECDi \u0111\u1EC9nh out == in, tr\u1EEB\
    \ \u0111\u1EC9nh \u0111\u1EA7u (deg == 1) v\xE0 \u0111\u1EC9nh cu\u1ED1i (deg\
    \ == -1)\n        int start = -1, last = -1;\n        for (int u = 0; u < n; u++)\
    \ {\n            if (abs(deg[u]) > 1) return {false, {}};\n            if (deg[u]\
    \ == 1) {\n                if (start != -1) return {false, {}};\n            \
    \    start = u;\n            } else if (deg[u] == -1) {\n                if (last\
    \ != -1) return {false, {}};\n                last = u;\n            }\n     \
    \   }\n        if (start != -1) {\n            if (s == -1) s = start;\n     \
    \       else if (s != start) return {false, {}};\n        }\n        if (s ==\
    \ -1) {\n            s = 0;\n            for (int u = 0; u < n; u++) {\n     \
    \           if (!adj[u].empty()) { s = u; break; }\n            }\n        }\n\
    \n        vector<int> ptr(n, 0);              // ptr[u]: c\u1EA1nh ti\u1EBFp theo\
    \ ch\u01B0a \u0111i c\u1EE7a u (kh\xF4ng x\xF3a c\u1EA1nh kh\u1ECFi adj)\n   \
    \     vector<pii> curPath = {{s, -1}};    // (\u0111\u1EC9nh, c\u1EA1nh v\u1EEB\
    a \u0111i \u0111\u1EC3 t\u1EDBi \u0111\u1EC9nh \u0111\xF3)\n        path.clear(),\
    \ edges.clear();\n        while (!curPath.empty()) {\n            auto [u, e]\
    \ = curPath.back();\n            if (ptr[u] < (int)adj[u].size()) {\n        \
    \        auto [v, id] = adj[u][ptr[u]++];\n                curPath.push_back({v,\
    \ id});\n            } else {\n                path.push_back(u);\n          \
    \      if (e != -1) edges.push_back(e);\n                curPath.pop_back();\n\
    \            }\n        }\n        if ((int)path.size() != m + 1) return {false,\
    \ {}};\n        reverse(path.begin(), path.end());\n        reverse(edges.begin(),\
    \ edges.end());\n        return {true, path};\n    }\n};\n"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: Graph/Euler/EulerPathDirected.h
  requiredBy: []
  timestamp: '2026-12-11 14:17:01+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Graph/Yosupo/Eulerian_trail_directed.test.cpp
documentation_of: Graph/Euler/EulerPathDirected.h
layout: document
redirect_from:
- /library/Graph/Euler/EulerPathDirected.h
- /library/Graph/Euler/EulerPathDirected.h.html
title: Graph/Euler/EulerPathDirected.h
---
