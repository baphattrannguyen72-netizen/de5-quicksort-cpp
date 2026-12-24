# BÁO CÁO ĐỀ TÀI 5: GIẢI THUẬT ĐỆ QUY VÀ PHÂN TÍCH QUICKSORT

> **Thông tin nhóm** *(điền trước khi xuất PDF/nộp)*:
> - **Số thứ tự nhóm:** `<STTNhom>`
> - **Thành viên 1:** `<Trần Nguyễn Bá Phát>` — `<2551012013>`
> - **Thành viên 2:** `<Đinh Quan Hiếu>` — `<2551012005>`
> - **Thành viên 3:** `<Đặng Xuân Hoàng>` — `<2551012006>`
> - **Mã commit nộp bài:** `<dán output của git rev-parse HEAD>`

---

## CHƯƠNG 1. GIỚI THIỆU BÀI TOÁN VÀ PHƯƠNG PHÁP

### 1.1. Mục tiêu đề tài
Đề tài tập trung nghiên cứu hai trụ cột cốt lõi của thiết kế và phân tích giải thuật:
1. **Giải thuật đệ quy và phương pháp giải hệ thức truy hồi:** hệ thống hóa kỹ thuật thiết kế đệ quy cùng 3 phương pháp phân tích kinh điển (*phương pháp thế, cây đệ quy, định lý Master*), mỗi phương pháp minh họa tối thiểu 2 ví dụ chi tiết.
2. **Phân tích và thực nghiệm giải thuật QuickSort:** chứng minh lý thuyết trường hợp tốt nhất, xấu nhất và trung bình ($O(n \log n)$); hiện thực bằng **C++17 chuẩn** và so sánh **8 biến thể QuickSort** (kết hợp 3 chiến lược chọn chốt × 3 lược đồ phân hoạch) đối chứng với **MergeSort** và **HeapSort** trên **4 loại dữ liệu**.
3. **Mở rộng ứng dụng:** giải và kiểm chứng **4 bài luyện tập LeetCode** (912, 215, 75, 50).

### 1.2. Phương pháp thực hiện
- **Nghiên cứu lý thuyết:** trình bày định nghĩa, chứng minh chặt chẽ bằng quy nạp, biến ngẫu nhiên chỉ thị và tính kỳ vọng tuyến tính.
- **Hiện thực tái lập (C++17):** xây dựng chương trình C++17 chuẩn hoàn toàn **không phụ thuộc thư viện ngoài**, biên dịch bằng MSVC `/O2` (hoặc `g++ -O2`), cố định hạt giống `kBaseSeed = 42`, tách riêng pha đo thời gian (`run_fast` dùng `std::chrono::steady_clock` sau bước warmup) và pha đếm thao tác xác định (`run_instrumented`).
- **Đối chiếu lý thuyết – thực nghiệm:** so sánh số phép so sánh, số phép hoán đổi/ghi, độ sâu ngăn xếp và thời gian chạy trung bình (ms) trên 4 phân bố dữ liệu với các kích thước $n \in \{1\,000, 2\,000, 5\,000, 10\,000, 25\,000, 50\,000\}$.

---

## CHƯƠNG 2. KỸ THUẬT THIẾT KẾ ĐỆ QUY VÀ GIẢI HỆ THỨC TRUY HỒI

### 2.1. Kỹ thuật thiết kế giải thuật đệ quy
Một giải thuật đệ quy giải bài toán kích thước $n$ bằng cách giảm bài toán về một hoặc nhiều bài toán con cùng dạng có kích thước nhỏ hơn, gồm 3 thành phần bắt buộc:
1. **Trường hợp cơ sở (Base case):** điều kiện dừng trả về nghiệm trực tiếp (ví dụ: mảng có `lo >= hi` trong QuickSort).
2. **Bước đệ quy (Recursive step):** tách/giảm bài toán kích thước $n$ thành các bài toán con nhỏ hơn và gọi lại chính hàm đó.
3. **Bước kết hợp (Combine):** ghép nghiệm các bài toán con (QuickSort là *in-place* nên kết hợp $O(1)$; MergeSort cần bước trộn $O(n)$).

