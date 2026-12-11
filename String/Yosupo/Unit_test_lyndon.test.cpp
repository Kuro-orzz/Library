#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../Lyndon.h"

// So sánh với cách làm trâu: xét mọi phép xoay
bool brute_necklace(const vector<int>& a, bool strict) {
    int n = a.size();
    for (int r = 1; r < n; r++) {
        vector<int> b(a.begin() + r, a.end());
        b.insert(b.end(), a.begin(), a.begin() + r);
        if (strict ? !(a < b) : !(a <= b)) return false;
    }
    return true;
}

int brute_min_rotation(const string& s) {
    int n = s.size(), r = 0;
    for (int i = 1; i < n; i++) {
        if (s.substr(i) + s.substr(0, i) < s.substr(r) + s.substr(0, r)) r = i;
    }
    return r;
}

// Từ đầu tiên của phân tích Lyndon là tiền tố Lyndon dài nhất
vector<int> brute_factorization(const string& s) {
    vector<int> res = {0};
    int i = 0, n = s.size();
    while (i < n) {
        int len = 1;
        for (int l = 1; i + l <= n; l++) {
            string w = s.substr(i, l);
            if (brute_necklace(vector<int>(w.begin(), w.end()), true)) len = l;
        }
        i += len;
        res.push_back(i);
    }
    return res;
}

ll ipow(ll b, int e) { ll r = 1; while (e--) r *= b; return r; }

void solve() {
    // FKM: đúng tập và đúng thứ tự từ điển so với duyệt hết k^n xâu
    for (int k = 1; k <= 4; k++) {
        for (int n = 1; ipow(k, n) <= 5000 && n <= 12; n++) {
            vector<vector<int>> L, N, P;
            vector<int> a(n, 0);
            for (ll x = 0; x < ipow(k, n); x++) {
                ll y = x;
                for (int i = n - 1; i >= 0; i--) a[i] = y % k, y /= k;
                if (brute_necklace(a, true)) L.push_back(a);
                if (brute_necklace(a, false)) N.push_back(a);
            }
            assert(lyndon_words(k, n) == L);
            assert(necklaces(k, n) == N);

            // mọi xâu FKM trả về đều tăng dần và có dạng a[i] = a[i - p]
            fkm(k, n, [&](const vector<int>& b, int p) {
                assert(P.empty() || P.back() < b);
                for (int i = p; i < n; i++) assert(b[i] == b[i - p]);
                assert(brute_necklace(vector<int>(b.begin(), b.begin() + p), true));
                P.push_back(b);
            });
        }
    }

    // Đếm bằng công thức mu / phi
    auto mu = [](int x) { int r = 1; for (int p = 2; p * p <= x; p++) if (x % p == 0) { x /= p; if (x % p == 0) return 0; r = -r; } return x > 1 ? -r : r; };
    auto phi = [](int x) { int r = x; for (int p = 2; p * p <= x; p++) if (x % p == 0) { while (x % p == 0) x /= p; r -= r / p; } return x > 1 ? r - r / x : r; };
    for (auto [k, n] : vector<pii>{ {2, 16}, {2, 18}, {3, 10}, {5, 7}, {26, 4} }) {
        ll cl = 0, cn = 0;
        for (int d = 1; d <= n; d++) if (n % d == 0) cl += mu(d) * ipow(k, n / d), cn += phi(d) * ipow(k, n / d);
        assert((ll)lyndon_words(k, n).size() == cl / n);
        assert((ll)necklaces(k, n).size() == cn / n);
    }

    // Ví dụ k = 2, n = 4
    assert(lyndon_words(2, 4) == (vector<vector<int>>{ {0, 0, 0, 1}, {0, 0, 1, 1}, {0, 1, 1, 1} }));
    assert(necklaces(2, 4).size() == 6u);

    // Duval và phép xoay nhỏ nhất
    assert(lyndon_factorization(string("babaabaab")) == (vector<int>{0, 1, 3, 6, 9}));
    assert(lyndon_factorization(string("ababacaca")) == (vector<int>{0, 8, 9}));
    assert(lyndon_factorization(vector<int>{3, 1, 2}) == (vector<int>{0, 1, 3}));
    assert(lyndon_factorization(string("")) == (vector<int>{0}));
    assert(min_rotation(string("bca")) == 2);
    assert(min_rotation(vector<int>{2, 0, 1, 0, 1}) == 1);
    mt19937 g(7);
    for (int it = 0; it < 20000; it++) {
        int n = g() % 12 + 1, k = g() % 3 + 1;
        string s;
        for (int i = 0; i < n; i++) s += char('a' + g() % k);
        assert(lyndon_factorization(s) == brute_factorization(s));
        assert(min_rotation(s) == brute_min_rotation(s));
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}
