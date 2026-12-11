# Từ Lyndon, FKM, phân tích Lyndon (Duval)

Reference:
- https://cp-algorithms.com/string/lyndon_factorization.html
- https://en.wikipedia.org/wiki/Lyndon_word

Code: [String/Lyndon.h](../../String/Lyndon.h), test: Library Checker `lyndon_factorization`, unit test `String/Yosupo/Unit_test_lyndon.test.cpp`

Quy ước: xâu đánh số từ 0, s[i..j) là đoạn từ i đến j − 1, |s| là độ dài, ký tự viết `0 1 2` hay `a b c` như nhau

| Phần | Nội dung |
|---|---|
| 1 | Khái niệm: so sánh từ điển, phép xoay, vòng cổ, từ Lyndon, tiền-vòng-cổ, định lý thêm 1 ký tự, phân tích Lyndon |
| 2 | `fkm`: duyệt mọi tiền-vòng-cổ |
| 3 | `lyndon_words`, `necklaces` |
| 4 | `lyndon_factorization` (Duval) |
| 5 | `min_rotation` |
| 6 | Liên hệ giữa các hàm |
| 7 | Bài tập |

## 1. Khái niệm

### 1.1 So sánh theo thứ tự từ điển

- So từng ký tự từ trái sang, vị trí khác nhau đầu tiên quyết định
- Nếu xâu này là **tiền tố** của xâu kia thì **xâu ngắn hơn nhỏ hơn**

| So sánh | Lý do |
|---|---|
| `abc` < `abd` | khác ở vị trí 2: c < d |
| `ab` < `abc` | `ab` là tiền tố của `abc` |
| `aab` < `ab` | khác ở vị trí 1: a < b (độ dài không quan trọng) |
| `b` > `abc` | khác ngay vị trí 0 |
| `a` < `aba` | `a` là tiền tố (quy tắc này quyết định nhiều thứ bên dưới) |

- Trong C++, `<` của `string` và `vector<int>` so sánh đúng theo quy tắc này

### 1.2 Phép xoay

- Phép xoay thứ r của s: `s[r..] + s[..r)` (cắt r ký tự đầu, chuyển ra cuối)
- VD s = `abc`: r = 0 → `abc`, r = 1 → `bca`, r = 2 → `cab`
- Hình dung n hạt trên **vòng tròn**, mỗi phép xoay là một cách chọn hạt bắt đầu đọc
- Lớp xoay của s: tập mọi phép xoay của s

### 1.3 Xâu lặp và xâu nguyên thủy

- Xâu lặp: ghép từ nhiều bản sao của một xâu ngắn hơn, VD `abab` = `ab`², `000` = `0`³
- Xâu nguyên thủy: không phải xâu lặp, VD `aab`, `0010`
- Xâu nguyên thủy độ dài n có đúng n phép xoay khác nhau, còn `abab` chỉ có 2 (`abab`, `baba`)

### 1.4 Vòng cổ (necklace)

- s là vòng cổ nếu **s ≤ mọi phép xoay của nó** (s nhỏ nhất trong lớp xoay)
- Mỗi lớp xoay có đúng 1 vòng cổ ⇒ dùng làm **đại diện** cho cả lớp
- VD k = 2, n = 4: 16 xâu, 6 lớp xoay, 6 vòng cổ

| Lớp xoay | Vòng cổ |
|---|---|
| {0000} | 0000 |
| {0001, 0010, 0100, 1000} | 0001 |
| {0011, 0110, 1100, 1001} | 0011 |
| {0101, 1010} | 0101 |
| {0111, 1110, 1101, 1011} | 0111 |
| {1111} | 1111 |

- `0110` không phải vòng cổ vì phép xoay `0011` nhỏ hơn
- Dùng khi đề coi các phép xoay là như nhau: tô màu hạt trên vòng tròn, bàn tròn, xâu vòng, ...

### 1.5 Từ Lyndon

- s là từ Lyndon nếu **s < mọi phép xoay khác** của nó (nhỏ hơn hẳn, không được bằng)
- ⇔ s là vòng cổ **và** là xâu nguyên thủy (xâu lặp có phép xoay khác bằng chính nó)