Các mẫu thiết kế đệ quy phổ biến:
- **Chia để trị (Divide and Conquer):** chia thành nhiều bài toán con độc lập (QuickSort, MergeSort, lũy thừa nhị phân `Pow(x, n)`).
- **Giảm để trị (Decrease and Conquer):** mỗi bước chỉ giải 1 bài toán con (QuickSelect — LeetCode 215, tìm kiếm nhị phân).
- **Quay lui / Nhánh cận (Backtracking / Branch and Bound):** thử và cắt tỉa các nhánh không hợp lệ.
- **Khử đệ quy đuôi (Tail Recursion Elimination):** chuyển lời gọi đệ quy cuối cùng thành vòng lặp `while` để giữ bộ nhớ ngăn xếp ở $O(\log n)$ (áp dụng trực tiếp trong `src/sorting.hpp`).

---

### 2.2. Phương pháp thế (Substitution Method)

**Nguyên lý:** (1) Đoán dạng nghiệm cận trên/cận dưới; (2) Dùng quy nạp toán học tìm hằng số $c > 0$ và ngưỡng $n_0$ chứng minh phỏng đoán đúng.

#### Ví dụ 2.2.1: Chứng minh $T(n) = 2T(\lfloor n/2 \rfloor) + n$ có nghiệm $T(n) = O(n \log n)$
- **Phỏng đoán:** $T(n) \le c\,n \log_2 n$ với mọi $n \ge n_0$.
- **Giả thiết quy nạp:** Giả sử đúng với mọi $k < n$, đặc biệt $T(\lfloor n/2 \rfloor) \le c \lfloor n/2 \rfloor \log_2 \lfloor n/2 \rfloor$.
- **Bước quy nạp:**
  $$T(n) \le 2c \lfloor n/2 \rfloor \log_2 \lfloor n/2 \rfloor + n \le c\,n \log_2(n/2) + n = c\,n (\log_2 n - 1) + n = c\,n \log_2 n - (c - 1)n$$
  Với $c \ge 1$, ta có $(c - 1)n \ge 0$, suy ra $T(n) \le c\,n \log_2 n$.
- **Cơ sở quy nạp:** Dịch ngưỡng sang $n_0 = 2$ (vì $\log_2 1 = 0$): chọn $c \ge T(1) + 1$ kiểm tra trực tiếp cho $n = 2$ và $n = 3$ đều thỏa. Do đó $T(n) = O(n \log n)$. $\blacksquare$

#### Ví dụ 2.2.2: Chứng minh $T(n) = T(n-1) + n$ có nghiệm $T(n) = \Theta(n^2)$
- **Cận trên:** Đoán $T(n) \le c\,n^2$ ($T(1) = d$).
  $$T(n) = T(n-1) + n \le c(n-1)^2 + n = c\,n^2 - ((2c - 1)n - c)$$
  Chọn $c \ge \max(1, d)$, mọi $n \ge 1$ có $(2c-1)n - c \ge c - 1 \ge 0 \implies T(n) = O(n^2)$.
- **Cận dưới:** Đoán $T(n) \ge c'\,n^2$. Ta có $T(n) \ge c'(n-1)^2 + n = c'n^2 + (1 - 2c')n + c'$. Chọn $c' = \min(1/2, d) \implies T(n) = \Omega(n^2)$.
- **Kết luận:** $T(n) = \Theta(n^2)$. $\blacksquare$

#### Ví dụ 2.2.3 (kỹ thuật trừ bậc thấp): $T(n) = T(\lfloor n/2 \rfloor) + T(\lceil n/2 \rceil) + 1$
- Nếu đoán trực tiếp $T(n) \le c\,n$ sẽ dư $+1$. Đoán chặt hơn $T(n) \le c\,n - b$ ($b \ge 1$):
  $$T(n) \le (c\lfloor n/2 \rfloor - b) + (c\lceil n/2 \rceil - b) + 1 = c\,n - b - (b - 1) \le c\,n - b$$
  Chọn $b = 1$ và $c$ đủ lớn cho cơ sở quy nạp $\implies T(n) = O(n)$. $\blacksquare$

---

### 2.3. Phương pháp cây đệ quy (Recursion Tree Method)

**Nguyên lý:** Triển khai từng mức đệ quy thành cây, tính chi phí *ngoài đệ quy* của mỗi mức rồi cộng tổng toàn cây.

