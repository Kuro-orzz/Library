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
    \ 0;\n}\n#line 2 \"Graph/Euler/EulerPath.h\"\n\n// Hierholzer: \u0111\u01B0\u1EDD\
    ng \u0111i/chu tr\xECnh Euler tr\xEAn \u0111\u1ED3 th\u1ECB c\xF3 h\u01B0\u1EDB\
    ng (m\u1ED7i c\u1EA1nh \u0111i qua \u0111\xFAng 1 l\u1EA7n) (Kh\xF4ng ki\u1EC3\
    m tra \u0111i\u1EC1u ki\u1EC7n t\u1ED3n t\u1EA1i)\n// s: \u0111\u1EC9nh c\xF3\
    \ out - in == 1, kh\xF4ng c\xF3 th\xEC ch\u1ECDn b\u1EA5t k\u1EF3\n// return E+1\
    \ \u0111\u1EC9nh\n// Complexity: O(V + E)\n// https://www.geeksforgeeks.org/dsa/hierholzers-algorithm-directed-graph/\n\
    vector<int> Hierholzer(int s, vector<vector<int>> &adj) {\n    int n = adj.size();\n\
    \    if (n == 0) return {};\n\n    vector<int> curPath, circuit;\n    curPath.push_back(s);\n\
    \    while (curPath.size() > 0) {\n        int currNode = curPath[curPath.size()\
    \ - 1];\n        if (adj[currNode].size() > 0) {\n            int nextNode = adj[currNode].back();\n\
    \            adj[currNode].pop_back();\n            curPath.push_back(nextNode);\n\
    \        } else {\n            circuit.push_back(curPath.back());\n          \
    \  curPath.pop_back();\n        }\n    }\n    reverse(circuit.begin(), circuit.end());\n\
    \    return circuit;\n}\n"
  code: "#include \"../../template.h\"\n\n// Hierholzer: \u0111\u01B0\u1EDDng \u0111\
    i/chu tr\xECnh Euler tr\xEAn \u0111\u1ED3 th\u1ECB c\xF3 h\u01B0\u1EDBng (m\u1ED7\
    i c\u1EA1nh \u0111i qua \u0111\xFAng 1 l\u1EA7n) (Kh\xF4ng ki\u1EC3m tra \u0111\
    i\u1EC1u ki\u1EC7n t\u1ED3n t\u1EA1i)\n// s: \u0111\u1EC9nh c\xF3 out - in ==\
    \ 1, kh\xF4ng c\xF3 th\xEC ch\u1ECDn b\u1EA5t k\u1EF3\n// return E+1 \u0111\u1EC9\
    nh\n// Complexity: O(V + E)\n// https://www.geeksforgeeks.org/dsa/hierholzers-algorithm-directed-graph/\n\
    vector<int> Hierholzer(int s, vector<vector<int>> &adj) {\n    int n = adj.size();\n\
    \    if (n == 0) return {};\n\n    vector<int> curPath, circuit;\n    curPath.push_back(s);\n\
    \    while (curPath.size() > 0) {\n        int currNode = curPath[curPath.size()\
    \ - 1];\n        if (adj[currNode].size() > 0) {\n            int nextNode = adj[currNode].back();\n\
    \            adj[currNode].pop_back();\n            curPath.push_back(nextNode);\n\
    \        } else {\n            circuit.push_back(curPath.back());\n          \
    \  curPath.pop_back();\n        }\n    }\n    reverse(circuit.begin(), circuit.end());\n\
    \    return circuit;\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: Graph/Euler/EulerPath.h
  requiredBy: []
  timestamp: '2026-12-06 14:32:44+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Graph/Euler/EulerPath.h
layout: document
redirect_from:
- /library/Graph/Euler/EulerPath.h
- /library/Graph/Euler/EulerPath.h.html
title: Graph/Euler/EulerPath.h
---