| Xâu | Lyndon? | Lý do |
|---|---|---|
| `0`, `1` | có | 1 ký tự không có phép xoay nào khác |
| `01`, `001`, `011`, `0011`, `0102` | có | |
| `00` | không | phép xoay `00` bằng chính nó |
| `0101` | không | là vòng cổ nhưng là xâu lặp `01`² |
| `010` | không | phép xoay `001` nhỏ hơn |
| `10` | không | phép xoay `01` nhỏ hơn |

- Định nghĩa tương đương (Duval dùng): s là từ Lyndon ⇔ **s nhỏ hơn mọi hậu tố thật sự** (khác rỗng) của nó
    + `aab`: hậu tố `ab`, `b` đều lớn hơn ⇒ Lyndon
    + `aba`: hậu tố `a` < `aba` (là tiền tố) ⇒ không
    + `abab`: hậu tố `ab` < `abab` ⇒ không
- Vì sao "nhỏ hơn mọi hậu tố" ⇒ "nhỏ hơn mọi phép xoay":
    + Viết s = x + v, phép xoay tương ứng là v + x
    + v > s nên v không thể là tiền tố của s (tiền tố thì nhỏ hơn s)
    + ⇒ v khác s tại một vị trí trong độ dài |v|, và lớn hơn ở đó ⇒ v + x > s
    + Chiều ngược lại cũng đúng (thừa nhận)
- Tính chất: u, v là từ Lyndon và u < v ⇒ u + v là từ Lyndon. VD `a` < `ab` ⇒ `aab`, `ab` < `b` ⇒ `abb`

### 1.6 Tiền-vòng-cổ (prenecklace)

- a là tiền-vòng-cổ nếu a là **tiền tố của một vòng cổ nào đó** (vòng cổ có thể dài hơn a)
- VD:
    + `010` không phải vòng cổ, nhưng là tiền tố của vòng cổ `0101` ⇒ là tiền-vòng-cổ
    + `0110` là tiền tố của vòng cổ `011011` ⇒ là tiền-vòng-cổ
- Phản VD:
    + `0100`: mọi xâu `0100…` đều có phép xoay bắt đầu ở `00…` nhỏ hơn ⇒ không bao giờ là tiền tố của vòng cổ
    + `10`: phép xoay bắt đầu từ `0` luôn nhỏ hơn
- Vì sao cần: tập tiền-vòng-cổ **đóng với tiền tố**, tập vòng cổ thì không (`0101` là vòng cổ, `010` thì không) ⇒ muốn dựng xâu từng ký tự và cắt nhánh sớm phải dùng tiền-vòng-cổ

#### Định lý cấu trúc

- Mọi tiền-vòng-cổ có dạng

```
a = w w … w u      w: từ Lyndon, |w| = p      u: tiền tố thật sự của w (có thể rỗng)
```

- **p = độ dài tiền tố Lyndon dài nhất của a**, cũng chính là chu kỳ nhỏ nhất của a
- Vì a là w lặp lại: `a[i] = a[i - p]` với mọi i ≥ p

| a | Phân tích | p |
|---|---|---|
| `0000` | `0`·`0`·`0`·`0` | 1 |
| `0001` | `0001` | 4 |
| `0010` | `001`·`0` | 3 |
| `0101` | `01`·`01` | 2 |
| `0110` | `011`·`0` | 3 |
| `aabaa` | `aab`·`aa` | 3 |

- Khi |a| = n:
    + a là vòng cổ ⇔ u rỗng ⇔ `n % p == 0` (a = w^(n/p)). Nếu u khác rỗng thì phép xoay bắt đầu từ u nhỏ hơn, VD `0010` = `001`·`0` có phép xoay `0001` nhỏ hơn
    + a là từ Lyndon ⇔ a = w ⇔ `p == n`
- Bao hàm: từ Lyndon ⊂ vòng cổ ⊂ tiền-vòng-cổ (k = 2, n = 4: 3 ⊂ 6 ⊂ 8 trong 16 xâu)

### 1.7 Định lý cốt lõi: thêm 1 ký tự

- Cả FKM lẫn Duval đều dựa trên định lý này
- Cho a là tiền-vòng-cổ, độ dài t, chu kỳ p. Thêm ký tự c, so với **ký tự mong đợi** b = a[t − p] (ký tự tiếp theo nếu cứ lặp w)

