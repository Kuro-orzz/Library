#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_G"

#include "../../template.h"
#include "../SegTree/LazySegTree.h"

// RSQ and RAQ: cộng x vào a[s..t], tính tổng a[s..t]

void solve() {
    int n, q; cin >> n >> q;
    LazySegTree<ll> st(n);
    while (q--) {
        int type, s, t; cin >> type >> s >> t;
        if (type == 0) {
            int x; cin >> x;
            st.update(1, 1, n, s, t, x);
        } else {
            cout << st.getSum(1, 1, n, s, t) << '\n';
        }
    }
}
