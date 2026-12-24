#pragma once

#include "sorting.hpp"
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace de5::leetcode {

// ----------------------------------------------------------------------------
// LeetCode 912 - Sort an Array (O(n log n))
// ----------------------------------------------------------------------------
inline std::vector<int> sort_array_mergesort(const std::vector<int>& nums) {
    auto copy = nums;
    merge_sort(copy);
    return copy;
}

inline std::vector<int> sort_array_heapsort(const std::vector<int>& nums) {
    auto copy = nums;
    heap_sort(copy);
    return copy;
}

inline std::vector<int> sort_array_quicksort_3way(const std::vector<int>& nums) {
    auto copy = nums;
    quick_sort(copy, PivotStrategy::Random, PartitionScheme::ThreeWay, 2026u);
    return copy;
}

// ----------------------------------------------------------------------------
// LeetCode 215 - Kth Largest Element in an Array (QuickSelect 3-way, TB O(n))
// ----------------------------------------------------------------------------
inline int find_kth_largest(const std::vector<int>& nums, int k) {
    if (k < 1 || k > static_cast<int>(nums.size())) {
        throw std::out_of_range("k out of range");
    }
    auto a = nums;
    int target = static_cast<int>(a.size()) - k;
    std::mt19937 rng(2026u);
    int lo = 0, hi = static_cast<int>(a.size()) - 1;

    while (lo <= hi) {
        std::uniform_int_distribution<int> dist(lo, hi);
        int p_idx = dist(rng);
        int pivot = a[p_idx];
        std::swap(a[lo], a[p_idx]);

        int lt = lo, i = lo + 1, gt = hi;
        while (i <= gt) {
            if (a[i] < pivot)      std::swap(a[lt++], a[i++]);
            else if (a[i] > pivot) std::swap(a[i], a[gt--]);
            else                   i++;
        }

        if (target < lt)      hi = lt - 1;
        else if (target > gt) lo = gt + 1;
        else                  return pivot;
    }
    throw std::runtime_error("Unexpected QuickSelect state");
}

// ----------------------------------------------------------------------------
// LeetCode 75 - Sort Colors (Dutch National Flag, O(n), O(1))
// ----------------------------------------------------------------------------
inline void sort_colors(std::vector<int>& nums) {
    int low = 0, mid = 0, high = static_cast<int>(nums.size()) - 1;
    while (mid <= high) {
        if (nums[mid] == 0) {
            std::swap(nums[low++], nums[mid++]);
        } else if (nums[mid] == 1) {
            mid++;
        } else {
            std::swap(nums[mid], nums[high--]);
        }
    }
}

// ----------------------------------------------------------------------------
// LeetCode 50 - Pow(x, n) (Fast Exponentiation, O(log |n|))
// ----------------------------------------------------------------------------
inline double fast_pow_rec(double x, int64_t exp) {
    if (exp == 0) return 1.0;
    double half = fast_pow_rec(x, exp >> 1);
    return ((exp & 1) == 0) ? (half * half) : (half * half * x);
}

inline double my_pow_recursive(double x, int n) {
    int64_t exp = n;
    if (exp < 0) {
        x = 1.0 / x;
        exp = -exp; // Tranh tran so voi INT_MIN (-2147483648)
    }
    return fast_pow_rec(x, exp);
}

inline double my_pow_iterative(double x, int n) {
    int64_t exp = n;
    if (exp < 0) {
        x = 1.0 / x;
        exp = -exp;
    }
    double res = 1.0;
    while (exp > 0) {
        if (exp & 1) res *= x;
        x *= x;
        exp >>= 1;
    }
    return res;
}

inline std::string vec_to_str(const std::vector<int>& v) {
    std::string s = "[";
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) s += ", ";
        s += std::to_string(v[i]);
    }
    s += "]";
    return s;
}

inline void run_demo() {
    std::cout << "============================================================\n";
    std::cout << "  DEMO PHAN MO RONG: 4 BAI LUYEN TAP LEETCODE (C++17)\n";
    std::cout << "============================================================\n";

    // LC 912
    std::vector<int> lc912 = {5, 1, 1, 2, 0, 0, 9, -3, 7};
    std::cout << "\n[LeetCode 912 - Sort an Array]\n";
    std::cout << "  Input        : " << vec_to_str(lc912) << "\n";
    std::cout << "  MergeSort    : " << vec_to_str(sort_array_mergesort(lc912)) << "\n";
    std::cout << "  HeapSort     : " << vec_to_str(sort_array_heapsort(lc912)) << "\n";
    std::cout << "  QS-3Way      : " << vec_to_str(sort_array_quicksort_3way(lc912)) << "\n";

    // LC 215
    std::vector<int> lc215a = {3, 2, 1, 5, 6, 4};
    std::vector<int> lc215b = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    std::cout << "\n[LeetCode 215 - Kth Largest Element (QuickSelect 3-Way)]\n";
    std::cout << "  nums=" << vec_to_str(lc215a) << ", k=2 => "
              << find_kth_largest(lc215a, 2) << " (expected 5)\n";
    std::cout << "  nums=" << vec_to_str(lc215b) << ", k=4 => "
              << find_kth_largest(lc215b, 4) << " (expected 4)\n";

    // LC 75
    std::vector<int> lc75 = {2, 0, 2, 1, 1, 0, 1, 2, 0};
    std::cout << "\n[LeetCode 75 - Sort Colors (Dutch National Flag)]\n";
    std::cout << "  Input        : " << vec_to_str(lc75) << "\n";
    sort_colors(lc75);
    std::cout << "  Output       : " << vec_to_str(lc75) << "\n";

    // LC 50
    std::cout << "\n[LeetCode 50 - Pow(x, n) (Fast Exponentiation)]\n";
    std::cout << "  Pow(2.0, 10)       = " << my_pow_recursive(2.0, 10)
              << " (iter: " << my_pow_iterative(2.0, 10) << ")\n";
    std::cout << std::fixed << std::setprecision(6)
              << "  Pow(2.1, 3)        = " << my_pow_recursive(2.1, 3)
              << " (iter: " << my_pow_iterative(2.1, 3) << ")\n"
              << std::defaultfloat;
    std::cout << "  Pow(2.0, -2)       = " << my_pow_recursive(2.0, -2)
              << " (iter: " << my_pow_iterative(2.0, -2) << ")\n";
    std::cout << "  Pow(1.0, INT_MIN)  = " << my_pow_recursive(1.0, std::numeric_limits<int>::min())
              << " (handles overflow)\n";
}

} // namespace de5::leetcode
