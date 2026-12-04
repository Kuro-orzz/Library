#include "../../template.h"

// color[u]: 0 not visit, 1 visiting, 2 visited 
// return false nếu gặp chu trình
bool topo_dfs(int u, vector<vector<int>>& adj, vector<int>& color, vector<int>& topo) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) return false;
        if (!color[v] && !topo_dfs(v, adj, color, topo)) return false;
    }
    color[u] = 2;
    topo.push_back(u);
    return true;
}

vector<int> dfs_topo(int n, vector<vector<int>>& adj) {
    vector<int> color(n, 0), topo;
    for (int i = 0; i < n; i++) {
        if (color[i]) continue;
        if (!topo_dfs(i, adj, color, topo)) return {};
    }
    reverse(topo.begin(), topo.end());
    return topo;
}