#define PROBLEM "https://judge.yosupo.jp/problem/addition_of_big_integers"

#include "../../template.h"
#include "../BigInt_full.h"

void solve() {
    int t; cin >> t;
    while (t--) {
        BigInt a, b; cin >> a >> b;
        cout << a + b << '\n';
    }
}
