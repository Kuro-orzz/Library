#include "../../template.h"

// Hierholzer: đường đi/chu trình Euler trên đồ thị có hướng (mỗi cạnh đi qua đúng 1 lần)
// Complexity: O(V + E)
// https://www.geeksforgeeks.org/dsa/hierholzers-algorithm-directed-graph/
class EulerPathDirected {
public:
    int n, m = 0;
    vector<vector<pii>> adj;        // adj[u] = {v, id}
    vector<int> deg;                // out - in
    vector<int> path, edges;        // E+1 vertex và danh sách id các cạnh

    EulerPathDirected(int n) : n(n), adj(n), deg(n, 0) {}

    void addEdge(int u, int v) {
        assert(0 <= u && u < n);
        assert(0 <= v && v < n);
        adj[u].push_back({v, m++});
        deg[u]++, deg[v]--;
    }

    // s: đỉnh bắt đầu, s = -1 thì tự chọn
    // return false nếu không có đường đi Euler bắt đầu từ s
    pair<bool, vector<int>> find(int s = -1) {
        if (n == 0) return {false, {}};

        // Điều kiện tồn tại: mọi đỉnh out == in, trừ đỉnh đầu (deg == 1) và đỉnh cuối (deg == -1)
        int start = -1, last = -1;
        for (int u = 0; u < n; u++) {
            if (abs(deg[u]) > 1) return {false, {}};
            if (deg[u] == 1) {
                if (start != -1) return {false, {}};
                start = u;
            } else if (deg[u] == -1) {
                if (last != -1) return {false, {}};
                last = u;
            }
        }
        if (start != -1) {
            if (s == -1) s = start;
            else if (s != start) return {false, {}};
        }
        if (s == -1) {
            s = 0;
            for (int u = 0; u < n; u++) {
                if (!adj[u].empty()) { s = u; break; }
            }
        }

        vector<int> ptr(n, 0);              // ptr[u]: cạnh tiếp theo chưa đi của u (không xóa cạnh khỏi adj)
        vector<pii> curPath = {{s, -1}};    // (đỉnh, cạnh vừa đi để tới đỉnh đó)
        path.clear(), edges.clear();
        while (!curPath.empty()) {
            auto [u, e] = curPath.back();
            if (ptr[u] < (int)adj[u].size()) {
                auto [v, id] = adj[u][ptr[u]++];
                curPath.push_back({v, id});
            } else {
                path.push_back(u);
                if (e != -1) edges.push_back(e);
                curPath.pop_back();
            }
        }
        if ((int)path.size() != m + 1) return {false, {}};
        reverse(path.begin(), path.end());
        reverse(edges.begin(), edges.end());
        return {true, path};
    }
};
