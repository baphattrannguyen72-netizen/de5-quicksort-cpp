#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace de5 {

struct SortStats {
    int64_t comparisons = 0;
    int64_t swaps = 0;
    int max_stack_depth = 0;
};

enum class PivotStrategy {
    FixedFirst,
    Random,
    MedianOfThree
};

enum class PartitionScheme {
    Lomuto,
    Hoare,
    ThreeWay
};

struct AlgorithmDescriptor {
    std::string id;
    std::string display_name;
    std::string short_name;
    std::string category;
    std::function<void(std::vector<int>&)> run_fast;
    std::function<SortStats(std::vector<int>&)> run_instrumented;
    bool is_quadratic_worst_case = false;
};

namespace detail {

constexpr uint32_t kDefaultSeed = 2026u;

inline int choose_pivot_fast(const std::vector<int>& a, int lo, int hi,
                             PivotStrategy strategy, std::mt19937& rng) {
    if (strategy == PivotStrategy::FixedFirst) {
        return lo;
    }
    if (strategy == PivotStrategy::Random) {
        std::uniform_int_distribution<int> dist(lo, hi);
        return dist(rng);
    }
    // Median-of-Three: lo, mid, hi
    int mid = lo + ((hi - lo) >> 1);
    int x = a[lo], y = a[mid], z = a[hi];
    if ((x <= y && y <= z) || (z <= y && y <= x)) return mid;
    if ((y <= x && x <= z) || (z <= x && x <= y)) return lo;
    return hi;
}

inline int choose_pivot_stats(const std::vector<int>& a, int lo, int hi,
                              PivotStrategy strategy, std::mt19937& rng,
                              SortStats& stats) {
    if (strategy == PivotStrategy::FixedFirst) {
        return lo;
    }
    if (strategy == PivotStrategy::Random) {
        std::uniform_int_distribution<int> dist(lo, hi);
        return dist(rng);
    }
    int mid = lo + ((hi - lo) >> 1);
    int x = a[lo], y = a[mid], z = a[hi];
    stats.comparisons++;
    if (x < y) {
        stats.comparisons++;
        if (y < z) return mid;
        stats.comparisons++;
        return (x < z) ? hi : lo;
    } else {
        stats.comparisons++;
        if (x < z) return lo;
        stats.comparisons++;
        return (y < z) ? hi : mid;
    }
}

// ============================================================================
// 1. QUICKSORT (FAST - khong co chi phi dem thong ke)
// Khu de quy duoi: luon de quy nhanh NHO truoc, lap nhanh LON -> stack O(log n)
// ============================================================================
inline void quicksort_range_fast(std::vector<int>& a, int lo, int hi,
                                 PivotStrategy pivot_strategy,
                                 PartitionScheme scheme,
                                 std::mt19937& rng) {
    while (lo < hi) {
        if (scheme == PartitionScheme::ThreeWay) {
            int p_idx = choose_pivot_fast(a, lo, hi, pivot_strategy, rng);
            int pivot = a[p_idx];
            if (p_idx != lo) std::swap(a[lo], a[p_idx]);

            // Dutch National Flag: [lo..lt-1] < pivot, [lt..gt] == pivot, [gt+1..hi] > pivot
            int lt = lo, i = lo + 1, gt = hi;
            while (i <= gt) {
                if (a[i] < pivot) {
                    std::swap(a[lt++], a[i++]);
                } else if (a[i] > pivot) {
                    std::swap(a[i], a[gt--]);
                } else {
                    i++;
                }
            }

            if (lt - lo < hi - gt) {
                quicksort_range_fast(a, lo, lt - 1, pivot_strategy, scheme, rng);
                lo = gt + 1;
            } else {
                quicksort_range_fast(a, gt + 1, hi, pivot_strategy, scheme, rng);
                hi = lt - 1;
            }
        } else if (scheme == PartitionScheme::Lomuto) {
            int p_idx = choose_pivot_fast(a, lo, hi, pivot_strategy, rng);
            if (p_idx != hi) std::swap(a[p_idx], a[hi]);
            int pivot = a[hi];

            int i = lo - 1;
            for (int j = lo; j < hi; j++) {
                if (a[j] <= pivot) {
                    i++;
                    if (i != j) std::swap(a[i], a[j]);
                }
            }
            int p = i + 1;
            if (p != hi) std::swap(a[p], a[hi]);

            if (p - lo < hi - p) {
                quicksort_range_fast(a, lo, p - 1, pivot_strategy, scheme, rng);
                lo = p + 1;
            } else {
                quicksort_range_fast(a, p + 1, hi, pivot_strategy, scheme, rng);
                hi = p - 1;
            }
        } else { // Hoare
            int p_idx = choose_pivot_fast(a, lo, hi, pivot_strategy, rng);
            // Dua chot ve a[lo] dam bao lo <= j < hi (khong bao gio lap vo han)
            if (p_idx != lo) std::swap(a[lo], a[p_idx]);
            int pivot = a[lo];

            int i = lo - 1;
            int j = hi + 1;
            while (true) {
                do { i++; } while (a[i] < pivot);
                do { j--; } while (a[j] > pivot);
                if (i >= j) break;
                std::swap(a[i], a[j]);
            }

            if (j - lo < hi - (j + 1)) {
                quicksort_range_fast(a, lo, j, pivot_strategy, scheme, rng);
                lo = j + 1;
            } else {
                quicksort_range_fast(a, j + 1, hi, pivot_strategy, scheme, rng);
                hi = j;
            }
        }
    }
}

// ============================================================================
// 2. QUICKSORT (INSTRUMENTED - dem so sanh, hoan doi, chieu sau stack)
// ============================================================================
inline void quicksort_range_stats(std::vector<int>& a, int lo, int hi,
                                  PivotStrategy pivot_strategy,
                                  PartitionScheme scheme,
                                  std::mt19937& rng,
                                  SortStats& stats,
                                  int depth) {
    while (lo < hi) {
        if (depth > stats.max_stack_depth) stats.max_stack_depth = depth;

        if (scheme == PartitionScheme::ThreeWay) {
            int p_idx = choose_pivot_stats(a, lo, hi, pivot_strategy, rng, stats);
            int pivot = a[p_idx];
            if (p_idx != lo) { std::swap(a[lo], a[p_idx]); stats.swaps++; }

            int lt = lo, i = lo + 1, gt = hi;
            while (i <= gt) {
                stats.comparisons++;
                if (a[i] < pivot) {
                    if (lt != i) { std::swap(a[lt], a[i]); stats.swaps++; }
                    lt++;
                    i++;
                } else {
                    stats.comparisons++;
                    if (a[i] > pivot) {
                        if (i != gt) { std::swap(a[i], a[gt]); stats.swaps++; }
                        gt--;
                    } else {
                        i++;
                    }
                }
            }

            if (lt - lo < hi - gt) {
                quicksort_range_stats(a, lo, lt - 1, pivot_strategy, scheme, rng, stats, depth + 1);
                lo = gt + 1;
            } else {
                quicksort_range_stats(a, gt + 1, hi, pivot_strategy, scheme, rng, stats, depth + 1);
                hi = lt - 1;
            }
        } else if (scheme == PartitionScheme::Lomuto) {
            int p_idx = choose_pivot_stats(a, lo, hi, pivot_strategy, rng, stats);
            if (p_idx != hi) { std::swap(a[p_idx], a[hi]); stats.swaps++; }
            int pivot = a[hi];

            int i = lo - 1;
            for (int j = lo; j < hi; j++) {
                stats.comparisons++;
                if (a[j] <= pivot) {
                    i++;
                    if (i != j) { std::swap(a[i], a[j]); stats.swaps++; }
                }
            }
            int p = i + 1;
            if (p != hi) { std::swap(a[p], a[hi]); stats.swaps++; }

            if (p - lo < hi - p) {
                quicksort_range_stats(a, lo, p - 1, pivot_strategy, scheme, rng, stats, depth + 1);
                lo = p + 1;
            } else {
                quicksort_range_stats(a, p + 1, hi, pivot_strategy, scheme, rng, stats, depth + 1);
                hi = p - 1;
            }
        } else { // Hoare
            int p_idx = choose_pivot_stats(a, lo, hi, pivot_strategy, rng, stats);
            if (p_idx != lo) { std::swap(a[lo], a[p_idx]); stats.swaps++; }
            int pivot = a[lo];

            int i = lo - 1;
            int j = hi + 1;
            while (true) {
                do { i++; stats.comparisons++; } while (a[i] < pivot);
                do { j--; stats.comparisons++; } while (a[j] > pivot);
                if (i >= j) break;
                std::swap(a[i], a[j]);
                stats.swaps++;
            }

            if (j - lo < hi - (j + 1)) {
                quicksort_range_stats(a, lo, j, pivot_strategy, scheme, rng, stats, depth + 1);
                lo = j + 1;
            } else {
                quicksort_range_stats(a, j + 1, hi, pivot_strategy, scheme, rng, stats, depth + 1);
                hi = j;
            }
        }
    }
}

// ============================================================================
// 3. MERGESORT (Top-down, 1 mang tam dung chung + bo qua neu da co thu tu)
// ============================================================================
inline void mergesort_range_fast(std::vector<int>& a, std::vector<int>& buf, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + ((hi - lo) >> 1);
    mergesort_range_fast(a, buf, lo, mid);
    mergesort_range_fast(a, buf, mid + 1, hi);

    if (a[mid] <= a[mid + 1]) return;

    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        buf[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    }
    while (i <= mid) buf[k++] = a[i++];
    while (j <= hi) buf[k++] = a[j++];
    std::copy(buf.begin() + lo, buf.begin() + hi + 1, a.begin() + lo);
}

inline void mergesort_range_stats(std::vector<int>& a, std::vector<int>& buf,
                                  int lo, int hi, SortStats& stats, int depth) {
    if (lo >= hi) return;
    if (depth > stats.max_stack_depth) stats.max_stack_depth = depth;

    int mid = lo + ((hi - lo) >> 1);
    mergesort_range_stats(a, buf, lo, mid, stats, depth + 1);
    mergesort_range_stats(a, buf, mid + 1, hi, stats, depth + 1);

    stats.comparisons++;
    if (a[mid] <= a[mid + 1]) return;

    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        stats.comparisons++;
        if (a[i] <= a[j]) buf[k++] = a[i++];
        else buf[k++] = a[j++];
        stats.swaps++; // dem so lan ghi phan tu khi tron
    }
    while (i <= mid) { buf[k++] = a[i++]; stats.swaps++; }
    while (j <= hi) { buf[k++] = a[j++]; stats.swaps++; }
    std::copy(buf.begin() + lo, buf.begin() + hi + 1, a.begin() + lo);
}

