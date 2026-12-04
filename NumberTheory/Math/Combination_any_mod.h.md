---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Binary_exponentiation.h
    title: NumberTheory/Math/Binary_exponentiation.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Factorization.h
    title: NumberTheory/Math/Factorization.h
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Yosupo/Binomial_coefficient.test.cpp
    title: NumberTheory/Yosupo/Binomial_coefficient.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://codeforces.com/blog/entry/116681
    - https://wiki.vnoi.info/translate/he/Lucas-theorem
  bundledCode: "#line 2 \"template.h\"\n\n#include <bits/stdc++.h>\nusing namespace\
    \ std;\n \n#define ll long long\n#define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n\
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/Binary_exponentiation.h\"\n\nusing u128 =\
    \ __uint128_t;\nusing i128 = __int128;\n\n// require: gcc/clang 64-bit, M < 10^18\n\
    // a, b \xE2m th\xEC k\u1EBFt qu\u1EA3 c\xF3 th\u1EC3 \xE2m\nll binMul(ll a, ll\
    \ b, ll M) { return (i128)a * b % M; }\n\n// long double trick\n// require: mantissa\
    \ 64 bit, x86 gcc/clang, M < 10^18\n// d\xF9ng khi c\u1EA7n t\u1ED1c \u0111\u1ED9\
    \nll binMul2(ll a, ll b, ll M) {\n    ll q = (ll)((long double)a * b / M);\n \
    \   ll r = (ll)((unsigned ll)a * b - (unsigned ll)q * M);\n    return r < 0 ?\
    \ r + M : (r >= M ? r - M : r);\n}\n\n// nh\xE2n \u1EA4n \u0110\u1ED9\n// require:\
    \ M < 10^18, b >= 0\nll binMul3(ll a, ll b, ll M) {\n    unsigned ll ua = ((a\
    \ % M) + M) % M, ub = b, um = M, res = 0;\n    while (ub) {\n        if (ub &\
    \ 1) { res += ua; if (res >= um) res -= um; }\n        ua <<= 1; if (ua >= um)\
    \ ua -= um;\n        ub >>= 1;\n    }\n    return res;\n}\n\n// nh\xE2n \u1EA4\
    n \u0110\u1ED9 \u0111\u1EC7 quy\n// require: M < 10^18\nll binMul4(ll a, ll b,\
    \ ll M) {\n    if (!b) return 0;\n    ll x = binMul4(a, b / 2, M);\n    if (b\
    \ & 1) return (2 * x + a) % M;\n    return 2 * x % M;\n}\n\nll binPow(ll a, ll\
    \ b, ll M) {\n    a %= M;\n    ll res = 1 % M;\n    while (b) {\n        if (b\
    \ & 1) res = (i128)res * a % M;\n        a = (i128)a * a % M;\n        b /= 2;\n\
    \    }\n    return res;\n}\n#line 2 \"NumberTheory/Math/Factorization.h\"\n\n\n\
    // Can use for n <= 10^18\n// 360 -> [2, 2, 2, 3, 3, 5]\nvector<ll> primeFactor(ll\
    \ n) {\n    vector<ll> factor;\n    for (int i : {2, 3, 5}) {\n        while (n\
    \ % i == 0) {\n            n /= i;\n            factor.push_back(i);\n       \
    \ }\n    }\n    int inc[] = {4, 2, 4, 2, 4, 6, 2, 6};\n    int j = 0;\n    ll\
    \ lim = sqrtl(n);\n    while (lim > 0 && lim > n / lim) lim--;\n    for (ll i\
    \ = 7; i <= lim; i += inc[j%8], j++) {\n        if (n % i) continue;\n       \
    \ while(n % i == 0) {\n            n /= i;\n            factor.push_back(i);\n\
    \        }\n        lim = sqrtl(n);\n        while (lim > 0 && lim > n / lim)\
    \ lim--;\n    }\n    if (n > 1) factor.push_back(n);\n    return factor;\n}\n\n\
    // [2, 2, 2, 3, 3, 5] -> [(2,3), (3,2), (5,1)]\nvector<pll> primeFactorPow(ll\
    \ n) {\n    vector<pll> res;\n    for (ll p : primeFactor(n))\n        if (!res.empty()\
    \ && res.back().fi == p) res.back().se++;\n        else res.push_back({p, 1});\n\
    \    return res;\n}\n\n#line 4 \"NumberTheory/Math/Combination_any_mod.h\"\n\n\
    \n// https://codeforces.com/blog/entry/116681\n// https://wiki.vnoi.info/translate/he/Lucas-theorem\n\
    // Extended Lucas (granville theorem)\n// C(n, k) % m when m is NOT prime\n//\n\
    // Step 1: cut m into prime powers\n//    m = p1^e1 * p2^e2 * ...\n// => solve\
    \ C(n, k) % p^e for each one, then glue them back by CRT\n// CRT works here because\
    \ p1^e1, p2^e2, ... are pairwise coprime\n//\n// Step 2: solve one p^e\n// write\
    \ each factorial as n! = p^t * a with gcd(a, p) = 1\n// => t counts how many times\
    \ p divides n!, a is everything else\n// a holds no factor p, so a is ALWAYS invertible\
    \ mod p^e\n//    C(n, k) = p^E * a(n) / (a(k) * a(n-k))\n//    E = t(n) - t(k)\
    \ - t(n-k)\n// => E >= e means p^e divides C(n, k), so the answer is 0\n//\n//\
    \ Step 3: how to get t (legendre formula)\n//    t = n/p + n/p^2 + n/p^3 + ...\
    \     (integer division, stop when it hits 0)\n//\n// Step 4: how to get a\n//\
    \ split off the multiples of p first\n//    n! = p^(n/p) * (n/p)! * n!_p\n// with\
    \ n!_p = product of j in [1, n] that p does not divide\n// => repeat on (n/p)!\
    \ until it becomes 0, that is log_p(n) rounds\n//\n// n!_p is easy because the\
    \ units repeat with period p^e\n//    n!_p = ((p^e - 1)!_p)^(n / p^e) * (n % p^e)!_p\n\
    // (p^e - 1)!_p is the product of every unit mod p^e\n// by wilson theorem it\
    \ is -1 when p is odd or p^e = 2 or 4, and +1 otherwise\n// => it is always +1\
    \ or -1, so only the parity of n / p^e matters, no binPow needed\n//\n// Example\
    \ m = 10 = 2 * 5, C(4, 2) = 6\n//    p = 2: t(4) = 3, t(2) = 1, t(2) = 1 => E\
    \ = 1 >= e = 1 => 0\n//    p = 5: t are all 0 => E = 0\n//           a(4) = 4,\
    \ a(2) = 2 => 4 * 2^-1 * 2^-1 = 4 * 3 * 3 = 1 (mod 5)\n//    CRT: x = 0 (mod 2),\
    \ x = 1 (mod 5) => x = 6, and 6 % 10 = 6\n\n\n// C(n, k) % p^e\n// O(p^e) build\
    \ and memory, O(log n) per query, require p^e <= 1e7\nstruct CombPrimePower {\n\
    \    ll p, e, pe, phi, unit;\n    vector<ll> f, pw;   // f[i] = prod of j in [1,\
    \ i] with p not dividing j, % pe\n                        // pw[i] = p^i % pe\n\
    \    // every value here is < pe <= 1e7 so products stay under 1e14, plain ll\
    \ is enough\n\n    CombPrimePower() {}\n    CombPrimePower(ll _p, ll _e) : p(_p),\
    \ e(_e) {\n        pe = 1;\n        for (ll i = 0; i < e; i++) pe *= p;\n    \
    \    phi = pe - pe / p;                  // a^-1 = binPow(a, phi-1, pe)\n    \
    \    f.resize(pe);\n        f[0] = 1 % pe;\n        for (ll i = 1; i < pe; i++)\
    \ f[i] = (i % p == 0) ? f[i-1] : f[i-1] * i % pe;\n        unit = f[pe-1];   \
    \                  // +1 or -1, so only parity matters in fact()\n        pw.resize(e+1);\n\
    \        pw[0] = 1 % pe;\n        for (ll i = 1; i <= e; i++) pw[i] = pw[i-1]\
    \ * p % pe;\n    }\n\n    // kept apart from fact() on purpose: it is the cheap\
    \ half, and letting comb()\n    // bail out on it first skips 3 fact() calls,\
    \ worth 3x on m with many factors\n    ll expo(ll n) {\n        ll t = 0;\n  \
    \      while (n > 0) {\n            n /= p;\n            t += n;\n        }\n\
    \        return t;\n    }\n\n    // same as factmod() in Factorial.h but for p^e\
    \ instead of p\n    ll fact(ll n) {\n        ll a = 1 % pe;\n        while (n\
    \ > 0) {\n            if ((n / pe) & 1) a = a * unit % pe;\n            a = a\
    \ * f[n % pe] % pe;\n            n /= p;\n        }\n        return a;\n    }\n\
    \n    ll comb(ll n, ll k) {\n        if (k < 0 || k > n) return 0;\n        ll\
    \ E = expo(n) - expo(k) - expo(n-k);\n        if (E >= e) return 0;\n        ll\
    \ d = fact(k) * fact(n-k) % pe;    // multiply first, one inverse instead of two\n\
    \        return fact(n) * binPow(d, phi-1, pe) % pe * pw[E] % pe;\n    }\n};\n\
    \n// C(n, k) % m for any m\n// O(m) build and memory, O(log^2 n) per query, require\
    \ every p^e <= 1e7\nstruct CombAnyMod {\n    ll m;\n    vector<CombPrimePower>\
    \ pp;\n    vector<ll> w;   // CRT weight, w[i] = M_i * (M_i^-1 % pe_i) % m with\
    \ M_i = m / pe_i\n\n    CombAnyMod() {}\n    CombAnyMod(ll _m) : m(_m) {\n   \
    \     for (pll pe : primeFactorPow(m)) pp.push_back(CombPrimePower(pe.fi, pe.se));\n\
    \        for (CombPrimePower &c : pp) {      // w does not depend on n, k\n  \
    \          ll M = m / c.pe;\n            w.push_back((i128)M * binPow(M % c.pe,\
    \ c.phi - 1, c.pe) % m);\n        }\n    }\n\n    ll comb(ll n, ll k) {\n    \
    \    ll res = 0;\n        for (int i = 0; i < (int)pp.size(); i++) {\n       \
    \     ll a = pp[i].comb(n, k);\n            if (a) res = (res + (i128)a * w[i]\
    \ % m) % m;\n        }\n        return res;\n    }\n};\n"
  code: "#include \"../../template.h\"\n#include \"Binary_exponentiation.h\"\n#include\
    \ \"Factorization.h\"\n\n\n// https://codeforces.com/blog/entry/116681\n// https://wiki.vnoi.info/translate/he/Lucas-theorem\n\
    // Extended Lucas (granville theorem)\n// C(n, k) % m when m is NOT prime\n//\n\
    // Step 1: cut m into prime powers\n//    m = p1^e1 * p2^e2 * ...\n// => solve\
    \ C(n, k) % p^e for each one, then glue them back by CRT\n// CRT works here because\
    \ p1^e1, p2^e2, ... are pairwise coprime\n//\n// Step 2: solve one p^e\n// write\
    \ each factorial as n! = p^t * a with gcd(a, p) = 1\n// => t counts how many times\
    \ p divides n!, a is everything else\n// a holds no factor p, so a is ALWAYS invertible\
    \ mod p^e\n//    C(n, k) = p^E * a(n) / (a(k) * a(n-k))\n//    E = t(n) - t(k)\
    \ - t(n-k)\n// => E >= e means p^e divides C(n, k), so the answer is 0\n//\n//\
    \ Step 3: how to get t (legendre formula)\n//    t = n/p + n/p^2 + n/p^3 + ...\
    \     (integer division, stop when it hits 0)\n//\n// Step 4: how to get a\n//\
    \ split off the multiples of p first\n//    n! = p^(n/p) * (n/p)! * n!_p\n// with\
    \ n!_p = product of j in [1, n] that p does not divide\n// => repeat on (n/p)!\
    \ until it becomes 0, that is log_p(n) rounds\n//\n// n!_p is easy because the\
    \ units repeat with period p^e\n//    n!_p = ((p^e - 1)!_p)^(n / p^e) * (n % p^e)!_p\n\
    // (p^e - 1)!_p is the product of every unit mod p^e\n// by wilson theorem it\
    \ is -1 when p is odd or p^e = 2 or 4, and +1 otherwise\n// => it is always +1\
    \ or -1, so only the parity of n / p^e matters, no binPow needed\n//\n// Example\
    \ m = 10 = 2 * 5, C(4, 2) = 6\n//    p = 2: t(4) = 3, t(2) = 1, t(2) = 1 => E\
    \ = 1 >= e = 1 => 0\n//    p = 5: t are all 0 => E = 0\n//           a(4) = 4,\
    \ a(2) = 2 => 4 * 2^-1 * 2^-1 = 4 * 3 * 3 = 1 (mod 5)\n//    CRT: x = 0 (mod 2),\
    \ x = 1 (mod 5) => x = 6, and 6 % 10 = 6\n\n\n// C(n, k) % p^e\n// O(p^e) build\
    \ and memory, O(log n) per query, require p^e <= 1e7\nstruct CombPrimePower {\n\
    \    ll p, e, pe, phi, unit;\n    vector<ll> f, pw;   // f[i] = prod of j in [1,\
    \ i] with p not dividing j, % pe\n                        // pw[i] = p^i % pe\n\
    \    // every value here is < pe <= 1e7 so products stay under 1e14, plain ll\
    \ is enough\n\n    CombPrimePower() {}\n    CombPrimePower(ll _p, ll _e) : p(_p),\
    \ e(_e) {\n        pe = 1;\n        for (ll i = 0; i < e; i++) pe *= p;\n    \
    \    phi = pe - pe / p;                  // a^-1 = binPow(a, phi-1, pe)\n    \
    \    f.resize(pe);\n        f[0] = 1 % pe;\n        for (ll i = 1; i < pe; i++)\
    \ f[i] = (i % p == 0) ? f[i-1] : f[i-1] * i % pe;\n        unit = f[pe-1];   \
    \                  // +1 or -1, so only parity matters in fact()\n        pw.resize(e+1);\n\
    \        pw[0] = 1 % pe;\n        for (ll i = 1; i <= e; i++) pw[i] = pw[i-1]\
    \ * p % pe;\n    }\n\n    // kept apart from fact() on purpose: it is the cheap\
    \ half, and letting comb()\n    // bail out on it first skips 3 fact() calls,\
    \ worth 3x on m with many factors\n    ll expo(ll n) {\n        ll t = 0;\n  \
    \      while (n > 0) {\n            n /= p;\n            t += n;\n        }\n\
    \        return t;\n    }\n\n    // same as factmod() in Factorial.h but for p^e\
    \ instead of p\n    ll fact(ll n) {\n        ll a = 1 % pe;\n        while (n\
    \ > 0) {\n            if ((n / pe) & 1) a = a * unit % pe;\n            a = a\
    \ * f[n % pe] % pe;\n            n /= p;\n        }\n        return a;\n    }\n\
    \n    ll comb(ll n, ll k) {\n        if (k < 0 || k > n) return 0;\n        ll\
    \ E = expo(n) - expo(k) - expo(n-k);\n        if (E >= e) return 0;\n        ll\
    \ d = fact(k) * fact(n-k) % pe;    // multiply first, one inverse instead of two\n\
    \        return fact(n) * binPow(d, phi-1, pe) % pe * pw[E] % pe;\n    }\n};\n\
    \n// C(n, k) % m for any m\n// O(m) build and memory, O(log^2 n) per query, require\
    \ every p^e <= 1e7\nstruct CombAnyMod {\n    ll m;\n    vector<CombPrimePower>\
    \ pp;\n    vector<ll> w;   // CRT weight, w[i] = M_i * (M_i^-1 % pe_i) % m with\
    \ M_i = m / pe_i\n\n    CombAnyMod() {}\n    CombAnyMod(ll _m) : m(_m) {\n   \
    \     for (pll pe : primeFactorPow(m)) pp.push_back(CombPrimePower(pe.fi, pe.se));\n\
    \        for (CombPrimePower &c : pp) {      // w does not depend on n, k\n  \
    \          ll M = m / c.pe;\n            w.push_back((i128)M * binPow(M % c.pe,\
    \ c.phi - 1, c.pe) % m);\n        }\n    }\n\n    ll comb(ll n, ll k) {\n    \
    \    ll res = 0;\n        for (int i = 0; i < (int)pp.size(); i++) {\n       \
    \     ll a = pp[i].comb(n, k);\n            if (a) res = (res + (i128)a * w[i]\
    \ % m) % m;\n        }\n        return res;\n    }\n};"
  dependsOn:
  - template.h
  - NumberTheory/Math/Binary_exponentiation.h
  - NumberTheory/Math/Factorization.h
  isVerificationFile: false
  path: NumberTheory/Math/Combination_any_mod.h
  requiredBy: []
  timestamp: '2026-12-04 11:09:38+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - NumberTheory/Yosupo/Binomial_coefficient.test.cpp
documentation_of: NumberTheory/Math/Combination_any_mod.h
layout: document
redirect_from:
- /library/NumberTheory/Math/Combination_any_mod.h
- /library/NumberTheory/Math/Combination_any_mod.h.html
title: NumberTheory/Math/Combination_any_mod.h
---