#### Ví dụ 2.3.1: Giải $T(n) = 2T(n/2) + n$ (QuickSort tốt nhất & MergeSort)
- Mức $i$ có $2^i$ bài toán kích thước $n/2^i$, tổng chi phí mức $i$ là $2^i \cdot (n/2^i) = n$.
- Chiều cao cây: $h = \log_2 n$. Số lá: $n$ (chi phí lá $\Theta(n)$).
- Tổng chi phí:
  $$T(n) = \sum_{i=0}^{\log_2 n - 1} n + \Theta(n) = n \log_2 n + \Theta(n) = \Theta(n \log n). \quad \blacksquare$$

#### Ví dụ 2.3.2: Giải $T(n) = T(n/3) + T(2n/3) + c\,n$ (phân hoạch lệch tỉ lệ cố định $1:2$)
- Nhánh trái ngắn nhất sâu $\log_3 n$; nhánh phải dài nhất sâu $\log_{3/2} n$.
- Mỗi mức đầy đủ $i < \log_3 n$ có tổng chi phí đúng bằng $c\,n \cdot (1/3 + 2/3)^i = c\,n$.
- Các mức sau có tổng chi phí $\le c\,n$.
- Cận trên: $T(n) \le c\,n(\log_{3/2} n + 1) = O(n \log n)$; cận dưới: $T(n) \ge c\,n \log_3 n = \Omega(n \log n)$.
- **Kết luận:** $T(n) = \Theta(n \log n)$ ngay cả khi phân hoạch lệch tỉ lệ cố định! $\blacksquare$

---

### 2.4. Định lý Master (Master Theorem)

Với $T(n) = a\,T(n/b) + f(n)$ ($a \ge 1$, $b > 1$), đặt $c_{\text{crit}} = \log_b a$:
1. **Trường hợp 1:** $f(n) = O(n^{c_{\text{crit}} - \varepsilon})$ ($\varepsilon > 0$) $\implies T(n) = \Theta(n^{\log_b a})$.
2. **Trường hợp 2:** $f(n) = \Theta(n^{c_{\text{crit}}} \log^k n)$ ($k \ge 0$) $\implies T(n) = \Theta(n^{\log_b a} \log^{k+1} n)$.
3. **Trường hợp 3:** $f(n) = \Omega(n^{c_{\text{crit}} + \varepsilon})$ ($\varepsilon > 0$) và $a\,f(n/b) \le \delta\,f(n)$ ($\delta < 1$) $\implies T(n) = \Theta(f(n))$.

- **Ví dụ 2.4.1 (Trường hợp 1):** $T(n) = 4T(n/2) + n$. Có $n^{\log_2 4} = n^2$, $f(n) = n = O(n^{2-1}) \implies T(n) = \Theta(n^2)$.
- **Ví dụ 2.4.2 (Trường hợp 2):** $T(n) = 2T(n/2) + n$ (MergeSort). Có $n^{\log_2 2} = n$, $f(n) = \Theta(n \log^0 n) \implies T(n) = \Theta(n \log n)$.
- **Ví dụ 2.4.3 (Trường hợp 2 & 3):**
  - `Pow(x, n)` (LC 50): $T(n) = T(n/2) + O(1)$, $n^{\log_2 1} = 1$, $f(n) = \Theta(1) \implies T(n) = \Theta(\log n)$ (Trường hợp 2).
  - $T(n) = 2T(n/2) + n^2$: $f(n) = n^2 = \Omega(n^{1+1})$, $2(n/2)^2 = \frac{1}{2}n^2 \le \frac{1}{2}f(n) \implies T(n) = \Theta(n^2)$ (Trường hợp 3).

---

## CHƯƠNG 3. PHÂN TÍCH GIẢI THUẬT QUICKSORT

### 3.1. Trường hợp tốt nhất — $\Theta(n \log n)$
Mỗi lần phân hoạch chia đôi cân bằng: $T_{\text{best}}(n) = 2T_{\text{best}}(n/2) + \Theta(n) \implies \Theta(n \log n)$ (Định lý Master, Trường hợp 2).

### 3.2. Trường hợp xấu nhất — $\Theta(n^2)$
Chốt luôn là cực trị (ví dụ chọn `a[lo]` trên mảng `Sorted`/`Reversed`):
$$T_{\text{worst}}(n) = T_{\text{worst}}(n-1) + c\,n = c\,\frac{n(n+1)}{2} = \Theta(n^2)$$
Số phép so sánh của Lomuto trên mảng `Sorted`/`Reversed` đúng bằng:
$$C_{\text{worst}}(n) = \sum_{k=1}^{n-1} k = \frac{n(n-1)}{2}$$
*(Với $n = 10\,000$: $\frac{10000 \times 9999}{2} = \mathbf{49\,995\,000}$ — khớp tuyệt đối kết quả thực nghiệm Chương 5!)*

