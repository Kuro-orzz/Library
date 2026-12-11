#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../SqrtDecomposition/Split_Rebuild/Full_version.h"

// Full_version: chèn, xoá, gán đoạn, đảo đoạn, tổng đoạn, đếm số phần tử >= x (chỉ số từ 1)
// So với vector thường. block_sz nhỏ để có nhiều block

mt19937 rd(2961);

void solve() {
    for (int it = 0; it < 300; it++) {
        int n = rd() % 20 + 1;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rd() % 50;
        Sqrt s(n, a);
        s.block_sz = rd() % 5 + 1;
        s.rebuild();
        vector<int> b(a.begin() + 1, a.end());          // b[i - 1] = phần tử thứ i

        for (int op = 0; op < 60; op++) {
            if (s.blockId.size() > 100) s.rebuild_if_need();
            int len = b.size(), type = rd() % 7;
            if (type == 0) {
                int i = rd() % (len + 1) + 1, x = rd() % 50;
                s.insert(i, x);
                b.insert(b.begin() + (i - 1), x);
                continue;
            }
            if (type == 1) {
                if (len == 1) continue;
                int i = rd() % len + 1;
                s.erase(i);
                b.erase(b.begin() + (i - 1));
                continue;
            }
            int l = rd() % len + 1, r = l + rd() % (len - l + 1);
            if (type == 2) {
                int x = rd() % 50;
                s.set(l, r, x);
                for (int i = l; i <= r; i++) b[i - 1] = x;
            } else if (type == 3) {
                s.Reverse(l, r);
                reverse(b.begin() + (l - 1), b.begin() + r);
            } else if (type == 4) {
                ll want = 0;
                for (int i = l; i <= r; i++) want += b[i - 1];
                assert(s.sum(l, r) == want);
            } else if (type == 5) {
                int x = rd() % 50, want = 0;
                for (int i = l; i <= r; i++) want += b[i - 1] >= x;
                assert(s.numGreater(l, r, x) == want);
            } else {
                s.rebuild_if_need();
            }
        }
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}