| Trường hợp | a + c | Chu kỳ mới |
|---|---|---|
| **c < b** | **không** còn là tiền-vòng-cổ | (cắt nhánh) |
| **c = b** | vẫn là tiền-vòng-cổ | p |
| **c > b** | là **từ Lyndon** | t + 1 |

- VD 1: a = `0`, p = 1, b = a[0] = 0: `00` (c = b, p = 1), `01` (c > b, Lyndon, p = 2)
- VD 2: a = `001`, p = 3, b = a[0] = 0: `0010` (c = b, p = 3), `0011` (c > b, Lyndon, p = 4)
- VD 3 (k = 3): a = `010` = `01`·`0`, p = 2, b = a[1] = 1

| Thêm | So với b | Kết quả |
|---|---|---|
| `0100` | 0 < 1 | loại |
| `0101` | 1 = 1 | p vẫn là 2 |
| `0102` | 2 > 1 | Lyndon, p = 4 |

- Trực giác:
    + c = b: chép tiếp w, hình dạng `w…w u` giữ nguyên
    + c < b: đặt x là vị trí bắt đầu bản sao cuối (phần u + c). Đoạn từ x giống tiền tố hết phần u, rồi c < b ⇒ đoạn từ x **nhỏ hơn** tiền tố cùng độ dài ⇒ dù viết thêm gì, phép xoay bắt đầu từ x vẫn nhỏ hơn. VD `0100`: x = 2, `00` < `01`
    + c > b: mọi hậu tố đều lớn hơn xâu (hậu tố bắt đầu ở đầu một bản sao w: giống tiền tố đến vị trí của c rồi lớn hơn; hậu tố bắt đầu giữa w: lớn hơn vì w là Lyndon) ⇒ theo 1.5, cả xâu là từ Lyndon

### 1.8 Phân tích Lyndon (định lý Chen–Fox–Lyndon)

- Mọi xâu s viết được **duy nhất** dưới dạng

```
s = w1 w2 … wm,    mỗi wi là từ Lyndon,    w1 >= w2 >= … >= wm
```

| s | Phân tích |
|---|---|
| `babaabaab` | `b` · `ab` · `aab` · `aab` |
| `banana` | `b` · `an` · `an` · `a` |
| `cba` | `c` · `b` · `a` |
| `zzza` | `z` · `z` · `z` · `a` |
| `abcab` | `abc` · `ab` |
| `abcabd` | `abcabd` (bản thân là Lyndon) |

- Vì sao phải ≥: nếu wi < wi+1 thì wi + wi+1 cũng là Lyndon (1.5) ⇒ gộp được ⇒ chưa chặt. Điều kiện ≥ làm cách tách duy nhất
- w1 = tiền tố Lyndon dài nhất của s (cách trâu trong unit test: liên tục cắt tiền tố Lyndon dài nhất)

## 2. `fkm`

- Duyệt mọi tiền-vòng-cổ độ dài n trên ký tự 0..k−1 theo thứ tự từ điển tăng dần, mỗi xâu gọi `f(a, p)`
- Người gọi tự lọc bằng p: `p == n` là từ Lyndon, `n % p == 0` là vòng cổ
- Ý tưởng: dựng xâu từ trái sang, mỗi vị trí chỉ chọn c ≥ b (1.7) ⇒ nhánh hỏng bị cắt ngay
- Cách trâu (duyệt kⁿ xâu, so n phép xoay): O(n² · kⁿ), trong khi chỉ khoảng kⁿ/n xâu là vòng cổ

### 2.1 Code từng dòng

```cpp
template <class F>
void fkm(int k, int n, F f) {
```

- `F` là kiểu của lambda truyền vào. Dùng template thay vì `std::function` để trình biên dịch nhúng thẳng thân lambda (f bị gọi hàng triệu lần)
- Gọi: `fkm(2, 4, [&](const vector<int>& a, int p) { ... });`

```cpp
    assert(k >= 1 && n >= 1);
```

- n = 0: mảng rỗng mà f vẫn bị gọi với p = 1 > n, vô nghĩa. k = 0: không có ký tự