### 3.3. Trường hợp trung bình — Chứng minh đầy đủ $\Theta(n \log n)$

Giả sử mảng gồm $n$ phần tử phân biệt có thứ tự tăng dần $z_1 < z_2 < \dots < z_n$, sử dụng **Random Pivot** (hoặc mọi hoán vị đầu vào đồng khả năng).

#### Cách 1: Biến ngẫu nhiên chỉ thị (CLRS)
Đặt $X$ là tổng số phép so sánh. Với mỗi cặp $1 \le i < j \le n$, định nghĩa:
$$X_{ij} = \mathbb{I}\{\,z_i \text{ được so sánh với } z_j\,\}$$

- Mỗi cặp $(z_i, z_j)$ được so sánh **tối đa 1 lần** (chỉ so sánh với chốt; chốt bị loại sau mỗi bước phân hoạch), nên $X = \sum_{i=1}^{n-1} \sum_{j=i+1}^{n} X_{ij}$.
- Xét $Z_{ij} = \{z_i, z_{i+1}, \dots, z_j\}$ ($|Z_{ij}| = j - i + 1$). Gọi $x$ là phần tử đầu tiên trong $Z_{ij}$ được chọn làm chốt:
  - $x \in \{z_i, z_j\} \implies X_{ij} = 1$.
  - $x \in \{z_{i+1}, \dots, z_{j-1}\} \implies z_i, z_j$ bị tách sang hai nhánh khác nhau $\implies X_{ij} = 0$.
- Vì mọi phần tử trong $Z_{ij}$ đồng khả năng được chọn đầu tiên:
  $$P(X_{ij} = 1) = \frac{2}{j - i + 1}$$
- Áp dụng tính tuyến tính của kỳ vọng (đặt $k = j - i$):
  $$E[X] = \sum_{i=1}^{n-1} \sum_{j=i+1}^{n} \frac{2}{j - i + 1} = \sum_{i=1}^{n-1} \sum_{k=1}^{n-i} \frac{2}{k + 1} < 2(n-1) H_n$$
  Với số điều hòa $H_n = \sum_{k=1}^{n} \frac{1}{k} = \ln n + \gamma + O(1/n)$:
  $$E[X] < 2n(\ln n + 1) = 2n \ln n + O(n) \approx 1.386\,n \log_2 n + O(n)$$
- Đánh giá chính xác cả cận dưới:
  $$E[X] = 2(n+1)(H_n - 1) - 2(n-1) = 2n \ln n + (2\gamma - 4)n + O(\ln n) = \Theta(n \log n). \quad \blacksquare$$

#### Cách 2: Kiểm chứng bằng hệ thức truy hồi kỳ vọng
$$T(n) = (n - 1) + \frac{2}{n} \sum_{k=0}^{n-1} T(k)$$
Nhân hai vế với $n$, trừ cho biểu thức tại $n - 1$ thu được $nT(n) = (n+1)T(n-1) + 2(n-1)$. Chia hai vế cho $n(n+1)$:
$$\frac{T(n)}{n+1} = \frac{T(n-1)}{n} + \frac{2(n-1)}{n(n+1)} \implies T(n) = 2n \ln n + O(n) = \Theta(n \log n). \quad \blacksquare$$

---

## CHƯƠNG 4. CÁC BIẾN THỂ QUICKSORT & THUẬT TOÁN ĐỐI CHỨNG

