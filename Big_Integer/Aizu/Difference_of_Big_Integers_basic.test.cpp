#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/courses/library/6/NTL/2/NTL_2_B"

#include "../../template.h"
#include "../BigInt.h"

void solve() {
    string x, y; cin >> x >> y;
    BigInt a(x), b(y);
    cout << a - b << '\n';
}
