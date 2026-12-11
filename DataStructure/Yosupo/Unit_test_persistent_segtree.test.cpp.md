---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/SegTree/PersistentSegTree.h
    title: DataStructure/SegTree/PersistentSegTree.h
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
  bundledCode: "#line 1 \"DataStructure/Yosupo/Unit_test_persistent_segtree.test.cpp\"\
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
    \ 0;\n}\n#line 2 \"DataStructure/SegTree/PersistentSegTree.h\"\n\n// Tested:\n\
    // - AC: https://cses.fi/problemset/task/1737/\n// - AC: https://www.spoj.com/problems/PSEGTREE/\n\
    \nstruct Node {\n    Node *left, *right;\n    ll sum;\n    Node() {}\n    Node(ll\
    \ _sum): left(NULL), right(NULL), sum(_sum) {}\n    Node(Node *l, Node *r, ll\
    \ _sum): left(l), right(r), sum(_sum) {}\n    ~Node() {\n        delete left;\n\
    \        delete right;\n    }\n};\n\nclass PersistentSegTree {\npublic:\n    vector<Node*>\
    \ ver;\n\n    PersistentSegTree() {}\n    PersistentSegTree(int n): ver(n+1) {}\n\
    \n    void build(Node *cur, int l, int r, const vector<int> &a) {\n        if\
    \ (l == r) {\n            cur->sum = a[l];\n            return;\n        }\n \
    \       int mid = (l + r) >> 1;\n        cur->left = new Node(NULL, NULL, 0);\n\
    \        cur->right = new Node(NULL, NULL, 0);\n        build(cur->left, l, mid,\
    \ a);\n        build(cur->right, mid+1, r, a);\n        cur->sum = cur->left->sum\
    \ + cur->right->sum;\n    }\n\n    void update(Node *prev, Node *cur, int l, int\
    \ r, int pos, ll x) {\n        if (l == r) {\n            cur->sum = x;\n    \
    \        return;\n        }\n        int mid = (l + r) >> 1;\n        if (pos\
    \ <= mid) {\n            cur->right = prev->right;\n            cur->left = new\
    \ Node(NULL, NULL, 0);\n            update(prev->left, cur->left, l, mid, pos,\
    \ x);\n        } else {\n            cur->left = prev->left;\n            cur->right\
    \ = new Node(NULL, NULL, 0);\n            update(prev->right, cur->right, mid+1,\
    \ r, pos, x);\n        }\n        cur->sum = cur->left->sum + cur->right->sum;\n\
    \    }\n\n    ll getSum(Node *cur, int l, int r, int u, int v) {\n        if (l\
    \ > v || r < u) return 0;\n        if (u <= l && r <= v) return cur->sum;\n  \
    \      int mid = (l + r) >> 1;\n        return getSum(cur->left, l, mid, u, v)\
    \ + getSum(cur->right, mid+1, r, u, v);\n    }\n};\n#line 5 \"DataStructure/Yosupo/Unit_test_persistent_segtree.test.cpp\"\
    \n\n// Gi\u1ED1ng CSES 1737 (Range Queries and Copies): g\xE1n a_k[pos] = x, t\u1ED5\
    ng \u0111o\u1EA1n c\u1EE7a a_k, sao ch\xE9p a_k th\xE0nh m\u1EA3ng m\u1EDBi\n\
    // So v\u1EDBi c\xE1ch l\xE0m tr\xE2u: gi\u1EEF nguy\xEAn t\u1EEBng m\u1EA3ng\n\
    \nmt19937 rd(1737);\n\nvoid solve() {\n    for (int it = 0; it < 300; it++) {\n\
    \        int n = rd() % 30 + 1;\n        vector<int> a(n + 1);\n        for (int\
    \ i = 1; i <= n; i++) a[i] = rd() % 1000;\n\n        PersistentSegTree t(n);\n\
    \        Node *root = new Node(NULL, NULL, 0);\n        t.build(root, 1, n, a);\n\
    \        vector<Node*> ver = {root};\n        vector<vector<ll>> arr = {vector<ll>(all(a))};\n\
    \n        for (int op = 0; op < 60; op++) {\n            int k = rd() % ver.size(),\
    \ type = rd() % 3;\n            if (type == 0) {                            //\
    \ g\xE1n\n                int pos = rd() % n + 1;\n                ll x = rd()\
    \ % 1000000000;\n                Node *nr = new Node(NULL, NULL, 0);\n       \
    \         t.update(ver[k], nr, 1, n, pos, x);\n                ver[k] = nr;\n\
    \                arr[k][pos] = x;\n            } else if (type == 1) {       \
    \              // t\u1ED5ng \u0111o\u1EA1n\n                int l = rd() % n +\
    \ 1, r = l + rd() % (n - l + 1);\n                ll want = 0;\n             \
    \   for (int i = l; i <= r; i++) want += arr[k][i];\n                assert(t.getSum(ver[k],\
    \ 1, n, l, r) == want);\n            } else {                                \
    \    // sao ch\xE9p\n                ver.push_back(ver[k]);\n                arr.push_back(arr[k]);\n\
    \            }\n        }\n    }\n\n    ll a, b; cin >> a >> b;\n    cout << a\
    \ + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../SegTree/PersistentSegTree.h\"\n\n// Gi\u1ED1\
    ng CSES 1737 (Range Queries and Copies): g\xE1n a_k[pos] = x, t\u1ED5ng \u0111\
    o\u1EA1n c\u1EE7a a_k, sao ch\xE9p a_k th\xE0nh m\u1EA3ng m\u1EDBi\n// So v\u1EDB\
    i c\xE1ch l\xE0m tr\xE2u: gi\u1EEF nguy\xEAn t\u1EEBng m\u1EA3ng\n\nmt19937 rd(1737);\n\
    \nvoid solve() {\n    for (int it = 0; it < 300; it++) {\n        int n = rd()\
    \ % 30 + 1;\n        vector<int> a(n + 1);\n        for (int i = 1; i <= n; i++)\
    \ a[i] = rd() % 1000;\n\n        PersistentSegTree t(n);\n        Node *root =\
    \ new Node(NULL, NULL, 0);\n        t.build(root, 1, n, a);\n        vector<Node*>\
    \ ver = {root};\n        vector<vector<ll>> arr = {vector<ll>(all(a))};\n\n  \
    \      for (int op = 0; op < 60; op++) {\n            int k = rd() % ver.size(),\
    \ type = rd() % 3;\n            if (type == 0) {                            //\
    \ g\xE1n\n                int pos = rd() % n + 1;\n                ll x = rd()\
    \ % 1000000000;\n                Node *nr = new Node(NULL, NULL, 0);\n       \
    \         t.update(ver[k], nr, 1, n, pos, x);\n                ver[k] = nr;\n\
    \                arr[k][pos] = x;\n            } else if (type == 1) {       \
    \              // t\u1ED5ng \u0111o\u1EA1n\n                int l = rd() % n +\
    \ 1, r = l + rd() % (n - l + 1);\n                ll want = 0;\n             \
    \   for (int i = l; i <= r; i++) want += arr[k][i];\n                assert(t.getSum(ver[k],\
    \ 1, n, l, r) == want);\n            } else {                                \
    \    // sao ch\xE9p\n                ver.push_back(ver[k]);\n                arr.push_back(arr[k]);\n\
    \            }\n        }\n    }\n\n    ll a, b; cin >> a >> b;\n    cout << a\
    \ + b << '\\n';\n}\n"
  dependsOn:
  - template.h
  - DataStructure/SegTree/PersistentSegTree.h
  isVerificationFile: true
  path: DataStructure/Yosupo/Unit_test_persistent_segtree.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Yosupo/Unit_test_persistent_segtree.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Yosupo/Unit_test_persistent_segtree.test.cpp
- /verify/DataStructure/Yosupo/Unit_test_persistent_segtree.test.cpp.html
title: DataStructure/Yosupo/Unit_test_persistent_segtree.test.cpp
---