| Thuật toán | Tốt nhất | Trung bình | Xấu nhất | Bộ nhớ phụ | Ổn định | Ghi chú |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| QS (Fixed + Lomuto) | $O(n\log n)$ | $O(n\log n)$ | **$O(n^2)$** | $O(\log n)^*$ | Không | Suy biến trên `Sorted`/`Reversed` & `Duplicates` |
| QS (Fixed + Hoare) | $O(n\log n)$ | $O(n\log n)$ | **$O(n^2)$** | $O(\log n)^*$ | Không | Ít swap hơn Lomuto; chia đều phần tử trùng |
| QS (Random + Lomuto) | $O(n\log n)$ | $O(n\log n)$ | $O(n^2)$† | $O(\log n)^*$ | Không | An toàn `Sorted`/`Reversed`, vẫn chậm `Duplicates` |
| QS (Random + Hoare) | $O(n\log n)$ | $O(n\log n)$ | $O(n^2)$† | $O(\log n)^*$ | Không | Cân bằng tốt trên cả 4 loại dữ liệu |
| QS (Median3 + Lomuto) | $O(n\log n)$ | $O(n\log n)$ | $O(n^2)$ | $O(\log n)^*$ | Không | Chọn trung vị 3 phần tử `(lo, mid, hi)` |
| QS (Median3 + Hoare) | $O(n\log n)$ | $O(n\log n)$ | $O(n^2)$ | $O(\log n)^*$ | Không | Rất nhanh trên `Sorted`/`Reversed` |
| QS (Random + 3-Way) | **$O(n)$** | $O(n\log n)$ | $O(n^2)$† | $O(\log n)^*$ | Không | Dutch National Flag; gom vùng `== pivot` |
| QS (Median3 + 3-Way) | **$O(n)$** | $O(n\log n)$ | $O(n^2)$ | $O(\log n)^*$ | Không | Nhanh nhất trên `Duplicates` |
| **MergeSort** | $O(n)$‡ | $O(n\log n)$ | **$O(n\log n)$** | $O(n)$ | **Có** | 1 mảng đệm + bỏ qua khi `a[mid] <= a[mid+1]` |
| **HeapSort** | $O(n\log n)$ | $O(n\log n)$ | **$O(n\log n)$** | **$O(1)$** | Không | Iterative, đảm bảo $O(n\log n)$ tại chỗ |

> `(*)` Stack vật lý $O(\log n)$ nhờ khử đệ quy đuôi. `(†)` Xác suất rơi vào $O(n^2)$ cực nhỏ. `(‡)` Tối ưu bỏ qua bước trộn giúp đạt $O(n)$ trên `Sorted`.

---

## CHƯƠNG 5. THIẾT KẾ VÀ KẾT QUẢ THỰC NGHIỆM (C++17)

### 5.1. Môi trường thực nghiệm
- **Ngôn ngữ & Trình biên dịch:** C++17, **MSVC 1952 (`cl /std:c++17 /O2 /EHsc /utf-8`)**
- **Hệ điều hành:** Microsoft Windows (x64)
- **CPU / RAM:** 16 logical cores, 15.7 GB RAM
- **Bộ dữ liệu (`kBaseSeed = 42`, lưu mẫu tại `data/`):** `Random`, `Sorted`, `Reversed`, `Duplicates` (10 khóa `0..9`).
- **Kích thước:** Standard `1.000, 2.000, 5.000, 10.000` (10 thuật toán); Extended `25.000, 50.000` (bỏ 2 biến thể `QS-Fixed` trên `Sorted`/`Reversed`).

### 5.2. Bảng số liệu thực nghiệm (nguyên bản từ `results/summary_tables.md`)

#### A. Dữ liệu Ngẫu nhiên (`Random`) — Thời gian trung bình (ms)
| Thuật toán | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.108 | 0.220 | 0.698 | 1.141 | 3.560 | 7.059 |
| QuickSort (Fixed + Hoare) | 0.100 | 0.226 | 0.496 | 1.215 | 3.866 | 9.649 |
| QuickSort (Random + Lomuto) | 0.097 | 0.231 | 0.562 | 1.496 | 4.204 | 8.797 |
| QuickSort (Random + Hoare) | 0.244 | 0.302 | 0.611 | 1.769 | 5.629 | 11.246 |
| QuickSort (Median3 + Lomuto) | 0.097 | 0.176 | 0.521 | 1.624 | 4.545 | 9.223 |
| QuickSort (Median3 + Hoare) | 0.111 | 0.218 | 0.684 | 1.383 | 4.357 | 8.041 |
| QuickSort (Random + 3-Way) | 0.113 | 0.254 | 0.715 | 1.892 | 5.756 | 8.273 |
| QuickSort (Median3 + 3-Way) | 0.103 | 0.229 | 0.598 | 1.675 | 4.847 | 7.569 |
| MergeSort | 0.084 | 0.169 | 0.454 | 1.526 | 4.064 | **5.798** |
| HeapSort | 0.054 | 0.122 | 0.354 | 1.421 | 3.550 | **4.912** |

