#define PROBLEM "https://judge.yosupo.jp/problem/eulerian_trail_directed"

#include "../../template.h"
#include "../Euler/EulerPathDirected.h"

void solve() {
    int t; cin >> t;
    while (t--) {
        int n, m; cin >> n >> m;
        EulerPathDirected ep(n);
        for (int i = 0; i < m; i++) {
            int u, v; cin >> u >> v;
            ep.addEdge(u, v);
        }
        if (!ep.find().fi) {
            cout << "No\n";
            continue;
        }
        cout << "Yes\n";
        for (int v : ep.path) cout << v << ' ';
        cout << '\n';
        for (int e : ep.edges) cout << e << ' ';
        cout << '\n';
    }
}
