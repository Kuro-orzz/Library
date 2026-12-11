---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/SegTree/SegTreeBeats2.h
    title: DataStructure/SegTree/SegTreeBeats2.h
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
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"DataStructure/Yosupo/Unit_test_segtree_beats2.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 2 \"template.h\"\
    \n\n#include <bits/stdc++.h>\nusing namespace std;\n \n#define ll long long\n\
    #define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n#define unique(x)\
    \ x.erase(unique(all(x)), x.end())\n\n#define vi vector<int>\n#define pii pair<int,\
    \ int>\n#define pll pair<ll, ll>\n#define fi first\n#define se second\n\nmt19937_64\
    \ rng(chrono::steady_clock::now().time_since_epoch().count());\nll get_rand(ll\
    \ r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\nconst int mod\
    \ = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE* f = fopen(TASK\
    \ \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK \".inp\"\
    , \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n    // }\n\
    \    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
    \    // int t; cin >> t;\n    // while(t--)\n        solve();\n    cerr << \"\\\
    nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" << '\\n';\n    return\
    \ 0;\n}\n#line 2 \"DataStructure/SegTree/SegTreeBeats2.h\"\n\n\nstruct Node {\n\
    \    ll max1, max2, cntMax, sum, lazy;\n\n    Node() {}\n\n    Node(int val) {\n\
    \        max1 = val;\n        max2 = -1;\n        cntMax = 1;\n        sum = val;\n\
    \        lazy = -1;\n    }\n\n    Node operator+(const Node &b) {\n        Node\
    \ res;\n        res.max1 = max(max1, b.max1);\n        res.max2 = max(max2, b.max2);\n\
    \        if (res.max1 != max1) res.max2 = max(res.max2, max1);\n        if (res.max1\
    \ != b.max1) res.max2 = max(res.max2, b.max1); \n        res.cntMax = 0;\n   \
    \     if (res.max1 == max1) res.cntMax += cntMax;\n        if (res.max1 == b.max1)\
    \ res.cntMax += b.cntMax;\n        res.sum = sum + b.sum;\n        res.lazy =\
    \ -1;\n        return res;\n    }\n\n    void setMin(int val) {\n        if (val\
    \ > max1) return;\n        sum -= (max1 - val) * cntMax;\n        max1 = val;\n\
    \        lazy = val;\n    }\n};\n\n// range chmin, sum\nclass SegTreeBeats {\n\
    public:\n    vector<Node> tree;\n\n    SegTreeBeats(int n): tree(4*n) {}\n\n \
    \   void build(int id, int l, int r, int u, int v, int val) {\n        if (l >\
    \ v || r < u) return;\n        if (u <= l && r <= v) {\n            tree[id] =\
    \ Node(val);\n            return;\n        }\n        int mid = (l + r) >> 1;\n\
    \        build(id*2, l, mid, u, v, val);\n        build(id*2+1, mid+1, r, u, v,\
    \ val);\n        tree[id] = tree[id*2] + tree[id*2+1];\n    }   \n\n    void push(int\
    \ id) {\n        if (tree[id].lazy < 0) return;\n        tree[id*2].setMin(tree[id].lazy);\n\
    \        tree[id*2+1].setMin(tree[id].lazy);\n        tree[id].lazy = -1;\n  \
    \  }\n\n    void updateChmin(int id, int l, int r, int u, int v, int x) {\n  \
    \      if (l > v || r < u) return;\n        if (tree[id].max1 <= x) return;\n\
    \        if (u <= l && r <= v && tree[id].max2 < x) {\n            tree[id].setMin(x);\n\
    \            return;\n        }\n        push(id);\n        int mid = (l + r)\
    \ >> 1;\n        updateChmin(id*2, l, mid, u, v, x);\n        updateChmin(id*2+1,\
    \ mid+1, r, u, v, x);\n        tree[id] = tree[id*2] + tree[id*2+1];\n    }\n\n\
    \    ll getSum(int id, int l, int r, int u, int v) {\n        if (l > v || r <\
    \ u) return 0;\n        if (u <= l && r <= v) return tree[id].sum;\n        push(id);\n\
    \        int mid = (l + r) >> 1;\n        ll t1 = getSum(id*2, l, mid, u, v);\n\
    \        ll t2 = getSum(id*2+1, mid+1, r, u, v);\n        return t1 + t2;\n  \
    \  }\n};\n#line 5 \"DataStructure/Yosupo/Unit_test_segtree_beats2.test.cpp\"\n\
    \n// a[i] = min(a[i], x) tr\xEAn \u0111o\u1EA1n, t\u1ED5ng \u0111o\u1EA1n (gi\xE1\
    \ tr\u1ECB kh\xF4ng \xE2m). So v\u1EDBi m\u1EA3ng th\u01B0\u1EDDng\n\nmt19937\
    \ rd(327313);\n\nvoid solve() {\n    for (int it = 0; it < 300; it++) {\n    \
    \    int n = rd() % 30 + 1;\n        SegTreeBeats st(n + 1);\n        vector<ll>\
    \ a(n + 1);\n        for (int i = 1; i <= n; i++) {\n            a[i] = rd() %\
    \ 1000000000;\n            st.build(1, 1, n, i, i, a[i]);\n        }\n       \
    \ for (int op = 0; op < 60; op++) {\n            int l = rd() % n + 1, r = l +\
    \ rd() % (n - l + 1);\n            if (rd() % 2) {\n                int x = rd()\
    \ % 1000000000;\n                st.updateChmin(1, 1, n, l, r, x);\n         \
    \       for (int i = l; i <= r; i++) a[i] = min(a[i], (ll)x);\n            } else\
    \ {\n                ll want = 0;\n                for (int i = l; i <= r; i++)\
    \ want += a[i];\n                assert(st.getSum(1, 1, n, l, r) == want);\n \
    \           }\n        }\n    }\n\n    ll a, b; cin >> a >> b;\n    cout << a\
    \ + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../SegTree/SegTreeBeats2.h\"\n\n// a[i] = min(a[i],\
    \ x) tr\xEAn \u0111o\u1EA1n, t\u1ED5ng \u0111o\u1EA1n (gi\xE1 tr\u1ECB kh\xF4\
    ng \xE2m). So v\u1EDBi m\u1EA3ng th\u01B0\u1EDDng\n\nmt19937 rd(327313);\n\nvoid\
    \ solve() {\n    for (int it = 0; it < 300; it++) {\n        int n = rd() % 30\
    \ + 1;\n        SegTreeBeats st(n + 1);\n        vector<ll> a(n + 1);\n      \
    \  for (int i = 1; i <= n; i++) {\n            a[i] = rd() % 1000000000;\n   \
    \         st.build(1, 1, n, i, i, a[i]);\n        }\n        for (int op = 0;\
    \ op < 60; op++) {\n            int l = rd() % n + 1, r = l + rd() % (n - l +\
    \ 1);\n            if (rd() % 2) {\n                int x = rd() % 1000000000;\n\
    \                st.updateChmin(1, 1, n, l, r, x);\n                for (int i\
    \ = l; i <= r; i++) a[i] = min(a[i], (ll)x);\n            } else {\n         \
    \       ll want = 0;\n                for (int i = l; i <= r; i++) want += a[i];\n\
    \                assert(st.getSum(1, 1, n, l, r) == want);\n            }\n  \
    \      }\n    }\n\n    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n\
    }\n"
  dependsOn:
  - template.h
  - DataStructure/SegTree/SegTreeBeats2.h
  isVerificationFile: true
  path: DataStructure/Yosupo/Unit_test_segtree_beats2.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Yosupo/Unit_test_segtree_beats2.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Yosupo/Unit_test_segtree_beats2.test.cpp
- /verify/DataStructure/Yosupo/Unit_test_segtree_beats2.test.cpp.html
title: DataStructure/Yosupo/Unit_test_segtree_beats2.test.cpp
---
