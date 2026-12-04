---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"template_gen_test.h\"\n#include <bits/stdc++.h>\nusing namespace\
    \ std;\n\n#define TASK \"test\"\n#define ll long long\n#define MOD (ll)(1e9+7)\n\
    #define all(x) (x).begin(),(x).end()\n\n#define vi vector<int>\n#define pii pair<int,\
    \ int>\n#define fi first\n#define se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll rnd(ll l, ll r) { return l + rng() % (r - l + 1); }\n\nvoid gen() {\n    ofstream\
    \ f(TASK \".inp\");\n    // int n = rnd(1, 10);\n    // f << n << \"\\n\";\n \
    \   // for (int i = 0; i < n; i++) f << rnd(1, 100) << \" \\n\"[i == n - 1];\n\
    }\n\nvector<ll> solve1(istream& cin) { vector<ll> ans; return ans; } // optimize\
    \ solution\nvector<ll> solve2(istream& cin) { vector<ll> ans; return ans; } //\
    \ bruteforce solution\n\nint main(){\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n\
    \    for (int t = 1; t <= 100; t++) {\n        gen();\n\n        ifstream i1(TASK\
    \ \".inp\"), i2(TASK \".inp\");\n        vector<ll> a = solve1(i1), b = solve2(i2);\n\
    \        \n        if (a.empty() && b.empty()) {\n            cout << \"Rong,\
    \ kiem tra gen/solve\\n\";\n            return 0;\n        }\n        if (a !=\
    \ b) {\n            cout << \"WRONG at test \" << t << \" (xem \" TASK \".inp)\\\
    n\";\n            cout << \"sol  :\"; for (ll x : a) cout << ' ' << x; cout <<\
    \ '\\n';\n            cout << \"brute:\"; for (ll x : b) cout << ' ' << x; cout\
    \ << '\\n';\n            return 0;\n        }\n    }\n    cout << \"AC\\n\";\n\
    \    cerr << \"\\nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" <<\
    \ '\\n';\n    return 0;\n}\n"
  code: "#include <bits/stdc++.h>\nusing namespace std;\n\n#define TASK \"test\"\n\
    #define ll long long\n#define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n\
    \n#define vi vector<int>\n#define pii pair<int, int>\n#define fi first\n#define\
    \ se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll rnd(ll l, ll r) { return l + rng() % (r - l + 1); }\n\nvoid gen() {\n    ofstream\
    \ f(TASK \".inp\");\n    // int n = rnd(1, 10);\n    // f << n << \"\\n\";\n \
    \   // for (int i = 0; i < n; i++) f << rnd(1, 100) << \" \\n\"[i == n - 1];\n\
    }\n\nvector<ll> solve1(istream& cin) { vector<ll> ans; return ans; } // optimize\
    \ solution\nvector<ll> solve2(istream& cin) { vector<ll> ans; return ans; } //\
    \ bruteforce solution\n\nint main(){\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n\
    \    for (int t = 1; t <= 100; t++) {\n        gen();\n\n        ifstream i1(TASK\
    \ \".inp\"), i2(TASK \".inp\");\n        vector<ll> a = solve1(i1), b = solve2(i2);\n\
    \        \n        if (a.empty() && b.empty()) {\n            cout << \"Rong,\
    \ kiem tra gen/solve\\n\";\n            return 0;\n        }\n        if (a !=\
    \ b) {\n            cout << \"WRONG at test \" << t << \" (xem \" TASK \".inp)\\\
    n\";\n            cout << \"sol  :\"; for (ll x : a) cout << ' ' << x; cout <<\
    \ '\\n';\n            cout << \"brute:\"; for (ll x : b) cout << ' ' << x; cout\
    \ << '\\n';\n            return 0;\n        }\n    }\n    cout << \"AC\\n\";\n\
    \    cerr << \"\\nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" <<\
    \ '\\n';\n    return 0;\n}"
  dependsOn: []
  isVerificationFile: false
  path: template_gen_test.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: template_gen_test.h
layout: document
redirect_from:
- /library/template_gen_test.h
- /library/template_gen_test.h.html
title: template_gen_test.h
---
