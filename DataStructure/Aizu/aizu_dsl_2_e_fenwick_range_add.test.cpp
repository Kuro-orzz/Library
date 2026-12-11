#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/2/DSL_2_E"

#include "../../template.h"
#include "../Fenwick/Fenwick.h"

// Range Add Query: cộng x vào a[s..t], hỏi a[i] => update_range + get(i)

void solve() {
    int n, q; cin >> n >> q;
    Fenwick<ll> BIT(n);
    while (q--) {
        int type; cin >> type;
        if (type == 0) {
            int s, t, x; cin >> s >> t >> x;
            BIT.update_range(s, t, x);
        } else {
            int i; cin >> i;
            cout << BIT.get(i) << '\n';
        }
    }
}
