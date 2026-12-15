#include "../../template.h"

typedef unsigned long long ull;


// for both negative + positive val
ll GCD(ll a, ll b) {
    a = llabs(a), b = llabs(b);
    return (!b ? a : GCD(b, a % b));
}
// Binary GCD (Stein's algorithm)
// ll GCD(ll a, ll b) {
//     if (!a || !b) return a | b;
//     int shift = __builtin_ctzll(a | b);
//     a >>= __builtin_ctzll(a);
//     do {
//         b >>= __builtin_ctzll(b);
//         if (a > b)
//             swap(a, b);
//         b -= a;
//     } while (b);
//     return a << shift;
// }
ll LCM(ll a, ll b) { return (!a || !b) ? 0 : llabs(a / GCD(a, b) * b); }

// Only positive
// ll GCD(ll a, ll b) { return (!b ? a : GCD(b, a % b)); }
// ll LCM(ll a, ll b) { return a / GCD(a, b) * b; }

// logb(a)
double log_base(ll a, ll b) { return log(a) / log(b); }


// Ver 1: Số âm có dấu
// use for 2 <= BASE <= 36
// Vd: (-1, 16) -> "-1", (-255, 16) -> "-FF", (-5, 2) -> "-101"
string decimal_to_base_signed(ll n, int BASE) {
    if (!n) return "0";
    bool neg = (n < 0);
    ull u = neg ? 0ull - (ull)n : (ull)n;   // tránh tràn số khi n = LLONG_MIN
    string num = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string res;
    while (u) {
        res.push_back(num[u % BASE]);
        u /= BASE;
    }
    if (neg) res.push_back('-');
    reverse(all(res));
    return res;
}

// Ver 2: Số âm bù 2 (two's complement)
// use for 2 <= BASE <= 36, 1 <= BITS <= 64
// Vd: (-1, 16) -> "FFFFFFFF", (-2, 16) -> "FFFFFFFE", (-1, 16, 64) -> "FFFFFFFFFFFFFFFF"
string decimal_to_base_twos(ll n, int BASE, int BITS = 32) {
    ull u = (ull)n;                              // bù 2 trên 64 bit
    if (BITS < 64) u &= (1ULL << BITS) - 1;      // giữ lại BITS bit thấp (cả số dương lẫn âm)
    if (!u) return "0";
    string num = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string res;
    while (u) {
        res.push_back(num[u % BASE]);
        u /= BASE;
    }
    reverse(all(res));
    return res;
}

// any BASE to decimal
// use ctype lib
ll convert_decimal(string s, int BASE) {
    auto val = [&](char c) { c = toupper(c); return (isdigit(c) ? c-'0' : c-'A'+10); };
    ll n = s.size(), p = 1, res = 0;
    for (int i = n-1; i >= 0; i--) {
        res += val(s[i]) * p;
        p = p * BASE;
    }
    return res;
}