#### B. Dữ liệu Đã sắp xếp (`Sorted`) — Thời gian trung bình (ms)
| Thuật toán | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.919 | 3.100 | 15.202 | **79.062** | *(bỏ qua)* | *(bỏ qua)* |
| QuickSort (Fixed + Hoare) | 0.683 | 2.878 | 14.033 | **63.400** | *(bỏ qua)* | *(bỏ qua)* |
| QuickSort (Random + Lomuto) | 0.067 | 0.143 | 0.379 | 0.677 | 1.651 | 3.636 |
| QuickSort (Random + Hoare) | 0.102 | 0.155 | 0.790 | 0.847 | 2.058 | 4.284 |
| QuickSort (Median3 + Lomuto) | 0.033 | 0.049 | 0.181 | 0.272 | 0.826 | 1.656 |
| QuickSort (Median3 + Hoare) | 0.043 | 0.062 | 0.219 | 0.390 | 0.739 | 1.841 |
| QuickSort (Random + 3-Way) | 0.106 | 0.199 | 0.582 | 0.912 | 2.553 | 4.969 |
| QuickSort (Median3 + 3-Way) | 0.104 | 0.255 | 0.872 | 1.880 | 8.338 | **20.599** |
| MergeSort | 0.010 | 0.033 | 0.095 | **0.136** | 0.300 | **0.615** |
| HeapSort | 0.046 | 0.150 | 0.416 | 0.779 | 2.417 | 5.231 |

#### C. Dữ liệu Sắp xếp ngược (`Reversed`) — Thời gian trung bình (ms)
| Thuật toán | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.792 | 4.096 | 21.359 | **83.765** | *(bỏ qua)* | *(bỏ qua)* |
| QuickSort (Fixed + Hoare) | 0.618 | 3.248 | 17.022 | **75.376** | *(bỏ qua)* | *(bỏ qua)* |
| QuickSort (Random + Lomuto) | 0.059 | 0.141 | 0.397 | 0.720 | 2.147 | 4.398 |
| QuickSort (Random + Hoare) | 0.104 | 0.180 | 0.511 | 0.847 | 2.245 | 5.046 |
| QuickSort (Median3 + Lomuto) | 0.038 | 0.136 | 0.313 | 0.589 | 1.606 | 4.084 |
| QuickSort (Median3 + Hoare) | 0.028 | 0.120 | 0.251 | **0.325** | 0.951 | **1.827** |
| QuickSort (Random + 3-Way) | 0.082 | 0.157 | 0.454 | 0.906 | 2.351 | 5.468 |
| QuickSort (Median3 + 3-Way) | 0.084 | 0.118 | 0.767 | 1.722 | 5.730 | 16.080 |
| MergeSort | 0.054 | 0.098 | 0.505 | 0.762 | 1.813 | 4.306 |
| HeapSort | 0.044 | 0.187 | 0.327 | 0.753 | 2.155 | 4.359 |

#### D. Dữ liệu Nhiều phần tử trùng lặp (`Duplicates`, 10 khóa) — Thời gian trung bình (ms)
| Thuật toán | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.147 | 0.639 | 2.520 | 10.226 | 62.385 | **259.498** |
| QuickSort (Fixed + Hoare) | 0.050 | 0.103 | 0.259 | 0.677 | 1.432 | 3.387 |
| QuickSort (Random + Lomuto) | 0.165 | 0.651 | 2.789 | 10.769 | 59.171 | **249.334** |
| QuickSort (Random + Hoare) | 0.083 | 0.171 | 0.437 | 1.110 | 2.517 | 4.330 |
| QuickSort (Median3 + Lomuto) | 0.213 | 0.546 | 2.796 | 11.388 | 57.753 | **239.297** |
| QuickSort (Median3 + Hoare) | 0.084 | 0.110 | 0.296 | 0.573 | 1.560 | 3.833 |
| QuickSort (Random + 3-Way) | 0.030 | 0.049 | 0.135 | 0.364 | 0.782 | **1.808** |
| QuickSort (Median3 + 3-Way) | 0.022 | 0.126 | 0.181 | **0.326** | **0.677** | **1.533** |
| MergeSort | 0.075 | 0.153 | 0.504 | 1.121 | 2.887 | 6.811 |
| HeapSort | 0.052 | 0.107 | 0.432 | 0.794 | 2.578 | 5.114 |

