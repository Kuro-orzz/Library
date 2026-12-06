#include "../../template.h"

// Hierholzer: đường đi/chu trình Euler trên đồ thị có hướng (mỗi cạnh đi qua đúng 1 lần) (Không kiểm tra điều kiện tồn tại)
// s: đỉnh có out - in == 1, không có thì chọn bất kỳ
// return E+1 đỉnh
// Complexity: O(V + E)
// https://www.geeksforgeeks.org/dsa/hierholzers-algorithm-directed-graph/
vector<int> Hierholzer(int s, vector<vector<int>> &adj) {
    int n = adj.size();
    if (n == 0) return {};

    vector<int> curPath, circuit;
    curPath.push_back(s);
    while (curPath.size() > 0) {
        int currNode = curPath[curPath.size() - 1];
        if (adj[currNode].size() > 0) {
            int nextNode = adj[currNode].back();
            adj[currNode].pop_back();
            curPath.push_back(nextNode);
        } else {
            circuit.push_back(curPath.back());
            curPath.pop_back();
        }
    }
    reverse(circuit.begin(), circuit.end());
    return circuit;
}