---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp
    title: DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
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
    \ 0;\n}\n#line 2 \"DataStructure/SegTree/LazySegTree.h\"\n\ntemplate <typename\
    \ T>\nstruct LazySegTree {\n    vector<T> st, lazy;\n\n    LazySegTree() {}\n\
    \    LazySegTree(int n): st(n*4), lazy(n*4) {}\n\n    void apply(int id, int l,\
    \ int r, T val) {\n        st[id] += val * (r - l + 1);\n        lazy[id] += val;\n\
    \    }\n\n    void push(int id, int l, int r) {\n        if (lazy[id]) {\n   \
    \         int mid = (l + r) >> 1;\n            apply(id*2, l, mid, lazy[id]);\n\
    \            apply(id*2+1, mid+1, r, lazy[id]);\n            lazy[id] = 0;\n \
    \       }\n    }\n\n    void update(int id, int l, int r, int u, int v, T val)\
    \ {\n        if (v < l || u > r) return;\n        if (u <= l && v >= r) {\n  \
    \          apply(id, l, r, val);\n            return;\n        }\n        push(id,\
    \ l, r);\n        int mid = (l + r) >> 1;\n        update(id*2, l, mid, u, v,\
    \ val);\n        update(id*2+1, mid+1, r, u, v, val);\n        st[id] = st[id*2]\
    \ + st[id*2+1];\n    }\n\n    T getSum(int id, int l, int r, int u, int v) {\n\
    \        if (l > v || r < u) return 0;\n        if (l >= u && r <= v) return st[id];\n\
    \        int mid = (l + r) >> 1;\n        push(id, l, r);\n        T t1 = getSum(id*2,\
    \ l, mid, u, v);\n        T t2 = getSum(id*2+1, mid+1, r, u, v);\n        return\
    \ t1 + t2;\n    }\n\n    T getSumMod(int id, int l, int r, int u, int v) {\n \
    \       return getSum(id, l, r, u, v) % mod;\n    }\n};\n"
  code: "#include \"../../template.h\"\n\ntemplate <typename T>\nstruct LazySegTree\
    \ {\n    vector<T> st, lazy;\n\n    LazySegTree() {}\n    LazySegTree(int n):\
    \ st(n*4), lazy(n*4) {}\n\n    void apply(int id, int l, int r, T val) {\n   \
    \     st[id] += val * (r - l + 1);\n        lazy[id] += val;\n    }\n\n    void\
    \ push(int id, int l, int r) {\n        if (lazy[id]) {\n            int mid =\
    \ (l + r) >> 1;\n            apply(id*2, l, mid, lazy[id]);\n            apply(id*2+1,\
    \ mid+1, r, lazy[id]);\n            lazy[id] = 0;\n        }\n    }\n\n    void\
    \ update(int id, int l, int r, int u, int v, T val) {\n        if (v < l || u\
    \ > r) return;\n        if (u <= l && v >= r) {\n            apply(id, l, r, val);\n\
    \            return;\n        }\n        push(id, l, r);\n        int mid = (l\
    \ + r) >> 1;\n        update(id*2, l, mid, u, v, val);\n        update(id*2+1,\
    \ mid+1, r, u, v, val);\n        st[id] = st[id*2] + st[id*2+1];\n    }\n\n  \
    \  T getSum(int id, int l, int r, int u, int v) {\n        if (l > v || r < u)\
    \ return 0;\n        if (l >= u && r <= v) return st[id];\n        int mid = (l\
    \ + r) >> 1;\n        push(id, l, r);\n        T t1 = getSum(id*2, l, mid, u,\
    \ v);\n        T t2 = getSum(id*2+1, mid+1, r, u, v);\n        return t1 + t2;\n\
    \    }\n\n    T getSumMod(int id, int l, int r, int u, int v) {\n        return\
    \ getSum(id, l, r, u, v) % mod;\n    }\n};"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: DataStructure/SegTree/LazySegTree.h
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp
documentation_of: DataStructure/SegTree/LazySegTree.h
layout: document
redirect_from:
- /library/DataStructure/SegTree/LazySegTree.h
- /library/DataStructure/SegTree/LazySegTree.h.html
title: DataStructure/SegTree/LazySegTree.h
---