#### E. Đối chiếu số phép so sánh / hoán đổi tại `n = 10,000`
| Thuật toán | Random (cmp / swap) | Sorted (cmp / swap) | Reversed (cmp / swap) | Duplicates (cmp / swap) |
| :--- | ---: | ---: | ---: | ---: |
| QS (Fixed + Lomuto) | 150,045 / 81,343 | **49,995,000** / 19,998 | **49,995,000** / 14,998 | **5,034,335** / 25,037 |
| QS (Fixed + Hoare) | 210,182 / 31,245 | **50,014,998** / 0 | **50,019,998** / 5,000 | 161,497 / 55,817 |
| QS (Random + Lomuto) | 165,143 / 81,236 | 172,118 / 9,906 | 159,739 / 63,424 | **5,041,622** / 25,054 |
| QS (Random + Hoare) | 206,728 / 38,070 | 199,803 / 14,462 | 195,367 / 19,450 | 161,898 / 62,517 |
| QS (Median3 + Lomuto) | 147,741 / 74,817 | 125,439 / 11,808 | 239,905 / 140,544 | **5,065,640** / 28,140 |
| QS (Median3 + Hoare) | 207,667 / 37,861 | 171,645 / 13,332 | 171,658 / 18,330 | 192,000 / 61,572 |
| QS (Random + 3-Way) | 230,142 / 151,899 | 224,562 / 148,692 | 230,244 / 160,032 | **63,710 / 24,887** |
| QS (Median3 + 3-Way) | 210,058 / 131,215 | 1,433,630 / 721,760 | 1,042,838 / 530,422 | **67,509 / 25,761** |
| MergeSort | 126,489 / 126,567 | **9,999 / 0** | 74,607 / 133,616 | 122,448 / 125,441 |
| HeapSort | 235,611 / 124,359 | 244,460 / 131,956 | 226,682 / 116,696 | 217,707 / 112,540 |

### 5.3. Biểu đồ trực quan (tự sinh bằng C++17)
- ![So sánh thời gian chạy 10 thuật toán tới n=10.000](../results/charts/runtime_all_n10k.svg)
- ![So sánh nhóm O(n log n) tới n=50.000](../results/charts/runtime_nlogn_n50k.svg)
- ![So sánh số phép so sánh tới n=10.000](../results/charts/comparisons_n10k.svg)
- ![Biểu đồ cột tại n=50.000](../results/charts/bar_n50k_comparison.svg)

### 5.4. Phân tích và nhận xét chuyên sâu
1. **Suy biến $\Theta(n^2)$ của chốt cố định:** Trên `Sorted` và `Reversed` tại $n = 10\,000$, `QS-Fixed-Lomuto` thực hiện chính xác **49,995,000** phép so sánh ($= \frac{n(n-1)}{2}$), mất **79.1–83.8 ms** — chậm hơn **~200–250 lần** so với `QS-Median3-Hoare` (**0.33–0.39 ms**). Khi tăng $n$ gấp đôi (`5,000 → 10,000`), thời gian tăng xấp xỉ **4–5 lần**, minh chứng trực tiếp bậc $O(n^2)$.
2. **Sụp đổ của phân hoạch Lomuto trên dữ liệu trùng lặp:** Tại `n = 50,000` (10 khóa phân biệt), **cả 3 biến thể Lomuto** (kể cả chốt ngẫu nhiên và median-of-three) đều mất **239.3–259.5 ms** (~125.2 triệu phép so sánh). Trong khi đó, **3-Way QuickSort** chỉ mất **1.53–1.81 ms** — **nhanh hơn Lomuto ~138–169 lần**, nhanh hơn **MergeSort (`6.81 ms`)** và **HeapSort (`5.11 ms`)** từ **3.3–4.4 lần**. **Hoare** cũng ổn định (3.39–4.33 ms) do chia đều các khóa bằng chốt sang hai phía.
3. **Trên `Random` (`n = 50,000`) với MSVC `/O2`:** Toàn bộ 10 thuật toán tăng đúng bậc $\Theta(n \log n)$. Đáng chú ý, **HeapSort (`4.91 ms`)** và **MergeSort (`5.80 ms`)** nhanh hơn các biến thể QuickSort (`7.06–11.25 ms`) ở kích thước này do tối ưu trình biên dịch MSVC `/O2` trên vòng lặp `sift_down` / `std::copy` gọn nhẹ và QuickSort chịu chi phí dự đoán nhánh (branch misprediction) lớn hơn trên dữ liệu ngẫu nhiên thuần. Tuy nhiên trên `Sorted`/`Reversed`/`Duplicates`, QuickSort chọn chốt tốt (`Median3-Hoare`, `3-Way`) lại dẫn đầu.
4. **Phát hiện về `QS-Median3-3Way` trên `Sorted`/`Reversed`:** Tại `n = 50,000`, `QS-Median3-3Way` tăng lên **20.60 ms** (`Sorted`, 15.7M so sánh) và **16.08 ms** (`Reversed`), trong khi `QS-Random-3Way` vẫn giữ vững $\Theta(n \log n)$ (**4.97–5.47 ms**). Nguyên nhân: phép hoán đổi `swap(a[lo], a[p_idx])` trước Dutch National Flag làm xáo trộn tính đơn điệu tại vị trí giữa `a[mid]`, gây lệch chốt liên tiếp. Đây là lý do thực tế các thư viện chuẩn (như `std::sort` của C++) kết hợp **IntroSort** (chuyển sang HeapSort khi độ sâu đệ quy vượt ngưỡng $2\lfloor \log_2 n \rfloor$).
5. **MergeSort tối ưu trên `Sorted`:** Nhờ kiểm tra `if (a[mid] <= a[mid + 1]) return;`, MergeSort chỉ tốn **0.615 ms** (`49,999` phép so sánh, `0` lần ghi) tại `n = 50,000` — đạt đúng $O(n)$ trong thực tế!