```cpp
    vector<int> a(n, 0);
    const vector<int>& cur = a;
    int p = 1;
```

- Xâu đầu tiên `00…0`: nhỏ nhất và luôn là vòng cổ
- `cur`: tham chiếu chỉ đọc, f không sửa được `a` (a là trạng thái của thuật toán)
- `p = 1`: tiền tố Lyndon dài nhất của `00…0` là `0` (`00` không phải Lyndon), đúng a[i] = a[i − 1]

```cpp
    while (true) {
        f(cur, p);
```

- Báo xâu hiện tại, rồi tìm xâu kế tiếp

```cpp
        int i = n - 1;
        while (i >= 0 && a[i] == k - 1) i--;
        if (i < 0) break;
```

- **Bước 1**: tìm vị trí cuối cùng còn tăng được. Sau i toàn k − 1, không tăng được ⇒ muốn xâu lớn hơn mà đổi ít nhất thì tăng ở i
- `i >= 0` phải đứng trước để không đọc `a[-1]`
- `i < 0`: xâu toàn k − 1, là xâu cuối cùng

```cpp
        a[i]++, p = i + 1;
```

- **Bước 2**: sau khi tăng, `a[0..i]` là từ Lyndon ⇒ p = i + 1
- Vì sao là trường hợp c > b của 1.7: `a[0..i]` cũ là tiền tố của tiền-vòng-cổ nên hợp lệ ⇒ `a[i]` cũ ≥ b ⇒ `a[i]` mới > b

```cpp
        for (int j = i + 1; j < n; j++) a[j] = a[j - p];
    }
}
```

- **Bước 3**: mỗi vị trí j > i lấy ký tự nhỏ nhất còn hợp lệ là b = `a[j - p]` (trường hợp c = b, p không đổi)
- j ≥ i + 1 = p nên `j - p >= 0`. `a[j - p]` có thể là ô vừa điền trong chính vòng này, đó chính là "chép lặp lại w"
- Vì sao ra đúng tiền-vòng-cổ **kế tiếp** theo thứ tự từ điển:
    1. Không tăng được ở vị trí nào sau i ⇒ phải tăng ở i
    2. Tăng đúng 1 là mức nhỏ nhất, vẫn hợp lệ (bước 2)
    3. Phần sau là nhỏ nhất có thể

### 2.2 Chạy tay: k = 2, n = 4

| Bước | a | p | Loại | Chuyển sang xâu kế |
|---|---|---|---|---|
| 0 | `0000` | 1 | vòng cổ | i = 3 → `0001`, p = 4 |
| 1 | `0001` | 4 | **Lyndon** | i = 2 → `001`, p = 3, điền a[3] = a[0] → `0010` |
| 2 | `0010` | 3 | tiền-vòng-cổ | i = 3 → `0011`, p = 4 |
| 3 | `0011` | 4 | **Lyndon** | i = 1 → `01`, p = 2, điền → `0101` |
| 4 | `0101` | 2 | vòng cổ | i = 2 → `011`, p = 3, điền → `0110` |
| 5 | `0110` | 3 | tiền-vòng-cổ | i = 3 → `0111`, p = 4 |
| 6 | `0111` | 4 | **Lyndon** | i = 0 → `1`, p = 1, điền → `1111` |
| 7 | `1111` | 1 | vòng cổ | không còn i → dừng |

- `0100` không bao giờ xuất hiện: từ `010` (p = 2), ký tự sau phải ≥ a[1] = 1. 8 xâu còn lại trong 16 xâu không hề được đụng tới
- Dãy De Bruijn: với bước có `n % p == 0`, lấy `a[0..p)` rồi nối lại

```
0 | 0001 | 0011 | 01 | 0111 | 1   →   0000100110101111
```

### 2.3 Chạy tay: k = 3, n = 3

