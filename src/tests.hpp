#pragma once

#include "datasets.hpp"
#include "leetcode.hpp"
#include "sorting.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace de5 {

inline int run_all_tests(bool verbose = true) {
    auto algorithms = get_all_algorithms();
    int passed = 0;
    int failed = 0;

    std::vector<int> three_way_stress(120);
    for (int i = 0; i < 120; i++) three_way_stress[i] = i % 3;

    std::vector<std::pair<std::string, std::vector<int>>> cases = {
        {"empty", {}},
        {"single", {42}},
        {"two_sorted", {1, 2}},
        {"two_rev", {2, 1}},
        {"two_equal", {7, 7}},
        {"all_equal", std::vector<int>(30, 5)},
        {"negatives", {-5, 3, -1, 0, -100, 99, 3, -5}},
        {"three_way_stress", three_way_stress},
        {"random_200", generate_dataset(DatasetType::Random, 200)},
        {"sorted_200", generate_dataset(DatasetType::Sorted, 200)},
        {"reversed_200", generate_dataset(DatasetType::Reversed, 200)},
        {"duplicates_200", generate_dataset(DatasetType::Duplicates, 200)},
    };

    auto check = [&](const std::string& name, bool cond) {
        if (cond) passed++;
        else {
            failed++;
            std::cout << "[FAIL] " << name << "\n";
        }
    };

    for (const auto& algo : algorithms) {
        for (const auto& [case_name, data] : cases) {
            auto expected = data;
            std::sort(expected.begin(), expected.end());

            auto actual_fast = data;
            algo.run_fast(actual_fast);
            check(algo.id + ".fast[" + case_name + "]", actual_fast == expected);

            auto actual_stats = data;
            auto stats = algo.run_instrumented(actual_stats);
            check(algo.id + ".stats[" + case_name + "]", actual_stats == expected);
            check(algo.id + ".stats_nonneg[" + case_name + "]",
                  stats.comparisons >= 0 && stats.swaps >= 0);
        }
    }

    // LeetCode 912
    std::vector<int> lc912_in = {5, 1, 1, 2, 0, 0, -4, 9};
    auto lc912_exp = lc912_in;
    std::sort(lc912_exp.begin(), lc912_exp.end());
    check("LC912.MergeSort", leetcode::sort_array_mergesort(lc912_in) == lc912_exp);
    check("LC912.HeapSort", leetcode::sort_array_heapsort(lc912_in) == lc912_exp);
    check("LC912.QS3Way", leetcode::sort_array_quicksort_3way(lc912_in) == lc912_exp);

    // LeetCode 215
    auto lc215 = generate_dataset(DatasetType::Duplicates, 150);
    auto lc215_sorted = lc215;
    std::sort(lc215_sorted.begin(), lc215_sorted.end());
    for (int k : {1, 2, 10, 75, 150}) {
        check("LC215.k=" + std::to_string(k),
              leetcode::find_kth_largest(lc215, k) == lc215_sorted[lc215_sorted.size() - k]);
    }
    check("LC215.sample1", leetcode::find_kth_largest({3, 2, 1, 5, 6, 4}, 2) == 5);
    check("LC215.sample2", leetcode::find_kth_largest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) == 4);

    // LeetCode 75
    std::vector<int> lc75 = {2, 0, 2, 1, 1, 0, 2, 2, 0, 1, 0};
    auto lc75_exp = lc75;
    std::sort(lc75_exp.begin(), lc75_exp.end());
    leetcode::sort_colors(lc75);
    check("LC75.SortColors", lc75 == lc75_exp);

    // LeetCode 50
    check("LC50.pow(2,10)", std::fabs(leetcode::my_pow_recursive(2.0, 10) - 1024.0) < 1e-9);
    check("LC50.pow(2,-2)", std::fabs(leetcode::my_pow_recursive(2.0, -2) - 0.25) < 1e-9);
    check("LC50.pow(2.1,3)", std::fabs(leetcode::my_pow_recursive(2.1, 3) - std::pow(2.1, 3)) < 1e-9);
    check("LC50.pow(1,INT_MIN)",
          std::fabs(leetcode::my_pow_recursive(1.0, std::numeric_limits<int>::min()) - 1.0) < 1e-9);
    check("LC50.iter(2,-3)", std::fabs(leetcode::my_pow_iterative(2.0, -3) - 0.125) < 1e-9);
    check("LC50.pow(0.5,5)", std::fabs(leetcode::my_pow_recursive(0.5, 5) - 0.03125) < 1e-9);

    if (verbose) {
        std::cout << "[UNIT TESTS] PASSED: " << passed << " | FAILED: " << failed << "\n";
    }
    return failed;
}

} // namespace de5
