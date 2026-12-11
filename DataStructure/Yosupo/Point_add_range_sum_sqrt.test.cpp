#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"

#include "../../template.h"
#include "../SqrtDecomposition/Sqrt.h"

void solve() {
    int n, q; cin >> n >> q;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    SimpleSqrt s(n, a);                     // chỉ số từ 0
    while (q--) {
        int type; cin >> type;
        if (type == 0) {
            int p, x; cin >> p >> x;
            s.add(p, x);
        } else {
            int l, r; cin >> l >> r;
            cout << s.query(l, r - 1) << '\n';
        }
    }
}