---

## CHƯƠNG 6. PHẦN MỞ RỘNG: 4 BÀI LUYỆN TẬP LEETCODE

Mã nguồn đặt tại [`src/leetcode.hpp`](../src/leetcode.hpp), được kiểm thử tự động qua `.\build\de5_quicksort.exe test`.

| Bài toán | Ý tưởng cốt lõi (liên hệ Đề 5) | Thời gian | Bộ nhớ phụ |
| :--- | :--- | :---: | :---: |
| **LC 912 — Sort an Array** | Đối chứng MergeSort, HeapSort và QuickSort 3-Way (chốt ngẫu nhiên). | $O(n \log n)$ | $O(n)$ / $O(1)$ / $O(\log n)$ |
| **LC 215 — Kth Largest Element** | **QuickSelect 3 nhánh** (*giảm để trị*): bỏ qua nhánh không chứa `n - k`, chống suy biến trùng lặp. | TB $O(n)$ | $O(1)$ |
| **LC 75 — Sort Colors** | Phân hoạch 3 nhánh **Dutch National Flag** 1 lượt duyệt (`low, mid, high`). | $O(n)$ | $O(1)$ |
| **LC 50 — Pow(x, n)** | Lũy thừa nhị phân (*chia để trị*): $T(n) = T(n/2) + O(1)$, ép `int64_t` tránh tràn `INT_MIN`. | $O(\log |n|)$ | $O(\log |n|)$ / $O(1)$ |

---

## CHƯƠNG 7. KẾT LUẬN

- Thực nghiệm C++17 xác nhận chặt chẽ mọi kết quả lý thuyết: QuickSort đạt $\Theta(n \log n)$ trung bình nhưng suy biến $\Theta(n^2)$ khi chốt kém (`Fixed` trên `Sorted`/`Reversed`) hoặc khi phân hoạch **Lomuto** gặp dữ liệu nhiều trùng lặp.
- **Khuyến nghị chọn thuật toán:**
  - Dữ liệu nhiều khóa trùng → **QuickSort 3-Way (Random)**.
  - Dữ liệu tổng quát, ưu tiên bảo toàn thứ tự (stable) → **MergeSort**.
  - RAM hạn chế, yêu cầu $O(n \log n)$ tuyệt đối → **HeapSort** (hoặc mô hình lai **IntroSort** như `std::sort`).
- Toàn bộ thí nghiệm tái lập trọn gói trên Windows bằng `.\run_demo.ps1` (hoặc `g++ -std=c++17 -O2 -Isrc src/main.cpp -o build/de5_quicksort && ./build/de5_quicksort all`).