| Bước | a | p | Loại |
|---|---|---|---|
| 0 | 000 | 1 | vòng cổ |
| 1 | 001 | 3 | Lyndon |
| 2 | 002 | 3 | Lyndon |
| 3 | 010 | 2 | tiền-vòng-cổ |
| 4 | 011 | 3 | Lyndon |
| 5 | 012 | 3 | Lyndon |
| 6 | 020 | 2 | tiền-vòng-cổ |
| 7 | 021 | 3 | Lyndon |
| 8 | 022 | 3 | Lyndon |
| 9 | 111 | 1 | vòng cổ |
| 10 | 112 | 3 | Lyndon |
| 11 | 121 | 2 | tiền-vòng-cổ |
| 12 | 122 | 3 | Lyndon |
| 13 | 222 | 1 | vòng cổ |

- Bước 8 → 9: từ `022`, i = 0, tăng thành `1` (p = 1), điền thành `111`. Bỏ qua hết `100`…`110` vì xâu bắt đầu bằng 1 thì mọi ký tự sau phải ≥ 1
- Kết quả: 8 từ Lyndon, 11 vòng cổ

### 2.4 Độ phức tạp

- Mỗi bước tốn n − i (lùi tìm i và điền lại) = số tầng phải leo lên rồi xuống lại trên cây tiền-vòng-cổ (gốc là xâu rỗng, con là "thêm 1 ký tự hợp lệ", lá ở độ sâu n)
- Tổng ≈ số nút của cây. Tầng t có gần gấp k lần tầng t − 1 ⇒ tổng số nút chỉ khoảng k/(k−1) lần số lá
- ⇒ **O(1) trung bình mỗi xâu** (chưa tính f)

| k, n | Số tiền-vòng-cổ | Thời gian |
|---|---|---|
| 2, 26 | 5,39 triệu | 13 ms |
| 3, 16 | 4,18 triệu | 7 ms |

### 2.5 Lỗi hay gặp

- Sửa `a` trong f: bị chặn vì `a` truyền vào là `const`, muốn sửa thì chép ra biến riêng
- Quên lọc theo p: f nhận **mọi** tiền-vòng-cổ (gồm cả `0010`, `0110`), không chỉ vòng cổ
- Quên chi phí chép: chép `a` ra ngoài tốn O(n) mỗi xâu. n = 26: 5 triệu xâu × 26 số ≈ 520 MB ⇒ nên đếm / xử lý ngay trong f

## 3. `lyndon_words` và `necklaces`

```cpp
vector<vector<int>> lyndon_words(int k, int n) {
    vector<vector<int>> res;
    fkm(k, n, [&](const vector<int>& a, int p) {
        if (p == n) res.push_back(a);
    });
    return res;
}
```

- Lớp bọc mỏng quanh `fkm`, `[&]` bắt `res` và `n` theo tham chiếu
- `necklaces` giống hệt, điều kiện là `n % p == 0`
- Kết quả theo thứ tự từ điển tăng dần
- VD:
    + `lyndon_words(2, 6)` → 000001 000011 000101 000111 001011 001101 001111 010111 011111 (9 từ)
    + `necklaces(2, 6).size()` → 14

### Công thức đếm

- Từ Lyndon:
    + Mỗi xâu độ dài n = (từ Lyndon w độ dài d, d | n) lặp n/d lần rồi xoay, mỗi w sinh đúng d xâu khác nhau
    + ⇒ $`k^n = \sum_{d \mid n} d \cdot L(d)`$. VD k = 2, n = 4: 16 = 1·2 + 2·1 + 4·3 ⇒ L(4) = 3
    + Nghịch đảo Möbius: $`L(n) = \frac{1}{n} \sum_{d \mid n} \mu(d) k^{n/d}`$
- Vòng cổ (Burnside cho phép xoay): $`N(n) = \frac{1}{n} \sum_{d \mid n} \varphi(d) k^{n/d}`$
    + VD k = 2, n = 4: (φ(1)·16 + φ(2)·4 + φ(4)·2) / 4 = (16 + 4 + 4) / 4 = 6

| Cần | Dùng |
|---|---|
| Chỉ đếm, không ràng buộc | Công thức, chạy được cả n = 10⁹ |
| Đếm có ràng buộc, n nhỏ | `fkm` + lọc trong lambda, không lưu xâu |
| Cần danh sách để xử lý tiếp | `lyndon_words` / `necklaces` |

- VD đếm có ràng buộc: số vòng cổ n hạt, 3 màu, 2 hạt kề nhau khác màu (tính cả hạt đầu và cuối)

