---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Big_Integer/BigInt_full.h
    title: Big_Integer/BigInt_full.h
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/EulerPhi.h
    title: NumberTheory/Math/EulerPhi.h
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
  bundledCode: "#line 1 \"Big_Integer/Yosupo/Unit_test_math.test.cpp\"\n#define PROBLEM\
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
    \ 0;\n}\n#line 2 \"NumberTheory/Math/EulerPhi.h\"\n\n\nll eulerPhi(ll n) {\n \
    \   if (n == 0) return 0;\n    ll ans = n;\n    for (ll i = 2; i*i <= n; i++)\
    \ {\n        if (n % i == 0) {\n            ans -= ans / i;\n            while\
    \ (n % i == 0) n /= i;\n        }\n    }\n    if (n > 1) ans -= ans / n;\n   \
    \ return ans;\n}\n\n// optimize version using wheel 6k+1\nll eulerPhi2(ll n) {\n\
    \    if (n == 0) return 0;\n    ll ans = n;\n    for (ll p : {2, 3}) {\n     \
    \   if (n % p == 0) { \n            ans -= ans/p;\n            while (n % p ==\
    \ 0) n /= p;\n        }\n    }\n    for (ll i = 5; i*i <= n; i += 6) {\n     \
    \   if (n % i == 0) { \n            ans -= ans/i; \n            while (n % i ==\
    \ 0) n /= i;\n        }\n        if (n % (i+2)==0) {\n            ans -= ans/(i+2);\n\
    \            while (n % (i+2) == 0) n /= (i+2);\n        }\n    }\n    if (n >\
    \ 1) ans -= ans/n;\n    return ans;\n}\n\nvector<int> phi_from_1_to_n(int n) {\n\
    \    vector<int> phi(n + 1);\n    iota(all(phi), 0);\n    \n    for (int i = 2;\
    \ i <= n; i++) {\n        if (phi[i] == i) {\n            for (int j = i; j <=\
    \ n; j += i) {\n                phi[j] -= phi[j] / i;\n            }\n       \
    \ }\n    }\n    return phi;\n}\n\n// phi(a * b) = phi(a) * phi(b) / phi(gcd(a,\
    \ b)) * gcd(a, b)\n// int gcd = __gcd(a, b);\n// int phi[a*b] = (1ull * phi[a]\
    \ * phi[b] / phi[gcd] * gcd) % mod;\n#line 3 \"Big_Integer/BigInt_full.h\"\n\n\
    \n// Still slow ver, need optimize by FFT\n// This template only work for base\
    \ <= 10\nconstexpr int pow10c(int k) { return k ? 10 * pow10c(k - 1) : 1; }\n\n\
    template<int D = 9>\nclass BigInt {\npublic:\n    static const int BASE_DIGITS\
    \ = D;\n    static const int BASE = pow10c(D);\n    int sign;\n    vector<uint32_t>\
    \ digit;\n\n    BigInt(): sign(1) {}\n\n    BigInt(const string &s) { *this =\
    \ s; }\n\n    BigInt(int64_t val) { *this = val; }\n\n    BigInt &operator = (const\
    \ string &s) {\n        read(s);\n        return *this;\n    }\n\n    BigInt &operator\
    \ = (int64_t val) {\n        sign = val >= 0 ? 1 : -1;\n        uint64_t u = val\
    \ >= 0 ? (uint64_t)val : -(uint64_t)val;     // -LLONG_MIN tr\xE0n int64 => \u0111\
    \u1ED5i sang unsigned tr\u01B0\u1EDBc\n        digit.clear();\n        for (;\
    \ u; u /= BASE) {\n            digit.push_back(u % BASE);\n        }\n       \
    \ trim();\n        return *this;\n    }\n\n    BigInt &operator += (const BigInt\
    \ &b) {\n        if (sign != b.sign) {\n            BigInt t = b;\n          \
    \  t.sign *= -1;\n            return *this -= t;\n        }\n        int carry\
    \ = 0, len = (int)max(size(), b.size());\n        for (int i = 0; i < len; i++)\
    \ {\n            int sum = carry;\n            if (i < (int)size()) sum += digit[i];\n\
    \            if (i < (int)b.size()) sum += b[i];\n            if (i < (int)size())\
    \ digit[i] = sum % BASE;\n            else digit.push_back(sum % BASE);\n    \
    \        carry = sum / BASE;\n        }\n        if (carry) digit.push_back(carry);\n\
    \        trim();\n        return *this;\n    }\n\n    BigInt &operator -= (const\
    \ BigInt &b) {\n        if (sign != b.sign) {\n            return *this += (-b);\n\
    \        }\n        if (__compare_abs(b) == -1) {\n            BigInt t = b;\n\
    \            t -= *this;\n            t.sign *= -1;\n            return *this\
    \ = t;\n        }\n        int borrow = 0, len = (int)max(size(), b.size());\n\
    \        for (int i = 0; i < len; i++) {\n            int sub = -borrow;\n   \
    \         if (i < (int)size()) sub += digit[i];\n            if (i < (int)b.size())\
    \ sub -= b[i];\n            if (sub < 0) sub += BASE, borrow = 1;\n          \
    \  else borrow = 0;\n            digit[i] = sub;\n        }\n        trim();\n\
    \        return *this;\n    }\n\n    BigInt &operator *= (const BigInt &b) {\n\
    \        return *this = karatsuba(*this, b);\n    }\n\n    BigInt &operator /=\
    \ (const BigInt &b) {\n        *this = divmod(*this, b).first;\n        return\
    \ *this;\n    }\n\n    BigInt &operator %= (const BigInt &b) {\n        *this\
    \ = divmod(*this, b).second;\n        return *this;\n    }\n\n    // ------------------------\
    \ Operator ------------------------\n    // BigInt += Int\n    BigInt &operator\
    \ += (int64_t t) { return *this += BigInt(t); }\n    BigInt &operator -= (int64_t\
    \ t) { return *this -= BigInt(t); }\n    BigInt &operator *= (int64_t t) { return\
    \ *this *= BigInt(t); }\n    BigInt &operator /= (int64_t t) { \n        assert(t\
    \ != 0); // not divided for 0\n        __int128 d = t; // __int128: -t v\xE0 rem\
    \ * BASE kh\xF4ng b\u1ECB tr\xE0n\n        if (d < 0) {\n            sign = -sign;\n\
    \            d = -d;\n        }\n        __int128 rem = 0;\n        for (int i\
    \ = (int)size() - 1; i >= 0; i--) {\n            __int128 cur = rem * BASE + (*this)[i];\n\
    \            (*this)[i] = uint32_t(cur / d);\n            rem = cur % d;\n   \
    \     } \n        trim();\n        return *this;\n    }\n    BigInt &operator\
    \ %= (int64_t t) {\n        assert(t != 0);\n        __int128 d = t < 0 ? -(__int128)t\
    \ : t, rem = 0;\n        for (int i = (int)size() - 1; i >= 0; i--) {\n      \
    \      rem = (rem * BASE + (*this)[i]) % d;\n        }\n        int s = sign;\n\
    \        *this = (int64_t)rem;\n        if (!isZero()) sign = s;\n        return\
    \ *this;\n    }\n\n    BigInt operator - () const { BigInt res = *this; res *=\
    \ -1; return res; } // -a;\n    BigInt operator + () const { return BigInt(*this);\
    \ } // +a;\n    BigInt &operator ++ () { *this += 1; return *this; } // ++a;\n\
    \    BigInt &operator -- () { *this -= 1; return *this; } // --a;\n    BigInt\
    \ operator ++ (int) { BigInt res = *this; *this += 1; return res; } // a++;\n\
    \    BigInt operator -- (int) { BigInt res = *this; *this -= 1; return res; }\
    \ // a--;\n\n    // BigInt = BigInt + BigInt\n    BigInt operator + (const BigInt\
    \ &b) const { return BigInt(*this) += b; }\n    BigInt operator - (const BigInt\
    \ &b) const { return BigInt(*this) -= b; }\n    BigInt operator * (const BigInt\
    \ &b) const { return BigInt(*this) *= b; }\n    BigInt operator / (const BigInt\
    \ &b) const { return BigInt(*this) /= b; }\n    BigInt operator % (const BigInt\
    \ &b) const { return BigInt(*this) %= b; }\n\n    // BigInt = BigInt + Int\n \
    \   BigInt operator + (int64_t t) const { return BigInt(*this) += t; }\n    BigInt\
    \ operator - (int64_t t) const { return BigInt(*this) -= t; }\n    BigInt operator\
    \ * (int64_t t) const { return BigInt(*this) *= t; }\n    BigInt operator / (int64_t\
    \ t) const { return BigInt(*this) /= t; }\n    BigInt operator % (int64_t t) const\
    \ { return BigInt(*this) %= t; }\n\n    // BigInt = Int + BigInt\n    friend BigInt\
    \ operator + (int64_t t, const BigInt &b) { BigInt res(t); res += b; return res;\
    \ }\n    friend BigInt operator - (int64_t t, const BigInt &b) { BigInt res(t);\
    \ res -= b; return res; }\n    friend BigInt operator * (int64_t t, const BigInt\
    \ &b) { BigInt res(t); res *= b; return res; }\n    friend BigInt operator / (int64_t\
    \ t, const BigInt &b) { BigInt res(t); res /= b; return res; }\n    friend BigInt\
    \ operator % (int64_t t, const BigInt &b) { BigInt res(t); res %= b; return res;\
    \ }\n\n    uint32_t operator [] (const int i) const { assert(i >= 0 && i < (int)size());\
    \ return digit[i]; }\n    uint32_t &operator [] (const int i) { assert(i >= 0\
    \ && i < (int)size()); return digit[i]; }\n\n    // -------------------------\
    \ Comparison ---------------------\n    bool operator < (const BigInt &b) const\
    \ {\n        if (sign != b.sign) {\n            return sign < b.sign;\n      \
    \  }\n        int c = __compare_abs(b);\n        return sign == 1 ? c < 0 : c\
    \ > 0;\n    }\n\n    bool operator > (const BigInt &b) const { return b < *this;\
    \ }\n    bool operator <= (const BigInt &b) const { return !(b < *this); }\n \
    \   bool operator >= (const BigInt &b) const { return !(*this < b); }\n    bool\
    \ operator == (const BigInt &b) const { return !(*this < b) && !(b < *this); }\n\
    \    bool operator != (const BigInt &b) const { return *this < b || b < *this;\
    \ }\n\n    bool operator == (int64_t t) const { return *this == BigInt(t); }\n\
    \    bool operator != (int64_t t) const { return *this != BigInt(t); }\n    bool\
    \ operator < (int64_t t) const { return *this < BigInt(t); }\n    bool operator\
    \ <= (int64_t t) const { return *this <= BigInt(t); }\n    bool operator > (int64_t\
    \ t) const { return *this > BigInt(t); }\n    bool operator >= (int64_t t) const\
    \ { return *this >= BigInt(t); }\n\n    // 0 if |a| == |b|\n    // -1 if |a| <\
    \ |b|\n    // 1 if |a| > |b|\n    int __compare_abs(const BigInt &b) const {\n\
    \        if (size() != b.size()) {\n            return size() < b.size() ? -1\
    \ : 1;\n        }\n        for (int i = (int)size() - 1; i >= 0; i--) {\n    \
    \        if ((*this)[i] != b[i]) {\n                return (*this)[i] < b[i] ?\
    \ -1 : 1;\n            }\n        }\n        return 0;\n    }\n\n    // --------------------\
    \ karatsuba ---------------------\n    BigInt mul_simple(const BigInt &a, const\
    \ BigInt &b) {\n        BigInt res;\n        res.sign = a.sign * b.sign;\n   \
    \     res.digit.resize(a.size() + b.size());\n        for (int i = 0; i < (int)a.size();\
    \ i++) {\n            uint64_t carry = 0;\n            for (int j = 0; j < (int)b.size();\
    \ j++) {\n                uint64_t cur = res[i+j] + carry;\n                cur\
    \ += 1ull * a[i] * b[j];\n                res[i+j] = cur % BASE;\n           \
    \     carry = cur / BASE;\n            }\n            if (carry) res[i+(int)b.size()]\
    \ += carry;\n        }\n        res.trim();\n        if (res.isZero()) res.sign\
    \ = 1;\n        return res;\n    }\n\n    BigInt shifted(int k) const {\n    \
    \    if (isZero()) return *this;\n        BigInt r = *this;\n        r.digit.insert(r.digit.begin(),\
    \ k, 0);\n        return r;\n    }\n\n    BigInt karatsuba(const BigInt &a, const\
    \ BigInt &b) {\n        if (a.size() < 32 || b.size() < 32) {\n            return\
    \ mul_simple(a, b);\n        }\n        size_t n = max(a.size(), b.size());\n\
    \        size_t k = n / 2;\n\n        BigInt a_low, a_high, b_low, b_high;\n \
    \       int m1 = min(k, a.size()), m2 = min(k, b.size());\n        a_low.digit.assign(a.digit.begin(),\
    \ a.digit.begin() + m1);\n        a_high.digit.assign(a.digit.begin() + m1, a.digit.end());\n\
    \        b_low.digit.assign(b.digit.begin(), b.digit.begin() + m2);\n        b_high.digit.assign(b.digit.begin()\
    \ + m2, b.digit.end());\n        a_low.sign = a_high.sign = b_low.sign = b_high.sign\
    \ = 1;\n        a_low.trim(); a_high.trim();\n        b_low.trim(); b_high.trim();\n\
    \n        BigInt z0 = karatsuba(a_low, b_low);\n        BigInt z1 = karatsuba(a_high,\
    \ b_high);\n        BigInt z2 = karatsuba(a_low + a_high, b_low + b_high) - z1\
    \ - z0;\n        BigInt res = z1.shifted(2 * k) + z2.shifted(k) + z0;\n      \
    \  res.trim();\n        res.sign = (a.sign != b.sign ? -1 : 1);\n        return\
    \ res;\n    }\n\n    // ------------------------ Div / Mod -----------------------\n\
    \    pair<BigInt, BigInt> divmod(const BigInt &a1, const BigInt &b1) {\n     \
    \   assert(b1 != 0); // not divided for 0\n        ll norm = BASE / (b1.digit.back()\
    \ + 1);\n        BigInt a = a1.abs() * norm;\n        BigInt b = b1.abs() * norm;\n\
    \        BigInt q = 0, r = 0;\n        q.digit.resize(a.size());\n\n        for\
    \ (int i = a.size() - 1; i >= 0; i--) {\n            r *= BASE;\n            r\
    \ += a[i];\n            int64_t s1 = r.size() <= b.size() ? 0 : r[b.size()];\n\
    \            int64_t s2 = r.size() <= b.size() - 1 ? 0 : r[b.size() - 1];\n  \
    \          int64_t d = (BASE * s1 + s2) / b.digit.back();\n            if (d >=\
    \ BASE) {\n                d = BASE - 1;\n            }\n            r -= b *\
    \ d;\n            while (r < 0) {\n                r += b, --d;\n            }\n\
    \            q[i] = d;\n        }\n        q.sign = a1.sign * b1.sign;\n     \
    \   r.sign = a1.sign;\n        q.trim(); r.trim();\n\n        BigInt remainder;\n\
    \        remainder.digit.resize(r.size());\n        int64_t carry = 0;\n     \
    \   for (int i = (int)r.size() - 1; i >= 0; i--) {\n            int64_t cur =\
    \ r[i] + carry * BASE;\n            remainder[i] = cur / norm;\n            carry\
    \ = cur % norm;\n        }\n        remainder.sign = r.sign;\n        remainder.trim();\n\
    \        auto res = make_pair(q, remainder);\n        return res;\n    }\n\n \
    \   // ------------------------- Misc ---------------------------\n    size_t\
    \ size() const { return digit.size(); }\n\n    bool isZero() const { return digit.empty();\
    \ }\n\n    void trim() {\n        while (!digit.empty() && !digit.back()) {\n\
    \            digit.pop_back();\n        }\n        if (digit.empty()) sign = 1;\n\
    \    }\n\n    BigInt abs() const { BigInt res = *this; res.sign = 1; return res;\
    \ }\n\n    string toString() const {\n        ostringstream oss;\n        oss\
    \ << *this;\n        return oss.str();\n    }\n\n    // ------------------- Binary\
    \ Exponentiation -----------------\n    friend BigInt pow(const BigInt &a, const\
    \ BigInt &b, ll mod) {\n        assert(mod >= 1 && b >= 0);\n        auto reduce\
    \ = [](const BigInt &x, ll m) {                       // |x| mod m, kh\xF4ng copy\n\
    \            __int128 r = 0;\n            for (int i = (int)x.size() - 1; i >=\
    \ 0; i--) r = (r * BASE + x[i]) % m;\n            return (ll)r;\n        };\n\
    \        ll x = reduce(a, mod), e = 0;\n        if (a.sign < 0 && x) x = mod -\
    \ x;\n        if (b.isZero()) return BigInt(1 % mod);\n        if (b >= 64) {\n\
    \            ll ph = eulerPhi(mod);\n            e = reduce(b, ph) + ph;\n   \
    \     } else {\n            for (int i = (int)b.size() - 1; i >= 0; i--) e = e\
    \ * BASE + b[i];\n        }\n        ll res = 1 % mod;\n        for (; e; e >>=\
    \ 1, x = (ll)((__int128)x * x % mod)) {\n            if (e & 1) res = (ll)((__int128)res\
    \ * x % mod);\n        }\n        return BigInt(res);\n    }\n\n    // only support\
    \ b >= 0, if b < 0 need to implement modulo inverse\n    friend BigInt pow(const\
    \ BigInt &a, const BigInt &b, const BigInt &mod) {\n        BigInt x = a % mod,\
    \ res = BigInt(1) % mod;\n        if (x < 0) x += mod;\n        auto pw = [&](BigInt\
    \ t, uint32_t e) {           // t^e mod `mod`\n            BigInt r = BigInt(1)\
    \ % mod;\n            while (e) {\n                if (e & 1) r = r * t % mod;\n\
    \                e >>= 1;\n                if (e) t = t * t % mod;\n         \
    \   }\n            return r;\n        };\n        for (int i = 0; i < (int)b.size();\
    \ i++) {       // b = sum b[i] * BASE^i\n            if (b[i]) res = res * pw(x,\
    \ b[i]) % mod;    // res *= x^(b[i])\n            if (i + 1 < (int)b.size()) x\
    \ = pw(x, BASE); // x = x^BASE\n        }\n        return res;\n    }\n    friend\
    \ BigInt pow(const BigInt &a, const BigInt &b) {\n        BigInt x(a), y(b), res(1);\n\
    \        while (y != 0) {\n            if (y[0] % 2 == 1) res = res * x;\n   \
    \         x = x * x;\n            y /= 2;\n        }\n        return res;\n  \
    \  }\n\n    friend BigInt __gcd(const BigInt &a, const BigInt &b) {\n        if\
    \ (b == 0) return a.abs();\n        return __gcd(b, a % b);\n    }\n\n    friend\
    \ BigInt __lcm(const BigInt &a, const BigInt &b) {\n        if (a == 0 || b ==\
    \ 0) return BigInt(0);\n        return (a / __gcd(a, b) * b).abs();\n    }\n\n\
    \    // safe sqrt for long long and BigInt\n    friend BigInt sqrt(const BigInt\
    \ &a1) {\n        BigInt a = a1;\n        while (a.digit.empty() || a.size() %\
    \ 2 == 1) {\n            a.digit.push_back(0);\n        }\n\n        int n = a.size();\n\
    \        int firstDigit = (int) min<ll>(BASE - 1, (ll) sqrt((double) a[n - 1]\
    \ * BASE + a[n - 2]));\n        int norm = BASE / (firstDigit + 1);\n        a\
    \ = a * norm * norm;\n        while (a.digit.empty() || a.size() % 2 == 1) {\n\
    \            a.digit.push_back(0);\n        }\n\n        BigInt r = 1ll * a[n\
    \ - 1] * BASE + a[n - 2];\n        firstDigit = (int) min<ll>(BASE - 1, (ll) sqrt((double)\
    \ a[n - 1] * BASE + a[n - 2]));\n        int q = firstDigit;\n        BigInt res;\n\
    \n        for (int j = n / 2 - 1; j >= 0; j--) {\n            auto rem = [&](ll\
    \ d) {                      // ph\u1EA7n d\u01B0 khi ch\u1ECDn ch\u1EEF s\u1ED1\
    \ d (< 0 ngh\u0129a l\xE0 d qu\xE1 l\u1EDBn)\n                BigInt r1 = (r -\
    \ (res * 2 * BigInt(BASE) + d) * d) * BigInt(BASE) * BigInt(BASE);\n         \
    \       r1 += (j > 0 ? 1ll * a[2 * j - 1] * BASE + a[2 * j - 2] : 0);\n      \
    \          return r1;\n            };\n            q = min(q, BASE - 1);\n   \
    \         BigInt r1 = rem(q);\n            while (r1 < 0) r1 = rem(--q);     \
    \          // \u01B0\u1EDBc l\u01B0\u1EE3ng qu\xE1 l\u1EDBn -> gi\u1EA3m\n   \
    \         while (q + 1 < BASE) {                      // \u01B0\u1EDBc l\u01B0\
    \u1EE3ng qu\xE1 nh\u1ECF -> t\u0103ng\n                BigInt r2 = rem(q + 1);\n\
    \                if (r2 < 0) break;\n                q++, r1 = r2;\n         \
    \   }\n            r = r1;\n            res *= BASE;\n            res += q;\n\n\
    \            if (j > 0) {\n                int d1 = res.size() + 2 < r.size()\
    \ ? r[res.size() + 2] : 0;\n                int d2 = res.size() + 1 < r.size()\
    \ ? r[res.size() + 1] : 0;\n                int d3 = res.size() < r.size() ? r[res.size()]\
    \ : 0;\n                q = (1ll * d1 * BASE * BASE + 1ll * d2 * BASE + d3) /\
    \ (firstDigit * 2);\n            }\n        }\n\n        res.trim();\n       \
    \ return res / norm;\n    }\n\n    // ---------------------- Input Output ---------------------\n\
    \    /* only use for decimal number */\n    void read(const string &s) {\n   \
    \     if (s.empty()) { *this = 0; return; }\n        sign = (s[0] == '-' ? -1\
    \ : 1);\n        digit.clear();\n        int pos = (s[0] == '-' ? 1 : 0);\n  \
    \      for (int i = (int)s.size() - 1; i >= pos; i -= BASE_DIGITS) {\n       \
    \     int x = 0;\n            int k = max(pos, i - BASE_DIGITS + 1);\n       \
    \     for (int j = k; j <= i; j++) {\n                x = x * 10 + (s[j] - '0');\n\
    \            }\n            digit.push_back(x);\n        }\n        trim();\n\
    \    }\n\n    friend istream &operator >> (istream &in, BigInt &a) {\n       \
    \ string s; in >> s;\n        a.read(s);\n        return in;\n    }\n\n    friend\
    \ ostream &operator << (ostream &out, const BigInt &a) {\n        if (a.sign ==\
    \ -1 && !a.isZero()) out << '-';\n        out << (a.digit.empty() ? 0 : a.digit.back());\n\
    \        char old = out.fill('0');\n        for (int i = (int)a.size() - 2; i\
    \ >= 0; i--)\n            out << setw(BASE_DIGITS) << a[i];\n        out.fill(old);\n\
    \        return out;\n    }\n};\n#line 5 \"Big_Integer/Yosupo/Unit_test_math.test.cpp\"\
    \n\nusing B  = BigInt<>;      // D = 9\nusing B4 = BigInt<4>;     // cung logic,\
    \ khac limb -> doi chieu cheo\nusing B1 = BigInt<1>;\n\nstring i128str(__int128\
    \ v) {\n    if (v == 0) return \"0\";\n    bool neg = v < 0; if (neg) v = -v;\n\
    \    string s;\n    while (v) { s += char('0' + int(v % 10)); v /= 10; }\n   \
    \ if (neg) s += '-';\n    reverse(s.begin(), s.end());\n    return s;\n}\n\n//\
    \ so sanh hai so nguyen dang chuoi, doc lap hoan toan voi BigInt\nint refCmp(string\
    \ x, string y) {\n    int sx = 1, sy = 1;\n    if (x[0] == '-') { sx = -1; x =\
    \ x.substr(1); }\n    if (y[0] == '-') { sy = -1; y = y.substr(1); }\n    x.erase(0,\
    \ min(x.find_first_not_of('0'), x.size() - 1));\n    y.erase(0, min(y.find_first_not_of('0'),\
    \ y.size() - 1));\n    if (x == \"0\") sx = 0;\n    if (y == \"0\") sy = 0;\n\
    \    if (sx != sy) return sx < sy ? -1 : 1;\n    int c = x.size() != y.size()\
    \ ? (x.size() < y.size() ? -1 : 1)\n                                 : (x == y\
    \ ? 0 : (x < y ? -1 : 1));\n    return sx >= 0 ? c : -c;\n}\n\nstring rndDigits(int\
    \ n, mt19937 &g, bool neg = false) {\n    string s;\n    if (neg) s += '-';\n\
    \    s += char('1' + g() % 9);\n    for (int i = 1; i < n; i++) s += char('0'\
    \ + g() % 10);\n    return s;\n}\n\n// ---------- luy thua modulo bang __int128,\
    \ doc lap voi BigInt (dung cho muc 13, 14) ----------\nll mulmod(ll a, ll b, ll\
    \ m) { return (ll)((__int128)a * b % m); }\nll powmod(ll x, ll e, ll m) {\n  \
    \  ll r = 1 % m;\n    for (x %= m; e; e >>= 1, x = mulmod(x, x, m)) if (e & 1)\
    \ r = mulmod(r, x, m);\n    return r;\n}\nll strMod(const string &s, ll m) { \
    \                 // s >= 0 dang xau thap phan\n    ll r = 0;\n    for (char c\
    \ : s) r = (ll)(((__int128)r * 10 + (c - '0')) % m);\n    return r;\n}\n// x^e\
    \ mod m voi e la xau thap phan: x^(10q + d) = (x^q)^10 * x^d\nll refPow(ll x,\
    \ const string &e, ll m) {\n    ll r = 1 % m;\n    for (char c : e) r = mulmod(powmod(r,\
    \ 10, m), powmod(x, c - '0', m), m);\n    return r;\n}\n\nvoid solve() {\n   \
    \ mt19937 g(20260726);\n\n    // ---------- 1. khoi tao va in ra ----------\n\
    \    assert(B().toString() == \"0\");\n    assert(B(0).toString() == \"0\");\n\
    \    assert(B(\"0\").toString() == \"0\");\n    assert(B(\"-0\").toString() ==\
    \ \"0\");\n    assert(B(\"0000123\").toString() == \"123\");\n    assert(B(\"\
    -0000123\").toString() == \"-123\");\n    assert(B(LLONG_MAX).toString() == \"\
    9223372036854775807\");\n    assert(B(LLONG_MIN + 1).toString() == \"-9223372036854775807\"\
    );\n\n    for (int t = 0; t < 300; t++) {\n        string s = rndDigits(1 + g()\
    \ % 60, g, g() & 1);\n        assert(B(s).toString() == s);\n        assert(B4(s).toString()\
    \ == s);\n        assert(B1(s).toString() == s);\n    }\n\n    // ---------- 2.\
    \ so 0 chi co MOT bieu dien ----------\n    vector<B> zeros = {B(), B(0), B(\"\
    0\"), B(\"-0\"), B(5) - B(5), B(0) * B(-7)};\n    { B t(-10); t %= 5LL; zeros.push_back(t);\
    \ }\n    { B t(-10); t /= 3LL; t /= 4LL; zeros.push_back(t); }\n    for (const\
    \ B &z : zeros) {\n        assert(z.isZero() && z.sign == 1 && z.toString() ==\
    \ \"0\");\n        for (const B &w : zeros)\n            assert(z == w && !(z\
    \ < w) && !(z > w) && z <= w && z >= w);\n    }\n\n    // ---------- 3. so hoc\
    \ doi chieu long long ----------\n    vector<ll> smalls;\n    for (ll x = -40;\
    \ x <= 40; x++) smalls.push_back(x);\n    for (ll x : {999999998LL, 999999999LL,\
    \ 1000000000LL, 1000000001LL,\n                 -1000000000LL, 123456789012345LL,\
    \ -987654321098765LL}) smalls.push_back(x);\n    for (ll a : smalls) for (ll b\
    \ : smalls) {\n        B A(a), B_(b);\n        assert((A + B_) == B(a + b));\n\
    \        assert((A - B_) == B(a - b));\n        assert((A * B_).toString() ==\
    \ i128str((__int128)a * b));\n        assert((A < B_) == (a < b) && (A > B_) ==\
    \ (a > b) && (A == B_) == (a == b));\n        assert((A <= B_) == (a <= b) &&\
    \ (A >= B_) == (a >= b) && (A != B_) == (a != b));\n        assert((A < b) ==\
    \ (a < b) && (A == b) == (a == b) && (A >= b) == (a >= b));\n        if (b !=\
    \ 0) {\n            assert((A / B_) == B(a / b));           // chat ve 0, giong\
    \ C++\n            assert((A % B_) == B(a % b));\n            assert(A / B_ *\
    \ B_ + A % B_ == A);      // bat bien\n        }\n        if (b != 0 && llabs(b)\
    \ <= 1000000000LL) {\n            B q = A, r = A;\n            q /= b; r %= b;\n\
    \            assert(q == B(a / b) && r == B(a % b));\n        }\n    }\n\n   \
    \ // ---------- 3b. so sanh ky: nhieu limb, co limb bang 0 ----------\n    {\n\
    \        vector<string> v = {\"0\", \"-0\", \"1\", \"-1\", \"999999999\", \"-999999999\"\
    ,\n            \"1000000000\", \"-1000000000\", \"1000000005\", \"-1000000005\"\
    ,\n            \"1000000000000000000\", \"-1000000000000000000\",\n          \
    \  \"1000000000000000001\", \"-1000000000000000001\",\n            \"2000000000\"\
    , \"-2000000000\", \"999999999999999999\", \"-999999999999999999\",\n        \
    \    \"1000000000000000000000000000\", \"-1000000000000000000000000000\",\n  \
    \          \"1000000000000000000000000001\", \"-1000000000000000000000000001\"\
    };\n        for (int t = 0; t < 200; t++) {\n            string s;\n         \
    \   int limbs = 1 + g() % 4;\n            for (int i = 0; i < limbs; i++) {\n\
    \                int d = (g() % 3 == 0) ? 0 : (int)(g() % 1000000000);\n     \
    \           string p = to_string(d);\n                s += string(9 - p.size(),\
    \ '0') + p;\n            }\n            s.erase(0, min(s.find_first_not_of('0'),\
    \ s.size() - 1));\n            v.push_back(s);\n            v.push_back(\"-\"\
    \ + s);\n        }\n        for (const string &x : v) for (const string &y : v)\
    \ {\n            int c = refCmp(x, y);\n            B a(x), b(y);\n          \
    \  assert((a < b) == (c < 0));\n            assert((a > b) == (c > 0));\n    \
    \        assert((a == b) == (c == 0));\n            assert((a <= b) == (c <= 0));\n\
    \            assert((a >= b) == (c >= 0));\n            assert((a != b) == (c\
    \ != 0));\n        }\n    }\n\n    // ---------- 4. don nguyen, tang giam ----------\n\
    \    for (ll x : {-7LL, -1LL, 0LL, 1LL, 9LL}) {\n        B a(x);\n        assert((-a)\
    \ == B(-x) && (+a) == B(x) && (-(-a)) == a);\n        B b = a; assert((++b) ==\
    \ B(x + 1) && b == B(x + 1));\n        B c = a; assert((c++) == B(x) && c == B(x\
    \ + 1));\n        B d = a; assert((--d) == B(x - 1));\n        B e = a; assert((e--)\
    \ == B(x) && e == B(x - 1));\n    }\n    assert((-B(0)).sign == 1 && (-B(0)).toString()\
    \ == \"0\");\n\n    // ---------- 5. int op BigInt (friend) ----------\n    assert((100LL\
    \ + B(23)) == B(123));\n    assert((100LL - B(23)) == B(77));\n    assert((100LL\
    \ * B(23)) == B(2300));\n    assert((100LL / B(23)) == B(4));\n    assert((100LL\
    \ % B(23)) == B(8));\n\n    // ---------- 6. so lon: doi chieu cheo D=9 / D=4\
    \ / D=1 ----------\n    for (int t = 0; t < 40; t++) {\n        int la = 50 +\
    \ g() % 700, lb = 50 + g() % 700;   // vuot nguong karatsuba\n        string sa\
    \ = rndDigits(la, g, g() & 1), sb = rndDigits(lb, g, false);\n        B a(sa),\
    \ b(sb);\n        B4 a4(sa), b4(sb);\n        B1 a1(sa), b1(sb);\n        assert((a\
    \ + b).toString() == (a4 + b4).toString());\n        assert((a - b).toString()\
    \ == (a4 - b4).toString());\n        assert((a * b).toString() == (a4 * b4).toString());\n\
    \        assert((a / b).toString() == (a4 / b4).toString());\n        assert((a\
    \ % b).toString() == (a4 % b4).toString());\n        assert((a * b).toString()\
    \ == (a1 * b1).toString());\n        assert(a / b * b + a % b == a);\n    }\n\n\
    \    // ---------- 7. dong nhat thuc so lon ----------\n    for (int k : {1, 5,\
    \ 20, 100, 400}) {\n        B p = pow(B(10), B(k));\n        assert(p.toString()\
    \ == \"1\" + string(k, '0'));\n        assert((p - 1) * (p + 1) == pow(B(10),\
    \ B(2 * k)) - 1);\n        B a = p - 1, b = p + 7;\n        assert((a + b) * (a\
    \ + b) == a * a + 2 * (a * b) + b * b);\n        assert((a - b) * (a + b) == a\
    \ * a - b * b);\n    }\n    B f1(1); for (int i = 1; i <= 100; i++) f1 *= i;\n\
    \    B f2(1); for (int i = 100; i >= 1; i--) f2 = f2 * i;\n    assert(f1 == f2);\n\
    \    assert(f1.toString().size() == 158);        // 100! co 158 chu so\n    assert(f1\
    \ % 101 == B(100));                 // wilson: 100! = -1 (mod 101)\n\n    // ----------\
    \ 8. sqrt ----------\n    for (ll x = 0; x <= 400; x++) {\n        assert(sqrt(B(x\
    \ * x)) == B(x));\n        if (x) assert(sqrt(B(x * x + x)) == B(x));\n      \
    \  if (x) assert(sqrt(B(x * x - 1)) == B(x - 1));\n    }\n    for (int t = 0;\
    \ t < 30; t++) {\n        B a(rndDigits(1 + g() % 60, g)), r = sqrt(a);\n    \
    \    assert(r * r <= a && (r + 1) * (r + 1) > a);\n    }\n\n    // ----------\
    \ 9. pow ----------\n    for (ll a = 2; a <= 12; a++) for (ll e = 0; e <= 15;\
    \ e++) {\n        ll p = 1; for (ll i = 0; i < e; i++) p *= a;\n        assert(pow(B(a),\
    \ B(e)) == B(p));\n        assert(pow(B(a), B(e), 1000000007LL) == B(p % 1000000007));\n\
    \    }\n    assert(pow(B(7), B(0)) == B(1));\n    assert(pow(B(0), B(5)) == B(0));\n\
    \    for (ll a : {2LL, 3LL, 123456LL})           // fermat\n        assert(pow(B(a),\
    \ B(1000000006LL), 1000000007LL) == B(1));\n\n    // ---------- 10. gcd / lcm\
    \ ----------\n    for (ll a = -30; a <= 30; a++) for (ll b = -30; b <= 30; b++)\
    \ {\n        B G = __gcd(B(a), B(b));\n        assert(G == B(__gcd(llabs(a), llabs(b)))\
    \ && G >= B(0));\n        B L = __lcm(B(a), B(b));\n        if (a == 0 || b ==\
    \ 0) assert(L == B(0));\n        else assert(L == B(llabs(a) / __gcd(llabs(a),\
    \ llabs(b)) * llabs(b)));\n    }\n    {\n        B gg = pow(B(10), B(30)) + 7;\n\
    \        assert(__gcd(B(999983) * gg, B(1000003) * gg) == gg);\n    }\n\n    //\
    \ ---------- 11. abs / isZero / size ----------\n    assert(B(-123).abs() == B(123)\
    \ && B(0).abs().sign == 1);\n    assert(B(0).isZero() && !B(1).isZero());\n  \
    \  assert(B(0).size() == 0 && B(\"999999999\").size() == 1 && B(\"1000000000\"\
    ).size() == 2);\n\n    // ---------- 12. stream khong bi ban ----------\n    {\
    \ ostringstream os; os << B(\"1000000000000000000\") << setw(5) << 42;\n     \
    \ assert(os.str() == \"1000000000000000000   42\"); }\n    { istringstream is(\"\
    -123456789012345678901234567890\"); B a; is >> a;\n      assert(a.toString() ==\
    \ \"-123456789012345678901234567890\"); }\n\n    // ---------- 13. pow(a, b, ll\
    \ mod): mod hop so, co so khong nguyen to cung nhau voi mod ----------\n    //\
    \ b < 64: tinh truc tiep; b >= 64: rut gon so mu theo phi(mod) (dinh ly Euler\
    \ mo rong)\n    // co so am; mod > 3e9 (x * x phai nhan bang __int128)\n    for\
    \ (ll m : {1LL, 2LL, 12LL, 1000000LL, 1LL << 31, 998244353LL * 3, 1000000007LL,\
    \ 10000000019LL, 1LL << 40}) {\n        for (ll a : {0LL, 1LL, 2LL, 6LL, 10LL,\
    \ 12LL, 999983LL, 123456789012LL, -1LL, -7LL, -12LL, -999983LL}) {\n         \
    \   vector<string> exps = {\"0\", \"1\", \"2\", \"3\", \"30\", \"31\", \"32\"\
    , \"33\", \"63\", \"64\", \"65\", \"100\"};\n            for (int t = 0; t < 4;\
    \ t++) exps.push_back(rndDigits(1 + g() % 40, g));\n            for (const string\
    \ &e : exps)\n                assert(pow(B(a), B(e), m) == B(refPow((a % m + m)\
    \ % m, e, m)));\n        }\n    }\n    // D = 1 (BASE = 10 < 64) va D = 4: nguong\
    \ so mu phai tinh theo gia tri b, khong theo so limb\n    for (ll m : {1LL <<\
    \ 31, 12LL, 1000000LL}) {\n        for (ll a : {2LL, 6LL, -10LL}) {\n        \
    \    for (int e = 0; e <= 100; e++) {\n                ll want = refPow((a % m\
    \ + m) % m, to_string(e), m);\n                assert(pow(B1(a), B1(e), m) ==\
    \ B1(want) && pow(B4(a), B4(e), m) == B4(want));\n            }\n        }\n \
    \   }\n    assert(pow(B1(2), B1(10), 1LL << 31) == B1(1024));\n    assert(pow(B(3),\
    \ B(100), 10000000019LL) == B(4637437921LL));\n\n    // ---------- 14. pow(a,\
    \ b, BigInt mod) ----------\n    // 14a. mod vua long long: doi chieu __int128\n\
    \    for (ll m : {1LL, 7LL, 1000000007LL, 998244353LL * 3, 999999999999999989LL,\
    \ 1000000000000000003LL, 4000000000000000000LL}) {\n        for (int t = 0; t\
    \ < 10; t++) {\n            string a = rndDigits(1 + g() % 30, g), e = t < 3 ?\
    \ to_string(t) : rndDigits(1 + g() % 25, g);\n            bool neg = t % 2;  \
    \                                             // co so am\n            ll am =\
    \ strMod(a, m);\n            if (neg) am = (m - am) % m;\n            B A = neg\
    \ ? -B(a) : B(a);\n            B r = pow(A, B(e), B(m));\n            assert(r\
    \ == B(refPow(am, e, m)) && r >= 0 && r < B(m));\n            if (m <= 1000000000000LL)\
    \ assert(r == pow(A, B(e), m));         // khop ban ll mod (phi(mod) can O(sqrt(mod)))\n\
    \        }\n    }\n    // 14b. mod lon: P = 2^127 - 1 la so nguyen to => a^(P-1)\
    \ = 1, a^P = a (mod P)\n    {\n        B P = pow(B(2), B(127)) - 1;\n        assert(P.toString()\
    \ == \"170141183460469231731687303715884105727\");\n        for (int t = 0; t\
    \ < 4; t++) {\n            B a(rndDigits(1 + g() % 35, g));\n            assert(pow(a,\
    \ P - 1, P) == 1 && pow(a, P, P) == a);\n        }\n        // a^(e1 + e2) = a^e1\
    \ * a^e2 (mod M) voi M bat ky\n        for (int t = 0; t < 4; t++) {\n       \
    \     B M(rndDigits(20 + g() % 50, g)), a(rndDigits(1 + g() % 80, g));\n     \
    \       B e1(rndDigits(1 + g() % 30, g)), e2(rndDigits(1 + g() % 30, g));\n  \
    \          assert(pow(a, e1 + e2, M) == pow(a, e1, M) * pow(a, e2, M) % M);\n\
    \            assert(pow(a, B(0), M) == 1 && pow(a, B(1), M) == a % M);\n     \
    \   }\n    }\n    // 14c. co so am, so mu chan va le: ket qua nam trong [0, mod)\n\
    \    for (ll m : {1000000007LL, 998244353LL * 3}) {\n        for (ll a : {-2LL,\
    \ -12LL, -999983LL}) {\n            for (const string &e : {string(\"0\"), string(\"\
    1\"), string(\"2\"), string(\"3\"), string(\"64\"), string(\"65\"),\n        \
    \                            string(\"100000000000000000000\"), string(\"100000000000000000001\"\
    )}) {\n                ll want = refPow((a % m + m) % m, e, m);\n            \
    \    assert(pow(B(a), B(e), m) == B(want) && pow(B(a), B(e), B(m)) == B(want));\n\
    \            }\n        }\n    }\n\n    // ---------- 15. sqrt: so lon (nhieu\
    \ limb) va D = 4, D = 1 ----------\n    auto checkSqrt = [](auto a) {        \
    \           // r = floor(sqrt(a)) <=> r^2 <= a < (r + 1)^2\n        auto r = sqrt(a);\n\
    \        assert(r >= 0 && r * r <= a && (r + 1) * (r + 1) > a);\n    };\n    for\
    \ (int t = 0; t < 30; t++) {\n        string s = rndDigits(1 + g() % 400, g);\n\
    \        checkSqrt(B(s));\n        checkSqrt(B4(s.substr(0, 1 + g() % 200)));\n\
    \        checkSqrt(B1(s.substr(0, 1 + g() % 80)));\n        B x(rndDigits(1 +\
    \ g() % 200, g));\n        assert(sqrt(x * x) == x && sqrt(x * x - 1) == x - 1\
    \ && sqrt(x * x + 2 * x) == x);\n        B4 x4(rndDigits(1 + g() % 100, g));\n\
    \        assert(sqrt(x4 * x4) == x4 && sqrt(x4 * x4 - 1) == x4 - 1);\n       \
    \ B1 x1(rndDigits(1 + g() % 40, g));\n        assert(sqrt(x1 * x1) == x1 && sqrt(x1\
    \ * x1 - 1) == x1 - 1);\n    }\n    for (int k : {1, 8, 9, 10, 18, 50, 100}) {\
    \      // 10^(2k) va 10^(2k) - 1\n        B p = pow(B(10), B(k)), p2 = p * p;\n\
    \        assert(sqrt(p2) == p && sqrt(p2 - 1) == p - 1);\n        assert(sqrt(B4(p2.toString()))\
    \ == B4(p.toString()) && sqrt(B1(p2.toString())) == B1(p.toString()));\n    }\n\
    \    // so bat dau bang nhieu chu so 9: double lam tron len => firstDigit = BASE\
    \ (chia cho 0),\n    // uoc luong chu so co the thap hon chu so dung\n    assert(sqrt(B(\"\
    999999999999999999\")) == B(999999999));\n    assert(sqrt(B(\"9999999999999999800000000000000001\"\
    )) == B(\"99999999999999999\"));\n    for (int k = 1; k <= 40; k++) {\n      \
    \  for (int dx = 1; dx <= 3; dx++) {\n            B x = pow(B(10), B(k)) - dx;\n\
    \            assert(sqrt(x * x) == x && sqrt(x * x - 1) == x - 1 && sqrt(x * x\
    \ + 2 * x) == x);\n        }\n    }\n\n    ll a, b; cin >> a >> b;\n    cout <<\
    \ a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../BigInt_full.h\"\n\nusing B  = BigInt<>;    \
    \  // D = 9\nusing B4 = BigInt<4>;     // cung logic, khac limb -> doi chieu cheo\n\
    using B1 = BigInt<1>;\n\nstring i128str(__int128 v) {\n    if (v == 0) return\
    \ \"0\";\n    bool neg = v < 0; if (neg) v = -v;\n    string s;\n    while (v)\
    \ { s += char('0' + int(v % 10)); v /= 10; }\n    if (neg) s += '-';\n    reverse(s.begin(),\
    \ s.end());\n    return s;\n}\n\n// so sanh hai so nguyen dang chuoi, doc lap\
    \ hoan toan voi BigInt\nint refCmp(string x, string y) {\n    int sx = 1, sy =\
    \ 1;\n    if (x[0] == '-') { sx = -1; x = x.substr(1); }\n    if (y[0] == '-')\
    \ { sy = -1; y = y.substr(1); }\n    x.erase(0, min(x.find_first_not_of('0'),\
    \ x.size() - 1));\n    y.erase(0, min(y.find_first_not_of('0'), y.size() - 1));\n\
    \    if (x == \"0\") sx = 0;\n    if (y == \"0\") sy = 0;\n    if (sx != sy) return\
    \ sx < sy ? -1 : 1;\n    int c = x.size() != y.size() ? (x.size() < y.size() ?\
    \ -1 : 1)\n                                 : (x == y ? 0 : (x < y ? -1 : 1));\n\
    \    return sx >= 0 ? c : -c;\n}\n\nstring rndDigits(int n, mt19937 &g, bool neg\
    \ = false) {\n    string s;\n    if (neg) s += '-';\n    s += char('1' + g() %\
    \ 9);\n    for (int i = 1; i < n; i++) s += char('0' + g() % 10);\n    return\
    \ s;\n}\n\n// ---------- luy thua modulo bang __int128, doc lap voi BigInt (dung\
    \ cho muc 13, 14) ----------\nll mulmod(ll a, ll b, ll m) { return (ll)((__int128)a\
    \ * b % m); }\nll powmod(ll x, ll e, ll m) {\n    ll r = 1 % m;\n    for (x %=\
    \ m; e; e >>= 1, x = mulmod(x, x, m)) if (e & 1) r = mulmod(r, x, m);\n    return\
    \ r;\n}\nll strMod(const string &s, ll m) {                  // s >= 0 dang xau\
    \ thap phan\n    ll r = 0;\n    for (char c : s) r = (ll)(((__int128)r * 10 +\
    \ (c - '0')) % m);\n    return r;\n}\n// x^e mod m voi e la xau thap phan: x^(10q\
    \ + d) = (x^q)^10 * x^d\nll refPow(ll x, const string &e, ll m) {\n    ll r =\
    \ 1 % m;\n    for (char c : e) r = mulmod(powmod(r, 10, m), powmod(x, c - '0',\
    \ m), m);\n    return r;\n}\n\nvoid solve() {\n    mt19937 g(20260726);\n\n  \
    \  // ---------- 1. khoi tao va in ra ----------\n    assert(B().toString() ==\
    \ \"0\");\n    assert(B(0).toString() == \"0\");\n    assert(B(\"0\").toString()\
    \ == \"0\");\n    assert(B(\"-0\").toString() == \"0\");\n    assert(B(\"0000123\"\
    ).toString() == \"123\");\n    assert(B(\"-0000123\").toString() == \"-123\");\n\
    \    assert(B(LLONG_MAX).toString() == \"9223372036854775807\");\n    assert(B(LLONG_MIN\
    \ + 1).toString() == \"-9223372036854775807\");\n\n    for (int t = 0; t < 300;\
    \ t++) {\n        string s = rndDigits(1 + g() % 60, g, g() & 1);\n        assert(B(s).toString()\
    \ == s);\n        assert(B4(s).toString() == s);\n        assert(B1(s).toString()\
    \ == s);\n    }\n\n    // ---------- 2. so 0 chi co MOT bieu dien ----------\n\
    \    vector<B> zeros = {B(), B(0), B(\"0\"), B(\"-0\"), B(5) - B(5), B(0) * B(-7)};\n\
    \    { B t(-10); t %= 5LL; zeros.push_back(t); }\n    { B t(-10); t /= 3LL; t\
    \ /= 4LL; zeros.push_back(t); }\n    for (const B &z : zeros) {\n        assert(z.isZero()\
    \ && z.sign == 1 && z.toString() == \"0\");\n        for (const B &w : zeros)\n\
    \            assert(z == w && !(z < w) && !(z > w) && z <= w && z >= w);\n   \
    \ }\n\n    // ---------- 3. so hoc doi chieu long long ----------\n    vector<ll>\
    \ smalls;\n    for (ll x = -40; x <= 40; x++) smalls.push_back(x);\n    for (ll\
    \ x : {999999998LL, 999999999LL, 1000000000LL, 1000000001LL,\n               \
    \  -1000000000LL, 123456789012345LL, -987654321098765LL}) smalls.push_back(x);\n\
    \    for (ll a : smalls) for (ll b : smalls) {\n        B A(a), B_(b);\n     \
    \   assert((A + B_) == B(a + b));\n        assert((A - B_) == B(a - b));\n   \
    \     assert((A * B_).toString() == i128str((__int128)a * b));\n        assert((A\
    \ < B_) == (a < b) && (A > B_) == (a > b) && (A == B_) == (a == b));\n       \
    \ assert((A <= B_) == (a <= b) && (A >= B_) == (a >= b) && (A != B_) == (a !=\
    \ b));\n        assert((A < b) == (a < b) && (A == b) == (a == b) && (A >= b)\
    \ == (a >= b));\n        if (b != 0) {\n            assert((A / B_) == B(a / b));\
    \           // chat ve 0, giong C++\n            assert((A % B_) == B(a % b));\n\
    \            assert(A / B_ * B_ + A % B_ == A);      // bat bien\n        }\n\
    \        if (b != 0 && llabs(b) <= 1000000000LL) {\n            B q = A, r = A;\n\
    \            q /= b; r %= b;\n            assert(q == B(a / b) && r == B(a % b));\n\
    \        }\n    }\n\n    // ---------- 3b. so sanh ky: nhieu limb, co limb bang\
    \ 0 ----------\n    {\n        vector<string> v = {\"0\", \"-0\", \"1\", \"-1\"\
    , \"999999999\", \"-999999999\",\n            \"1000000000\", \"-1000000000\"\
    , \"1000000005\", \"-1000000005\",\n            \"1000000000000000000\", \"-1000000000000000000\"\
    ,\n            \"1000000000000000001\", \"-1000000000000000001\",\n          \
    \  \"2000000000\", \"-2000000000\", \"999999999999999999\", \"-999999999999999999\"\
    ,\n            \"1000000000000000000000000000\", \"-1000000000000000000000000000\"\
    ,\n            \"1000000000000000000000000001\", \"-1000000000000000000000000001\"\
    };\n        for (int t = 0; t < 200; t++) {\n            string s;\n         \
    \   int limbs = 1 + g() % 4;\n            for (int i = 0; i < limbs; i++) {\n\
    \                int d = (g() % 3 == 0) ? 0 : (int)(g() % 1000000000);\n     \
    \           string p = to_string(d);\n                s += string(9 - p.size(),\
    \ '0') + p;\n            }\n            s.erase(0, min(s.find_first_not_of('0'),\
    \ s.size() - 1));\n            v.push_back(s);\n            v.push_back(\"-\"\
    \ + s);\n        }\n        for (const string &x : v) for (const string &y : v)\
    \ {\n            int c = refCmp(x, y);\n            B a(x), b(y);\n          \
    \  assert((a < b) == (c < 0));\n            assert((a > b) == (c > 0));\n    \
    \        assert((a == b) == (c == 0));\n            assert((a <= b) == (c <= 0));\n\
    \            assert((a >= b) == (c >= 0));\n            assert((a != b) == (c\
    \ != 0));\n        }\n    }\n\n    // ---------- 4. don nguyen, tang giam ----------\n\
    \    for (ll x : {-7LL, -1LL, 0LL, 1LL, 9LL}) {\n        B a(x);\n        assert((-a)\
    \ == B(-x) && (+a) == B(x) && (-(-a)) == a);\n        B b = a; assert((++b) ==\
    \ B(x + 1) && b == B(x + 1));\n        B c = a; assert((c++) == B(x) && c == B(x\
    \ + 1));\n        B d = a; assert((--d) == B(x - 1));\n        B e = a; assert((e--)\
    \ == B(x) && e == B(x - 1));\n    }\n    assert((-B(0)).sign == 1 && (-B(0)).toString()\
    \ == \"0\");\n\n    // ---------- 5. int op BigInt (friend) ----------\n    assert((100LL\
    \ + B(23)) == B(123));\n    assert((100LL - B(23)) == B(77));\n    assert((100LL\
    \ * B(23)) == B(2300));\n    assert((100LL / B(23)) == B(4));\n    assert((100LL\
    \ % B(23)) == B(8));\n\n    // ---------- 6. so lon: doi chieu cheo D=9 / D=4\
    \ / D=1 ----------\n    for (int t = 0; t < 40; t++) {\n        int la = 50 +\
    \ g() % 700, lb = 50 + g() % 700;   // vuot nguong karatsuba\n        string sa\
    \ = rndDigits(la, g, g() & 1), sb = rndDigits(lb, g, false);\n        B a(sa),\
    \ b(sb);\n        B4 a4(sa), b4(sb);\n        B1 a1(sa), b1(sb);\n        assert((a\
    \ + b).toString() == (a4 + b4).toString());\n        assert((a - b).toString()\
    \ == (a4 - b4).toString());\n        assert((a * b).toString() == (a4 * b4).toString());\n\
    \        assert((a / b).toString() == (a4 / b4).toString());\n        assert((a\
    \ % b).toString() == (a4 % b4).toString());\n        assert((a * b).toString()\
    \ == (a1 * b1).toString());\n        assert(a / b * b + a % b == a);\n    }\n\n\
    \    // ---------- 7. dong nhat thuc so lon ----------\n    for (int k : {1, 5,\
    \ 20, 100, 400}) {\n        B p = pow(B(10), B(k));\n        assert(p.toString()\
    \ == \"1\" + string(k, '0'));\n        assert((p - 1) * (p + 1) == pow(B(10),\
    \ B(2 * k)) - 1);\n        B a = p - 1, b = p + 7;\n        assert((a + b) * (a\
    \ + b) == a * a + 2 * (a * b) + b * b);\n        assert((a - b) * (a + b) == a\
    \ * a - b * b);\n    }\n    B f1(1); for (int i = 1; i <= 100; i++) f1 *= i;\n\
    \    B f2(1); for (int i = 100; i >= 1; i--) f2 = f2 * i;\n    assert(f1 == f2);\n\
    \    assert(f1.toString().size() == 158);        // 100! co 158 chu so\n    assert(f1\
    \ % 101 == B(100));                 // wilson: 100! = -1 (mod 101)\n\n    // ----------\
    \ 8. sqrt ----------\n    for (ll x = 0; x <= 400; x++) {\n        assert(sqrt(B(x\
    \ * x)) == B(x));\n        if (x) assert(sqrt(B(x * x + x)) == B(x));\n      \
    \  if (x) assert(sqrt(B(x * x - 1)) == B(x - 1));\n    }\n    for (int t = 0;\
    \ t < 30; t++) {\n        B a(rndDigits(1 + g() % 60, g)), r = sqrt(a);\n    \
    \    assert(r * r <= a && (r + 1) * (r + 1) > a);\n    }\n\n    // ----------\
    \ 9. pow ----------\n    for (ll a = 2; a <= 12; a++) for (ll e = 0; e <= 15;\
    \ e++) {\n        ll p = 1; for (ll i = 0; i < e; i++) p *= a;\n        assert(pow(B(a),\
    \ B(e)) == B(p));\n        assert(pow(B(a), B(e), 1000000007LL) == B(p % 1000000007));\n\
    \    }\n    assert(pow(B(7), B(0)) == B(1));\n    assert(pow(B(0), B(5)) == B(0));\n\
    \    for (ll a : {2LL, 3LL, 123456LL})           // fermat\n        assert(pow(B(a),\
    \ B(1000000006LL), 1000000007LL) == B(1));\n\n    // ---------- 10. gcd / lcm\
    \ ----------\n    for (ll a = -30; a <= 30; a++) for (ll b = -30; b <= 30; b++)\
    \ {\n        B G = __gcd(B(a), B(b));\n        assert(G == B(__gcd(llabs(a), llabs(b)))\
    \ && G >= B(0));\n        B L = __lcm(B(a), B(b));\n        if (a == 0 || b ==\
    \ 0) assert(L == B(0));\n        else assert(L == B(llabs(a) / __gcd(llabs(a),\
    \ llabs(b)) * llabs(b)));\n    }\n    {\n        B gg = pow(B(10), B(30)) + 7;\n\
    \        assert(__gcd(B(999983) * gg, B(1000003) * gg) == gg);\n    }\n\n    //\
    \ ---------- 11. abs / isZero / size ----------\n    assert(B(-123).abs() == B(123)\
    \ && B(0).abs().sign == 1);\n    assert(B(0).isZero() && !B(1).isZero());\n  \
    \  assert(B(0).size() == 0 && B(\"999999999\").size() == 1 && B(\"1000000000\"\
    ).size() == 2);\n\n    // ---------- 12. stream khong bi ban ----------\n    {\
    \ ostringstream os; os << B(\"1000000000000000000\") << setw(5) << 42;\n     \
    \ assert(os.str() == \"1000000000000000000   42\"); }\n    { istringstream is(\"\
    -123456789012345678901234567890\"); B a; is >> a;\n      assert(a.toString() ==\
    \ \"-123456789012345678901234567890\"); }\n\n    // ---------- 13. pow(a, b, ll\
    \ mod): mod hop so, co so khong nguyen to cung nhau voi mod ----------\n    //\
    \ b < 64: tinh truc tiep; b >= 64: rut gon so mu theo phi(mod) (dinh ly Euler\
    \ mo rong)\n    // co so am; mod > 3e9 (x * x phai nhan bang __int128)\n    for\
    \ (ll m : {1LL, 2LL, 12LL, 1000000LL, 1LL << 31, 998244353LL * 3, 1000000007LL,\
    \ 10000000019LL, 1LL << 40}) {\n        for (ll a : {0LL, 1LL, 2LL, 6LL, 10LL,\
    \ 12LL, 999983LL, 123456789012LL, -1LL, -7LL, -12LL, -999983LL}) {\n         \
    \   vector<string> exps = {\"0\", \"1\", \"2\", \"3\", \"30\", \"31\", \"32\"\
    , \"33\", \"63\", \"64\", \"65\", \"100\"};\n            for (int t = 0; t < 4;\
    \ t++) exps.push_back(rndDigits(1 + g() % 40, g));\n            for (const string\
    \ &e : exps)\n                assert(pow(B(a), B(e), m) == B(refPow((a % m + m)\
    \ % m, e, m)));\n        }\n    }\n    // D = 1 (BASE = 10 < 64) va D = 4: nguong\
    \ so mu phai tinh theo gia tri b, khong theo so limb\n    for (ll m : {1LL <<\
    \ 31, 12LL, 1000000LL}) {\n        for (ll a : {2LL, 6LL, -10LL}) {\n        \
    \    for (int e = 0; e <= 100; e++) {\n                ll want = refPow((a % m\
    \ + m) % m, to_string(e), m);\n                assert(pow(B1(a), B1(e), m) ==\
    \ B1(want) && pow(B4(a), B4(e), m) == B4(want));\n            }\n        }\n \
    \   }\n    assert(pow(B1(2), B1(10), 1LL << 31) == B1(1024));\n    assert(pow(B(3),\
    \ B(100), 10000000019LL) == B(4637437921LL));\n\n    // ---------- 14. pow(a,\
    \ b, BigInt mod) ----------\n    // 14a. mod vua long long: doi chieu __int128\n\
    \    for (ll m : {1LL, 7LL, 1000000007LL, 998244353LL * 3, 999999999999999989LL,\
    \ 1000000000000000003LL, 4000000000000000000LL}) {\n        for (int t = 0; t\
    \ < 10; t++) {\n            string a = rndDigits(1 + g() % 30, g), e = t < 3 ?\
    \ to_string(t) : rndDigits(1 + g() % 25, g);\n            bool neg = t % 2;  \
    \                                             // co so am\n            ll am =\
    \ strMod(a, m);\n            if (neg) am = (m - am) % m;\n            B A = neg\
    \ ? -B(a) : B(a);\n            B r = pow(A, B(e), B(m));\n            assert(r\
    \ == B(refPow(am, e, m)) && r >= 0 && r < B(m));\n            if (m <= 1000000000000LL)\
    \ assert(r == pow(A, B(e), m));         // khop ban ll mod (phi(mod) can O(sqrt(mod)))\n\
    \        }\n    }\n    // 14b. mod lon: P = 2^127 - 1 la so nguyen to => a^(P-1)\
    \ = 1, a^P = a (mod P)\n    {\n        B P = pow(B(2), B(127)) - 1;\n        assert(P.toString()\
    \ == \"170141183460469231731687303715884105727\");\n        for (int t = 0; t\
    \ < 4; t++) {\n            B a(rndDigits(1 + g() % 35, g));\n            assert(pow(a,\
    \ P - 1, P) == 1 && pow(a, P, P) == a);\n        }\n        // a^(e1 + e2) = a^e1\
    \ * a^e2 (mod M) voi M bat ky\n        for (int t = 0; t < 4; t++) {\n       \
    \     B M(rndDigits(20 + g() % 50, g)), a(rndDigits(1 + g() % 80, g));\n     \
    \       B e1(rndDigits(1 + g() % 30, g)), e2(rndDigits(1 + g() % 30, g));\n  \
    \          assert(pow(a, e1 + e2, M) == pow(a, e1, M) * pow(a, e2, M) % M);\n\
    \            assert(pow(a, B(0), M) == 1 && pow(a, B(1), M) == a % M);\n     \
    \   }\n    }\n    // 14c. co so am, so mu chan va le: ket qua nam trong [0, mod)\n\
    \    for (ll m : {1000000007LL, 998244353LL * 3}) {\n        for (ll a : {-2LL,\
    \ -12LL, -999983LL}) {\n            for (const string &e : {string(\"0\"), string(\"\
    1\"), string(\"2\"), string(\"3\"), string(\"64\"), string(\"65\"),\n        \
    \                            string(\"100000000000000000000\"), string(\"100000000000000000001\"\
    )}) {\n                ll want = refPow((a % m + m) % m, e, m);\n            \
    \    assert(pow(B(a), B(e), m) == B(want) && pow(B(a), B(e), B(m)) == B(want));\n\
    \            }\n        }\n    }\n\n    // ---------- 15. sqrt: so lon (nhieu\
    \ limb) va D = 4, D = 1 ----------\n    auto checkSqrt = [](auto a) {        \
    \           // r = floor(sqrt(a)) <=> r^2 <= a < (r + 1)^2\n        auto r = sqrt(a);\n\
    \        assert(r >= 0 && r * r <= a && (r + 1) * (r + 1) > a);\n    };\n    for\
    \ (int t = 0; t < 30; t++) {\n        string s = rndDigits(1 + g() % 400, g);\n\
    \        checkSqrt(B(s));\n        checkSqrt(B4(s.substr(0, 1 + g() % 200)));\n\
    \        checkSqrt(B1(s.substr(0, 1 + g() % 80)));\n        B x(rndDigits(1 +\
    \ g() % 200, g));\n        assert(sqrt(x * x) == x && sqrt(x * x - 1) == x - 1\
    \ && sqrt(x * x + 2 * x) == x);\n        B4 x4(rndDigits(1 + g() % 100, g));\n\
    \        assert(sqrt(x4 * x4) == x4 && sqrt(x4 * x4 - 1) == x4 - 1);\n       \
    \ B1 x1(rndDigits(1 + g() % 40, g));\n        assert(sqrt(x1 * x1) == x1 && sqrt(x1\
    \ * x1 - 1) == x1 - 1);\n    }\n    for (int k : {1, 8, 9, 10, 18, 50, 100}) {\
    \      // 10^(2k) va 10^(2k) - 1\n        B p = pow(B(10), B(k)), p2 = p * p;\n\
    \        assert(sqrt(p2) == p && sqrt(p2 - 1) == p - 1);\n        assert(sqrt(B4(p2.toString()))\
    \ == B4(p.toString()) && sqrt(B1(p2.toString())) == B1(p.toString()));\n    }\n\
    \    // so bat dau bang nhieu chu so 9: double lam tron len => firstDigit = BASE\
    \ (chia cho 0),\n    // uoc luong chu so co the thap hon chu so dung\n    assert(sqrt(B(\"\
    999999999999999999\")) == B(999999999));\n    assert(sqrt(B(\"9999999999999999800000000000000001\"\
    )) == B(\"99999999999999999\"));\n    for (int k = 1; k <= 40; k++) {\n      \
    \  for (int dx = 1; dx <= 3; dx++) {\n            B x = pow(B(10), B(k)) - dx;\n\
    \            assert(sqrt(x * x) == x && sqrt(x * x - 1) == x - 1 && sqrt(x * x\
    \ + 2 * x) == x);\n        }\n    }\n\n    ll a, b; cin >> a >> b;\n    cout <<\
    \ a + b << '\\n';\n}"
  dependsOn:
  - template.h
  - Big_Integer/BigInt_full.h
  - NumberTheory/Math/EulerPhi.h
  isVerificationFile: true
  path: Big_Integer/Yosupo/Unit_test_math.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 01:24:24+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Big_Integer/Yosupo/Unit_test_math.test.cpp
layout: document
redirect_from:
- /verify/Big_Integer/Yosupo/Unit_test_math.test.cpp
- /verify/Big_Integer/Yosupo/Unit_test_math.test.cpp.html
title: Big_Integer/Yosupo/Unit_test_math.test.cpp
---
