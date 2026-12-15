#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../template.h"
#include "../Math/Divisors.h"
#include "../Math/Factorial.h"
#include "../Math/Misc.h"
#include "../Math/Sieve.h"

void solve() {
    const int N = 200000;

    // count_divisor vs sieve_count_divisors
    auto dv = sieve_count_divisors(N);
    for (int n = 1; n <= N; n++) assert(count_divisor(n) == dv[n]);

    // sum_of_divisor vs prefix sum of sieve_sum_divisors
    auto sd = sieve_sum_divisors(N);
    ll acc = 0;
    for (int n = 1; n <= N; n++) {
        acc = (acc + sd[n]) % MOD;
        if (n % 4096 == 0 || n == N) assert(sum_of_divisor(n) == acc);
    }

    // factmod vs brute force
    for (ll p : {2LL, 3LL, 97LL, 9973LL}) {
        ll r = 1;
        for (ll n = 1; n <= 5000; n++) {
            ll x = n;
            while (x % p == 0) x /= p;
            r = r * (x % p) % p;
            assert(factmod(n, p) == r);
        }
    }

    // GCD, LCM
    for (ll a = -60; a <= 60; a++) for (ll b = -60; b <= 60; b++) {
        ll g = GCD(a, b), l = LCM(a, b);
        if (a && b) {
            assert(llabs(a) % g == 0 && llabs(b) % g == 0);
            assert(l == llabs(a * b) / g);
        } else assert(l == 0);
    }

    // ---------- đổi cơ số ----------
    // tham chiếu độc lập: hệ 10 bằng to_string, hệ 8 / 16 bằng ostream (oct / hex)
    auto ref = [](ull x, int base) {
        ostringstream os;
        os << uppercase << (base == 16 ? hex : oct) << x;
        return os.str();
    };
    mt19937_64 g(16);
    vector<ll> vals = {0, 1, 7, 8, 15, 16, 255, 256, 1000000007, LLONG_MAX, LLONG_MIN, LLONG_MIN + 1};
    for (int i = 0; i < 2000; i++) vals.push_back((ll)g() >> (g() % 64));
    for (ll v : vals) {
        ull u = v < 0 ? 0ull - (ull)v : (ull)v;            // |v|, kể cả LLONG_MIN
        string sign = v < 0 ? "-" : "";
        // Ver 1: số âm có dấu
        assert(decimal_to_base_signed(v, 10) == to_string(v));
        assert(decimal_to_base_signed(v, 16) == sign + ref(u, 16));
        assert(decimal_to_base_signed(v, 8) == sign + ref(u, 8));
        // Ver 2: bù 2 trên 64 bit và 32 bit (mặc định)
        assert(decimal_to_base_twos(v, 16, 64) == ref((ull)v, 16));
        assert(decimal_to_base_twos(v, 8, 64) == ref((ull)v, 8));
        assert(decimal_to_base_twos(v, 16) == ref((ull)v & 0xFFFFFFFFull, 16));
    }
    // ví dụ trong comment
    assert(decimal_to_base_signed(-1, 16) == "-1" && decimal_to_base_signed(-255, 16) == "-FF");
    assert(decimal_to_base_signed(-5, 2) == "-101");
    assert(decimal_to_base_twos(-1, 16) == "FFFFFFFF" && decimal_to_base_twos(-2, 16) == "FFFFFFFE");
    assert(decimal_to_base_twos(-1, 16, 64) == "FFFFFFFFFFFFFFFF" && decimal_to_base_twos(-1, 2, 8) == "11111111");
    // đổi sang cơ số base rồi đổi lại (convert_decimal chỉ đọc số không dấu)
    for (int base = 2; base <= 36; base++) {
        for (ll v = 0; v <= 3000; v++) {
            assert(convert_decimal(decimal_to_base_signed(v, base), base) == v);
            assert(convert_decimal(decimal_to_base_twos(v, base), base) == v);
        }
        for (ll v = -3000; v < 0; v++) {
            assert(decimal_to_base_signed(v, base) == "-" + decimal_to_base_signed(-v, base));
            assert(convert_decimal(decimal_to_base_twos(v, base), base) == v + (1LL << 32));        // bù 2, 32 bit
            assert(convert_decimal(decimal_to_base_twos(v, base, 16), base) == v + (1LL << 16));    // bù 2, 16 bit
        }
    }

    ll a, b; cin >> a >> b;
    cout << a + b << '\n';
}