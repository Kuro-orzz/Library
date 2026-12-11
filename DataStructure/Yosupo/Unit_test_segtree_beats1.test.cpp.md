---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/SegTree/SegTreeBeats1.h
    title: DataStructure/SegTree/SegTreeBeats1.h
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
  bundledCode: "#line 1 \"DataStructure/Yosupo/Unit_test_segtree_beats1.test.cpp\"\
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
    \ 0;\n}\n#line 2 \"DataStructure/SegTree/SegTreeBeats1.h\"\n\n\nstruct Node {\n\
    \    ll Max, sum;\n\n    Node() {}\n\n    Node(int val) {\n        Max = val;\n\
    \        sum = val;\n    }\n\n    Node operator+(const Node &b) {\n        Node\
    \ res;\n        res.Max = max(Max, b.Max);\n        res.sum = sum + b.sum;\n \
    \       return res;\n    }\n};\n\n// range mod, sum query\n// point assign query\n\
    class SegTreeBeats {\npublic:\n    vector<Node> tree;\n\n    SegTreeBeats(int\
    \ n): tree(4*n) {}\n\n    void build(int id, int l, int r, int u, int v, int val)\
    \ {\n        if (l > v || r < u) return;\n        if (u <= l && r <= v) {\n  \
    \          tree[id] = Node(val);\n            return;\n        }\n        int\
    \ mid = (l + r) >> 1;\n        build(id*2, l, mid, u, v, val);\n        build(id*2+1,\
    \ mid+1, r, u, v, val);\n        tree[id] = tree[id*2] + tree[id*2+1];\n    }\
    \   \n\n    void updateMod(int id, int l, int r, int u, int v, int x) {\n    \
    \    if (l > v || r < u) return;\n        if (tree[id].Max < x) return;\n    \
    \    if (l == r) {\n            tree[id].Max %= x;\n            tree[id].sum =\
    \ tree[id].Max;\n            return;\n        }\n        int mid = (l + r) >>\
    \ 1;\n        updateMod(id*2, l, mid, u, v, x);\n        updateMod(id*2+1, mid+1,\
    \ r, u, v, x);\n        tree[id] = tree[id*2] + tree[id*2+1];\n    }\n\n    ll\
    \ getSum(int id, int l, int r, int u, int v) {\n        if (l > v || r < u) return\
    \ 0;\n        if (u <= l && r <= v) return tree[id].sum;\n        int mid = (l\
    \ + r) >> 1;\n        ll t1 = getSum(id*2, l, mid, u, v);\n        ll t2 = getSum(id*2+1,\
    \ mid+1, r, u, v);\n        return t1 + t2;\n    }\n};\n#line 5 \"DataStructure/Yosupo/Unit_test_segtree_beats1.test.cpp\"\
    \n\n// Gi\u1ED1ng CF 438D: a[i] %= x tr\xEAn \u0111o\u1EA1n, g\xE1n 1 \u0111i\u1EC3\
    m, t\u1ED5ng \u0111o\u1EA1n. So v\u1EDBi m\u1EA3ng th\u01B0\u1EDDng\n\nmt19937\
    \ rd(438);\n\nvoid solve() {\n    for (int it = 0; it < 300; it++) {\n       \
    \ int n = rd() % 30 + 1;\n        SegTreeBeats st(n);\n        vector<ll> a(n\
    \ + 1);\n        for (int i = 1; i <= n; i++) {\n            a[i] = rd() % 1000000000;\n\
    \            st.build(1, 1, n, i, i, a[i]);\n        }\n        for (int op =\
    \ 0; op < 60; op++) {\n            int type = rd() % 3, l = rd() % n + 1, r =\
    \ l + rd() % (n - l + 1);\n            if (type == 0) {\n                int x\
    \ = rd() % 1000 + 1;\n                st.updateMod(1, 1, n, l, r, x);\n      \
    \          for (int i = l; i <= r; i++) a[i] %= x;\n            } else if (type\
    \ == 1) {\n                int x = rd() % 1000000000;\n                st.build(1,\
    \ 1, n, l, l, x);\n                a[l] = x;\n            } else {\n         \
    \       ll want = 0;\n                for (int i = l; i <= r; i++) want += a[i];\n\
    \                assert(st.getSum(1, 1, n, l, r) == want);\n            }\n  \
    \      }\n    }\n\n    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../SegTree/SegTreeBeats1.h\"\n\n// Gi\u1ED1ng CF\
    \ 438D: a[i] %= x tr\xEAn \u0111o\u1EA1n, g\xE1n 1 \u0111i\u1EC3m, t\u1ED5ng \u0111\
    o\u1EA1n. So v\u1EDBi m\u1EA3ng th\u01B0\u1EDDng\n\nmt19937 rd(438);\n\nvoid solve()\
    \ {\n    for (int it = 0; it < 300; it++) {\n        int n = rd() % 30 + 1;\n\
    \        SegTreeBeats st(n);\n        vector<ll> a(n + 1);\n        for (int i\
    \ = 1; i <= n; i++) {\n            a[i] = rd() % 1000000000;\n            st.build(1,\
    \ 1, n, i, i, a[i]);\n        }\n        for (int op = 0; op < 60; op++) {\n \
    \           int type = rd() % 3, l = rd() % n + 1, r = l + rd() % (n - l + 1);\n\
    \            if (type == 0) {\n                int x = rd() % 1000 + 1;\n    \
    \            st.updateMod(1, 1, n, l, r, x);\n                for (int i = l;\
    \ i <= r; i++) a[i] %= x;\n            } else if (type == 1) {\n             \
    \   int x = rd() % 1000000000;\n                st.build(1, 1, n, l, l, x);\n\
    \                a[l] = x;\n            } else {\n                ll want = 0;\n\
    \                for (int i = l; i <= r; i++) want += a[i];\n                assert(st.getSum(1,\
    \ 1, n, l, r) == want);\n            }\n        }\n    }\n\n    ll a, b; cin >>\
    \ a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - template.h
  - DataStructure/SegTree/SegTreeBeats1.h
  isVerificationFile: true
  path: DataStructure/Yosupo/Unit_test_segtree_beats1.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Yosupo/Unit_test_segtree_beats1.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Yosupo/Unit_test_segtree_beats1.test.cpp
- /verify/DataStructure/Yosupo/Unit_test_segtree_beats1.test.cpp.html
title: DataStructure/Yosupo/Unit_test_segtree_beats1.test.cpp
---
