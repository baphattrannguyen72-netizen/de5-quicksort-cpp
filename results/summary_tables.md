# Bang so lieu thuc nghiem C++17 (tu dong sinh tu benchmark_results.csv)

## Ngau nhien (Random) — Thoi gian chay trung binh (ms)

| Thuat toan | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.037 | 0.070 | 0.217 | 0.457 | 1.267 | 2.830 |
| QuickSort (Fixed + Hoare) | 0.028 | 0.096 | 0.263 | 0.518 | 1.500 | 3.219 |
| QuickSort (Random + Lomuto) | 0.033 | 0.087 | 0.246 | 0.506 | 1.497 | 3.132 |
| QuickSort (Random + Hoare) | 0.035 | 0.106 | 0.311 | 0.606 | 1.742 | 3.848 |
| QuickSort (Median3 + Lomuto) | 0.035 | 0.074 | 0.222 | 0.458 | 1.294 | 3.033 |
| QuickSort (Median3 + Hoare) | 0.030 | 0.084 | 0.266 | 0.513 | 1.371 | 3.401 |
| QuickSort (Random + 3-Way) | 0.042 | 0.102 | 0.285 | 0.546 | 1.587 | 3.491 |
| QuickSort (Median3 + 3-Way) | 0.036 | 0.087 | 0.253 | 0.536 | 1.654 | 3.222 |
| MergeSort | 0.027 | 0.060 | 0.180 | 0.398 | 1.085 | 2.296 |
| HeapSort | 0.016 | 0.040 | 0.123 | 0.310 | 0.882 | 1.977 |

### Ngau nhien (Random) — Chi tiet tai n = 10,000

| Thuat toan | Thoi gian (ms) | So phep so sanh | So phep hoan doi/ghi | Do sau stack (TCO) |
| :--- | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.457 | 150,045 | 81,343 | 9 |
| QuickSort (Fixed + Hoare) | 0.518 | 210,182 | 31,245 | 9 |
| QuickSort (Random + Lomuto) | 0.506 | 165,143 | 81,236 | 8 |
| QuickSort (Random + Hoare) | 0.606 | 206,728 | 38,070 | 8 |
| QuickSort (Median3 + Lomuto) | 0.458 | 147,741 | 74,817 | 9 |
| QuickSort (Median3 + Hoare) | 0.513 | 207,667 | 37,861 | 9 |
| QuickSort (Random + 3-Way) | 0.546 | 230,142 | 151,899 | 8 |
| QuickSort (Median3 + 3-Way) | 0.536 | 210,058 | 131,215 | 8 |
| MergeSort | 0.398 | 126,489 | 126,567 | 14 |
| HeapSort | 0.310 | 235,611 | 124,359 | 1 |

## Da sap xep (Sorted) — Thoi gian chay trung binh (ms)

| Thuat toan | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.182 | 0.685 | 4.375 | 16.362 | *(bo qua)* | *(bo qua)* |
| QuickSort (Fixed + Hoare) | 0.195 | 0.782 | 4.490 | 17.747 | *(bo qua)* | *(bo qua)* |
| QuickSort (Random + Lomuto) | 0.018 | 0.036 | 0.090 | 0.224 | 0.535 | 1.176 |
| QuickSort (Random + Hoare) | 0.024 | 0.049 | 0.124 | 0.253 | 0.747 | 1.564 |
| QuickSort (Median3 + Lomuto) | 0.008 | 0.016 | 0.055 | 0.074 | 0.231 | 0.498 |
| QuickSort (Median3 + Hoare) | 0.010 | 0.020 | 0.046 | 0.097 | 0.264 | 0.545 |
| QuickSort (Random + 3-Way) | 0.023 | 0.053 | 0.141 | 0.263 | 0.822 | 1.720 |
| QuickSort (Median3 + 3-Way) | 0.020 | 0.049 | 0.160 | 0.384 | 1.641 | 4.518 |
| MergeSort | 0.004 | 0.007 | 0.022 | 0.052 | 0.102 | 0.211 |
| HeapSort | 0.015 | 0.034 | 0.099 | 0.202 | 0.663 | 1.464 |

### Da sap xep (Sorted) — Chi tiet tai n = 10,000

| Thuat toan | Thoi gian (ms) | So phep so sanh | So phep hoan doi/ghi | Do sau stack (TCO) |
| :--- | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 16.362 | 49,995,000 | 19,998 | 1 |
| QuickSort (Fixed + Hoare) | 17.747 | 50,014,998 | 0 | 1 |
| QuickSort (Random + Lomuto) | 0.224 | 172,118 | 9,906 | 8 |
| QuickSort (Random + Hoare) | 0.253 | 199,803 | 14,462 | 8 |
| QuickSort (Median3 + Lomuto) | 0.074 | 125,439 | 11,808 | 12 |
| QuickSort (Median3 + Hoare) | 0.097 | 171,645 | 13,332 | 12 |
| QuickSort (Random + 3-Way) | 0.263 | 224,562 | 148,692 | 8 |
| QuickSort (Median3 + 3-Way) | 0.384 | 1,433,630 | 721,760 | 6 |
| MergeSort | 0.052 | 9,999 | 0 | 14 |
| HeapSort | 0.202 | 244,460 | 131,956 | 1 |

