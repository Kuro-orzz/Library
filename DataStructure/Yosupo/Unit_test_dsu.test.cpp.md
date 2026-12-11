---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/DSU/Dsu.h
    title: DataStructure/DSU/Dsu.h
  - icon: ':heavy_check_mark:'
    path: DataStructure/DSU/Dsu_2D.h
    title: DataStructure/DSU/Dsu_2D.h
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
  bundledCode: "#line 1 \"DataStructure/Yosupo/Unit_test_dsu.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 2 \"template.h\"\n\n#include\
    \ <bits/stdc++.h>\nusing namespace std;\n \n#define ll long long\n#define MOD\
    \ (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n#define unique(x) x.erase(unique(all(x)),\
    \ x.end())\n\n#define vi vector<int>\n#define pii pair<int, int>\n#define pll\
    \ pair<ll, ll>\n#define fi first\n#define se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll get_rand(ll r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\n\
    const int mod = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE*\
    \ f = fopen(TASK \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK\
    \ \".inp\", \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n\
    \    // }\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
    \    // int t; cin >> t;\n    // while(t--)\n        solve();\n    cerr << \"\\\
    nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" << '\\n';\n    return\
    \ 0;\n}\n#line 2 \"DataStructure/DSU/Dsu.h\"\n\n/* Diff: different between a[u]\
    \ and a[par[u]] */\n\nstruct Dsu {\n    vector<int> par, sz;\n    vector<ll> diff;\n\
    \n    Dsu() {}\n    Dsu(int n): par(n+1), sz(n+1, 1), diff(n+1) {\n        iota(all(par),\
    \ 0);\n    }\n\n    int find(int v) {\n        if (v == par[v]) return v;\n  \
    \      return par[v] = find(par[v]);\n    }\n    \n    void merge(int a, int b)\
    \ {\n        a = find(a);\n        b = find(b);\n        if (a == b) return;\n\
    \        if (sz[a] < sz[b]) swap(a, b);\n        par[b] = a;\n        sz[a] +=\
    \ sz[b];\n    }\n\n    bool same_component(int u, int v) {\n        return find(u)\
    \ == find(v);\n    }\n\n    int component_size(int u) {\n        u = find(u);\n\
    \        return sz[u];\n    }\n\n    /* https://judge.yosupo.jp/problem/unionfind_with_potential\
    \ */\n    int findPotential(int v, int mod) {\n        if (v == par[v]) return\
    \ v;\n        int p = par[v];\n        int root = findPotential(p, mod);\n   \
    \     diff[v] = (diff[v] + diff[p]) % mod;\n        return par[v] = root;\n  \
    \  }\n\n    bool mergePotential(int u, int v, int x, int mod) {\n        int pu\
    \ = findPotential(u, mod);\n        int pv = findPotential(v, mod);\n        if\
    \ (pu == pv) {\n            return (diff[u] - diff[v] + mod) % mod == x;\n   \
    \     }\n        if(sz[pu] < sz[pv]) {\n            swap(u, v);\n            swap(pu,\
    \ pv);\n            x = (mod - x) % mod;\n        }\n        par[pv] = pu;\n \
    \       sz[pu] += sz[pv];\n        diff[pv] = ((diff[u] - diff[v] - x) % mod +\
    \ mod) % mod;\n        return true;\n    }\n\n    int getDiff(int u, int v, int\
    \ mod) {\n        int pu = findPotential(u, mod);\n        int pv = findPotential(v,\
    \ mod);\n        if (pu != pv) return -1;\n        return (diff[u] - diff[v] +\
    \ mod) % mod;\n    }\n};\n#line 2 \"DataStructure/DSU/Dsu_2D.h\"\n\ntemplate <typename\
    \ T>\nstruct Dsu_2D {\n    int n, m;\n    vector<vector<pii>> par;\n    vector<vector<int>>\
    \ sz;\n\n    Dsu_2D() {}\n    Dsu_2D(int _n, int _m): n(_n), m(_m) {\n       \
    \ par.resize(n+1, vector<pii>(m+1));\n        sz.resize(n+1, vector<int>(m+1,\
    \ 1));\n        for (int i = 0; i <= n; i++) {\n            for (int j = 0; j\
    \ <= m; j++) {\n                par[i][j] = {i, j};\n            }\n        }\n\
    \    }\n\n    pii find(pii v) {\n        if (v == par[v.fi][v.se]) {\n       \
    \     return v;\n        }\n        return par[v.fi][v.se] = find(par[v.fi][v.se]);\n\
    \    }\n\n    void merge(pii a, pii b) {\n        a = find(a);\n        b = find(b);\n\
    \        if (a == b) return;\n        if (sz[a.fi][a.se] < sz[b.fi][b.se]) {\n\
    \            swap(a, b);\n        }\n        par[b.fi][b.se] = a;\n        sz[a.fi][a.se]\
    \ += sz[b.fi][b.se];\n    }\n\n    bool same_component(pii u, pii v) {\n     \
    \   return find(u) == find(v);\n    }\n\n    int component_size(pii u) {\n   \
    \     u = find(u);\n        return sz[u.fi][u.se];\n    }\n\n    int max_component()\
    \ {\n        int res = 0;\n        for (int i = 0; i < n; i++) {\n           \
    \ for (int j = 0; j < m; j++) {\n                res = max(res, sz[i][j]);\n \
    \           }\n        }\n        return res;\n    }\n\n    bool isValid(int n,\
    \ int m, pii u) {\n        return u.fi >= 0 && u.fi < n && u.se >= 0 && u.se <\
    \ m;\n    }\n\n    /*----------- Paint cell and check maximum component ---------*/\n\
    \    int Try_all_cell (vector<vector<T>> &a) {\n        int dx[4] = {-1, 0, 0,\
    \ 1};\n        int dy[4] = {0, -1, 1, 0};\n        int ans = max_component();\n\
    \        for (int i = 0; i < n; i++) {\n            for (int j = 0; j < m; j++)\
    \ {\n                if (a[i][j]) continue;\n                int t = 1;\n    \
    \            set<pii> s;\n                for (int k = 0; k < 4; k++) {\n    \
    \                pii u = {i + dx[k], j + dy[k]};\n                    if (isValid(n,\
    \ m, u) && a[u.fi][u.se]) {\n                        pii v = find(u);\n      \
    \                  if (s.count(v)) continue;\n                        t += sz[v.fi][v.se];\n\
    \                        s.insert(v);\n                    }\n               \
    \ }\n                ans = max(ans, t);\n            }\n        }\n        return\
    \ ans;\n    }\n    /*------------------------------------------------------------*/\n\
    \n    /*-------------------- Paint all row or col ------------------*/\n    int\
    \ Try_Row(int k, vector<vector<T>> &a) {\n        int dx[2] = {-1, 1};\n     \
    \   int dy[2] = {0, 0};\n        int res = 0;\n        set<pii> s;\n        for\
    \ (int i = 0; i < m; i++) {\n            if (a[k][i] == '.') res++;\n        \
    \    if (a[k][i] == '#') {\n                pii x = find({k, i});\n          \
    \      if (s.find(x) == s.end()) {\n                    res += sz[x.fi][x.se];\n\
    \                    s.insert({x.fi, x.se});\n                }\n            }\
    \ \n            for (int j = 0; j < 2; j++) {\n                pii u = {k + dx[j],\
    \ i + dy[j]};\n                if (isValid(n, m, u) && a[u.fi][u.se] == '#') {\n\
    \                    pii v = find(u);\n                    if (s.find(v) == s.end())\
    \ {\n                        s.insert(v);\n                        res += sz[v.fi][v.se];\n\
    \                    }   \n                }\n            }\n        }\n     \
    \   return res;\n    }\n\n    int Try_Col(int k, vector<vector<T>> &a) {\n   \
    \     int dx[2] = {0, 0};\n        int dy[2] = {-1, 1};\n        int res = 0;\n\
    \        set<pii> s;\n        for (int i = 0; i < n; i++) {\n            if (a[i][k]\
    \ == '.') res++;\n            if (a[i][k] == '#') {\n                pii x = find({i,\
    \ k});\n                if (s.find(x) == s.end()) {\n                    res +=\
    \ sz[x.fi][x.se];\n                    s.insert({x.fi, x.se});\n             \
    \   }\n            } \n            for (int j = 0; j < 2; j++) {\n           \
    \     pii u = {i+dx[j], k+dy[j]};\n                if (isValid(n, m, u) && a[u.fi][u.se]\
    \ == '#') {\n                    pii v = find(u);\n                    if (s.find(v)\
    \ == s.end()) {\n                        s.insert(v);\n                      \
    \  res += sz[v.fi][v.se];\n                    }   \n                }\n     \
    \       }\n        }\n        return res;\n    }\n    /*------------------------------------------------------------*/\n\
    };\n#line 6 \"DataStructure/Yosupo/Unit_test_dsu.test.cpp\"\n\n// C\xE1c ch\u1EE9\
    c n\u0103ng ch\xEDnh ch\u01B0a c\xF3 b\xE0i judge n\xE0o ki\u1EC3m tra: Dsu::component_size,\
    \ Dsu_2D (so v\u1EDBi BFS)\n\nmt19937 rd(20261212);\nint rnd(int l, int r) { return\
    \ l + rd() % (r - l + 1); }\n\n// k\xEDch th\u01B0\u1EDBc th\xE0nh ph\u1EA7n li\xEA\
    n th\xF4ng ch\u1EE9a (sx, sy) tr\xEAn l\u01B0\u1EDBi g (1 = \xF4 \u0111\u1EA7\
    y), BFS\nint bfs(const vector<vector<int>> &g, int sx, int sy) {\n    int n =\
    \ g.size(), m = g[0].size(), cnt = 0;\n    vector<vector<int>> vis(n, vector<int>(m,\
    \ 0));\n    queue<pii> q;\n    q.push({sx, sy}); vis[sx][sy] = 1;\n    int dx[4]\
    \ = {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};\n    while (!q.empty()) {\n        auto\
    \ [x, y] = q.front(); q.pop(); cnt++;\n        for (int k = 0; k < 4; k++) {\n\
    \            int a = x + dx[k], b = y + dy[k];\n            if (a >= 0 && a <\
    \ n && b >= 0 && b < m && g[a][b] && !vis[a][b]) vis[a][b] = 1, q.push({a, b});\n\
    \        }\n    }\n    return cnt;\n}\n\n// nh\xE3n th\xE0nh ph\u1EA7n li\xEA\
    n th\xF4ng c\u1EE7a m\u1ECDi \xF4 \u0111\u1EA7y (\xF4 tr\u1ED1ng = -1), BFS\n\
    vector<vector<int>> label(const vector<vector<int>> &g) {\n    int n = g.size(),\
    \ m = g[0].size(), id = 0;\n    vector<vector<int>> lab(n, vector<int>(m, -1));\n\
    \    int dx[4] = {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};\n    for (int i = 0; i\
    \ < n; i++) for (int j = 0; j < m; j++) {\n        if (!g[i][j] || lab[i][j] !=\
    \ -1) continue;\n        queue<pii> q;\n        q.push({i, j}); lab[i][j] = id;\n\
    \        while (!q.empty()) {\n            auto [x, y] = q.front(); q.pop();\n\
    \            for (int k = 0; k < 4; k++) {\n                int a = x + dx[k],\
    \ b = y + dy[k];\n                if (a >= 0 && a < n && b >= 0 && b < m && g[a][b]\
    \ && lab[a][b] == -1) lab[a][b] = id, q.push({a, b});\n            }\n       \
    \ }\n        id++;\n    }\n    return lab;\n}\n\nint largest(const vector<vector<int>>\
    \ &g) {\n    int res = 0;\n    for (int i = 0; i < (int)g.size(); i++)\n     \
    \   for (int j = 0; j < (int)g[0].size(); j++) if (g[i][j]) res = max(res, bfs(g,\
    \ i, j));\n    return res;\n}\n\nvoid solve() {\n    // ---------- Dsu: merge,\
    \ same_component, component_size (so v\u1EDBi g\xE1n nh\xE3n tr\xE2u) ----------\n\
    \    for (int it = 0; it < 500; it++) {\n        int n = rnd(1, 40);\n       \
    \ Dsu g(n);\n        vector<int> comp(n + 1);\n        iota(all(comp), 0);\n \
    \       for (int op = 0; op < 80; op++) {\n            int u = rnd(0, n), v =\
    \ rnd(0, n);\n            if (rd() % 2) {\n                g.merge(u, v);\n  \
    \              int cv = comp[v];\n                for (int &c : comp) if (c ==\
    \ cv) c = comp[u];\n            } else {\n                assert(g.same_component(u,\
    \ v) == (comp[u] == comp[v]));\n                assert(g.component_size(u) ==\
    \ count(all(comp), comp[u]));\n            }\n        }\n    }\n\n    // ----------\
    \ Dsu_2D (so v\u1EDBi BFS tr\xEAn l\u01B0\u1EDBi) ----------\n    int dx[4] =\
    \ {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};\n    for (int it = 0; it < 500; it++)\
    \ {\n        int n = rnd(1, 7), m = rnd(1, 7);\n        vector<vector<int>> gi(n,\
    \ vector<int>(m));\n        vector<vector<char>> gc(n, vector<char>(m));\n   \
    \     for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) gi[i][j] = rd()\
    \ % 2;\n        gi[rnd(0, n - 1)][rnd(0, m - 1)] = 1;                  // lu\xF4\
    n c\xF3 \xEDt nh\u1EA5t 1 \xF4 \u0111\u1EA7y\n        for (int i = 0; i < n; i++)\
    \ for (int j = 0; j < m; j++) gc[i][j] = gi[i][j] ? '#' : '.';\n\n        Dsu_2D<int>\
    \ di(n, m);\n        Dsu_2D<char> dc(n, m);\n        for (int i = 0; i < n; i++)\
    \ for (int j = 0; j < m; j++) {\n            if (!gi[i][j]) continue;\n      \
    \      for (int k = 0; k < 4; k++) {\n                pii u = {i + dx[k], j +\
    \ dy[k]};\n                if (di.isValid(n, m, u) && gi[u.fi][u.se]) di.merge({i,\
    \ j}, u), dc.merge({i, j}, u);\n            }\n        }\n\n        // component_size,\
    \ same_component (v\u1EDBi c\xE1c \xF4 \u0111\u1EA7y)\n        auto lab = label(gi);\n\
    \        for (int t = 0; t < 10; t++) {\n            pii a = {rnd(0, n - 1), rnd(0,\
    \ m - 1)}, b = {rnd(0, n - 1), rnd(0, m - 1)};\n            if (!gi[a.fi][a.se]\
    \ || !gi[b.fi][b.se]) continue;\n            assert(di.component_size(a) == bfs(gi,\
    \ a.fi, a.se));\n            assert(di.same_component(a, b) == (lab[a.fi][a.se]\
    \ == lab[b.fi][b.se]));\n        }\n\n        // max_component\n        assert(di.max_component()\
    \ == largest(gi));\n\n        // Try_all_cell: l\u1EADt th\xEAm 1 \xF4 tr\u1ED1\
    ng th\xE0nh \xF4 \u0111\u1EA7y, th\xE0nh ph\u1EA7n l\u1EDBn nh\u1EA5t (LeetCode\
    \ 827)\n        int want = largest(gi);\n        for (int i = 0; i < n; i++) for\
    \ (int j = 0; j < m; j++) if (!gi[i][j]) {\n            auto h = gi; h[i][j] =\
    \ 1;\n            want = max(want, largest(h));\n        }\n        assert(di.Try_all_cell(gi)\
    \ == want);\n\n        // Try_Row / Try_Col: t\xF4 k\xEDn 1 h\xE0ng / 1 c\u1ED9\
    t, k\xEDch th\u01B0\u1EDBc th\xE0nh ph\u1EA7n ch\u1EE9a h\xE0ng / c\u1ED9t \u0111\
    \xF3 (CF 1985 H1)\n        for (int k = 0; k < n; k++) {\n            auto h =\
    \ gi;\n            for (int j = 0; j < m; j++) h[k][j] = 1;\n            assert(dc.Try_Row(k,\
    \ gc) == bfs(h, k, 0));\n        }\n        for (int k = 0; k < m; k++) {\n  \
    \          auto h = gi;\n            for (int i = 0; i < n; i++) h[i][k] = 1;\n\
    \            assert(dc.Try_Col(k, gc) == bfs(h, 0, k));\n        }\n    }\n\n\
    \    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../DSU/Dsu.h\"\n#include \"../DSU/Dsu_2D.h\"\n\n\
    // C\xE1c ch\u1EE9c n\u0103ng ch\xEDnh ch\u01B0a c\xF3 b\xE0i judge n\xE0o ki\u1EC3\
    m tra: Dsu::component_size, Dsu_2D (so v\u1EDBi BFS)\n\nmt19937 rd(20261212);\n\
    int rnd(int l, int r) { return l + rd() % (r - l + 1); }\n\n// k\xEDch th\u01B0\
    \u1EDBc th\xE0nh ph\u1EA7n li\xEAn th\xF4ng ch\u1EE9a (sx, sy) tr\xEAn l\u01B0\
    \u1EDBi g (1 = \xF4 \u0111\u1EA7y), BFS\nint bfs(const vector<vector<int>> &g,\
    \ int sx, int sy) {\n    int n = g.size(), m = g[0].size(), cnt = 0;\n    vector<vector<int>>\
    \ vis(n, vector<int>(m, 0));\n    queue<pii> q;\n    q.push({sx, sy}); vis[sx][sy]\
    \ = 1;\n    int dx[4] = {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};\n    while (!q.empty())\
    \ {\n        auto [x, y] = q.front(); q.pop(); cnt++;\n        for (int k = 0;\
    \ k < 4; k++) {\n            int a = x + dx[k], b = y + dy[k];\n            if\
    \ (a >= 0 && a < n && b >= 0 && b < m && g[a][b] && !vis[a][b]) vis[a][b] = 1,\
    \ q.push({a, b});\n        }\n    }\n    return cnt;\n}\n\n// nh\xE3n th\xE0nh\
    \ ph\u1EA7n li\xEAn th\xF4ng c\u1EE7a m\u1ECDi \xF4 \u0111\u1EA7y (\xF4 tr\u1ED1\
    ng = -1), BFS\nvector<vector<int>> label(const vector<vector<int>> &g) {\n   \
    \ int n = g.size(), m = g[0].size(), id = 0;\n    vector<vector<int>> lab(n, vector<int>(m,\
    \ -1));\n    int dx[4] = {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};\n    for (int i\
    \ = 0; i < n; i++) for (int j = 0; j < m; j++) {\n        if (!g[i][j] || lab[i][j]\
    \ != -1) continue;\n        queue<pii> q;\n        q.push({i, j}); lab[i][j] =\
    \ id;\n        while (!q.empty()) {\n            auto [x, y] = q.front(); q.pop();\n\
    \            for (int k = 0; k < 4; k++) {\n                int a = x + dx[k],\
    \ b = y + dy[k];\n                if (a >= 0 && a < n && b >= 0 && b < m && g[a][b]\
    \ && lab[a][b] == -1) lab[a][b] = id, q.push({a, b});\n            }\n       \
    \ }\n        id++;\n    }\n    return lab;\n}\n\nint largest(const vector<vector<int>>\
    \ &g) {\n    int res = 0;\n    for (int i = 0; i < (int)g.size(); i++)\n     \
    \   for (int j = 0; j < (int)g[0].size(); j++) if (g[i][j]) res = max(res, bfs(g,\
    \ i, j));\n    return res;\n}\n\nvoid solve() {\n    // ---------- Dsu: merge,\
    \ same_component, component_size (so v\u1EDBi g\xE1n nh\xE3n tr\xE2u) ----------\n\
    \    for (int it = 0; it < 500; it++) {\n        int n = rnd(1, 40);\n       \
    \ Dsu g(n);\n        vector<int> comp(n + 1);\n        iota(all(comp), 0);\n \
    \       for (int op = 0; op < 80; op++) {\n            int u = rnd(0, n), v =\
    \ rnd(0, n);\n            if (rd() % 2) {\n                g.merge(u, v);\n  \
    \              int cv = comp[v];\n                for (int &c : comp) if (c ==\
    \ cv) c = comp[u];\n            } else {\n                assert(g.same_component(u,\
    \ v) == (comp[u] == comp[v]));\n                assert(g.component_size(u) ==\
    \ count(all(comp), comp[u]));\n            }\n        }\n    }\n\n    // ----------\
    \ Dsu_2D (so v\u1EDBi BFS tr\xEAn l\u01B0\u1EDBi) ----------\n    int dx[4] =\
    \ {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};\n    for (int it = 0; it < 500; it++)\
    \ {\n        int n = rnd(1, 7), m = rnd(1, 7);\n        vector<vector<int>> gi(n,\
    \ vector<int>(m));\n        vector<vector<char>> gc(n, vector<char>(m));\n   \
    \     for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) gi[i][j] = rd()\
    \ % 2;\n        gi[rnd(0, n - 1)][rnd(0, m - 1)] = 1;                  // lu\xF4\
    n c\xF3 \xEDt nh\u1EA5t 1 \xF4 \u0111\u1EA7y\n        for (int i = 0; i < n; i++)\
    \ for (int j = 0; j < m; j++) gc[i][j] = gi[i][j] ? '#' : '.';\n\n        Dsu_2D<int>\
    \ di(n, m);\n        Dsu_2D<char> dc(n, m);\n        for (int i = 0; i < n; i++)\
    \ for (int j = 0; j < m; j++) {\n            if (!gi[i][j]) continue;\n      \
    \      for (int k = 0; k < 4; k++) {\n                pii u = {i + dx[k], j +\
    \ dy[k]};\n                if (di.isValid(n, m, u) && gi[u.fi][u.se]) di.merge({i,\
    \ j}, u), dc.merge({i, j}, u);\n            }\n        }\n\n        // component_size,\
    \ same_component (v\u1EDBi c\xE1c \xF4 \u0111\u1EA7y)\n        auto lab = label(gi);\n\
    \        for (int t = 0; t < 10; t++) {\n            pii a = {rnd(0, n - 1), rnd(0,\
    \ m - 1)}, b = {rnd(0, n - 1), rnd(0, m - 1)};\n            if (!gi[a.fi][a.se]\
    \ || !gi[b.fi][b.se]) continue;\n            assert(di.component_size(a) == bfs(gi,\
    \ a.fi, a.se));\n            assert(di.same_component(a, b) == (lab[a.fi][a.se]\
    \ == lab[b.fi][b.se]));\n        }\n\n        // max_component\n        assert(di.max_component()\
    \ == largest(gi));\n\n        // Try_all_cell: l\u1EADt th\xEAm 1 \xF4 tr\u1ED1\
    ng th\xE0nh \xF4 \u0111\u1EA7y, th\xE0nh ph\u1EA7n l\u1EDBn nh\u1EA5t (LeetCode\
    \ 827)\n        int want = largest(gi);\n        for (int i = 0; i < n; i++) for\
    \ (int j = 0; j < m; j++) if (!gi[i][j]) {\n            auto h = gi; h[i][j] =\
    \ 1;\n            want = max(want, largest(h));\n        }\n        assert(di.Try_all_cell(gi)\
    \ == want);\n\n        // Try_Row / Try_Col: t\xF4 k\xEDn 1 h\xE0ng / 1 c\u1ED9\
    t, k\xEDch th\u01B0\u1EDBc th\xE0nh ph\u1EA7n ch\u1EE9a h\xE0ng / c\u1ED9t \u0111\
    \xF3 (CF 1985 H1)\n        for (int k = 0; k < n; k++) {\n            auto h =\
    \ gi;\n            for (int j = 0; j < m; j++) h[k][j] = 1;\n            assert(dc.Try_Row(k,\
    \ gc) == bfs(h, k, 0));\n        }\n        for (int k = 0; k < m; k++) {\n  \
    \          auto h = gi;\n            for (int i = 0; i < n; i++) h[i][k] = 1;\n\
    \            assert(dc.Try_Col(k, gc) == bfs(h, 0, k));\n        }\n    }\n\n\
    \    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - template.h
  - DataStructure/DSU/Dsu.h
  - DataStructure/DSU/Dsu_2D.h
  isVerificationFile: true
  path: DataStructure/Yosupo/Unit_test_dsu.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:28:54+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: DataStructure/Yosupo/Unit_test_dsu.test.cpp
layout: document
redirect_from:
- /verify/DataStructure/Yosupo/Unit_test_dsu.test.cpp
- /verify/DataStructure/Yosupo/Unit_test_dsu.test.cpp.html
title: DataStructure/Yosupo/Unit_test_dsu.test.cpp
---
