#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/3/DSL/1/DSL_1_A"

#include "../../template.h"
#include "../DSU/Dsu.h"

void solve() {
    int n, q; cin >> n >> q;
    Dsu g(n);
    while (q--) {
        int com, x, y; cin >> com >> x >> y;
        if (com == 0) g.merge(x, y);
        else cout << (g.same_component(x, y) ? 1 : 0) << '\n';
    }
}