// ============================================================================
// 4. HEAPSORT (In-place max-heap, iterative -> stack O(1))
// ============================================================================
inline void sift_down_fast(std::vector<int>& a, int root, int heap_size) {
    while (true) {
        int left = 2 * root + 1;
        if (left >= heap_size) break;
        int largest = left;
        int right = left + 1;
        if (right < heap_size && a[right] > a[left]) largest = right;
        if (a[root] >= a[largest]) break;
        std::swap(a[root], a[largest]);
        root = largest;
    }
}

inline void sift_down_stats(std::vector<int>& a, int root, int heap_size, SortStats& stats) {
    while (true) {
        int left = 2 * root + 1;
        if (left >= heap_size) break;
        int largest = left;
        int right = left + 1;
        if (right < heap_size) {
            stats.comparisons++;
            if (a[right] > a[left]) largest = right;
        }
        stats.comparisons++;
        if (a[root] >= a[largest]) break;
        std::swap(a[root], a[largest]);
        stats.swaps++;
        root = largest;
    }
}

} // namespace detail

inline void quick_sort(std::vector<int>& a, PivotStrategy pivot,
                       PartitionScheme scheme, uint32_t seed = detail::kDefaultSeed) {
    if (a.size() <= 1) return;
    std::mt19937 rng(seed);
    detail::quicksort_range_fast(a, 0, static_cast<int>(a.size()) - 1, pivot, scheme, rng);
}

