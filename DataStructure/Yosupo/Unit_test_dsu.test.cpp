#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../DSU/Dsu.h"
#include "../DSU/Dsu_2D.h"

// Các chức năng chính chưa có bài judge nào kiểm tra: Dsu::component_size, Dsu_2D (so với BFS)

mt19937 rd(20261212);
int rnd(int l, int r) { return l + rd() % (r - l + 1); }

// kích thước thành phần liên thông chứa (sx, sy) trên lưới g (1 = ô đầy), BFS
int bfs(const vector<vector<int>> &g, int sx, int sy) {
    int n = g.size(), m = g[0].size(), cnt = 0;
    vector<vector<int>> vis(n, vector<int>(m, 0));
    queue<pii> q;
    q.push({sx, sy}); vis[sx][sy] = 1;
    int dx[4] = {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop(); cnt++;
        for (int k = 0; k < 4; k++) {
            int a = x + dx[k], b = y + dy[k];
            if (a >= 0 && a < n && b >= 0 && b < m && g[a][b] && !vis[a][b]) vis[a][b] = 1, q.push({a, b});
        }
    }
    return cnt;
}

// nhãn thành phần liên thông của mọi ô đầy (ô trống = -1), BFS
vector<vector<int>> label(const vector<vector<int>> &g) {
    int n = g.size(), m = g[0].size(), id = 0;
    vector<vector<int>> lab(n, vector<int>(m, -1));
    int dx[4] = {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) {
        if (!g[i][j] || lab[i][j] != -1) continue;
        queue<pii> q;
        q.push({i, j}); lab[i][j] = id;
        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop();
            for (int k = 0; k < 4; k++) {
                int a = x + dx[k], b = y + dy[k];
                if (a >= 0 && a < n && b >= 0 && b < m && g[a][b] && lab[a][b] == -1) lab[a][b] = id, q.push({a, b});
            }
        }
        id++;
    }
    return lab;
}

int largest(const vector<vector<int>> &g) {
    int res = 0;
    for (int i = 0; i < (int)g.size(); i++)
        for (int j = 0; j < (int)g[0].size(); j++) if (g[i][j]) res = max(res, bfs(g, i, j));
    return res;
}

void solve() {
    // ---------- Dsu: merge, same_component, component_size (so với gán nhãn trâu) ----------
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 40);
        Dsu g(n);
        vector<int> comp(n + 1);
        iota(all(comp), 0);
        for (int op = 0; op < 80; op++) {
            int u = rnd(0, n), v = rnd(0, n);
            if (rd() % 2) {
                g.merge(u, v);
                int cv = comp[v];
                for (int &c : comp) if (c == cv) c = comp[u];
            } else {
                assert(g.same_component(u, v) == (comp[u] == comp[v]));
                assert(g.component_size(u) == count(all(comp), comp[u]));
            }
        }
    }

    // ---------- Dsu_2D (so với BFS trên lưới) ----------
    int dx[4] = {-1, 0, 0, 1}, dy[4] = {0, -1, 1, 0};
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 7), m = rnd(1, 7);
        vector<vector<int>> gi(n, vector<int>(m));
        vector<vector<char>> gc(n, vector<char>(m));
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) gi[i][j] = rd() % 2;
        gi[rnd(0, n - 1)][rnd(0, m - 1)] = 1;                  // luôn có ít nhất 1 ô đầy
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) gc[i][j] = gi[i][j] ? '#' : '.';

        Dsu_2D<int> di(n, m);
        Dsu_2D<char> dc(n, m);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) {
            if (!gi[i][j]) continue;
            for (int k = 0; k < 4; k++) {
                pii u = {i + dx[k], j + dy[k]};
                if (di.isValid(n, m, u) && gi[u.fi][u.se]) di.merge({i, j}, u), dc.merge({i, j}, u);
            }
        }

        // component_size, same_component (với các ô đầy)
        auto lab = label(gi);
        for (int t = 0; t < 10; t++) {
            pii a = {rnd(0, n - 1), rnd(0, m - 1)}, b = {rnd(0, n - 1), rnd(0, m - 1)};
            if (!gi[a.fi][a.se] || !gi[b.fi][b.se]) continue;
            assert(di.component_size(a) == bfs(gi, a.fi, a.se));
            assert(di.same_component(a, b) == (lab[a.fi][a.se] == lab[b.fi][b.se]));
        }

        // max_component
        assert(di.max_component() == largest(gi));

        // Try_all_cell: lật thêm 1 ô trống thành ô đầy, thành phần lớn nhất (LeetCode 827)
        int want = largest(gi);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (!gi[i][j]) {
            auto h = gi; h[i][j] = 1;
            want = max(want, largest(h));
        }
        assert(di.Try_all_cell(gi) == want);

        // Try_Row / Try_Col: tô kín 1 hàng / 1 cột, kích thước thành phần chứa hàng / cột đó (CF 1985 H1)
        for (int k = 0; k < n; k++) {
            auto h = gi;
            for (int j = 0; j < m; j++) h[k][j] = 1;
            assert(dc.Try_Row(k, gc) == bfs(h, k, 0));
        }
        for (int k = 0; k < m; k++) {
            auto h = gi;
            for (int i = 0; i < n; i++) h[i][k] = 1;
            assert(dc.Try_Col(k, gc) == bfs(h, 0, k));
        }
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}
