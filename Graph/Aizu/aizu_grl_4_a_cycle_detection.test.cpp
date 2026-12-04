#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/4/GRL_4_A"

#include "../../template.h"
#include "../Topological/bfs_topo.h"

void solve() {
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0);
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        indeg[v]++;
    }
    cout << (bfs_topo(n, adj, indeg).empty() ? 1 : 0) << '\n';
}