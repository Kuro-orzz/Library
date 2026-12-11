---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/SegTree/LazySegTree.h
    title: DataStructure/SegTree/LazySegTree.h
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
    PROBLEM: https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_G
    links:
    - https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_G
  bundledCode: "#line 1 \"DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp\"\n\
    #define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_G\"\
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
    \       return getSum(id, l, r, u, v) % mod;\n    }\n};\n#line 5 \"DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp\"\
    \n\n// RSQ and RAQ: c\u1ED9ng x v\xE0o a[s..t], t\xEDnh t\u1ED5ng a[s..t]\n\n\
    void solve() {\n    int n, q; cin >> n >> q;\n    LazySegTree<ll> st(n);\n   \
    \ while (q--) {\n        int type, s, t; cin >> type >> s >> t;\n        if (type\
    \ == 0) {\n            int x; cin >> x;\n            st.update(1, 1, n, s, t,\
    \ x);\n        } else {\n            cout << st.getSum(1, 1, n, s, t) << '\\n';\n\
    \        }\n    }\n}\n"
  code: "#define PROBLEM \"https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_G\"\
    \n\n#include \"../../template.h\"\n#include \"../SegTree/LazySegTree.h\"\n\n//\
    \ RSQ and RAQ: c\u1ED9ng x v\xE0o a[s..t], t\xEDnh t\u1ED5ng a[s..t]\n\nvoid solve()\
    \ {\n    int n, q; cin >> n >> q;\n    LazySegTree<ll> st(n);\n    while (q--)\
    \ {\n        int type, s, t; cin >> type >> s >> t;\n        if (type == 0) {\n\
    \            int x; cin >> x;\n            st.update(1, 1, n, s, t, x);\n    \
    \    } else {\n            cout << st.getSum(1, 1, n, s, t) << '\\n';\n      \
    \  }\n    }\n}\n"
  dependsOn:
  - template.h
  - DataStructure/SegTree/LazySegTree.h
  isVerificationFile: true
  path: DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp
- /verify/DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp.html
title: DataStructure/Aizu/aizu_dsl_2_g_lazy_segtree.test.cpp
---
