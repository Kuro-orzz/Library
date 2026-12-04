---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://codeforces.com/contest/221/problem/D
  bundledCode: "#line 1 \"DataStructure/Problem/Mo1.cpp\"\n// https://codeforces.com/contest/221/problem/D\n\
    \n#line 2 \"template.h\"\n\n#include <bits/stdc++.h>\nusing namespace std;\n \n\
    #define ll long long\n#define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n\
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
    \ 0;\n}\n#line 4 \"DataStructure/Problem/Mo1.cpp\"\n\nint block_sz;\nvector<int>\
    \ a;\n \nstruct Query{\n    int l, r, idx;\n};\n \nvector<Query> q;\n \nbool cmp(Query\
    \ a, Query b){\n    if(a.l/block_sz != b.l/block_sz)\n        return a.l/block_sz\
    \ < b.l/block_sz;\n    return a.r < b.r;\n}\n\nunordered_map<int, int> fre;\n\
    int cnt = 0;\n\nvoid insert(int i){\n    if(fre[a[i]] == a[i]) cnt--;\n    fre[a[i]]++;\n\
    \    if(fre[a[i]] == a[i]) cnt++;\n}\n \nvoid remove(int i){\n    if(fre[a[i]]\
    \ == a[i]) cnt--;\n    fre[a[i]]--;\n    if(fre[a[i]] == a[i]) cnt++;\n}\n \n\
    vector<int> query(){\n    sort(q.begin(), q.end(), cmp);\n    int curL = 0, curR\
    \ = 0;\n    vector<int> ans((int)q.size());\n    for(int i = 0; i < (int)q.size();\
    \ i++){\n        auto [L, R, idx] = q[i];\n        while(curL < L) remove(curL++);\n\
    \        while(curL > L) insert(--curL);\n        while(curR <= R) insert(curR++);\n\
    \        while(curR > R+1) remove(--curR);\n        ans[idx] = cnt;\n    }\n \
    \   return ans;\n}\n \nvoid solve(){\n    int n, t; cin >> n >> t;\n    a.resize(n);\n\
    \    for(int i = 0; i < n; i++)\n        cin >> a[i];\n    for(int i = 0; i <\
    \ t; i++){\n        int l, r; cin >> l >> r;\n        q.push_back({l-1, r-1, i});\n\
    \    }\n    block_sz = sqrt(n);\n    vector<int> ans = query();\n    for(auto\
    \ it : ans) cout << it << '\\n';\n}\n"
  code: "// https://codeforces.com/contest/221/problem/D\n\n#include \"../../template.h\"\
    \n\nint block_sz;\nvector<int> a;\n \nstruct Query{\n    int l, r, idx;\n};\n\
    \ \nvector<Query> q;\n \nbool cmp(Query a, Query b){\n    if(a.l/block_sz != b.l/block_sz)\n\
    \        return a.l/block_sz < b.l/block_sz;\n    return a.r < b.r;\n}\n\nunordered_map<int,\
    \ int> fre;\nint cnt = 0;\n\nvoid insert(int i){\n    if(fre[a[i]] == a[i]) cnt--;\n\
    \    fre[a[i]]++;\n    if(fre[a[i]] == a[i]) cnt++;\n}\n \nvoid remove(int i){\n\
    \    if(fre[a[i]] == a[i]) cnt--;\n    fre[a[i]]--;\n    if(fre[a[i]] == a[i])\
    \ cnt++;\n}\n \nvector<int> query(){\n    sort(q.begin(), q.end(), cmp);\n   \
    \ int curL = 0, curR = 0;\n    vector<int> ans((int)q.size());\n    for(int i\
    \ = 0; i < (int)q.size(); i++){\n        auto [L, R, idx] = q[i];\n        while(curL\
    \ < L) remove(curL++);\n        while(curL > L) insert(--curL);\n        while(curR\
    \ <= R) insert(curR++);\n        while(curR > R+1) remove(--curR);\n        ans[idx]\
    \ = cnt;\n    }\n    return ans;\n}\n \nvoid solve(){\n    int n, t; cin >> n\
    \ >> t;\n    a.resize(n);\n    for(int i = 0; i < n; i++)\n        cin >> a[i];\n\
    \    for(int i = 0; i < t; i++){\n        int l, r; cin >> l >> r;\n        q.push_back({l-1,\
    \ r-1, i});\n    }\n    block_sz = sqrt(n);\n    vector<int> ans = query();\n\
    \    for(auto it : ans) cout << it << '\\n';\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: DataStructure/Problem/Mo1.cpp
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: DataStructure/Problem/Mo1.cpp
layout: document
redirect_from:
- /library/DataStructure/Problem/Mo1.cpp
- /library/DataStructure/Problem/Mo1.cpp.html
title: DataStructure/Problem/Mo1.cpp
---
