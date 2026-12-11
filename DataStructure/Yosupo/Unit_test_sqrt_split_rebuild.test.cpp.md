---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/SqrtDecomposition/Split_Rebuild/Full_version.h
    title: DataStructure/SqrtDecomposition/Split_Rebuild/Full_version.h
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
  bundledCode: "#line 1 \"DataStructure/Yosupo/Unit_test_sqrt_split_rebuild.test.cpp\"\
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
    \ 0;\n}\n#line 2 \"DataStructure/SqrtDecomposition/Split_Rebuild/Full_version.h\"\
    \n\n// Full version\n// Idea: https://acm.math.spbu.ru/~sk1/mm/lections/mipt2016-sqrt/mipt-2016-burunduk1-sqrt.en.pdf\n\
    // Implement: https://github.com/ShahjalalShohag/code-library/blob/main/Data%20Structures/Square%20Root%20Decomposition%20With%20Reverse%20Update.cpp\n\
    struct Block {\n    vector<int> v, sorted_v;\n    int sz = 0, assigned = -1;\n\
    \    bool rev = false;\n    ll sum = 0;\n\n    Block() {}\n    \n    Block(int\
    \ _sz, int _assign, bool _rev = false) {\n        this->sz = _sz;\n        this->assigned\
    \ = _assign;\n        this->rev = _rev;\n    }\n\n    Block(vector<int> &a, int\
    \ _assign = -1, bool _rev = false) {\n        this->v = a;\n        this->sz =\
    \ a.size();\n        this->assigned = _assign;\n        this->rev = _rev;\n  \
    \      this->sorted_v = v;\n        sort(all(sorted_v));\n        this->sum =\
    \ accumulate(all(sorted_v), 0LL);\n    }\n\n    int size() { return sz; }\n\n\
    \    ll getSum() { return assigned != -1 ? 1LL * assigned * sz : sum; }\n\n  \
    \  int getGreater(int x) {\n        if (assigned != -1) {\n            return\
    \ assigned >= x ? sz : 0;\n        }\n        int n = sorted_v.size();\n     \
    \   int it = lower_bound(all(sorted_v), x) - sorted_v.begin();\n        return\
    \ n - it; \n    }\n\n    void perform_reverse() {\n        rev ^= true;\n    \
    \    if (assigned != -1) return;\n        reverse(all(v));\n    }\n\n    void\
    \ truncate(int k) {\n        sz = k;\n        if (rev) perform_reverse();\n  \
    \      if (assigned != -1) return;\n        v.resize(k);\n        sorted_v = v;\n\
    \        sort(all(sorted_v));\n        if (assigned != -1) {\n            sum\
    \ = 1LL * assigned * sz;\n        } else {\n            sum = accumulate(all(v),\
    \ 0ll);\n        }\n    }\n};\n\nstruct Sqrt {\n    int n, cnt, block_sz = 450;\n\
    \    vector<Block> blocks;\n    vector<int> a, blockId;\n\n    Sqrt() {}\n   \
    \ Sqrt(int _n, vector<int> &a) {\n        this->n = _n;\n        this->a = a;\n\
    \        cnt = 0;\n        blocks.assign(4000, {});\n    }\n\n    void rebuild()\
    \ {\n        cnt = 0;\n        blockId.clear();\n        for (int i = 1; i <=\
    \ n; i += block_sz) {\n            int l = i, r = min(i + block_sz - 1, n);\n\
    \            vector<int> v(a.begin() + l, a.begin() + r + 1);\n            blocks[++cnt]\
    \ = Block(v);\n            blockId.push_back(cnt);\n        }\n    }\n\n    int\
    \ split(int i) {\n        if (i > n) return blockId.size();\n        int curPos\
    \ = 1;\n        for (auto it = blockId.begin(); it != blockId.end(); it++) {\n\
    \            int id = *it;\n            int curL = curPos, curR = curPos + blocks[id].size()\
    \ - 1;\n            if (curL <= i && i <= curR) {\n                if (i == curL)\
    \ return it-blockId.begin();\n                \n                if (blocks[id].rev)\
    \ {\n                    blocks[id].perform_reverse();\n                }\n  \
    \              int k = i - curL;\n                int newId = ++cnt;\n       \
    \         if (blocks[id].assigned != -1) {\n                    blocks[newId]\
    \ = Block(curR - curL + 1 - k, blocks[id].assigned);\n                } else {\n\
    \                    vector<int> tail = vector<int>(blocks[id].v.begin() + k,\
    \ blocks[id].v.end());\n                    blocks[newId] = Block(tail);\n   \
    \             }\n                blocks[id].truncate(k);\n                ++it;\n\
    \                it = blockId.insert(it, newId);\n                return it -\
    \ blockId.begin();\n            }\n            curPos = curR + 1;\n        }\n\
    \        return 0;\n    }\n\n    void insert(int i, int x) {\n        int j =\
    \ split(i);\n        n++;\n        int cur = ++cnt;\n        vector<int> v({x});\n\
    \        blocks[cur] = Block(v);\n        blockId.insert(blockId.begin() + j,\
    \ cur);\n    }\n\n    void erase(int i) {\n        int j = split(i);\n       \
    \ split(i + 1);\n        blockId.erase(blockId.begin() + j);\n        n--;\n \
    \   }\n\n    void set(int l, int r, int x) {\n        l = split(l), r = split(r\
    \ + 1);\n        for (int i = l; i < r; i++) {\n            blocks[blockId[i]].assigned\
    \ = x;\n        }\n    }\n\n    ll sum(int l, int r) {\n        l = split(l),\
    \ r = split(r + 1);\n        ll res = 0;\n        for (int i = l; i < r; i++)\
    \ {\n            res += blocks[ blockId[i] ].getSum();\n        }\n        return\
    \ res;\n    }\n\n    int numGreater(int l, int r, int x) {\n        l = split(l),\
    \ r = split(r + 1);\n        int res = 0;\n        for (int i = l; i < r; i++)\
    \ {\n            res += blocks[blockId[i]].getGreater(x);\n        }\n       \
    \ return res;\n    }\n\n    void Reverse(int l, int r) {\n        l = split(l),\
    \ r = split(r + 1);\n        for (int i = l; i < r; i++) {\n            blocks[blockId[i]].rev\
    \ ^= 1;\n        }\n        reverse(blockId.begin() + l, blockId.begin() + r);\n\
    \    }\n\n    void rebuild_if_need() {\n        a.resize(1);\n        for (auto\
    \ it : blockId) {\n            if (blocks[it].rev) {\n                blocks[it].perform_reverse();\n\
    \            }\n            if (blocks[it].assigned == -1) {\n               \
    \ for (auto x : blocks[it].v)\n                    a.push_back(x);\n         \
    \   } else {\n                for (int i = 0; i < blocks[it].sz; i++)\n      \
    \              a.push_back(blocks[it].assigned);\n            }\n        }\n \
    \       n = a.size() - 1;\n        rebuild();\n    }\n};\n#line 5 \"DataStructure/Yosupo/Unit_test_sqrt_split_rebuild.test.cpp\"\
    \n\n// Full_version: ch\xE8n, xo\xE1, g\xE1n \u0111o\u1EA1n, \u0111\u1EA3o \u0111\
    o\u1EA1n, t\u1ED5ng \u0111o\u1EA1n, \u0111\u1EBFm s\u1ED1 ph\u1EA7n t\u1EED >=\
    \ x (ch\u1EC9 s\u1ED1 t\u1EEB 1)\n// So v\u1EDBi vector th\u01B0\u1EDDng. block_sz\
    \ nh\u1ECF \u0111\u1EC3 c\xF3 nhi\u1EC1u block\n\nmt19937 rd(2961);\n\nvoid solve()\
    \ {\n    for (int it = 0; it < 300; it++) {\n        int n = rd() % 20 + 1;\n\
    \        vector<int> a(n + 1);\n        for (int i = 1; i <= n; i++) a[i] = rd()\
    \ % 50;\n        Sqrt s(n, a);\n        s.block_sz = rd() % 5 + 1;\n        s.rebuild();\n\
    \        vector<int> b(a.begin() + 1, a.end());          // b[i - 1] = ph\u1EA7\
    n t\u1EED th\u1EE9 i\n\n        for (int op = 0; op < 60; op++) {\n          \
    \  if (s.blockId.size() > 100) s.rebuild_if_need();\n            int len = b.size(),\
    \ type = rd() % 7;\n            if (type == 0) {\n                int i = rd()\
    \ % (len + 1) + 1, x = rd() % 50;\n                s.insert(i, x);\n         \
    \       b.insert(b.begin() + (i - 1), x);\n                continue;\n       \
    \     }\n            if (type == 1) {\n                if (len == 1) continue;\n\
    \                int i = rd() % len + 1;\n                s.erase(i);\n      \
    \          b.erase(b.begin() + (i - 1));\n                continue;\n        \
    \    }\n            int l = rd() % len + 1, r = l + rd() % (len - l + 1);\n  \
    \          if (type == 2) {\n                int x = rd() % 50;\n            \
    \    s.set(l, r, x);\n                for (int i = l; i <= r; i++) b[i - 1] =\
    \ x;\n            } else if (type == 3) {\n                s.Reverse(l, r);\n\
    \                reverse(b.begin() + (l - 1), b.begin() + r);\n            } else\
    \ if (type == 4) {\n                ll want = 0;\n                for (int i =\
    \ l; i <= r; i++) want += b[i - 1];\n                assert(s.sum(l, r) == want);\n\
    \            } else if (type == 5) {\n                int x = rd() % 50, want\
    \ = 0;\n                for (int i = l; i <= r; i++) want += b[i - 1] >= x;\n\
    \                assert(s.numGreater(l, r, x) == want);\n            } else {\n\
    \                s.rebuild_if_need();\n            }\n        }\n    }\n\n   \
    \ ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../SqrtDecomposition/Split_Rebuild/Full_version.h\"\
    \n\n// Full_version: ch\xE8n, xo\xE1, g\xE1n \u0111o\u1EA1n, \u0111\u1EA3o \u0111\
    o\u1EA1n, t\u1ED5ng \u0111o\u1EA1n, \u0111\u1EBFm s\u1ED1 ph\u1EA7n t\u1EED >=\
    \ x (ch\u1EC9 s\u1ED1 t\u1EEB 1)\n// So v\u1EDBi vector th\u01B0\u1EDDng. block_sz\
    \ nh\u1ECF \u0111\u1EC3 c\xF3 nhi\u1EC1u block\n\nmt19937 rd(2961);\n\nvoid solve()\
    \ {\n    for (int it = 0; it < 300; it++) {\n        int n = rd() % 20 + 1;\n\
    \        vector<int> a(n + 1);\n        for (int i = 1; i <= n; i++) a[i] = rd()\
    \ % 50;\n        Sqrt s(n, a);\n        s.block_sz = rd() % 5 + 1;\n        s.rebuild();\n\
    \        vector<int> b(a.begin() + 1, a.end());          // b[i - 1] = ph\u1EA7\
    n t\u1EED th\u1EE9 i\n\n        for (int op = 0; op < 60; op++) {\n          \
    \  if (s.blockId.size() > 100) s.rebuild_if_need();\n            int len = b.size(),\
    \ type = rd() % 7;\n            if (type == 0) {\n                int i = rd()\
    \ % (len + 1) + 1, x = rd() % 50;\n                s.insert(i, x);\n         \
    \       b.insert(b.begin() + (i - 1), x);\n                continue;\n       \
    \     }\n            if (type == 1) {\n                if (len == 1) continue;\n\
    \                int i = rd() % len + 1;\n                s.erase(i);\n      \
    \          b.erase(b.begin() + (i - 1));\n                continue;\n        \
    \    }\n            int l = rd() % len + 1, r = l + rd() % (len - l + 1);\n  \
    \          if (type == 2) {\n                int x = rd() % 50;\n            \
    \    s.set(l, r, x);\n                for (int i = l; i <= r; i++) b[i - 1] =\
    \ x;\n            } else if (type == 3) {\n                s.Reverse(l, r);\n\
    \                reverse(b.begin() + (l - 1), b.begin() + r);\n            } else\
    \ if (type == 4) {\n                ll want = 0;\n                for (int i =\
    \ l; i <= r; i++) want += b[i - 1];\n                assert(s.sum(l, r) == want);\n\
    \            } else if (type == 5) {\n                int x = rd() % 50, want\
    \ = 0;\n                for (int i = l; i <= r; i++) want += b[i - 1] >= x;\n\
    \                assert(s.numGreater(l, r, x) == want);\n            } else {\n\
    \                s.rebuild_if_need();\n            }\n        }\n    }\n\n   \
    \ ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - template.h
  - DataStructure/SqrtDecomposition/Split_Rebuild/Full_version.h
  isVerificationFile: true
  path: DataStructure/Yosupo/Unit_test_sqrt_split_rebuild.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Yosupo/Unit_test_sqrt_split_rebuild.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Yosupo/Unit_test_sqrt_split_rebuild.test.cpp
- /verify/DataStructure/Yosupo/Unit_test_sqrt_split_rebuild.test.cpp.html
title: DataStructure/Yosupo/Unit_test_sqrt_split_rebuild.test.cpp
---
