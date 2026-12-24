# Đề 5 — Giải thuật đệ quy và phân tích QuickSort (C++17)

Kho mã **C++17 chuẩn** (không phụ thuộc thư viện ngoài) tái lập thực nghiệm cho **Đề 5**: phân tích giải thuật đệ quy, chứng minh QuickSort trung bình $O(n \log n)$, hiện thực **8 biến thể QuickSort** (Fixed / Random / Median-of-Three × Lomuto / Hoare / 3-Way), so sánh với **MergeSort** và **HeapSort** trên **4 loại dữ liệu**, cùng **4 bài luyện tập LeetCode** (912, 215, 75, 50).

---

## 1. Cấu trúc kho mã

```text
de5-quicksort-cpp/
├── CMakeLists.txt             # Mở trực tiếp bằng VS Code / Visual Studio / CLion / CMake
├── build.bat                  # Script biên dịch 1 lệnh (tự tìm MSVC cl.exe hoặc g++)
├── run_demo.ps1               # Script biên dịch + chạy trọn bộ demo cho video
├── README.md                  # Hướng dẫn cài đặt & tái lập thực nghiệm
├── src/
│   ├── main.cpp               # CLI: env | test | benchmark | charts | leetcode | all
│   ├── sorting.hpp            # 8 biến thể QuickSort + MergeSort + HeapSort
│   ├── datasets.hpp           # Sinh 4 loại dữ liệu cố định kBaseSeed = 42
│   ├── benchmark.hpp          # Đo thời gian (std::chrono::steady_clock) + xuất CSV/JSON/MD
│   ├── charts.hpp             # Tự sinh 4 biểu đồ vector SVG (không cần matplotlib)
│   ├── leetcode.hpp           # LC 912, LC 215, LC 75, LC 50
│   └── tests.hpp              # Unit tests kiểm chứng 10 thuật toán & 4 bài LeetCode
├── data/                      # Mẫu dữ liệu (n=100) + manifest.txt
├── results/                   # benchmark_results.csv/json, summary_tables.md, run_log.txt, charts/*.svg
├── docs/
│   ├── bao_cao.md             # Báo cáo học thuật đầy đủ (số liệu C++17 thật)
│   ├── slides.html            # Slide thuyết trình (mở trực tiếp bằng trình duyệt)
│   ├── kich_ban_video.md      # Kịch bản thuyết minh video 6–7 phút
│   └── HUONG_DAN_LAM_THEO.md  # Checklist tối giản cho 3 thành viên
└── submission/
    └── STTNhom_Mssv01_Mssv02_Mssv03.txt  # Mẫu file nộp link
```

---

## 2. Yêu cầu môi trường & Biên dịch

Chỉ cần **1 trong 3** trình biên dịch C++17 sau (không cần cài thêm bất kỳ thư viện ngoài nào):
- **Windows:** Visual Studio (MSVC `cl.exe`) — `build.bat` tự động nạp `vcvars64.bat`.
- **Windows (MinGW-w64) / Linux / macOS:** `g++` hoặc `clang++` hỗ trợ `-std=c++17`.
- **CMake (tùy chọn):** dùng `CMakeLists.txt`.

### Cách 1: Windows (nhanh nhất)

```powershell
.\build.bat
.\build\de5_quicksort.exe all
```

Hoặc chạy gộp bằng 1 lệnh:

```powershell
.\run_demo.ps1
```

### Cách 2: Linux / macOS / MinGW (`g++`)

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/main.cpp -o build/de5_quicksort
./build/de5_quicksort all
```

### Cách 3: CMake

```powershell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

## 3. Các lệnh chạy riêng (tiện khi quay video)

```powershell
git rev-parse HEAD                      # Hiển thị mã commit nộp bài
.\build\de5_quicksort.exe env           # Mục 2: Cấu hình máy, compiler & mã commit
.\build\de5_quicksort.exe test          # Unit tests (10 thuật toán + 4 bài LeetCode)
.\build\de5_quicksort.exe benchmark     # Mục 3: Chạy thực nghiệm chính
.\build\de5_quicksort.exe charts        # Vẽ 4 biểu đồ vector SVG
.\build\de5_quicksort.exe leetcode      # Mục 6: Phần mở rộng (4 bài LeetCode)
```

---

## 4. Lưu ý kỹ thuật

- **Khử đệ quy đuôi (Tail Recursion Elimination):** Mọi biến thể QuickSort đều đệ quy vào nhánh **nhỏ hơn** trước và dùng vòng lặp cho nhánh lớn hơn, đảm bảo độ sâu stack vật lý $O(\log n)$ (không bị tràn stack trên `Sorted`/`Reversed` với `n = 10,000`), trong khi số phép so sánh và độ phức tạp $\Theta(n^2)$ vẫn được giữ nguyên.
- **Hoare an toàn:** Trước khi phân hoạch Hoare, chốt được hoán đổi về `a[lo]` để đảm bảo bất biến `lo <= j < hi` và tránh lặp vô hạn.
- **Tách riêng đo thời gian và đếm thao tác:** `run_fast` đo bằng `std::chrono::steady_clock` ở mức tối ưu `/O2` sau bước warmup; `run_instrumented` đếm xác định số phép so sánh, hoán đổi và độ sâu stack.

---

## 5. Tài liệu đi kèm

- Báo cáo đầy đủ: [`docs/bao_cao.md`](docs/bao_cao.md)
- Slide thuyết trình: [`docs/slides.html`](docs/slides.html) (mở bằng Chrome/Edge, bấm `F11` toàn màn hình, `Ctrl+P` xuất PDF)
- Kịch bản quay video: [`docs/kich_ban_video.md`](docs/kich_ban_video.md)
- Hướng dẫn chia 3 việc tối giản: [`docs/HUONG_DAN_LAM_THEO.md`](docs/HUONG_DAN_LAM_THEO.md)