```cpp
ll cnt = 0;
fkm(3, n, [&](const vector<int>& a, int p) {
    if (n % p != 0) return;                                  // chỉ lấy vòng cổ
    for (int i = 0; i < n; i++) if (a[i] == a[(i + 1) % n]) return;
    cnt++;
});
```

- Điều kiện phải **không đổi khi xoay** xâu thì kiểm tra trên đại diện mới đúng cho cả lớp

## 4. `lyndon_factorization` (Duval)

- Cho s, tìm phân tích Lyndon (1.8) trong O(|s|)
- Trả về **vị trí cắt** `0 = a0 < a1 < … < am = |s|` (đúng format Library Checker)
- Lấy lại các từ:

```cpp
auto c = lyndon_factorization(s);
for (int q = 0; q + 1 < (int)c.size(); q++) cout << s.substr(c[q], c[q + 1] - c[q]) << ' ';
```

### 4.1 Ý tưởng: định lý 1.7 áp lên xâu cho sẵn

- Đọc từ trái sang, luôn giữ đoạn đang xét `s[i..j)` là **tiền-vòng-cổ**

```
s[i..j) = u u … u v      u: từ Lyndon,  v: tiền tố thật sự của u,  |u| = j - k
```

- `k` là vị trí **ký tự mong đợi** (b ở 1.7). So `s[j]` với `s[k]`:

| So sánh | Trường hợp ở 1.7 | Code |
|---|---|---|
| `s[k] == s[j]` | c = b: vẫn lặp u | `k++`, `j++` |
| `s[k] < s[j]` | c > b: cả `s[i..j]` thành từ Lyndon mới | `k = i`, `j++` |
| `s[k] > s[j]` | c < b: không kéo dài được | dừng, cắt |

- Khi dừng: cắt các bản sao u (mỗi bản là 1 từ của phân tích), đọc lại v từ đầu (v ghép với phần sau có thể thành từ khác)

### 4.2 Code từng dòng

```cpp
template <class T>
vector<int> lyndon_factorization(const T& s) {
```

- Template ⇒ nhận cả `string` lẫn `vector<int>` (chỉ cần `size()`, `[]`, `<`)

```cpp
    int n = s.size(), i = 0;
    vector<int> res = {0};
```

- `i`: vị trí bắt đầu phần chưa cắt. Vị trí cắt đầu tiên luôn là 0

```cpp
    while (i < n) {
        int j = i + 1, k = i;
```

- u ban đầu = `s[i]` (1 ký tự luôn là Lyndon, |u| = 1), `j` là ký tự sắp đọc, `k = j - |u| = i`

```cpp
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else k++;
            j++;
        }
```

- Bất biến |u| = j − k:
    + Bằng: k và j cùng tăng 1, hiệu không đổi
    + Nhỏ hơn: u mới = `s[i..j]`, độ dài j + 1 − i. Sau `k = i; j++` thì j − k đúng bằng độ dài đó, ký tự mong đợi tiếp theo là `s[i]`

```cpp
        while (i <= k) {
            i += j - k;
            res.push_back(i);
        }
    }
    return res;
}
```

- `i <= k` ⇔ `i + |u| <= j` ⇔ từ i còn chứa trọn 1 bản sao u ⇒ cắt, nhảy i qua bản sao đó
- Vòng dừng thì phần còn lại từ i đến j là v, vòng ngoài đọc lại v

### 4.3 Chạy tay

- `babaabaab`:

| Vòng ngoài | Các bước đọc | Đoạn s[i..j) | Cắt |
|---|---|---|---|
| i = 0 | j=1: 'b' > 'a', dừng | `b` | `b` → i = 1 |
| i = 1 | j=2: a < b, u = `ab`<br>j=3: a = a<br>j=4: s[2]='b' > s[4]='a', dừng | `aba` = `ab`·`a` | `ab` → i = 3, đọc lại v = `a` |
| i = 3 | j=4: a = a (`aa`)<br>j=5: a < b, u = `aab`<br>j=6, 7, 8: bằng<br>j=9 = n | `aabaab` = `aab`·`aab` | `aab`, `aab` → i = 9 |

