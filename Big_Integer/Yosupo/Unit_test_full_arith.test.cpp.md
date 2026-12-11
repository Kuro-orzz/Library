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
  bundledCode: "#line 1 \"Big_Integer/Yosupo/Unit_test_full_arith.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 2 \"template.h\"\
    \n\n#include <bits/stdc++.h>\nusing namespace std;\n \n#define ll long long\n\
    #define MOD (ll)(1e9+7)\n#define all(x) (x).begin(),(x).end()\n#define unique(x)\
    \ x.erase(unique(all(x)), x.end())\n\n#define vi vector<int>\n#define pii pair<int,\
    \ int>\n#define pll pair<ll, ll>\n#define fi first\n#define se second\n\nmt19937_64\
    \ rng(chrono::steady_clock::now().time_since_epoch().count());\nll get_rand(ll\
    \ r) { return uniform_int_distribution<ll>(0, r - 1)(rng); }\n\nconst int mod\
    \ = 998244353;\n\nvoid solve();\n\nint main() {\n    // if (FILE* f = fopen(TASK\
    \ \".inp\", \"r\")) {\n    //     fclose(f);\n    //     freopen(TASK \".inp\"\
    , \"r\", stdin);\n    //     freopen(TASK \".out\", \"w\", stdout);\n    // }\n\
    \    ios_base::sync_with_stdio(false);cin.tie(NULL);\n    // cin.exceptions(cin.failbit);\n\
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
    \        return out;\n    }\n};\n#line 5 \"Big_Integer/Yosupo/Unit_test_full_arith.test.cpp\"\
    \n\n// Ki\u1EC3m tra + - * / %, ph\xE9p t\xEDnh v\u1EDBi int64, ++ / --, so s\xE1\
    nh v\u1EDBi s\u1ED1 nguy\xEAn, ph\xE9p g\xE1n c\u1EE7a BigInt_full.h\n// b\u1EB1\
    ng s\u1ED1 h\u1ECDc tr\xEAn x\xE2u (\u0111\u1ED9c l\u1EADp v\u1EDBi BigInt), cho\
    \ D = 9, 4, 1\n// (Unit_test_math.test.cpp ki\u1EC3m tra c\xE1c h\xE0m to\xE1\
    n: pow, sqrt, gcd, ...)\n\n// ---------- S\u1ED1 h\u1ECDc tr\xEAn x\xE2u th\u1EAD\
    p ph\xE2n, \u0111\u1ED9c l\u1EADp v\u1EDBi BigInt, d\xF9ng \u0111\u1EC3 \u0111\
    \u1ED1i chi\u1EBFu ----------\n// X\xE2u c\xF3 d\u1EA1ng \"123\", \"-45\", \"\
    0\" (kh\xF4ng c\xF3 s\u1ED1 0 th\u1EEBa \u1EDF \u0111\u1EA7u)\nint cmpAbs(const\
    \ string &a, const string &b) {          // a, b kh\xF4ng d\u1EA5u\n    if (a.size()\
    \ != b.size()) return a.size() < b.size() ? -1 : 1;\n    return a < b ? -1 : (a\
    \ > b ? 1 : 0);\n}\n\nstring addAbs(const string &a, const string &b) {\n    string\
    \ r;\n    int c = 0;\n    for (int i = (int)a.size() - 1, j = (int)b.size() -\
    \ 1; i >= 0 || j >= 0 || c; i--, j--) {\n        int s = c + (i >= 0 ? a[i] -\
    \ '0' : 0) + (j >= 0 ? b[j] - '0' : 0);\n        r += char('0' + s % 10);\n  \
    \      c = s / 10;\n    }\n    reverse(all(r));\n    return r;\n}\n\nstring subAbs(const\
    \ string &a, const string &b) {       // a >= b\n    string r;\n    int c = 0;\n\
    \    for (int i = (int)a.size() - 1, j = (int)b.size() - 1; i >= 0; i--, j--)\
    \ {\n        int s = (a[i] - '0') - c - (j >= 0 ? b[j] - '0' : 0);\n        c\
    \ = s < 0;\n        r += char('0' + (s + 10) % 10);\n    }\n    while (r.size()\
    \ > 1 && r.back() == '0') r.pop_back();\n    reverse(all(r));\n    return r;\n\
    }\n\nstring mulAbs(const string &a, const string &b) {\n    vector<ll> c(a.size()\
    \ + b.size(), 0);\n    for (int i = 0; i < (int)a.size(); i++)\n        for (int\
    \ j = 0; j < (int)b.size(); j++) c[i + j + 1] += (a[i] - '0') * (b[j] - '0');\n\
    \    for (int k = (int)c.size() - 1; k > 0; k--) c[k - 1] += c[k] / 10, c[k] %=\
    \ 10;\n    string r;\n    for (ll x : c) if (!r.empty() || x) r += char('0' +\
    \ x);\n    return r.empty() ? \"0\" : r;\n}\n\npair<bool, string> splitSign(const\
    \ string &x) {\n    return x[0] == '-' ? make_pair(true, x.substr(1)) : make_pair(false,\
    \ x);\n}\nstring withSign(bool neg, const string &m) { return (neg && m != \"\
    0\" ? \"-\" : \"\") + m; }\n\nstring refNeg(const string &x) { return x == \"\
    0\" ? x : (x[0] == '-' ? x.substr(1) : \"-\" + x); }\nstring refAdd(const string\
    \ &x, const string &y) {\n    auto [nx, a] = splitSign(x);\n    auto [ny, b] =\
    \ splitSign(y);\n    if (nx == ny) return withSign(nx, addAbs(a, b));\n    int\
    \ c = cmpAbs(a, b);\n    if (c == 0) return \"0\";\n    return c > 0 ? withSign(nx,\
    \ subAbs(a, b)) : withSign(ny, subAbs(b, a));\n}\nstring refSub(const string &x,\
    \ const string &y) { return refAdd(x, refNeg(y)); }\nstring refMul(const string\
    \ &x, const string &y) {\n    auto [nx, a] = splitSign(x);\n    auto [ny, b] =\
    \ splitSign(y);\n    return withSign(nx != ny, mulAbs(a, b));\n}\n\nstring rndNum(int\
    \ len, mt19937 &g, bool canNeg = true) {   // len ch\u1EEF s\u1ED1, kh\xF4ng c\xF3\
    \ s\u1ED1 0 th\u1EEBa\n    string s(1, char('1' + g() % 9));\n    for (int i =\
    \ 1; i < len; i++) s += char('0' + g() % 10);\n    return canNeg && g() % 2 ?\
    \ \"-\" + s : s;\n}\n\n// S\u1ED1 c\xF3 d\u1EA1ng \u0111\u1EB7c bi\u1EC7t theo\
    \ limb: 10^k, 10^k - 1, limb \u0111\u1EA7u nh\u1ECF / l\u1EDBn, nhi\u1EC1u limb\
    \ b\u1EB1ng 0\nstring specialNum(int D, mt19937 &g) {\n    int k = 1 + g() % (6\
    \ * D);\n    string s;\n    switch (g() % 5) {\n        case 0: s = \"1\" + string(k,\
    \ '0'); break;\n        case 1: s = string(k, '9'); break;\n        case 2: s\
    \ = \"1\" + string(D * (1 + g() % 5), '0') + rndNum(D, g, false); break;\n   \
    \     case 3: s = string(D, '9') + string(D * (1 + g() % 5), '0'); break;\n  \
    \      default: s = rndNum(k, g, false);\n    }\n    s.erase(0, min(s.find_first_not_of('0'),\
    \ s.size() - 1));\n    return g() % 2 ? withSign(true, s) : s;\n}\n\n// q, r l\xE0\
    \ k\u1EBFt qu\u1EA3 chia a cho b (ch\u1EB7t v\u1EC1 0, gi\u1ED1ng C++) <=> a =\
    \ q*b + r, |r| < |b|, r = 0 ho\u1EB7c r c\xF9ng d\u1EA5u a\nbool isDivMod(const\
    \ string &a, const string &b, const string &q, const string &r) {\n    if (refAdd(refMul(q,\
    \ b), r) != a) return false;\n    if (cmpAbs(splitSign(r).se, splitSign(b).se)\
    \ >= 0) return false;\n    return r == \"0\" || splitSign(r).fi == splitSign(a).fi;\n\
    }\n\nint refCmp(const string &x, const string &y) {          // so s\xE1nh 2 s\u1ED1\
    \ c\xF3 d\u1EA5u\n    auto [nx, a] = splitSign(x);\n    auto [ny, b] = splitSign(y);\n\
    \    if (nx != ny) return nx ? -1 : 1;\n    int c = cmpAbs(a, b);\n    return\
    \ nx ? -c : c;\n}\n\nll rndLL(mt19937 &g) {                                  //\
    \ int64 ng\u1EABu nhi\xEAn \u0111\u1EE7 m\u1ECDi \u0111\u1ED9 l\u1EDBn, th\u1EC9\
    nh tho\u1EA3ng l\xE0 LLONG_MIN / LLONG_MAX\n    if (g() % 20 == 0) return g()\
    \ % 2 ? LLONG_MIN : LLONG_MAX;\n    return (ll)(((uint64_t)g() << 32) | g()) >>\
    \ (g() % 63);\n}\n\ntemplate <int D>\nvoid checkAll(mt19937 &g, int iters, int\
    \ maxLimbs) {\n    using B = BigInt<D>;\n    const int BASE = B::BASE;\n    const\
    \ ll SAFE = LLONG_MAX / BASE;       // |t| > SAFE th\xEC rem * BASE tr\xE0n int64\
    \ (l\u1ED7i c\u0169 c\u1EE7a /= v\xE0 %= v\u1EDBi int64)\n\n    // ----------\
    \ 1. Hai s\u1ED1 BigInt ng\u1EABu nhi\xEAn, \u0111\u1ED9 d\xE0i quanh ng\u01B0\
    \u1EE1ng karatsuba (32 limb) ----------\n    vector<int> limbs = {1, 2, 5, 31,\
    \ 32, 33, 64, 65, maxLimbs};\n    for (int it = 0; it < iters; it++) {\n     \
    \   int la = limbs[g() % limbs.size()] * D - (int)(g() % D), lb = limbs[g() %\
    \ limbs.size()] * D - (int)(g() % D);\n        string x = g() % 4 ? rndNum(la,\
    \ g) : specialNum(D, g);\n        string y = g() % 4 ? rndNum(lb, g) : specialNum(D,\
    \ g);\n        B a(x), b(y);\n        assert((a + b).toString() == refAdd(x, y));\n\
    \        assert((a - b).toString() == refSub(x, y));\n        assert((a * b).toString()\
    \ == refMul(x, y));\n        assert(isDivMod(x, y, (a / b).toString(), (a % b).toString()));\n\
    \        assert(isDivMod(y, x, (b / a).toString(), (b % a).toString()));\n   \
    \ }\n\n    // ---------- 2. D\u1EF1ng s\u1EB5n a = q*b + r r\u1ED3i ki\u1EC3m\
    \ tra a / b == q, a % b == r ----------\n    // b c\xF3 limb \u0111\u1EA7u nh\u1ECF\
    \ (1) / l\u1EDBn (BASE - 1) \u0111\u1EC3 th\u1EED b\u01B0\u1EDBc chu\u1EA9n ho\xE1\
    \ norm, r = |b| - 1 l\xE0 d\u01B0 l\u1EDBn nh\u1EA5t\n    for (int it = 0; it\
    \ < iters; it++) {\n        string b = g() % 2 ? specialNum(D, g) : rndNum(1 +\
    \ g() % (maxLimbs * D), g);\n        string q = g() % 5 ? rndNum(1 + g() % (maxLimbs\
    \ * D), g) : \"0\";\n        string bAbs = splitSign(b).se, rAbs;\n        switch\
    \ (g() % 4) {\n            case 0: rAbs = \"0\"; break;\n            case 1: rAbs\
    \ = subAbs(bAbs, \"1\"); break;\n            default: rAbs = rndNum(1 + g() %\
    \ bAbs.size(), g, false); if (cmpAbs(rAbs, bAbs) >= 0) rAbs = subAbs(bAbs, \"\
    1\");\n        }\n        string qb = refMul(q, b);\n        bool neg = qb !=\
    \ \"0\" ? splitSign(qb).fi : g() % 2;\n        string r = withSign(neg, rAbs),\
    \ a = refAdd(qb, r);\n        assert((B(a) / B(b)).toString() == q);\n       \
    \ assert((B(a) % B(b)).toString() == r);\n    }\n\n    // ---------- 3. BigInt\
    \ v\u1EDBi int64 ----------\n    for (int it = 0; it < iters; it++) {\n      \
    \  string x = g() % 4 ? rndNum(1 + g() % (maxLimbs * D), g) : specialNum(D, g);\n\
    \        ll t = rndLL(g);\n        string ts = to_string(t);\n        B a(x);\n\
    \        assert((a + t).toString() == refAdd(x, ts) && (t + a).toString() == refAdd(ts,\
    \ x));\n        assert((a - t).toString() == refSub(x, ts) && (t - a).toString()\
    \ == refSub(ts, x));\n        assert((a * t).toString() == refMul(x, ts) && (t\
    \ * a).toString() == refMul(ts, x));\n        ll d = t != 0 ? t : 1 + g() % 9;\
    \               // m\u1ECDi int64 kh\xE1c 0, k\u1EC3 c\u1EA3 |d| > SAFE v\xE0\
    \ LLONG_MIN\n        assert(isDivMod(x, to_string(d), (a / d).toString(), (a %\
    \ d).toString()));\n        assert((a / d).toString() == (a / B(d)).toString()\
    \ && (a % d).toString() == (a % B(d)).toString());\n        B c = a; c /= d; assert(c\
    \ == a / d);\n        c = a; c %= d; assert(c == a % d);\n    }\n    for (ll d\
    \ : {1LL, -1LL, 2LL, -2LL, (ll)BASE - 1, (ll)BASE, (ll)BASE + 1, -(ll)BASE, SAFE,\
    \ -SAFE,\n                 SAFE + 1, -(SAFE + 1), LLONG_MAX, LLONG_MIN + 1, LLONG_MIN})\
    \ {\n        string x = rndNum(maxLimbs * D, g);\n        B a(x);\n        assert(isDivMod(x,\
    \ to_string(d), (a / d).toString(), (a % d).toString()));\n    }\n\n    // ----------\
    \ 4. To\xE1n t\u1EED g\xE1n d\xF9ng ch\xEDnh n\xF3: a += a, a -= a, ... ----------\n\
    \    for (int it = 0; it < 20; it++) {\n        string x = rndNum(1 + g() % (maxLimbs\
    \ * D), g);\n        B a(x);\n        a += a; assert(a.toString() == refAdd(x,\
    \ x));\n        a = B(x); a -= a; assert(a.toString() == \"0\" && a.sign == 1);\n\
    \        a = B(x); a *= a; assert(a.toString() == refMul(x, x));\n        a =\
    \ B(x); a /= a; assert(a.toString() == \"1\");\n        a = B(x); a %= a; assert(a.toString()\
    \ == \"0\" && a.sign == 1);\n    }\n\n    // ---------- 5. \u0110\u1ED3ng nh\u1EA5\
    t th\u1EE9c v\u1EDBi s\u1ED1 r\u1EA5t l\u1EDBn (karatsuba \u0111\u1EC7 quy nhi\u1EC1\
    u t\u1EA7ng) ----------\n    for (int it = 0; it < 2; it++) {\n        B a(rndNum(10\
    \ * maxLimbs * D, g)), b(rndNum(8 * maxLimbs * D, g)), c(rndNum(3 * maxLimbs *\
    \ D, g));\n        assert((a + b) * (a - b) == a * a - b * b);\n        assert((a\
    \ * b) * c == a * (b * c));\n        assert(a * (b + c) == a * b + a * c);\n \
    \       assert((a * b) / b == a && (a * b) % b == 0);\n        B n = a * b + c,\
    \ q = n / b, r = n % b;          // ch\u1EB7t v\u1EC1 0: r = 0 ho\u1EB7c r c\xF9\
    ng d\u1EA5u n\n        assert(q * b + r == n && r.abs() < b.abs() && (r == 0 ||\
    \ r.sign == n.sign));\n    }\n\n    // ---------- 6. ++ / -- qua ranh gi\u1EDB\
    i limb: BASE - 1 -> BASE, -BASE -> -(BASE - 1), 0 <-> +-1 ----------\n    string\
    \ Bs = to_string(BASE), B2 = refMul(Bs, Bs);\n    vector<string> edges = {\"0\"\
    , \"1\", \"-1\", to_string(BASE - 1), Bs, \"-\" + to_string(BASE - 1), \"-\" +\
    \ Bs,\n                            refSub(B2, \"1\"), B2, \"-\" + B2, refAdd(\"\
    -\" + B2, \"1\")};\n    for (const string &x : edges) {\n        string up = refAdd(x,\
    \ \"1\"), down = refSub(x, \"1\");\n        B a(x);\n        B b = a; assert((++b).toString()\
    \ == up && b.toString() == up);\n        B c = a; assert((c++).toString() == x\
    \ && c.toString() == up);\n        B d = a; assert((--d).toString() == down &&\
    \ d.toString() == down);\n        B e = a; assert((e--).toString() == x && e.toString()\
    \ == down);\n        assert((-a).toString() == refNeg(x) && (+a).toString() ==\
    \ x);\n    }\n\n    // ---------- 7. So s\xE1nh BigInt v\u1EDBi s\u1ED1 nguy\xEA\
    n: \u0111\u1EE7 6 ph\xE9p < <= > >= == != ----------\n    for (int it = 0; it\
    \ < 3 * iters; it++) {\n        ll t = g() % 5 ? rndLL(g) : 0;\n        string\
    \ x;\n        switch (g() % 4) {\n            case 0: x = to_string(t); break;\
    \                                // b\u1EB1ng nhau\n            case 1: x = to_string(rndLL(g));\
    \ break;                         // c\xF9ng c\u1EE1 long long\n            case\
    \ 2: x = refAdd(to_string(t), g() % 2 ? \"1\" : \"-1\"); break;  // l\u1EC7ch\
    \ 1\n            default: x = rndNum(1 + g() % (maxLimbs * D), g);           \
    \    // l\u1EDBn h\u01A1n long long\n        }\n        int c = refCmp(x, to_string(t));\n\
    \        B a(x);\n        assert((a < t) == (c < 0) && (a <= t) == (c <= 0) &&\
    \ (a > t) == (c > 0));\n        assert((a >= t) == (c >= 0) && (a == t) == (c\
    \ == 0) && (a != t) == (c != 0));\n    }\n\n    // ---------- 8. G\xE1n l\u1EA1\
    i cho bi\u1EBFn \u0111ang c\xF3 gi\xE1 tr\u1ECB, \u0111\u1ECDc x\xE2u r\u1ED7\
    ng ----------\n    {\n        B a(rndNum(maxLimbs * D, g));\n        a = int64_t(5);\n\
    \        assert(a.toString() == \"5\" && a.size() == 1 && a.sign == 1);\n    \
    \    a = int64_t(-123456789012345LL);\n        assert(a.toString() == \"-123456789012345\"\
    \ && a.sign == -1);\n        a = int64_t(0);\n        assert(a.isZero() && a.sign\
    \ == 1);\n        a = int64_t(LLONG_MIN);\n        assert(a.toString() == \"-9223372036854775808\"\
    \ && a.sign == -1);\n        a = B(\"-\" + string(5 * D, '9'));\n        a = int64_t(1);\n\
    \        assert(a.toString() == \"1\" && a.sign == 1);\n        string s = rndNum(maxLimbs\
    \ * D, g);\n        a = s;\n        assert(a.toString() == s);\n        a = \"\
    -000\";\n        assert(a.isZero() && a.sign == 1);\n        a = \"-000123\";\n\
    \        assert(a.toString() == \"-123\");\n        assert(B(\"\").isZero() &&\
    \ B(\"\").sign == 1 && B(\"-\").isZero() && B(\"-\").sign == 1);\n        istringstream\
    \ is(\"0 -0 00012 -00012\");\n        B p, q, r, t;\n        is >> p >> q >> r\
    \ >> t;\n        assert(p.toString() == \"0\" && q.toString() == \"0\" && r.toString()\
    \ == \"12\" && t.toString() == \"-12\");\n    }\n}\n\nvoid solve() {\n    mt19937\
    \ g(20261211);\n\n    // B\u1ED9 \u0111\u1ED1i chi\u1EBFu \u0111\xFAng v\u1EDB\
    i __int128\n    for (int it = 0; it < 2000; it++) {\n        ll a = (ll)(((uint64_t)g()\
    \ << 32) | g()) >> (g() % 63), b = (ll)(((uint64_t)g() << 32) | g()) >> (g() %\
    \ 63);\n        auto str = [](__int128 v) {\n            if (v == 0) return string(\"\
    0\");\n            bool neg = v < 0;\n            string s;\n            for (;\
    \ v; v /= 10) s += char('0' + int(neg ? -(v % 10) : v % 10));\n            if\
    \ (neg) s += '-';\n            reverse(all(s));\n            return s;\n     \
    \   };\n        assert(refAdd(str(a), str(b)) == str((__int128)a + b));\n    \
    \    assert(refSub(str(a), str(b)) == str((__int128)a - b));\n        assert(refMul(str(a),\
    \ str(b)) == str((__int128)a * b));\n        if (b != 0 && !(a == LLONG_MIN &&\
    \ b == -1)) assert(isDivMod(str(a), str(b), str(a / b), str(a % b)));\n    }\n\
    \n    checkAll<9>(g, 150, 40);\n    checkAll<4>(g, 150, 60);\n    checkAll<1>(g,\
    \ 100, 70);\n\n    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../template.h\"\n#include \"../BigInt_full.h\"\n\n// Ki\u1EC3m tra + - * /\
    \ %, ph\xE9p t\xEDnh v\u1EDBi int64, ++ / --, so s\xE1nh v\u1EDBi s\u1ED1 nguy\xEA\
    n, ph\xE9p g\xE1n c\u1EE7a BigInt_full.h\n// b\u1EB1ng s\u1ED1 h\u1ECDc tr\xEA\
    n x\xE2u (\u0111\u1ED9c l\u1EADp v\u1EDBi BigInt), cho D = 9, 4, 1\n// (Unit_test_math.test.cpp\
    \ ki\u1EC3m tra c\xE1c h\xE0m to\xE1n: pow, sqrt, gcd, ...)\n\n// ---------- S\u1ED1\
    \ h\u1ECDc tr\xEAn x\xE2u th\u1EADp ph\xE2n, \u0111\u1ED9c l\u1EADp v\u1EDBi BigInt,\
    \ d\xF9ng \u0111\u1EC3 \u0111\u1ED1i chi\u1EBFu ----------\n// X\xE2u c\xF3 d\u1EA1\
    ng \"123\", \"-45\", \"0\" (kh\xF4ng c\xF3 s\u1ED1 0 th\u1EEBa \u1EDF \u0111\u1EA7\
    u)\nint cmpAbs(const string &a, const string &b) {          // a, b kh\xF4ng d\u1EA5\
    u\n    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;\n    return\
    \ a < b ? -1 : (a > b ? 1 : 0);\n}\n\nstring addAbs(const string &a, const string\
    \ &b) {\n    string r;\n    int c = 0;\n    for (int i = (int)a.size() - 1, j\
    \ = (int)b.size() - 1; i >= 0 || j >= 0 || c; i--, j--) {\n        int s = c +\
    \ (i >= 0 ? a[i] - '0' : 0) + (j >= 0 ? b[j] - '0' : 0);\n        r += char('0'\
    \ + s % 10);\n        c = s / 10;\n    }\n    reverse(all(r));\n    return r;\n\
    }\n\nstring subAbs(const string &a, const string &b) {       // a >= b\n    string\
    \ r;\n    int c = 0;\n    for (int i = (int)a.size() - 1, j = (int)b.size() -\
    \ 1; i >= 0; i--, j--) {\n        int s = (a[i] - '0') - c - (j >= 0 ? b[j] -\
    \ '0' : 0);\n        c = s < 0;\n        r += char('0' + (s + 10) % 10);\n   \
    \ }\n    while (r.size() > 1 && r.back() == '0') r.pop_back();\n    reverse(all(r));\n\
    \    return r;\n}\n\nstring mulAbs(const string &a, const string &b) {\n    vector<ll>\
    \ c(a.size() + b.size(), 0);\n    for (int i = 0; i < (int)a.size(); i++)\n  \
    \      for (int j = 0; j < (int)b.size(); j++) c[i + j + 1] += (a[i] - '0') *\
    \ (b[j] - '0');\n    for (int k = (int)c.size() - 1; k > 0; k--) c[k - 1] += c[k]\
    \ / 10, c[k] %= 10;\n    string r;\n    for (ll x : c) if (!r.empty() || x) r\
    \ += char('0' + x);\n    return r.empty() ? \"0\" : r;\n}\n\npair<bool, string>\
    \ splitSign(const string &x) {\n    return x[0] == '-' ? make_pair(true, x.substr(1))\
    \ : make_pair(false, x);\n}\nstring withSign(bool neg, const string &m) { return\
    \ (neg && m != \"0\" ? \"-\" : \"\") + m; }\n\nstring refNeg(const string &x)\
    \ { return x == \"0\" ? x : (x[0] == '-' ? x.substr(1) : \"-\" + x); }\nstring\
    \ refAdd(const string &x, const string &y) {\n    auto [nx, a] = splitSign(x);\n\
    \    auto [ny, b] = splitSign(y);\n    if (nx == ny) return withSign(nx, addAbs(a,\
    \ b));\n    int c = cmpAbs(a, b);\n    if (c == 0) return \"0\";\n    return c\
    \ > 0 ? withSign(nx, subAbs(a, b)) : withSign(ny, subAbs(b, a));\n}\nstring refSub(const\
    \ string &x, const string &y) { return refAdd(x, refNeg(y)); }\nstring refMul(const\
    \ string &x, const string &y) {\n    auto [nx, a] = splitSign(x);\n    auto [ny,\
    \ b] = splitSign(y);\n    return withSign(nx != ny, mulAbs(a, b));\n}\n\nstring\
    \ rndNum(int len, mt19937 &g, bool canNeg = true) {   // len ch\u1EEF s\u1ED1\
    , kh\xF4ng c\xF3 s\u1ED1 0 th\u1EEBa\n    string s(1, char('1' + g() % 9));\n\
    \    for (int i = 1; i < len; i++) s += char('0' + g() % 10);\n    return canNeg\
    \ && g() % 2 ? \"-\" + s : s;\n}\n\n// S\u1ED1 c\xF3 d\u1EA1ng \u0111\u1EB7c bi\u1EC7\
    t theo limb: 10^k, 10^k - 1, limb \u0111\u1EA7u nh\u1ECF / l\u1EDBn, nhi\u1EC1\
    u limb b\u1EB1ng 0\nstring specialNum(int D, mt19937 &g) {\n    int k = 1 + g()\
    \ % (6 * D);\n    string s;\n    switch (g() % 5) {\n        case 0: s = \"1\"\
    \ + string(k, '0'); break;\n        case 1: s = string(k, '9'); break;\n     \
    \   case 2: s = \"1\" + string(D * (1 + g() % 5), '0') + rndNum(D, g, false);\
    \ break;\n        case 3: s = string(D, '9') + string(D * (1 + g() % 5), '0');\
    \ break;\n        default: s = rndNum(k, g, false);\n    }\n    s.erase(0, min(s.find_first_not_of('0'),\
    \ s.size() - 1));\n    return g() % 2 ? withSign(true, s) : s;\n}\n\n// q, r l\xE0\
    \ k\u1EBFt qu\u1EA3 chia a cho b (ch\u1EB7t v\u1EC1 0, gi\u1ED1ng C++) <=> a =\
    \ q*b + r, |r| < |b|, r = 0 ho\u1EB7c r c\xF9ng d\u1EA5u a\nbool isDivMod(const\
    \ string &a, const string &b, const string &q, const string &r) {\n    if (refAdd(refMul(q,\
    \ b), r) != a) return false;\n    if (cmpAbs(splitSign(r).se, splitSign(b).se)\
    \ >= 0) return false;\n    return r == \"0\" || splitSign(r).fi == splitSign(a).fi;\n\
    }\n\nint refCmp(const string &x, const string &y) {          // so s\xE1nh 2 s\u1ED1\
    \ c\xF3 d\u1EA5u\n    auto [nx, a] = splitSign(x);\n    auto [ny, b] = splitSign(y);\n\
    \    if (nx != ny) return nx ? -1 : 1;\n    int c = cmpAbs(a, b);\n    return\
    \ nx ? -c : c;\n}\n\nll rndLL(mt19937 &g) {                                  //\
    \ int64 ng\u1EABu nhi\xEAn \u0111\u1EE7 m\u1ECDi \u0111\u1ED9 l\u1EDBn, th\u1EC9\
    nh tho\u1EA3ng l\xE0 LLONG_MIN / LLONG_MAX\n    if (g() % 20 == 0) return g()\
    \ % 2 ? LLONG_MIN : LLONG_MAX;\n    return (ll)(((uint64_t)g() << 32) | g()) >>\
    \ (g() % 63);\n}\n\ntemplate <int D>\nvoid checkAll(mt19937 &g, int iters, int\
    \ maxLimbs) {\n    using B = BigInt<D>;\n    const int BASE = B::BASE;\n    const\
    \ ll SAFE = LLONG_MAX / BASE;       // |t| > SAFE th\xEC rem * BASE tr\xE0n int64\
    \ (l\u1ED7i c\u0169 c\u1EE7a /= v\xE0 %= v\u1EDBi int64)\n\n    // ----------\
    \ 1. Hai s\u1ED1 BigInt ng\u1EABu nhi\xEAn, \u0111\u1ED9 d\xE0i quanh ng\u01B0\
    \u1EE1ng karatsuba (32 limb) ----------\n    vector<int> limbs = {1, 2, 5, 31,\
    \ 32, 33, 64, 65, maxLimbs};\n    for (int it = 0; it < iters; it++) {\n     \
    \   int la = limbs[g() % limbs.size()] * D - (int)(g() % D), lb = limbs[g() %\
    \ limbs.size()] * D - (int)(g() % D);\n        string x = g() % 4 ? rndNum(la,\
    \ g) : specialNum(D, g);\n        string y = g() % 4 ? rndNum(lb, g) : specialNum(D,\
    \ g);\n        B a(x), b(y);\n        assert((a + b).toString() == refAdd(x, y));\n\
    \        assert((a - b).toString() == refSub(x, y));\n        assert((a * b).toString()\
    \ == refMul(x, y));\n        assert(isDivMod(x, y, (a / b).toString(), (a % b).toString()));\n\
    \        assert(isDivMod(y, x, (b / a).toString(), (b % a).toString()));\n   \
    \ }\n\n    // ---------- 2. D\u1EF1ng s\u1EB5n a = q*b + r r\u1ED3i ki\u1EC3m\
    \ tra a / b == q, a % b == r ----------\n    // b c\xF3 limb \u0111\u1EA7u nh\u1ECF\
    \ (1) / l\u1EDBn (BASE - 1) \u0111\u1EC3 th\u1EED b\u01B0\u1EDBc chu\u1EA9n ho\xE1\
    \ norm, r = |b| - 1 l\xE0 d\u01B0 l\u1EDBn nh\u1EA5t\n    for (int it = 0; it\
    \ < iters; it++) {\n        string b = g() % 2 ? specialNum(D, g) : rndNum(1 +\
    \ g() % (maxLimbs * D), g);\n        string q = g() % 5 ? rndNum(1 + g() % (maxLimbs\
    \ * D), g) : \"0\";\n        string bAbs = splitSign(b).se, rAbs;\n        switch\
    \ (g() % 4) {\n            case 0: rAbs = \"0\"; break;\n            case 1: rAbs\
    \ = subAbs(bAbs, \"1\"); break;\n            default: rAbs = rndNum(1 + g() %\
    \ bAbs.size(), g, false); if (cmpAbs(rAbs, bAbs) >= 0) rAbs = subAbs(bAbs, \"\
    1\");\n        }\n        string qb = refMul(q, b);\n        bool neg = qb !=\
    \ \"0\" ? splitSign(qb).fi : g() % 2;\n        string r = withSign(neg, rAbs),\
    \ a = refAdd(qb, r);\n        assert((B(a) / B(b)).toString() == q);\n       \
    \ assert((B(a) % B(b)).toString() == r);\n    }\n\n    // ---------- 3. BigInt\
    \ v\u1EDBi int64 ----------\n    for (int it = 0; it < iters; it++) {\n      \
    \  string x = g() % 4 ? rndNum(1 + g() % (maxLimbs * D), g) : specialNum(D, g);\n\
    \        ll t = rndLL(g);\n        string ts = to_string(t);\n        B a(x);\n\
    \        assert((a + t).toString() == refAdd(x, ts) && (t + a).toString() == refAdd(ts,\
    \ x));\n        assert((a - t).toString() == refSub(x, ts) && (t - a).toString()\
    \ == refSub(ts, x));\n        assert((a * t).toString() == refMul(x, ts) && (t\
    \ * a).toString() == refMul(ts, x));\n        ll d = t != 0 ? t : 1 + g() % 9;\
    \               // m\u1ECDi int64 kh\xE1c 0, k\u1EC3 c\u1EA3 |d| > SAFE v\xE0\
    \ LLONG_MIN\n        assert(isDivMod(x, to_string(d), (a / d).toString(), (a %\
    \ d).toString()));\n        assert((a / d).toString() == (a / B(d)).toString()\
    \ && (a % d).toString() == (a % B(d)).toString());\n        B c = a; c /= d; assert(c\
    \ == a / d);\n        c = a; c %= d; assert(c == a % d);\n    }\n    for (ll d\
    \ : {1LL, -1LL, 2LL, -2LL, (ll)BASE - 1, (ll)BASE, (ll)BASE + 1, -(ll)BASE, SAFE,\
    \ -SAFE,\n                 SAFE + 1, -(SAFE + 1), LLONG_MAX, LLONG_MIN + 1, LLONG_MIN})\
    \ {\n        string x = rndNum(maxLimbs * D, g);\n        B a(x);\n        assert(isDivMod(x,\
    \ to_string(d), (a / d).toString(), (a % d).toString()));\n    }\n\n    // ----------\
    \ 4. To\xE1n t\u1EED g\xE1n d\xF9ng ch\xEDnh n\xF3: a += a, a -= a, ... ----------\n\
    \    for (int it = 0; it < 20; it++) {\n        string x = rndNum(1 + g() % (maxLimbs\
    \ * D), g);\n        B a(x);\n        a += a; assert(a.toString() == refAdd(x,\
    \ x));\n        a = B(x); a -= a; assert(a.toString() == \"0\" && a.sign == 1);\n\
    \        a = B(x); a *= a; assert(a.toString() == refMul(x, x));\n        a =\
    \ B(x); a /= a; assert(a.toString() == \"1\");\n        a = B(x); a %= a; assert(a.toString()\
    \ == \"0\" && a.sign == 1);\n    }\n\n    // ---------- 5. \u0110\u1ED3ng nh\u1EA5\
    t th\u1EE9c v\u1EDBi s\u1ED1 r\u1EA5t l\u1EDBn (karatsuba \u0111\u1EC7 quy nhi\u1EC1\
    u t\u1EA7ng) ----------\n    for (int it = 0; it < 2; it++) {\n        B a(rndNum(10\
    \ * maxLimbs * D, g)), b(rndNum(8 * maxLimbs * D, g)), c(rndNum(3 * maxLimbs *\
    \ D, g));\n        assert((a + b) * (a - b) == a * a - b * b);\n        assert((a\
    \ * b) * c == a * (b * c));\n        assert(a * (b + c) == a * b + a * c);\n \
    \       assert((a * b) / b == a && (a * b) % b == 0);\n        B n = a * b + c,\
    \ q = n / b, r = n % b;          // ch\u1EB7t v\u1EC1 0: r = 0 ho\u1EB7c r c\xF9\
    ng d\u1EA5u n\n        assert(q * b + r == n && r.abs() < b.abs() && (r == 0 ||\
    \ r.sign == n.sign));\n    }\n\n    // ---------- 6. ++ / -- qua ranh gi\u1EDB\
    i limb: BASE - 1 -> BASE, -BASE -> -(BASE - 1), 0 <-> +-1 ----------\n    string\
    \ Bs = to_string(BASE), B2 = refMul(Bs, Bs);\n    vector<string> edges = {\"0\"\
    , \"1\", \"-1\", to_string(BASE - 1), Bs, \"-\" + to_string(BASE - 1), \"-\" +\
    \ Bs,\n                            refSub(B2, \"1\"), B2, \"-\" + B2, refAdd(\"\
    -\" + B2, \"1\")};\n    for (const string &x : edges) {\n        string up = refAdd(x,\
    \ \"1\"), down = refSub(x, \"1\");\n        B a(x);\n        B b = a; assert((++b).toString()\
    \ == up && b.toString() == up);\n        B c = a; assert((c++).toString() == x\
    \ && c.toString() == up);\n        B d = a; assert((--d).toString() == down &&\
    \ d.toString() == down);\n        B e = a; assert((e--).toString() == x && e.toString()\
    \ == down);\n        assert((-a).toString() == refNeg(x) && (+a).toString() ==\
    \ x);\n    }\n\n    // ---------- 7. So s\xE1nh BigInt v\u1EDBi s\u1ED1 nguy\xEA\
    n: \u0111\u1EE7 6 ph\xE9p < <= > >= == != ----------\n    for (int it = 0; it\
    \ < 3 * iters; it++) {\n        ll t = g() % 5 ? rndLL(g) : 0;\n        string\
    \ x;\n        switch (g() % 4) {\n            case 0: x = to_string(t); break;\
    \                                // b\u1EB1ng nhau\n            case 1: x = to_string(rndLL(g));\
    \ break;                         // c\xF9ng c\u1EE1 long long\n            case\
    \ 2: x = refAdd(to_string(t), g() % 2 ? \"1\" : \"-1\"); break;  // l\u1EC7ch\
    \ 1\n            default: x = rndNum(1 + g() % (maxLimbs * D), g);           \
    \    // l\u1EDBn h\u01A1n long long\n        }\n        int c = refCmp(x, to_string(t));\n\
    \        B a(x);\n        assert((a < t) == (c < 0) && (a <= t) == (c <= 0) &&\
    \ (a > t) == (c > 0));\n        assert((a >= t) == (c >= 0) && (a == t) == (c\
    \ == 0) && (a != t) == (c != 0));\n    }\n\n    // ---------- 8. G\xE1n l\u1EA1\
    i cho bi\u1EBFn \u0111ang c\xF3 gi\xE1 tr\u1ECB, \u0111\u1ECDc x\xE2u r\u1ED7\
    ng ----------\n    {\n        B a(rndNum(maxLimbs * D, g));\n        a = int64_t(5);\n\
    \        assert(a.toString() == \"5\" && a.size() == 1 && a.sign == 1);\n    \
    \    a = int64_t(-123456789012345LL);\n        assert(a.toString() == \"-123456789012345\"\
    \ && a.sign == -1);\n        a = int64_t(0);\n        assert(a.isZero() && a.sign\
    \ == 1);\n        a = int64_t(LLONG_MIN);\n        assert(a.toString() == \"-9223372036854775808\"\
    \ && a.sign == -1);\n        a = B(\"-\" + string(5 * D, '9'));\n        a = int64_t(1);\n\
    \        assert(a.toString() == \"1\" && a.sign == 1);\n        string s = rndNum(maxLimbs\
    \ * D, g);\n        a = s;\n        assert(a.toString() == s);\n        a = \"\
    -000\";\n        assert(a.isZero() && a.sign == 1);\n        a = \"-000123\";\n\
    \        assert(a.toString() == \"-123\");\n        assert(B(\"\").isZero() &&\
    \ B(\"\").sign == 1 && B(\"-\").isZero() && B(\"-\").sign == 1);\n        istringstream\
    \ is(\"0 -0 00012 -00012\");\n        B p, q, r, t;\n        is >> p >> q >> r\
    \ >> t;\n        assert(p.toString() == \"0\" && q.toString() == \"0\" && r.toString()\
    \ == \"12\" && t.toString() == \"-12\");\n    }\n}\n\nvoid solve() {\n    mt19937\
    \ g(20261211);\n\n    // B\u1ED9 \u0111\u1ED1i chi\u1EBFu \u0111\xFAng v\u1EDB\
    i __int128\n    for (int it = 0; it < 2000; it++) {\n        ll a = (ll)(((uint64_t)g()\
    \ << 32) | g()) >> (g() % 63), b = (ll)(((uint64_t)g() << 32) | g()) >> (g() %\
    \ 63);\n        auto str = [](__int128 v) {\n            if (v == 0) return string(\"\
    0\");\n            bool neg = v < 0;\n            string s;\n            for (;\
    \ v; v /= 10) s += char('0' + int(neg ? -(v % 10) : v % 10));\n            if\
    \ (neg) s += '-';\n            reverse(all(s));\n            return s;\n     \
    \   };\n        assert(refAdd(str(a), str(b)) == str((__int128)a + b));\n    \
    \    assert(refSub(str(a), str(b)) == str((__int128)a - b));\n        assert(refMul(str(a),\
    \ str(b)) == str((__int128)a * b));\n        if (b != 0 && !(a == LLONG_MIN &&\
    \ b == -1)) assert(isDivMod(str(a), str(b), str(a / b), str(a % b)));\n    }\n\
    \n    checkAll<9>(g, 150, 40);\n    checkAll<4>(g, 150, 60);\n    checkAll<1>(g,\
    \ 100, 70);\n\n    ll a, b; cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - template.h
  - Big_Integer/BigInt_full.h
  - NumberTheory/Math/EulerPhi.h
  isVerificationFile: true
  path: Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
  requiredBy: []
  timestamp: '2026-12-12 01:24:24+07:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
layout: document
redirect_from:
- /verify/Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
- /verify/Big_Integer/Yosupo/Unit_test_full_arith.test.cpp.html
title: Big_Integer/Yosupo/Unit_test_full_arith.test.cpp
---