## Sap xep nguoc (Reversed) — Thoi gian chay trung binh (ms)

| Thuat toan | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.192 | 0.768 | 4.753 | 20.214 | *(bo qua)* | *(bo qua)* |
| QuickSort (Fixed + Hoare) | 0.198 | 0.759 | 4.742 | 19.041 | *(bo qua)* | *(bo qua)* |
| QuickSort (Random + Lomuto) | 0.018 | 0.038 | 0.114 | 0.267 | 0.689 | 1.305 |
| QuickSort (Random + Hoare) | 0.023 | 0.053 | 0.178 | 0.285 | 0.829 | 1.473 |
| QuickSort (Median3 + Lomuto) | 0.019 | 0.031 | 0.091 | 0.172 | 0.555 | 1.193 |
| QuickSort (Median3 + Hoare) | 0.010 | 0.019 | 0.051 | 0.095 | 0.278 | 0.595 |
| QuickSort (Random + 3-Way) | 0.030 | 0.048 | 0.155 | 0.307 | 0.837 | 1.774 |
| QuickSort (Median3 + 3-Way) | 0.017 | 0.039 | 0.137 | 0.341 | 1.283 | 3.235 |
| MergeSort | 0.020 | 0.040 | 0.126 | 0.261 | 0.706 | 1.509 |
| HeapSort | 0.014 | 0.029 | 0.099 | 0.229 | 0.629 | 1.416 |

### Sap xep nguoc (Reversed) — Chi tiet tai n = 10,000

| Thuat toan | Thoi gian (ms) | So phep so sanh | So phep hoan doi/ghi | Do sau stack (TCO) |
| :--- | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 20.214 | 49,995,000 | 14,998 | 1 |
| QuickSort (Fixed + Hoare) | 19.041 | 50,019,998 | 5,000 | 1 |
| QuickSort (Random + Lomuto) | 0.267 | 159,739 | 63,424 | 7 |
| QuickSort (Random + Hoare) | 0.285 | 195,367 | 19,450 | 8 |
| QuickSort (Median3 + Lomuto) | 0.172 | 239,905 | 140,544 | 11 |
| QuickSort (Median3 + Hoare) | 0.095 | 171,658 | 18,330 | 12 |
| QuickSort (Random + 3-Way) | 0.307 | 230,244 | 160,032 | 8 |
| QuickSort (Median3 + 3-Way) | 0.341 | 1,042,838 | 530,422 | 7 |
| MergeSort | 0.261 | 74,607 | 133,616 | 14 |
| HeapSort | 0.229 | 226,682 | 116,696 | 1 |

## Nhieu trung lap (Duplicates) — Thoi gian chay trung binh (ms)

| Thuat toan | n=1,000 | n=2,000 | n=5,000 | n=10,000 | n=25,000 | n=50,000 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 0.040 | 0.132 | 0.659 | 2.323 | 13.916 | 52.527 |
| QuickSort (Fixed + Hoare) | 0.013 | 0.027 | 0.085 | 0.232 | 0.533 | 1.044 |
| QuickSort (Random + Lomuto) | 0.045 | 0.137 | 0.667 | 2.340 | 13.357 | 50.522 |
| QuickSort (Random + Hoare) | 0.021 | 0.046 | 0.144 | 0.325 | 0.756 | 1.457 |
| QuickSort (Median3 + Lomuto) | 0.040 | 0.130 | 0.665 | 2.336 | 13.314 | 50.348 |
| QuickSort (Median3 + Hoare) | 0.014 | 0.028 | 0.107 | 0.202 | 0.542 | 1.143 |
| QuickSort (Random + 3-Way) | 0.008 | 0.020 | 0.050 | 0.113 | 0.270 | 0.555 |
| QuickSort (Median3 + 3-Way) | 0.007 | 0.016 | 0.056 | 0.096 | 0.300 | 0.525 |
| MergeSort | 0.027 | 0.060 | 0.176 | 0.369 | 1.080 | 1.904 |
| HeapSort | 0.016 | 0.034 | 0.114 | 0.241 | 0.739 | 1.584 |

### Nhieu trung lap (Duplicates) — Chi tiet tai n = 10,000

| Thuat toan | Thoi gian (ms) | So phep so sanh | So phep hoan doi/ghi | Do sau stack (TCO) |
| :--- | ---: | ---: | ---: | ---: |
| QuickSort (Fixed + Lomuto) | 2.323 | 5,034,335 | 25,037 | 3 |
| QuickSort (Fixed + Hoare) | 0.232 | 161,497 | 55,817 | 11 |
| QuickSort (Random + Lomuto) | 2.340 | 5,041,622 | 25,054 | 3 |
| QuickSort (Random + Hoare) | 0.325 | 161,898 | 62,517 | 11 |
| QuickSort (Median3 + Lomuto) | 2.336 | 5,065,640 | 28,140 | 3 |
| QuickSort (Median3 + Hoare) | 0.202 | 192,000 | 61,572 | 11 |
| QuickSort (Random + 3-Way) | 0.113 | 63,710 | 24,887 | 3 |
| QuickSort (Median3 + 3-Way) | 0.096 | 67,509 | 25,761 | 2 |
| MergeSort | 0.369 | 122,448 | 125,441 | 14 |
| HeapSort | 0.241 | 217,707 | 112,540 | 1 |

