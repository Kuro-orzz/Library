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
    \ 0;\n}\n#line 2 \"Misc/Compress.h\"\n\ntemplate <typename T>\nstruct Compress\
    \ {\n    int cnt = 1;\n    map<T, int> compressed;\n    vector<T> decompress;\n\
    \n    Compress(const vector<T> &a) {\n        decompress.push_back(T(0));\n  \
    \      vector<T> b = a;\n        sort(all(b));\n        unique(b);\n        for\
    \ (T x : b) {\n            compressed[x] = cnt++;\n            decompress.push_back(x);\n\
    \        }\n    }\n\n    int operator[] (const T &x) const { assert(compressed.count(x));\
    \ return compressed.at(x); }\n\n    T getDecomp(int i) const { return decompress[i];\
    \ }\n};\n"
  code: "#include \"../template.h\"\n\ntemplate <typename T>\nstruct Compress {\n\
    \    int cnt = 1;\n    map<T, int> compressed;\n    vector<T> decompress;\n\n\
    \    Compress(const vector<T> &a) {\n        decompress.push_back(T(0));\n   \
    \     vector<T> b = a;\n        sort(all(b));\n        unique(b);\n        for\
    \ (T x : b) {\n            compressed[x] = cnt++;\n            decompress.push_back(x);\n\
    \        }\n    }\n\n    int operator[] (const T &x) const { assert(compressed.count(x));\
    \ return compressed.at(x); }\n\n    T getDecomp(int i) const { return decompress[i];\
    \ }\n};"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: Misc/Compress.h
  requiredBy: []
  timestamp: '2026-12-06 14:32:44+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Misc/Compress.h
layout: document
redirect_from:
- /library/Misc/Compress.h
- /library/Misc/Compress.h.html
title: Misc/Compress.h
---