inline SortStats quick_sort_stats(std::vector<int>& a, PivotStrategy pivot,
                                  PartitionScheme scheme, uint32_t seed = detail::kDefaultSeed) {
    SortStats stats;
    if (a.size() <= 1) return stats;
    std::mt19937 rng(seed);
    detail::quicksort_range_stats(a, 0, static_cast<int>(a.size()) - 1, pivot, scheme, rng, stats, 1);
    return stats;
}

inline void merge_sort(std::vector<int>& a) {
    if (a.size() <= 1) return;
    std::vector<int> buf(a.size());
    detail::mergesort_range_fast(a, buf, 0, static_cast<int>(a.size()) - 1);
}

inline SortStats merge_sort_stats(std::vector<int>& a) {
    SortStats stats;
    if (a.size() <= 1) return stats;
    std::vector<int> buf(a.size());
    detail::mergesort_range_stats(a, buf, 0, static_cast<int>(a.size()) - 1, stats, 1);
    return stats;
}

inline void heap_sort(std::vector<int>& a) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return;
    for (int i = n / 2 - 1; i >= 0; i--) detail::sift_down_fast(a, i, n);
    for (int end = n - 1; end > 0; end--) {
        std::swap(a[0], a[end]);
        detail::sift_down_fast(a, 0, end);
    }
}

