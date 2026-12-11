---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Lyndon.h
    title: String/Lyndon.h
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"String/Yosupo/Unit_test_lyndon.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 2 \"template.h\"\n\n#include\
    \ <bits/stdc++.h>\nusing namespace std;\n \n#define ll long long\n#define MOD\
    \ (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n#define unique(x) x.erase(unique(all(x)),\
    \ x.end())\n\n#define vi vector<int>\n#define pii pair<int, int>\n#define pll\
    \ pair<ll, ll>\n#define fi first\n#define se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll get_rand(ll r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\n\
    const int mod = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE*\
    \ f = fopen(TASK \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK\
    \ \".inp\", \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n\
    \    // }\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
    \    // int t; cin >> t;\n    // while(t--)\n        solve();\n    cerr << \"\\\
    nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" << '\\n';\n    return\
    \ 0;\n}\n#line 2 \"String/Lyndon.h\"\n\n// Lyndon word: l\xE0 string < m\u1ECD\
    i ph\xE9p xoay kh\xE1c v\xE0 ph\u1EA3i l\xE0 x\xE2u nguy\xEAn th\u1EE7y\n// V\xF2\
    ng c\u1ED5 (necklace): x\xE2u nh\u1ECF nh\u1EA5t (<=) trong c\xE1c ph\xE9p xoay\
    \ c\u1EE7a n\xF3, vd \"aab\", \"abab\", \"aaa\"\n//     m\u1ED7i l\u1EDBp x\xE2\
    u xoay v\xF2ng \u0111\u01B0\u1EE3c v\u1EDBi nhau c\xF3 \u0111\xFAng 1 v\xF2ng\
    \ c\u1ED5 l\xE0m \u0111\u1EA1i di\u1EC7n\n// Ti\u1EC1n-v\xF2ng-c\u1ED5 (prenecklace):\
    \ ti\u1EC1n t\u1ED1 c\u1EE7a m\u1ED9t v\xF2ng c\u1ED5, vd \"aba\" (ti\u1EC1n t\u1ED1\
    \ c\u1EE7a \"abab\")\n\n// FKM: duy\u1EC7t m\u1ECDi ti\u1EC1n-v\xF2ng-c\u1ED5\
    \ a[0..n-1] tr\xEAn k k\xFD t\u1EF1 0..k-1 theo th\u1EE9 t\u1EF1 t\u1EEB \u0111\
    i\u1EC3n t\u0103ng d\u1EA7n,\n// v\u1EDBi m\u1ED7i x\xE2u g\u1ECDi f(a, p), p\
    \ = \u0111\u1ED9 d\xE0i ti\u1EC1n t\u1ED1 Lyndon d\xE0i nh\u1EA5t c\u1EE7a a (a[i]\
    \ = a[i - p] v\u1EDBi m\u1ECDi i >= p)\n//     a l\xE0 v\xF2ng c\u1ED5  <=>  n\
    \ % p == 0\n//     a l\xE0 t\u1EEB Lyndon <=> p == n\n// Complexity: O(1) trung\
    \ b\xECnh m\u1ED7i x\xE2u (k >= 2), ch\u01B0a t\xEDnh th\u1EDDi gian c\u1EE7a\
    \ f\ntemplate <class F>\nvoid fkm(int k, int n, F f) {\n    assert(k >= 1 && n\
    \ >= 1);\n    vector<int> a(n, 0);\n    const vector<int>& cur = a;         //\
    \ f ch\u1EC9 \u0111\u01B0\u1EE3c \u0111\u1ECDc a\n    int p = 1;\n    while (true)\
    \ {\n        f(cur, p);\n        int i = n - 1;                  // v\u1ECB tr\xED\
    \ cu\u1ED1i c\xF9ng c\xF2n t\u0103ng \u0111\u01B0\u1EE3c\n        while (i >=\
    \ 0 && a[i] == k - 1) i--;\n        if (i < 0) break;\n        a[i]++, p = i +\
    \ 1;\n        for (int j = i + 1; j < n; j++) a[j] = a[j - p];\n    }\n}\n\n//\
    \ M\u1ECDi t\u1EEB Lyndon \u0111\u1ED9 d\xE0i n, theo th\u1EE9 t\u1EF1 t\u1EEB\
    \ \u0111i\u1EC3n\n// S\u1ED1 l\u01B0\u1EE3ng: (1/n) * sum_{d | n} mu(d) * k^(n/d),\
    \ vd k = 2: 2, 1, 2, 3, 6, 9, 18, ... (n = 1, 2, ...)\nvector<vector<int>> lyndon_words(int\
    \ k, int n) {\n    vector<vector<int>> res;\n    fkm(k, n, [&](const vector<int>&\
    \ a, int p) {\n        if (p == n) res.push_back(a);\n    });\n    return res;\n\
    }\n\n// M\u1ECDi v\xF2ng c\u1ED5 \u0111\u1ED9 d\xE0i n, theo th\u1EE9 t\u1EF1\
    \ t\u1EEB \u0111i\u1EC3n (= s\u1ED1 c\xE1ch t\xF4 n h\u1EA1t tr\xEAn v\xF2ng tr\xF2\
    n b\u1EB1ng k m\xE0u, coi ph\xE9p xoay l\xE0 nh\u01B0 nhau)\n// S\u1ED1 l\u01B0\
    \u1EE3ng: (1/n) * sum_{d | n} phi(d) * k^(n/d), vd k = 2: 2, 3, 4, 6, 8, 14, 20,\
    \ ... (n = 1, 2, ...)\nvector<vector<int>> necklaces(int k, int n) {\n    vector<vector<int>>\
    \ res;\n    fkm(k, n, [&](const vector<int>& a, int p) {\n        if (n % p ==\
    \ 0) res.push_back(a);\n    });\n    return res;\n}\n\n// Ph\xE2n t\xEDch Lyndon\
    \ (Duval): s = w1 w2 ... wm, m\u1ED7i wi l\xE0 t\u1EEB Lyndon v\xE0 w1 >= w2 >=\
    \ ... >= wm (c\xE1ch t\xE1ch l\xE0 duy nh\u1EA5t)\n// Tr\u1EA3 v\u1EC1 v\u1ECB\
    \ tr\xED c\u1EAFt 0 = a0 < a1 < ... < am = |s|, wi = s[a(i-1), ai)\n// vd \"babaabaab\"\
    \ -> 0 1 3 6 9 (b | ab | aab | aab)\n// T: string ho\u1EB7c vector\n// Complexity:\
    \ O(|s|)\ntemplate <class T>\nvector<int> lyndon_factorization(const T& s) {\n\
    \    int n = s.size(), i = 0;\n    vector<int> res = {0};\n    while (i < n) {\n\
    \        // s[i..j) = u^t v v\u1EDBi u = s[i, i + j - k) l\xE0 t\u1EEB Lyndon,\
    \ v l\xE0 ti\u1EC1n t\u1ED1 th\u1EADt s\u1EF1 c\u1EE7a u\n        int j = i +\
    \ 1, k = i;\n        while (j < n && s[k] <= s[j]) {\n            if (s[k] < s[j])\
    \ k = i;     // s[i..j] th\xE0nh 1 t\u1EEB Lyndon m\u1EDBi d\xE0i h\u01A1n\n \
    \           else k++;                   // v\u1EABn l\u1EB7p l\u1EA1i u\n    \
    \        j++;\n        }\n        while (i <= k) {                // t\xE1ch c\xE1\
    c b\u1EA3n sao c\u1EE7a u\n            i += j - k;\n            res.push_back(i);\n\
    \        }\n    }\n    return res;\n}\n\n// Ph\xE9p xoay nh\u1ECF nh\u1EA5t: tr\u1EA3\
    \ v\u1EC1 r nh\u1ECF nh\u1EA5t sao cho s[r..] + s[..r) nh\u1ECF nh\u1EA5t theo\
    \ th\u1EE9 t\u1EF1 t\u1EEB \u0111i\u1EC3n\n// Duval tr\xEAn s + s: r = \u0111\u1EA7\
    u nh\xF3m cu\u1ED1i c\xF9ng (c\xE1c t\u1EEB Lyndon b\u1EB1ng nhau li\xEAn ti\u1EBF\
    p) b\u1EAFt \u0111\u1EA7u tr\u01B0\u1EDBc |s|\n// Complexity: O(|s|)\ntemplate\
    \ <class T>\nint min_rotation(const T& t) {\n    int n = t.size(), i = 0, r =\
    \ 0;\n    T s = t;\n    s.insert(s.end(), t.begin(), t.end());\n    while (i <\
    \ n) {\n        r = i;\n        int j = i + 1, k = i;\n        while (j < 2 *\
    \ n && s[k] <= s[j]) {\n            if (s[k] < s[j]) k = i;\n            else\
    \ k++;\n            j++;\n        }\n        while (i <= k) i += j - k;\n    }\n\
    \    return r;\n}\n#line 5 \"String/Yosupo/Unit_test_lyndon.test.cpp\"\n\n// So\
    \ s\xE1nh v\u1EDBi c\xE1ch l\xE0m tr\xE2u: x\xE9t m\u1ECDi ph\xE9p xoay\nbool\
    \ brute_necklace(const vector<int>& a, bool strict) {\n    int n = a.size();\n\
    \    for (int r = 1; r < n; r++) {\n        vector<int> b(a.begin() + r, a.end());\n\
    \        b.insert(b.end(), a.begin(), a.begin() + r);\n        if (strict ? !(a\
    \ < b) : !(a <= b)) return false;\n    }\n    return true;\n}\n\nint brute_min_rotation(const\
    \ string& s) {\n    int n = s.size(), r = 0;\n    for (int i = 1; i < n; i++)\
    \ {\n        if (s.substr(i) + s.substr(0, i) < s.substr(r) + s.substr(0, r))\
    \ r = i;\n    }\n    return r;\n}\n\n// T\u1EEB \u0111\u1EA7u ti\xEAn c\u1EE7\
    a ph\xE2n t\xEDch Lyndon l\xE0 ti\u1EC1n t\u1ED1 Lyndon d\xE0i nh\u1EA5t\nvector<int>\
    \ brute_factorization(const string& s) {\n    vector<int> res = {0};\n    int\
    \ i = 0, n = s.size();\n    while (i < n) {\n        int len = 1;\n        for\
    \ (int l = 1; i + l <= n; l++) {\n            string w = s.substr(i, l);\n   \
    \         if (brute_necklace(vector<int>(w.begin(), w.end()), true)) len = l;\n\
    \        }\n        i += len;\n        res.push_back(i);\n    }\n    return res;\n\
    }\n\nll ipow(ll b, int e) { ll r = 1; while (e--) r *= b; return r; }\n\nvoid\
    \ solve() {\n    // FKM: \u0111\xFAng t\u1EADp v\xE0 \u0111\xFAng th\u1EE9 t\u1EF1\
    \ t\u1EEB \u0111i\u1EC3n so v\u1EDBi duy\u1EC7t h\u1EBFt k^n x\xE2u\n    for (int\
    \ k = 1; k <= 4; k++) {\n        for (int n = 1; ipow(k, n) <= 5000 && n <= 12;\
    \ n++) {\n            vector<vector<int>> L, N, P;\n            vector<int> a(n,\
    \ 0);\n            for (ll x = 0; x < ipow(k, n); x++) {\n                ll y\
    \ = x;\n                for (int i = n - 1; i >= 0; i--) a[i] = y % k, y /= k;\n\
    \                if (brute_necklace(a, true)) L.push_back(a);\n              \
    \  if (brute_necklace(a, false)) N.push_back(a);\n            }\n            assert(lyndon_words(k,\
    \ n) == L);\n            assert(necklaces(k, n) == N);\n\n            // m\u1ECD\
    i x\xE2u FKM tr\u1EA3 v\u1EC1 \u0111\u1EC1u t\u0103ng d\u1EA7n v\xE0 c\xF3 d\u1EA1\
    ng a[i] = a[i - p]\n            fkm(k, n, [&](const vector<int>& b, int p) {\n\
    \                assert(P.empty() || P.back() < b);\n                for (int\
    \ i = p; i < n; i++) assert(b[i] == b[i - p]);\n                assert(brute_necklace(vector<int>(b.begin(),\
    \ b.begin() + p), true));\n                P.push_back(b);\n            });\n\
    \        }\n    }\n\n    // \u0110\u1EBFm b\u1EB1ng c\xF4ng th\u1EE9c mu / phi\n\
    \    auto mu = [](int x) { int r = 1; for (int p = 2; p * p <= x; p++) if (x %\
    \ p == 0) { x /= p; if (x % p == 0) return 0; r = -r; } return x > 1 ? -r : r;\
    \ };\n    auto phi = [](int x) { int r = x; for (int p = 2; p * p <= x; p++) if\
    \ (x % p == 0) { while (x % p == 0) x /= p; r -= r / p; } return x > 1 ? r - r\
    \ / x : r; };\n    for (auto [k, n] : vector<pii>{ {2, 16}, {2, 18}, {3, 10},\
    \ {5, 7}, {26, 4} }) {\n        ll cl = 0, cn = 0;\n        for (int d = 1; d\
    \ <= n; d++) if (n % d == 0) cl += mu(d) * ipow(k, n / d), cn += phi(d) * ipow(k,\
    \ n / d);\n        assert((ll)lyndon_words(k, n).size() == cl / n);\n        assert((ll)necklaces(k,\
    \ n).size() == cn / n);\n    }\n\n    // V\xED d\u1EE5 k = 2, n = 4\n    assert(lyndon_words(2,\
    \ 4) == (vector<vector<int>>{ {0, 0, 0, 1}, {0, 0, 1, 1}, {0, 1, 1, 1} }));\n\
    \    assert(necklaces(2, 4).size() == 6u);\n\n    // Duval v\xE0 ph\xE9p xoay\
    \ nh\u1ECF nh\u1EA5t\n    assert(lyndon_factorization(string(\"babaabaab\")) ==\
    \ (vector<int>{0, 1, 3, 6, 9}));\n    assert(lyndon_factorization(string(\"ababacaca\"\
    )) == (vector<int>{0, 8, 9}));\n    assert(lyndon_factorization(vector<int>{3,\
    \ 1, 2}) == (vector<int>{0, 1, 3}));\n    assert(lyndon_factorization(string(\"\
    \")) == (vector<int>{0}));\n    assert(min_rotation(string(\"bca\")) == 2);\n\
    \    assert(min_rotation(vector<int>{2, 0, 1, 0, 1}) == 1);\n    mt19937 g(7);\n\
    \    for (int it = 0; it < 20000; it++) {\n        int n = g() % 12 + 1, k = g()\
    \ % 3 + 1;\n        string s;\n        for (int i = 0; i < n; i++) s += char('a'\
    \ + g() % k);\n        assert(lyndon_factorization(s) == brute_factorization(s));\n\
    \        assert(min_rotation(s) == brute_min_rotation(s));\n    }\n\n    ll a,\
    \ b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../Lyndon.h\"\n\n// So s\xE1nh v\u1EDBi c\xE1ch\
    \ l\xE0m tr\xE2u: x\xE9t m\u1ECDi ph\xE9p xoay\nbool brute_necklace(const vector<int>&\
    \ a, bool strict) {\n    int n = a.size();\n    for (int r = 1; r < n; r++) {\n\
    \        vector<int> b(a.begin() + r, a.end());\n        b.insert(b.end(), a.begin(),\
    \ a.begin() + r);\n        if (strict ? !(a < b) : !(a <= b)) return false;\n\
    \    }\n    return true;\n}\n\nint brute_min_rotation(const string& s) {\n   \
    \ int n = s.size(), r = 0;\n    for (int i = 1; i < n; i++) {\n        if (s.substr(i)\
    \ + s.substr(0, i) < s.substr(r) + s.substr(0, r)) r = i;\n    }\n    return r;\n\
    }\n\n// T\u1EEB \u0111\u1EA7u ti\xEAn c\u1EE7a ph\xE2n t\xEDch Lyndon l\xE0 ti\u1EC1\
    n t\u1ED1 Lyndon d\xE0i nh\u1EA5t\nvector<int> brute_factorization(const string&\
    \ s) {\n    vector<int> res = {0};\n    int i = 0, n = s.size();\n    while (i\
    \ < n) {\n        int len = 1;\n        for (int l = 1; i + l <= n; l++) {\n \
    \           string w = s.substr(i, l);\n            if (brute_necklace(vector<int>(w.begin(),\
    \ w.end()), true)) len = l;\n        }\n        i += len;\n        res.push_back(i);\n\
    \    }\n    return res;\n}\n\nll ipow(ll b, int e) { ll r = 1; while (e--) r *=\
    \ b; return r; }\n\nvoid solve() {\n    // FKM: \u0111\xFAng t\u1EADp v\xE0 \u0111\
    \xFAng th\u1EE9 t\u1EF1 t\u1EEB \u0111i\u1EC3n so v\u1EDBi duy\u1EC7t h\u1EBF\
    t k^n x\xE2u\n    for (int k = 1; k <= 4; k++) {\n        for (int n = 1; ipow(k,\
    \ n) <= 5000 && n <= 12; n++) {\n            vector<vector<int>> L, N, P;\n  \
    \          vector<int> a(n, 0);\n            for (ll x = 0; x < ipow(k, n); x++)\
    \ {\n                ll y = x;\n                for (int i = n - 1; i >= 0; i--)\
    \ a[i] = y % k, y /= k;\n                if (brute_necklace(a, true)) L.push_back(a);\n\
    \                if (brute_necklace(a, false)) N.push_back(a);\n            }\n\
    \            assert(lyndon_words(k, n) == L);\n            assert(necklaces(k,\
    \ n) == N);\n\n            // m\u1ECDi x\xE2u FKM tr\u1EA3 v\u1EC1 \u0111\u1EC1\
    u t\u0103ng d\u1EA7n v\xE0 c\xF3 d\u1EA1ng a[i] = a[i - p]\n            fkm(k,\
    \ n, [&](const vector<int>& b, int p) {\n                assert(P.empty() || P.back()\
    \ < b);\n                for (int i = p; i < n; i++) assert(b[i] == b[i - p]);\n\
    \                assert(brute_necklace(vector<int>(b.begin(), b.begin() + p),\
    \ true));\n                P.push_back(b);\n            });\n        }\n    }\n\
    \n    // \u0110\u1EBFm b\u1EB1ng c\xF4ng th\u1EE9c mu / phi\n    auto mu = [](int\
    \ x) { int r = 1; for (int p = 2; p * p <= x; p++) if (x % p == 0) { x /= p; if\
    \ (x % p == 0) return 0; r = -r; } return x > 1 ? -r : r; };\n    auto phi = [](int\
    \ x) { int r = x; for (int p = 2; p * p <= x; p++) if (x % p == 0) { while (x\
    \ % p == 0) x /= p; r -= r / p; } return x > 1 ? r - r / x : r; };\n    for (auto\
    \ [k, n] : vector<pii>{ {2, 16}, {2, 18}, {3, 10}, {5, 7}, {26, 4} }) {\n    \
    \    ll cl = 0, cn = 0;\n        for (int d = 1; d <= n; d++) if (n % d == 0)\
    \ cl += mu(d) * ipow(k, n / d), cn += phi(d) * ipow(k, n / d);\n        assert((ll)lyndon_words(k,\
    \ n).size() == cl / n);\n        assert((ll)necklaces(k, n).size() == cn / n);\n\
    \    }\n\n    // V\xED d\u1EE5 k = 2, n = 4\n    assert(lyndon_words(2, 4) ==\
    \ (vector<vector<int>>{ {0, 0, 0, 1}, {0, 0, 1, 1}, {0, 1, 1, 1} }));\n    assert(necklaces(2,\
    \ 4).size() == 6u);\n\n    // Duval v\xE0 ph\xE9p xoay nh\u1ECF nh\u1EA5t\n  \
    \  assert(lyndon_factorization(string(\"babaabaab\")) == (vector<int>{0, 1, 3,\
    \ 6, 9}));\n    assert(lyndon_factorization(string(\"ababacaca\")) == (vector<int>{0,\
    \ 8, 9}));\n    assert(lyndon_factorization(vector<int>{3, 1, 2}) == (vector<int>{0,\
    \ 1, 3}));\n    assert(lyndon_factorization(string(\"\")) == (vector<int>{0}));\n\
    \    assert(min_rotation(string(\"bca\")) == 2);\n    assert(min_rotation(vector<int>{2,\
    \ 0, 1, 0, 1}) == 1);\n    mt19937 g(7);\n    for (int it = 0; it < 20000; it++)\
    \ {\n        int n = g() % 12 + 1, k = g() % 3 + 1;\n        string s;\n     \
    \   for (int i = 0; i < n; i++) s += char('a' + g() % k);\n        assert(lyndon_factorization(s)\
    \ == brute_factorization(s));\n        assert(min_rotation(s) == brute_min_rotation(s));\n\
    \    }\n\n    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - template.h
  - String/Lyndon.h
  isVerificationFile: true
  path: String/Yosupo/Unit_test_lyndon.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 02:41:48+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: String/Yosupo/Unit_test_lyndon.test.cpp
layout: document
redirect_from:
- /verify/String/Yosupo/Unit_test_lyndon.test.cpp
- /verify/String/Yosupo/Unit_test_lyndon.test.cpp.html
title: String/Yosupo/Unit_test_lyndon.test.cpp
---
