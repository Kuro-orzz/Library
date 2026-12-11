#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../SegTree/SegTreeBeats2.h"

// a[i] = min(a[i], x) trên đoạn, tổng đoạn (giá trị không âm). So với mảng thường

mt19937 rd(327313);

void solve() {
    for (int it = 0; it < 300; it++) {
        int n = rd() % 30 + 1;
        SegTreeBeats st(n + 1);
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rd() % 1000000000;
            st.build(1, 1, n, i, i, a[i]);
        }
        for (int op = 0; op < 60; op++) {
            int l = rd() % n + 1, r = l + rd() % (n - l + 1);
            if (rd() % 2) {
                int x = rd() % 1000000000;
                st.updateChmin(1, 1, n, l, r, x);
                for (int i = l; i <= r; i++) a[i] = min(a[i], (ll)x);
            } else {
                ll want = 0;
                for (int i = l; i <= r; i++) want += a[i];
                assert(st.getSum(1, 1, n, l, r) == want);
            }
        }
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}
