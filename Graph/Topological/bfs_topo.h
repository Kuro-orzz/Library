#include "../../template.h"


vector<int> bfs_topo(int n, vector<vector<int>>& adj, vector<int> indeg) {
    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (!indeg[i]) q.push(i);
    }
    vector<int> topo;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : adj[u]) {
            indeg[v]--;
            if (!indeg[v]) q.push(v);
        }
    }
    if (topo.size() != n) return {};
    return topo;
}