inline SortStats heap_sort_stats(std::vector<int>& a) {
    SortStats stats;
    stats.max_stack_depth = 1;
    int n = static_cast<int>(a.size());
    if (n <= 1) return stats;
    for (int i = n / 2 - 1; i >= 0; i--) detail::sift_down_stats(a, i, n, stats);
    for (int end = n - 1; end > 0; end--) {
        std::swap(a[0], a[end]);
        stats.swaps++;
        detail::sift_down_stats(a, 0, end, stats);
    }
    return stats;
}

inline std::vector<AlgorithmDescriptor> get_all_algorithms() {
    return {
        {"qs_fixed_lomuto", "QuickSort (Fixed + Lomuto)",   "QS-Fix-Lom",  "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::FixedFirst, PartitionScheme::Lomuto); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::FixedFirst, PartitionScheme::Lomuto); },
            true},
        {"qs_fixed_hoare",  "QuickSort (Fixed + Hoare)",    "QS-Fix-Hoa",  "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::FixedFirst, PartitionScheme::Hoare); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::FixedFirst, PartitionScheme::Hoare); },
            true},
        {"qs_rand_lomuto",  "QuickSort (Random + Lomuto)",  "QS-Rnd-Lom",  "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::Random, PartitionScheme::Lomuto); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::Random, PartitionScheme::Lomuto); },
            false},
        {"qs_rand_hoare",   "QuickSort (Random + Hoare)",   "QS-Rnd-Hoa",  "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::Random, PartitionScheme::Hoare); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::Random, PartitionScheme::Hoare); },
            false},
        {"qs_mot_lomuto",   "QuickSort (Median3 + Lomuto)", "QS-Mot-Lom",  "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::MedianOfThree, PartitionScheme::Lomuto); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::MedianOfThree, PartitionScheme::Lomuto); },
            false},
        {"qs_mot_hoare",    "QuickSort (Median3 + Hoare)",  "QS-Mot-Hoa",  "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::MedianOfThree, PartitionScheme::Hoare); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::MedianOfThree, PartitionScheme::Hoare); },
            false},
        {"qs_3way_rand",    "QuickSort (Random + 3-Way)",   "QS-Rnd-3Way", "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::Random, PartitionScheme::ThreeWay); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::Random, PartitionScheme::ThreeWay); },
            false},
        {"qs_3way_mot",     "QuickSort (Median3 + 3-Way)",  "QS-Mot-3Way", "QuickSort",
            [](std::vector<int>& a) { quick_sort(a, PivotStrategy::MedianOfThree, PartitionScheme::ThreeWay); },
            [](std::vector<int>& a) { return quick_sort_stats(a, PivotStrategy::MedianOfThree, PartitionScheme::ThreeWay); },
            false},
        {"mergesort",       "MergeSort",                    "MergeSort",   "Baseline",
            [](std::vector<int>& a) { merge_sort(a); },
            [](std::vector<int>& a) { return merge_sort_stats(a); },
            false},
        {"heapsort",        "HeapSort",                     "HeapSort",    "Baseline",
            [](std::vector<int>& a) { heap_sort(a); },
            [](std::vector<int>& a) { return heap_sort_stats(a); },
            false},
    };
}

} // namespace de5
