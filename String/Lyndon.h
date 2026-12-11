#include "../template.h"

// Lyndon word: là string < mọi phép xoay khác và phải là xâu nguyên thủy
// Vòng cổ (necklace): xâu nhỏ nhất (<=) trong các phép xoay của nó, vd "aab", "abab", "aaa"
//     mỗi lớp xâu xoay vòng được với nhau có đúng 1 vòng cổ làm đại diện
// Tiền-vòng-cổ (prenecklace): tiền tố của một vòng cổ, vd "aba" (tiền tố của "abab")

// FKM: duyệt mọi tiền-vòng-cổ a[0..n-1] trên k ký tự 0..k-1 theo thứ tự từ điển tăng dần,
// với mỗi xâu gọi f(a, p), p = độ dài tiền tố Lyndon dài nhất của a (a[i] = a[i - p] với mọi i >= p)
//     a là vòng cổ  <=>  n % p == 0
//     a là từ Lyndon <=> p == n
// Complexity: O(1) trung bình mỗi xâu (k >= 2), chưa tính thời gian của f
template <class F>
void fkm(int k, int n, F f) {
    assert(k >= 1 && n >= 1);
    vector<int> a(n, 0);
    const vector<int>& cur = a;         // f chỉ được đọc a
    int p = 1;
    while (true) {
        f(cur, p);
        int i = n - 1;                  // vị trí cuối cùng còn tăng được
        while (i >= 0 && a[i] == k - 1) i--;
        if (i < 0) break;
        a[i]++, p = i + 1;
        for (int j = i + 1; j < n; j++) a[j] = a[j - p];
    }
}

// Mọi từ Lyndon độ dài n, theo thứ tự từ điển
// Số lượng: (1/n) * sum_{d | n} mu(d) * k^(n/d), vd k = 2: 2, 1, 2, 3, 6, 9, 18, ... (n = 1, 2, ...)
vector<vector<int>> lyndon_words(int k, int n) {
    vector<vector<int>> res;
    fkm(k, n, [&](const vector<int>& a, int p) {
        if (p == n) res.push_back(a);
    });
    return res;
}

// Mọi vòng cổ độ dài n, theo thứ tự từ điển (= số cách tô n hạt trên vòng tròn bằng k màu, coi phép xoay là như nhau)
// Số lượng: (1/n) * sum_{d | n} phi(d) * k^(n/d), vd k = 2: 2, 3, 4, 6, 8, 14, 20, ... (n = 1, 2, ...)
vector<vector<int>> necklaces(int k, int n) {
    vector<vector<int>> res;
    fkm(k, n, [&](const vector<int>& a, int p) {
        if (n % p == 0) res.push_back(a);
    });
    return res;
}

// Phân tích Lyndon (Duval): s = w1 w2 ... wm, mỗi wi là từ Lyndon và w1 >= w2 >= ... >= wm (cách tách là duy nhất)
// Trả về vị trí cắt 0 = a0 < a1 < ... < am = |s|, wi = s[a(i-1), ai)
// vd "babaabaab" -> 0 1 3 6 9 (b | ab | aab | aab)
// T: string hoặc vector
// Complexity: O(|s|)
template <class T>
vector<int> lyndon_factorization(const T& s) {
    int n = s.size(), i = 0;
    vector<int> res = {0};
    while (i < n) {
        // s[i..j) = u^t v với u = s[i, i + j - k) là từ Lyndon, v là tiền tố thật sự của u
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;     // s[i..j] thành 1 từ Lyndon mới dài hơn
            else k++;                   // vẫn lặp lại u
            j++;
        }
        while (i <= k) {                // tách các bản sao của u
            i += j - k;
            res.push_back(i);
        }
    }
    return res;
}

// Phép xoay nhỏ nhất: trả về r nhỏ nhất sao cho s[r..] + s[..r) nhỏ nhất theo thứ tự từ điển
// Duval trên s + s: r = đầu nhóm cuối cùng (các từ Lyndon bằng nhau liên tiếp) bắt đầu trước |s|
// Complexity: O(|s|)
template <class T>
int min_rotation(const T& t) {
    int n = t.size(), i = 0, r = 0;
    T s = t;
    s.insert(s.end(), t.begin(), t.end());
    while (i < n) {
        r = i;
        int j = i + 1, k = i;
        while (j < 2 * n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else k++;
            j++;
        }
        while (i <= k) i += j - k;
    }
    return r;
}
