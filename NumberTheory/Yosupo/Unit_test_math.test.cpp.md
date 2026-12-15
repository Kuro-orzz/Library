---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Binary_exponentiation.h
    title: NumberTheory/Math/Binary_exponentiation.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Divisors.h
    title: NumberTheory/Math/Divisors.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Factorial.h
    title: NumberTheory/Math/Factorial.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/MillerRabin.h
    title: NumberTheory/Math/MillerRabin.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Misc.h
    title: NumberTheory/Math/Misc.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/Sieve.h
    title: NumberTheory/Math/Sieve.h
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
  bundledCode: "#line 1 \"NumberTheory/Yosupo/Unit_test_math.test.cpp\"\n#define PROBLEM\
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
    \    }\n    return res;\n}\n#line 3 \"NumberTheory/Math/MillerRabin.h\"\n\n\n\
    bool millerTest(ll a, ll n, ll k, ll m) {\n    ll mod = binPow(a, m, n);\n   \
    \ if (mod == 1 || mod == n - 1) return true;\n    for (int l = 1; l < k; l++)\
    \ {\n        mod = (u128)mod * mod % n;\n        if (mod == n - 1) return true;\n\
    \    }\n    return false;\n}\n\n// Miller rabin\nbool MillerRabin0(ll n) {\n \
    \   if (n < 4) return n == 2 || n == 3;\n    if (n % 2 == 0) return false;\n \
    \   ll k = 0, m = n - 1;\n    while(m % 2 == 0) {\n        m /= 2;\n        k++;\n\
    \    }\n    for (int i = 0; i < 5; i++) {\n        ll a = get_rand(n-3) + 2;\n\
    \        if (!millerTest(a, n, k, m)) return false;\n    }\n    return true;\n\
    }\n\n// Miller Rabin deterministic version\nbool MillerRabin(ll n) {\n    if (n\
    \ <= 1) return false;\n    ll k = 0, m = n-1;\n    while (m % 2 == 0) {\n    \
    \    m /= 2;\n        k++;\n    }\n    for (int a : {2, 3, 5, 7, 11, 13, 17, 19,\
    \ 23, 29, 31, 37}) {\n        if (n == a) return true;\n        if (!millerTest(a,\
    \ n, k, m)) return false;\n    }\n    return true;\n}\n#line 2 \"NumberTheory/Math/Sieve.h\"\
    \n\n#line 4 \"NumberTheory/Math/Sieve.h\"\n\n\nvector<int> sieve(int n) {\n  \
    \  vector<int> nt(n+1, 1);\n    nt[0] = nt[1] = 0;\n    for (int i = 2; i * i\
    \ <= n; i++) {\n        if (!nt[i]) continue;\n        for (int j = i * i; j <=\
    \ n; j += i)\n            nt[j] = 0;\n    }\n    return nt;\n}\n\nvector<int>\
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
    \        }\n    }\n    return div;\n}\n#line 4 \"NumberTheory/Math/Divisors.h\"\
    \n\nusing u128 = __uint128_t;\n\n// sum of all divisor [1, n]\n// https://usaco.guide/problems/cses-1082-sum-of-divisors/solution\n\
    ll sum_of_divisor(ll n) {\n    ll res = 0, i = 1;\n    while (i <= n) {\n    \
    \    ll l = i;\n        ll r = n / (n / i);\n        ll val = n / l;\n       \
    \ ll csc = (u128)(r - l + 1) * (l + r) / 2 % MOD;\n        res = (res + csc *\
    \ val) % MOD;\n        i = r + 1;\n    }\n    return res;\n}\n\n// count number\
    \ of divisor up to n <= 1e18\n// AC: https://codeforces.com/gym/100753 (Probblem\
    \ F)\nint count_divisor(ll n) {\n    if (n == 1) return 1;\n    static vector<ll>\
    \ prime = listPrime(1, 1e6+5);\n    int ans = 1;\n    for (int p : prime) {\n\
    \        if (1ll * p * p * p > n) break;\n        int cnt = 0;\n        while\
    \ (n % p == 0) {\n            n /= p;\n            cnt++;\n        }\n       \
    \ ans *= cnt + 1;\n    }\n    auto isSqrt = [&](ll n)->bool {\n        ll c =\
    \ sqrtl(n);\n        return c * c == n;\n    };\n    if (n == 1) return ans;\n\
    \    if (MillerRabin(n)) ans *= 2;\n    else if (isSqrt(n)) ans *= 3;\n    else\
    \ ans *= 4;\n    return ans;\n}\n#line 2 \"NumberTheory/Math/Factorial.h\"\n\n\
    \n// https://wiki.vnoi.info/translate/he/Wilsons-theorem\n// Wilson theorem\n\
    // n > 1 is prime <=> (n-1)! \u2261 -1 (mod n)\n//\n// Proof:\n//    a^(n-2) \u2261\
    \ a^(-1) (mod n) (Fermat's little theorem)\n// => a^(n-2) * a \u2261 1 (mod n)\n\
    // Set b = a^(n-2)\n// => ab \u2261 1 (mod n)\n//\n// Have a = b <=> a^2 \u2261\
    \ 1 (mod n) <=> a = 1 or a = n-1\n//\n// So if a = 2,3,...,n-2 then a != b\n//\
    \ => we have (n-3)/2 distinct pairs (because with each a, b is unique)\n// so\
    \ we multiple all paris\n// => 2.3...(n-2) \u2261 1 (mod n)\n// => (n-1)! \u2261\
    \ n-1 (mod n)\n\n// Proof by contradiction:\n// if n is not prime => n have divisors\
    \ in range [2, n)\n//                   => gcd((n-1)!, n) > 1\n//            \
    \       => gcd(n-1, n) > 1 (contradiction)\n\n\n// use for small prime p <= 46341\n\
    // slow version\nint factmod0(int n, int p) {\n    vector<int> f(p);\n    f[0]\
    \ = 1;\n    for (int i = 1; i < p; i++) {\n        f[i] = f[i-1] * i % p;\n  \
    \  }\n    int res = 1;\n    while (n > 1) {\n        if ((n/p) % 2) res = p -\
    \ res;\n        res = res * f[n % p] % p;\n        n /= p;\n    }\n    return\
    \ res;\n}\n\n\n// Optimize version using static to cache, can work with multiple\
    \ calling\nll factmod(ll n, ll p) {\n    static ll lastp = -1;\n    static vector<ll>\
    \ f;\n    if (p != lastp) {\n        lastp = p;\n        f.assign(p, 1);\n   \
    \     for (ll i = 1; i < p; i++) f[i] = f[i-1] * i % p;\n    }\n    ll res = 1;\n\
    \    while (n > 1) {\n        if ((n/p) % 2) res = p - res;\n        res = res\
    \ * f[n % p] % p;\n        n /= p;\n    }\n    return res;\n}\n#line 2 \"NumberTheory/Math/Misc.h\"\
    \n\ntypedef unsigned long long ull;\n\n\n// for both negative + positive val\n\
    ll GCD(ll a, ll b) {\n    a = llabs(a), b = llabs(b);\n    return (!b ? a : GCD(b,\
    \ a % b));\n}\n// Binary GCD (Stein's algorithm)\n// ll GCD(ll a, ll b) {\n//\
    \     if (!a || !b) return a | b;\n//     int shift = __builtin_ctzll(a | b);\n\
    //     a >>= __builtin_ctzll(a);\n//     do {\n//         b >>= __builtin_ctzll(b);\n\
    //         if (a > b)\n//             swap(a, b);\n//         b -= a;\n//    \
    \ } while (b);\n//     return a << shift;\n// }\nll LCM(ll a, ll b) { return (!a\
    \ || !b) ? 0 : llabs(a / GCD(a, b) * b); }\n\n// Only positive\n// ll GCD(ll a,\
    \ ll b) { return (!b ? a : GCD(b, a % b)); }\n// ll LCM(ll a, ll b) { return a\
    \ / GCD(a, b) * b; }\n\n// logb(a)\ndouble log_base(ll a, ll b) { return log(a)\
    \ / log(b); }\n\n\n// Ver 1: S\u1ED1 \xE2m c\xF3 d\u1EA5u\n// use for 2 <= BASE\
    \ <= 36\n// Vd: (-1, 16) -> \"-1\", (-255, 16) -> \"-FF\", (-5, 2) -> \"-101\"\
    \nstring decimal_to_base_signed(ll n, int BASE) {\n    if (!n) return \"0\";\n\
    \    bool neg = (n < 0);\n    ull u = neg ? 0ull - (ull)n : (ull)n;   // tr\xE1\
    nh tr\xE0n s\u1ED1 khi n = LLONG_MIN\n    string num = \"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ\"\
    ;\n    string res;\n    while (u) {\n        res.push_back(num[u % BASE]);\n \
    \       u /= BASE;\n    }\n    if (neg) res.push_back('-');\n    reverse(all(res));\n\
    \    return res;\n}\n\n// Ver 2: S\u1ED1 \xE2m b\xF9 2 (two's complement)\n//\
    \ use for 2 <= BASE <= 36, 1 <= BITS <= 64\n// Vd: (-1, 16) -> \"FFFFFFFF\", (-2,\
    \ 16) -> \"FFFFFFFE\", (-1, 16, 64) -> \"FFFFFFFFFFFFFFFF\"\nstring decimal_to_base_twos(ll\
    \ n, int BASE, int BITS = 32) {\n    ull u = (ull)n;                         \
    \     // b\xF9 2 tr\xEAn 64 bit\n    if (BITS < 64) u &= (1ULL << BITS) - 1; \
    \     // gi\u1EEF l\u1EA1i BITS bit th\u1EA5p (c\u1EA3 s\u1ED1 d\u01B0\u01A1ng\
    \ l\u1EABn \xE2m)\n    if (!u) return \"0\";\n    string num = \"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ\"\
    ;\n    string res;\n    while (u) {\n        res.push_back(num[u % BASE]);\n \
    \       u /= BASE;\n    }\n    reverse(all(res));\n    return res;\n}\n\n// any\
    \ BASE to decimal\n// use ctype lib\nll convert_decimal(string s, int BASE) {\n\
    \    auto val = [&](char c) { c = toupper(c); return (isdigit(c) ? c-'0' : c-'A'+10);\
    \ };\n    ll n = s.size(), p = 1, res = 0;\n    for (int i = n-1; i >= 0; i--)\
    \ {\n        res += val(s[i]) * p;\n        p = p * BASE;\n    }\n    return res;\n\
    }\n#line 8 \"NumberTheory/Yosupo/Unit_test_math.test.cpp\"\n\nvoid solve() {\n\
    \    const int N = 200000;\n\n    // count_divisor vs sieve_count_divisors\n \
    \   auto dv = sieve_count_divisors(N);\n    for (int n = 1; n <= N; n++) assert(count_divisor(n)\
    \ == dv[n]);\n\n    // sum_of_divisor vs prefix sum of sieve_sum_divisors\n  \
    \  auto sd = sieve_sum_divisors(N);\n    ll acc = 0;\n    for (int n = 1; n <=\
    \ N; n++) {\n        acc = (acc + sd[n]) % MOD;\n        if (n % 4096 == 0 ||\
    \ n == N) assert(sum_of_divisor(n) == acc);\n    }\n\n    // factmod vs brute\
    \ force\n    for (ll p : {2LL, 3LL, 97LL, 9973LL}) {\n        ll r = 1;\n    \
    \    for (ll n = 1; n <= 5000; n++) {\n            ll x = n;\n            while\
    \ (x % p == 0) x /= p;\n            r = r * (x % p) % p;\n            assert(factmod(n,\
    \ p) == r);\n        }\n    }\n\n    // GCD, LCM\n    for (ll a = -60; a <= 60;\
    \ a++) for (ll b = -60; b <= 60; b++) {\n        ll g = GCD(a, b), l = LCM(a,\
    \ b);\n        if (a && b) {\n            assert(llabs(a) % g == 0 && llabs(b)\
    \ % g == 0);\n            assert(l == llabs(a * b) / g);\n        } else assert(l\
    \ == 0);\n    }\n\n    // ---------- \u0111\u1ED5i c\u01A1 s\u1ED1 ----------\n\
    \    // tham chi\u1EBFu \u0111\u1ED9c l\u1EADp: h\u1EC7 10 b\u1EB1ng to_string,\
    \ h\u1EC7 8 / 16 b\u1EB1ng ostream (oct / hex)\n    auto ref = [](ull x, int base)\
    \ {\n        ostringstream os;\n        os << uppercase << (base == 16 ? hex :\
    \ oct) << x;\n        return os.str();\n    };\n    mt19937_64 g(16);\n    vector<ll>\
    \ vals = {0, 1, 7, 8, 15, 16, 255, 256, 1000000007, LLONG_MAX, LLONG_MIN, LLONG_MIN\
    \ + 1};\n    for (int i = 0; i < 2000; i++) vals.push_back((ll)g() >> (g() % 64));\n\
    \    for (ll v : vals) {\n        ull u = v < 0 ? 0ull - (ull)v : (ull)v;    \
    \        // |v|, k\u1EC3 c\u1EA3 LLONG_MIN\n        string sign = v < 0 ? \"-\"\
    \ : \"\";\n        // Ver 1: s\u1ED1 \xE2m c\xF3 d\u1EA5u\n        assert(decimal_to_base_signed(v,\
    \ 10) == to_string(v));\n        assert(decimal_to_base_signed(v, 16) == sign\
    \ + ref(u, 16));\n        assert(decimal_to_base_signed(v, 8) == sign + ref(u,\
    \ 8));\n        // Ver 2: b\xF9 2 tr\xEAn 64 bit v\xE0 32 bit (m\u1EB7c \u0111\
    \u1ECBnh)\n        assert(decimal_to_base_twos(v, 16, 64) == ref((ull)v, 16));\n\
    \        assert(decimal_to_base_twos(v, 8, 64) == ref((ull)v, 8));\n        assert(decimal_to_base_twos(v,\
    \ 16) == ref((ull)v & 0xFFFFFFFFull, 16));\n    }\n    // v\xED d\u1EE5 trong\
    \ comment\n    assert(decimal_to_base_signed(-1, 16) == \"-1\" && decimal_to_base_signed(-255,\
    \ 16) == \"-FF\");\n    assert(decimal_to_base_signed(-5, 2) == \"-101\");\n \
    \   assert(decimal_to_base_twos(-1, 16) == \"FFFFFFFF\" && decimal_to_base_twos(-2,\
    \ 16) == \"FFFFFFFE\");\n    assert(decimal_to_base_twos(-1, 16, 64) == \"FFFFFFFFFFFFFFFF\"\
    \ && decimal_to_base_twos(-1, 2, 8) == \"11111111\");\n    // \u0111\u1ED5i sang\
    \ c\u01A1 s\u1ED1 base r\u1ED3i \u0111\u1ED5i l\u1EA1i (convert_decimal ch\u1EC9\
    \ \u0111\u1ECDc s\u1ED1 kh\xF4ng d\u1EA5u)\n    for (int base = 2; base <= 36;\
    \ base++) {\n        for (ll v = 0; v <= 3000; v++) {\n            assert(convert_decimal(decimal_to_base_signed(v,\
    \ base), base) == v);\n            assert(convert_decimal(decimal_to_base_twos(v,\
    \ base), base) == v);\n        }\n        for (ll v = -3000; v < 0; v++) {\n \
    \           assert(decimal_to_base_signed(v, base) == \"-\" + decimal_to_base_signed(-v,\
    \ base));\n            assert(convert_decimal(decimal_to_base_twos(v, base), base)\
    \ == v + (1LL << 32));        // b\xF9 2, 32 bit\n            assert(convert_decimal(decimal_to_base_twos(v,\
    \ base, 16), base) == v + (1LL << 16));    // b\xF9 2, 16 bit\n        }\n   \
    \ }\n\n    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../Math/Divisors.h\"\n#include \"../Math/Factorial.h\"\
    \n#include \"../Math/Misc.h\"\n#include \"../Math/Sieve.h\"\n\nvoid solve() {\n\
    \    const int N = 200000;\n\n    // count_divisor vs sieve_count_divisors\n \
    \   auto dv = sieve_count_divisors(N);\n    for (int n = 1; n <= N; n++) assert(count_divisor(n)\
    \ == dv[n]);\n\n    // sum_of_divisor vs prefix sum of sieve_sum_divisors\n  \
    \  auto sd = sieve_sum_divisors(N);\n    ll acc = 0;\n    for (int n = 1; n <=\
    \ N; n++) {\n        acc = (acc + sd[n]) % MOD;\n        if (n % 4096 == 0 ||\
    \ n == N) assert(sum_of_divisor(n) == acc);\n    }\n\n    // factmod vs brute\
    \ force\n    for (ll p : {2LL, 3LL, 97LL, 9973LL}) {\n        ll r = 1;\n    \
    \    for (ll n = 1; n <= 5000; n++) {\n            ll x = n;\n            while\
    \ (x % p == 0) x /= p;\n            r = r * (x % p) % p;\n            assert(factmod(n,\
    \ p) == r);\n        }\n    }\n\n    // GCD, LCM\n    for (ll a = -60; a <= 60;\
    \ a++) for (ll b = -60; b <= 60; b++) {\n        ll g = GCD(a, b), l = LCM(a,\
    \ b);\n        if (a && b) {\n            assert(llabs(a) % g == 0 && llabs(b)\
    \ % g == 0);\n            assert(l == llabs(a * b) / g);\n        } else assert(l\
    \ == 0);\n    }\n\n    // ---------- \u0111\u1ED5i c\u01A1 s\u1ED1 ----------\n\
    \    // tham chi\u1EBFu \u0111\u1ED9c l\u1EADp: h\u1EC7 10 b\u1EB1ng to_string,\
    \ h\u1EC7 8 / 16 b\u1EB1ng ostream (oct / hex)\n    auto ref = [](ull x, int base)\
    \ {\n        ostringstream os;\n        os << uppercase << (base == 16 ? hex :\
    \ oct) << x;\n        return os.str();\n    };\n    mt19937_64 g(16);\n    vector<ll>\
    \ vals = {0, 1, 7, 8, 15, 16, 255, 256, 1000000007, LLONG_MAX, LLONG_MIN, LLONG_MIN\
    \ + 1};\n    for (int i = 0; i < 2000; i++) vals.push_back((ll)g() >> (g() % 64));\n\
    \    for (ll v : vals) {\n        ull u = v < 0 ? 0ull - (ull)v : (ull)v;    \
    \        // |v|, k\u1EC3 c\u1EA3 LLONG_MIN\n        string sign = v < 0 ? \"-\"\
    \ : \"\";\n        // Ver 1: s\u1ED1 \xE2m c\xF3 d\u1EA5u\n        assert(decimal_to_base_signed(v,\
    \ 10) == to_string(v));\n        assert(decimal_to_base_signed(v, 16) == sign\
    \ + ref(u, 16));\n        assert(decimal_to_base_signed(v, 8) == sign + ref(u,\
    \ 8));\n        // Ver 2: b\xF9 2 tr\xEAn 64 bit v\xE0 32 bit (m\u1EB7c \u0111\
    \u1ECBnh)\n        assert(decimal_to_base_twos(v, 16, 64) == ref((ull)v, 16));\n\
    \        assert(decimal_to_base_twos(v, 8, 64) == ref((ull)v, 8));\n        assert(decimal_to_base_twos(v,\
    \ 16) == ref((ull)v & 0xFFFFFFFFull, 16));\n    }\n    // v\xED d\u1EE5 trong\
    \ comment\n    assert(decimal_to_base_signed(-1, 16) == \"-1\" && decimal_to_base_signed(-255,\
    \ 16) == \"-FF\");\n    assert(decimal_to_base_signed(-5, 2) == \"-101\");\n \
    \   assert(decimal_to_base_twos(-1, 16) == \"FFFFFFFF\" && decimal_to_base_twos(-2,\
    \ 16) == \"FFFFFFFE\");\n    assert(decimal_to_base_twos(-1, 16, 64) == \"FFFFFFFFFFFFFFFF\"\
    \ && decimal_to_base_twos(-1, 2, 8) == \"11111111\");\n    // \u0111\u1ED5i sang\
    \ c\u01A1 s\u1ED1 base r\u1ED3i \u0111\u1ED5i l\u1EA1i (convert_decimal ch\u1EC9\
    \ \u0111\u1ECDc s\u1ED1 kh\xF4ng d\u1EA5u)\n    for (int base = 2; base <= 36;\
    \ base++) {\n        for (ll v = 0; v <= 3000; v++) {\n            assert(convert_decimal(decimal_to_base_signed(v,\
    \ base), base) == v);\n            assert(convert_decimal(decimal_to_base_twos(v,\
    \ base), base) == v);\n        }\n        for (ll v = -3000; v < 0; v++) {\n \
    \           assert(decimal_to_base_signed(v, base) == \"-\" + decimal_to_base_signed(-v,\
    \ base));\n            assert(convert_decimal(decimal_to_base_twos(v, base), base)\
    \ == v + (1LL << 32));        // b\xF9 2, 32 bit\n            assert(convert_decimal(decimal_to_base_twos(v,\
    \ base, 16), base) == v + (1LL << 16));    // b\xF9 2, 16 bit\n        }\n   \
    \ }\n\n    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}"
  dependsOn:
  - template.h
  - NumberTheory/Math/Divisors.h
  - NumberTheory/Math/MillerRabin.h
  - NumberTheory/Math/Binary_exponentiation.h
  - NumberTheory/Math/Sieve.h
  - NumberTheory/Math/Factorial.h
  - NumberTheory/Math/Misc.h
  isVerificationFile: true
  path: NumberTheory/Yosupo/Unit_test_math.test.cpp
  requiredBy: []
  timestamp: '2026-12-16 00:55:47+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: NumberTheory/Yosupo/Unit_test_math.test.cpp
layout: document
redirect_from:
- /verify/NumberTheory/Yosupo/Unit_test_math.test.cpp
- /verify/NumberTheory/Yosupo/Unit_test_math.test.cpp.html
title: NumberTheory/Yosupo/Unit_test_math.test.cpp
---
