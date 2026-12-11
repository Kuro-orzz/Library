---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: NumberTheory/Math/EulerPhi.h
    title: NumberTheory/Math/EulerPhi.h
  - icon: ':heavy_check_mark:'
    path: template.h
    title: template.h
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Addition_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Addition_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Difference_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Difference_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Division_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Division_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Multiplication_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Multiplication_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Multiplication_of_Big_Integers_II.test.cpp
    title: Big_Integer/Aizu/Multiplication_of_Big_Integers_II.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Aizu/Remainder_of_Big_Integers.test.cpp
    title: Big_Integer/Aizu/Remainder_of_Big_Integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Yosupo/Addition_of_Big_Integers_full.test.cpp
    title: Big_Integer/Yosupo/Addition_of_Big_Integers_full.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
    title: Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
  - icon: ':heavy_check_mark:'
    path: Big_Integer/Yosupo/Unit_test_math.test.cpp
    title: Big_Integer/Yosupo/Unit_test_math.test.cpp
  _isVerificationFailed: false
  _pathExtension: h
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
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
    \        return out;\n    }\n};\n"
  code: "#include \"../template.h\"\n#include \"../NumberTheory/Math/EulerPhi.h\"\n\
    \n\n// Still slow ver, need optimize by FFT\n// This template only work for base\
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
    \        return out;\n    }\n};"
  dependsOn:
  - template.h
  - NumberTheory/Math/EulerPhi.h
  isVerificationFile: false
  path: Big_Integer/BigInt_full.h
  requiredBy: []
  timestamp: '2026-12-12 01:24:24+07:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Big_Integer/Yosupo/Unit_test_math.test.cpp
  - Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
  - Big_Integer/Yosupo/Addition_of_Big_Integers_full.test.cpp
  - Big_Integer/Aizu/Remainder_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Difference_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Multiplication_of_Big_Integers_II.test.cpp
  - Big_Integer/Aizu/Addition_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Multiplication_of_Big_Integers.test.cpp
  - Big_Integer/Aizu/Division_of_Big_Integers.test.cpp
documentation_of: Big_Integer/BigInt_full.h
layout: document
redirect_from:
- /library/Big_Integer/BigInt_full.h
- /library/Big_Integer/BigInt_full.h.html
title: Big_Integer/BigInt_full.h
---