- Kết quả `0 1 3 6 9`. Ở vòng i = 1, v = `a` bị đọc lại rồi thành đầu của `aab` (không đọc lại là cắt sai)

- `aabaabaa` (v dài hơn 1):

| Vòng ngoài | Đoạn đọc được | \|u\| | Cắt | Đọc lại v |
|---|---|---|---|---|
| i = 0 | `aabaabaa` = `aab`·`aab`·`aa` (hết xâu) | 3 | `aab`, `aab` | `aa` |
| i = 6 | `aa` = `a`·`a` | 1 | `a`, `a` | (rỗng) |

- Kết quả `0 3 6 7 8` = `aab | aab | a | a`

- `ababacaca` (|u| tăng dần):

```
j=1: a<b  → u = ab        (|u| = 2)
j=2..4: lặp ab
j=5: s[k]='b' < 'c' → u = ababac   (|u| = 6)
j=6: lặp
j=7: 'b' < 'c' → u = ababacac      (|u| = 8)
j=8: lặp, j = 9 hết xâu → cắt ababacac, đọc lại v = "a" → cắt a
```

- Kết quả `0 8 9`

### 4.4 Độ phức tạp

- Mỗi vòng ngoài đọc `j − i` ký tự, i tiến `t·|u|` (t ≥ 1 bản sao), phần đọc lại chỉ có |v| < |u| ≤ t·|u|
- ⇒ số ký tự đọc < 2 lần mức i tiến lên. i tiến tổng cộng n ⇒ **tổng < 2n bước**
- Xâu 5·10⁵ ký tự chạy dưới 5 ms

### 4.5 Thêm VD

- `banana` → `0 1 3 5 6` (b | an | an | a)
- `cba` → `0 1 2 3` (mỗi vòng dừng ngay vì ký tự sau nhỏ hơn)
- `aaa` → `0 1 2 3` (các từ bằng nhau vẫn hợp lệ vì điều kiện là ≥)
- Xâu rỗng → `{0}`

## 5. `min_rotation`

- Cho s, tìm r nhỏ nhất sao cho `s[r..] + s[..r)` nhỏ nhất (chính là vòng cổ đại diện của lớp xoay)
- Cách trâu thử mọi r: O(n²). Cách dưới: O(n)
- Dùng khi:
    + Kiểm tra t có phải phép xoay của s: so phép xoay nhỏ nhất hai bên
    + Gom nhóm xâu vòng: đưa về dạng chuẩn rồi dùng `set` / `map`
    + Bài xâu vòng, chuỗi hạt cần đại diện duy nhất cho mỗi lớp xoay

### 5.1 Ý tưởng

- Mọi phép xoay nằm trong s + s: phép xoay thứ r = `ss[r .. r+n)`. Chạy Duval trên ss:
    + Không bắt đầu giữa một từ Lyndon: hậu tố của từ Lyndon luôn lớn hơn chính từ đó (1.5)
    + Các từ không tăng ⇒ từ càng về sau càng nhỏ, nhưng phép xoay phải bắt đầu **trước n**
    + ⇒ r = **đầu của nhóm cuối cùng** (các từ bằng nhau liên tiếp) bắt đầu trước n. Lấy đầu nhóm để r nhỏ nhất
- Đây là trực giác. Chứng minh đầy đủ ở cp-algorithms. Unit test đã so với cách trâu trên 20 000 xâu

### 5.2 Code từng dòng

```cpp
template <class T>
int min_rotation(const T& t) {
    int n = t.size(), i = 0, r = 0;
    T s = t;
    s.insert(s.end(), t.begin(), t.end());
```

- Tạo s = t + t, viết chung cho `string` và `vector` (`vector` không có `+`)
- Phải chép ra `s` trước: `s.insert(s.end(), s.begin(), s.end())` (chèn chính s vào s) là **hành vi không xác định**, vì khi cấp phát lại bộ nhớ, iterator đang đọc bị vô hiệu

```cpp
    while (i < n) {
        r = i;
```

- Chỉ xét các nhóm bắt đầu trước n (không cần phân tích hết ss)
- `r = i`: ghi lại đầu nhóm hiện tại, nhóm cuối còn thỏa `i < n` là đáp án

