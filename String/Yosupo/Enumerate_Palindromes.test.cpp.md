---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Manacher.h
    title: String/Manacher.h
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
    PROBLEM: https://judge.yosupo.jp/problem/enumerate_palindromes
    links:
    - https://judge.yosupo.jp/problem/enumerate_palindromes
  bundledCode: "#line 1 \"String/Yosupo/Enumerate_Palindromes.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/enumerate_palindromes\"\n\n#line 2\
    \ \"template.h\"\n\n#include <bits/stdc++.h>\nusing namespace std;\n \n#define\
    \ ll long long\n#define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n\
    #define unique(x) x.erase(unique(all(x)), x.end())\n\n#define vi vector<int>\n\
    #define pii pair<int, int>\n#define pll pair<ll, ll>\n#define fi first\n#define\
    \ se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll get_rand(ll r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\n\
    const int mod = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE*\
    \ f = fopen(TASK \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK\
    \ \".inp\", \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n\
    \    // }\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
    \    // int t; cin >> t;\n    // while(t--)\n        solve();\n    cerr << \"\\\
    nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" << '\\n';\n    return\
    \ 0;\n}\n#line 2 \"String/Manacher.h\"\n\n// Base = 1\n// s = '$' + s;\n// vector<int>\
    \ odd = calc_odd(s);\n// vector<int> even = calc_even(s);\n// not count center\
    \ as palindrome\n\nvector<int> calc_odd(string &s) {\n    int n = s.size();\n\
    \    vector<int> d(n);\n    int l = 1, r = 0;\n    for (int i = 1; i < n; i++)\
    \ {\n        if (i > r) d[i] = 0;\n        else d[i] = min(r-i, d[l+r-i]);\n \
    \       while (i-d[i]-1 > 0 && i+d[i]+1 < n && s[i-d[i]-1] == s[i+d[i]+1]) {\n\
    \            d[i]++;\n        }\n        if (i + d[i] > r) {\n            l =\
    \ i - d[i];\n            r = i + d[i];\n        }\n    }\n    return d;\n}\n\n\
    vector<int> calc_even(string &s) {\n    int n = s.size();\n    vector<int> d(n);\n\
    \    int l = 1, r = 0;\n    for (int i = 1; i < n-1; i++) {\n        int j = i+1;\n\
    \        if (j > r) d[i] = 0;\n        else d[i] = min(r-j+1, d[l+r-j]);\n   \
    \     while (i-d[i] >= 0 && j+d[i] < n && s[i-d[i]] == s[j+d[i]]) {\n        \
    \    d[i]++;\n        }\n        if (i + d[i] > r) {\n            l = j - d[i];\n\
    \            r = i + d[i];\n        }\n    }\n    return d;\n}\n#line 5 \"String/Yosupo/Enumerate_Palindromes.test.cpp\"\
    \n\nvoid solve() {\n    string s; cin >> s;\n    s = '$' + s;\n    vector<int>\
    \ odd = calc_odd(s);\n    vector<int> even = calc_even(s);\n    int n = s.size();\n\
    \    for (int i = 1; i < n; i++) {\n        if (i != n-1) {\n            cout\
    \ << odd[i]*2+1 << ' ' << even[i]*2 << ' ';\n        } else {\n            cout\
    \ << odd[i]*2+1;\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_palindromes\"\
    \n\n#include \"../../template.h\"\n#include \"../Manacher.h\"\n\nvoid solve()\
    \ {\n    string s; cin >> s;\n    s = '$' + s;\n    vector<int> odd = calc_odd(s);\n\
    \    vector<int> even = calc_even(s);\n    int n = s.size();\n    for (int i =\
    \ 1; i < n; i++) {\n        if (i != n-1) {\n            cout << odd[i]*2+1 <<\
    \ ' ' << even[i]*2 << ' ';\n        } else {\n            cout << odd[i]*2+1;\n\
    \        }\n    }\n}"
  dependsOn:
  - template.h
  - String/Manacher.h
  isVerificationFile: true
  path: String/Yosupo/Enumerate_Palindromes.test.cpp
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: String/Yosupo/Enumerate_Palindromes.test.cpp
layout: document
redirect_from:
- /verify/String/Yosupo/Enumerate_Palindromes.test.cpp
- /verify/String/Yosupo/Enumerate_Palindromes.test.cpp.html
title: String/Yosupo/Enumerate_Palindromes.test.cpp
---
