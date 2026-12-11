#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../SegTree/PersistentSegTree.h"

// Giống CSES 1737 (Range Queries and Copies): gán a_k[pos] = x, tổng đoạn của a_k, sao chép a_k thành mảng mới
// So với cách làm trâu: giữ nguyên từng mảng

mt19937 rd(1737);

void solve() {
    for (int it = 0; it < 300; it++) {
        int n = rd() % 30 + 1;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rd() % 1000;

        PersistentSegTree t(n);
        Node *root = new Node(NULL, NULL, 0);
        t.build(root, 1, n, a);
        vector<Node*> ver = {root};
        vector<vector<ll>> arr = {vector<ll>(all(a))};

        for (int op = 0; op < 60; op++) {
            int k = rd() % ver.size(), type = rd() % 3;
            if (type == 0) {                            // gán
                int pos = rd() % n + 1;
                ll x = rd() % 1000000000;
                Node *nr = new Node(NULL, NULL, 0);
                t.update(ver[k], nr, 1, n, pos, x);
                ver[k] = nr;
                arr[k][pos] = x;
            } else if (type == 1) {                     // tổng đoạn
                int l = rd() % n + 1, r = l + rd() % (n - l + 1);
                ll want = 0;
                for (int i = l; i <= r; i++) want += arr[k][i];
                assert(t.getSum(ver[k], 1, n, l, r) == want);
            } else {                                    // sao chép
                ver.push_back(ver[k]);
                arr.push_back(arr[k]);
            }
        }
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}