```cpp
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
```

- Y hệt Duval, chỉ khác: đọc tới `2 * n`, không lưu vị trí cắt

### 5.3 Chạy tay

| s | ss | Các nhóm | Đáp án |
|---|---|---|---|
| `bca` | `bcabca` | r=0: `bc` → i = 2<br>r=2: `abc` → i = 5 ≥ 3, dừng | r = 2, `abc` |
| `baab` | `baabbaab` | r=0: `b` → i = 1<br>r=1: `aabb` → i = 5 ≥ 4, dừng | r = 1, `aabb` |
| `abab` | `abababab` | r=0: `ab` × 4 → i = 8 | r = 0, `abab` |
| `ababa` | `ababaababa` | r=0: `ab`, `ab` → i = 4<br>r=4: `aabab` → i = 9 | r = 4, `aabab` |

- `abab`: r = 2 cũng cho `abab`, code trả về 0 vì `r = i` được gán ở **đầu nhóm**
- `ababa`: nhóm `ab ab` bắt đầu trước n nhưng chưa phải nhóm cuối, nhóm `aabab` (bắt đầu ở 4 < 5) mới là đáp án
- `banana` → r = 5, `abanan`

## 6. Liên hệ giữa các hàm

- Cả file xoay quanh **một** định lý (1.7), áp vào 2 tình huống:

| | `fkm` | `lyndon_factorization` / `min_rotation` |
|---|---|---|
| Tình huống | **tự chọn** ký tự để dựng xâu | **đọc** ký tự của xâu cho sẵn |
| Trạng thái | `a[0..t)` là tiền-vòng-cổ, chu kỳ p | `s[i..j)` là tiền-vòng-cổ, chu kỳ \|u\| = j − k |
| Ký tự mong đợi | b = `a[t - p]` | b = `s[k]` |
| c = b | điền `a[j] = a[j - p]` | `k++` |
| c > b | `a[i]++`, p = i + 1 | `k = i` (u mới = cả đoạn) |
| c < b | không bao giờ chọn (cắt nhánh) | dừng, cắt các bản sao u |

- FKM né c < b bằng cách không bao giờ chọn. Duval gặp c < b thì cắt
- `min_rotation` = Duval trên s + s. `lyndon_words`, `necklaces` = FKM + lọc theo p

## 7. Bài tập

1. Phân loại (Lyndon / vòng cổ / tiền-vòng-cổ / không là gì): `0011`, `0110`, `1001`, `0102`, `0100`, `aabab`
2. a = `0110` (p = 3, k = 2): thêm ký tự nào thì còn là tiền-vòng-cổ, chu kỳ mới bao nhiêu?
3. Chạy tay `fkm(2, 5)`, đếm số từ Lyndon và vòng cổ, kiểm tra bằng công thức μ/φ
4. Chạy tay Duval trên `abcab` và `zzza`
5. Tìm `min_rotation("abcab")`
6. Vì sao `min_rotation` phải chép `t` ra `s` trước khi `insert`?

### Đáp án

1. Phân loại:
    + `0011`: Lyndon
    + `0110`: chỉ là tiền-vòng-cổ (= `011`·`0`)
    + `1001`: không là gì (phép xoay `0011` nhỏ hơn, bắt đầu bằng 1 mà sau có 0)
    + `0102`: Lyndon
    + `0100`: không là gì
    + `aabab`: Lyndon
2. b = a[4 − 3] = a[1] = 1: thêm `1` (c = b) được `01101`, p vẫn là 3. Thêm `0` (c < b) thì không còn là tiền-vòng-cổ
3. k = 2, n = 5:
    + Lyndon: (2⁵ − 2)/5 = 6 từ: 00001, 00011, 00101, 00111, 01011, 01111
    + Vòng cổ: (1·32 + 4·2)/5 = 8 = 6 từ Lyndon + 00000, 11111
4. `abcab` → `0 3 5` (abc | ab). `zzza` → `0 1 2 3 4` (z | z | z | a)
5. r = 3 → `ababc`
6. Chèn một đoạn của chính vector vào nó là hành vi không xác định: khi cấp phát lại bộ nhớ, iterator đang đọc bị vô hiệu
