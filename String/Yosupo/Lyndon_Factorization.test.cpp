#define PROBLEM "https://judge.yosupo.jp/problem/lyndon_factorization"

#include "../../template.h"
#include "../Lyndon.h"

void solve() {
    string s; cin >> s;
    for (int x : lyndon_factorization(s)) cout << x << ' ';
    cout << '\n';
}
