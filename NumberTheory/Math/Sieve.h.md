---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Divisors.h
    title: NumberTheory/Math/Divisors.h
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Enumerate_primes.test.cpp
    title: NumberTheory/Yosupo/Enumerate_primes.test.cpp
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Unit_test_math.test.cpp
    title: NumberTheory/Yosupo/Unit_test_math.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"NumberTheory/Math/Sieve.h\"\n\n#line 2 \"template.h\"\n\n\
    #include <bits/stdc++.h>\nusing namespace std;\n \n#define ll long long\n#define\
    \ MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n#define unique(x) x.erase(unique(all(x)),\
    \ x.end())\n\n#define vi vector<int>\n#define pii pair<int, int>\n#define pll\
    \ pair<ll, ll>\n#define fi first\n#define se second\n\nmt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());\n\
    ll get_rand(ll r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\n\
    const int mod = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE*\
    \ f = fopen(TASK \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK\
    \ \".inp\", \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n\
    \    // }\n    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
    \    // int t; cin >> t;\n    // while(t--)\n        solve();\n    cerr << \"\\\
    nTime run: \" << 1000 * clock() / CLOCKS_PER_SEC << \"ms\" << '\\n';\n    return\
    \ 0;\n}\n#line 4 \"NumberTheory/Math/Sieve.h\"\n\n\nvector<int> sieve(int n) {\n\
    \    vector<int> nt(n+1, 1);\n    nt[0] = nt[1] = 0;\n    for (int i = 2; i *\
    \ i <= n; i++) {\n        if (!nt[i]) continue;\n        for (int j = i * i; j\
    \ <= n; j += i)\n            nt[j] = 0;\n    }\n    return nt;\n}\n\nvector<int>\
    \ segmentSieve(ll l, ll r){\n    ll sq = sqrtl(r);\n    while (sq * sq > r) sq--;\n\
    \    while (sq+1 <= r/(sq+1)) sq++;\n    vector<int> small(sq+1, 1);\n    for\
    \ (ll i = 2; i*i <= sq; i++) {\n        if (!small[i]) continue;\n        for\
    \ (ll j = i*i; j <= sq; j += i) {\n            small[j] = 0;\n        }\n    }\n\
    \    vector<int> prime(r-l+1, 1);\n    for(ll p = 2; p <= sq; p++){\n        if\
    \ (!small[p]) continue;\n        ll lim = max(p*p, (l+p-1)/p*p);\n        for(ll\
    \ j = lim; j <= r; j += p) {\n            prime[j-l] = 0;\n        }\n    }\n\
    \    if (l == 0) prime[0] = 0;\n    if (l == 0 && r > l) prime[1] = 0;\n    if\
    \ (l == 1) prime[1-l] = 0;\n    return prime;\n}\n\nvector<ll> listPrime(ll l,\
    \ ll r) {\n    vector<int> prime = segmentSieve(l, r);\n    vector<ll> listOfPrimes;\n\
    \    for (ll i = l; i <= r; i++) {\n        if (prime[i-l]) listOfPrimes.push_back(i);\n\
    \    }\n    return listOfPrimes;\n}\n\nvector<int> sieve_count_divisors(int n)\
    \ {\n    vector<int> divisors(n+1, 0);\n    for (ll i = 1; i*i <= n; i++) {\n\
    \        for (ll j = i*i; j <= n; j += i) {\n            divisors[j] += 2;\n \
    \       }\n        divisors[i*i]--;\n    }\n    return divisors;\n}\n\nvector<int>\
    \ sieve_sum_divisors(int n) {\n    vector<int> sumDiv(n+1, 0);\n    for (int i\
    \ = 1; i*i <= n; i++) {\n        for (int j = i*i; j <= n; j += i) {\n       \
    \     sumDiv[j] += i;\n            if (i*i != j) sumDiv[j] += j/i;\n        }\n\
    \    }\n    return sumDiv;\n}\n\nvector<int> segmentSieveDivisors(int l, int r){\n\
    \    vector<int> div(r-l+1, 0);\n    for(ll i = 1; i*i <= r; i++){\n        ll\
    \ lim = max(i*i, (l+i-1)/i*i);\n        for(ll j = lim; j <= r; j += i) {\n  \
    \          div[j-l] += 2;\n        }\n        if (i * i >= l) div[i*i-l]--;\n\
    \    }\n    if (l == 0) div[0] = 0;\n    return div;\n}\n\nvector<vector<int>>\
    \ sieve_prime_divisors(int n) {\n    vector<int> prime = sieve(n);\n    vector<vector<int>>\
    \ div(n+1);\n    for (int i = 2; i <= n; i++) {\n        if (!prime[i]) continue;\n\
    \        for (int j = i; j <= n; j += i) {\n            div[j].push_back(i);\n\
    \        }\n    }\n    return div;\n}\n"
  code: "#pragma once\n\n#include \"../../template.h\"\n\n\nvector<int> sieve(int\
    \ n) {\n    vector<int> nt(n+1, 1);\n    nt[0] = nt[1] = 0;\n    for (int i =\
    \ 2; i * i <= n; i++) {\n        if (!nt[i]) continue;\n        for (int j = i\
    \ * i; j <= n; j += i)\n            nt[j] = 0;\n    }\n    return nt;\n}\n\nvector<int>\
    \ segmentSieve(ll l, ll r){\n    ll sq = sqrtl(r);\n    while (sq * sq > r) sq--;\n\
    \    while (sq+1 <= r/(sq+1)) sq++;\n    vector<int> small(sq+1, 1);\n    for\
    \ (ll i = 2; i*i <= sq; i++) {\n        if (!small[i]) continue;\n        for\
    \ (ll j = i*i; j <= sq; j += i) {\n            small[j] = 0;\n        }\n    }\n\
    \    vector<int> prime(r-l+1, 1);\n    for(ll p = 2; p <= sq; p++){\n        if\
    \ (!small[p]) continue;\n        ll lim = max(p*p, (l+p-1)/p*p);\n        for(ll\
    \ j = lim; j <= r; j += p) {\n            prime[j-l] = 0;\n        }\n    }\n\
    \    if (l == 0) prime[0] = 0;\n    if (l == 0 && r > l) prime[1] = 0;\n    if\
    \ (l == 1) prime[1-l] = 0;\n    return prime;\n}\n\nvector<ll> listPrime(ll l,\
    \ ll r) {\n    vector<int> prime = segmentSieve(l, r);\n    vector<ll> listOfPrimes;\n\
    \    for (ll i = l; i <= r; i++) {\n        if (prime[i-l]) listOfPrimes.push_back(i);\n\
    \    }\n    return listOfPrimes;\n}\n\nvector<int> sieve_count_divisors(int n)\
    \ {\n    vector<int> divisors(n+1, 0);\n    for (ll i = 1; i*i <= n; i++) {\n\
    \        for (ll j = i*i; j <= n; j += i) {\n            divisors[j] += 2;\n \
    \       }\n        divisors[i*i]--;\n    }\n    return divisors;\n}\n\nvector<int>\
    \ sieve_sum_divisors(int n) {\n    vector<int> sumDiv(n+1, 0);\n    for (int i\
    \ = 1; i*i <= n; i++) {\n        for (int j = i*i; j <= n; j += i) {\n       \
    \     sumDiv[j] += i;\n            if (i*i != j) sumDiv[j] += j/i;\n        }\n\
    \    }\n    return sumDiv;\n}\n\nvector<int> segmentSieveDivisors(int l, int r){\n\
    \    vector<int> div(r-l+1, 0);\n    for(ll i = 1; i*i <= r; i++){\n        ll\
    \ lim = max(i*i, (l+i-1)/i*i);\n        for(ll j = lim; j <= r; j += i) {\n  \
    \          div[j-l] += 2;\n        }\n        if (i * i >= l) div[i*i-l]--;\n\
    \    }\n    if (l == 0) div[0] = 0;\n    return div;\n}\n\nvector<vector<int>>\
    \ sieve_prime_divisors(int n) {\n    vector<int> prime = sieve(n);\n    vector<vector<int>>\
    \ div(n+1);\n    for (int i = 2; i <= n; i++) {\n        if (!prime[i]) continue;\n\
    \        for (int j = i; j <= n; j += i) {\n            div[j].push_back(i);\n\
    \        }\n    }\n    return div;\n}"
  dependsOn:
  - template.h
  isVerificationFile: false
  path: NumberTheory/Math/Sieve.h
  requiredBy:
  - NumberTheory/Math/Divisors.h
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Unit_test_math.test.cpp
  - NumberTheory/Yosupo/Enumerate_primes.test.cpp
documentation_of: NumberTheory/Math/Sieve.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Sieve.h
- /library/NumberTheory/Math/Sieve.h.html
title: NumberTheory/Math/Sieve.h
---
