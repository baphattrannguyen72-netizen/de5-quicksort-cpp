#pragma once

#include "datasets.hpp"
#include "sorting.hpp"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace de5 {

struct BenchmarkRecord {
    std::string dataset;
    int size = 0;
    std::string algorithm_id;
    std::string algorithm_name;
    std::string short_name;
    int repeats = 0;
    double mean_ms = 0.0;
    double min_ms = 0.0;
    double max_ms = 0.0;
    int64_t comparisons = 0;
    int64_t swaps = 0;
    int max_stack_depth = 0;
};

inline std::string fmt_commas(int64_t value) {
    std::string s = std::to_string(value);
    std::string out;
    int count = 0;
    for (int i = static_cast<int>(s.size()) - 1; i >= 0; i--) {
        if (s[i] != '-' && count > 0 && count % 3 == 0) out.push_back(',');
        out.push_back(s[i]);
        if (s[i] != '-') count++;
    }
    std::reverse(out.begin(), out.end());
    return out;
}

inline void save_csv(const std::filesystem::path& path, const std::vector<BenchmarkRecord>& records) {
    std::ofstream ofs(path);
    ofs << "dataset,size,algorithm_id,algorithm_name,short_name,repeats,mean_ms,min_ms,max_ms,comparisons,swaps,max_stack_depth\n";
    ofs << std::fixed << std::setprecision(4);
    for (const auto& r : records) {
        ofs << r.dataset << ","
            << r.size << ","
            << r.algorithm_id << ","
            << "\"" << r.algorithm_name << "\","
            << r.short_name << ","
            << r.repeats << ","
            << r.mean_ms << ","
            << r.min_ms << ","
            << r.max_ms << ","
            << r.comparisons << ","
            << r.swaps << ","
            << r.max_stack_depth << "\n";
    }
}

inline void save_json(const std::filesystem::path& path, const std::vector<BenchmarkRecord>& records) {
    std::ofstream ofs(path);
    ofs << "[\n" << std::fixed << std::setprecision(4);
    for (size_t i = 0; i < records.size(); i++) {
        const auto& r = records[i];
        ofs << "  {\n"
            << "    \"dataset\": \"" << r.dataset << "\",\n"
            << "    \"size\": " << r.size << ",\n"
            << "    \"algorithm_id\": \"" << r.algorithm_id << "\",\n"
            << "    \"algorithm_name\": \"" << r.algorithm_name << "\",\n"
            << "    \"short_name\": \"" << r.short_name << "\",\n"
            << "    \"repeats\": " << r.repeats << ",\n"
            << "    \"mean_ms\": " << r.mean_ms << ",\n"
            << "    \"min_ms\": " << r.min_ms << ",\n"
            << "    \"max_ms\": " << r.max_ms << ",\n"
            << "    \"comparisons\": " << r.comparisons << ",\n"
            << "    \"swaps\": " << r.swaps << ",\n"
            << "    \"max_stack_depth\": " << r.max_stack_depth << "\n"
            << "  }" << (i + 1 < records.size() ? "," : "") << "\n";
    }
    ofs << "]\n";
}

inline void save_markdown_tables(const std::filesystem::path& path, const std::vector<BenchmarkRecord>& records) {
    auto algorithms = get_all_algorithms();
    std::ofstream ofs(path);
    ofs << "# Bang so lieu thuc nghiem C++17 (tu dong sinh tu benchmark_results.csv)\n\n";
    ofs << std::fixed << std::setprecision(3);

    for (auto ds : all_dataset_types()) {
        std::string key = dataset_key(ds);
        std::vector<int> sizes = {1000, 2000, 5000, 10000, 25000, 50000};

        ofs << "## " << dataset_display_name(ds) << " — Thoi gian chay trung binh (ms)\n\n";
        ofs << "| Thuat toan |";
        for (int n : sizes) ofs << " n=" << fmt_commas(n) << " |";
        ofs << "\n| :--- |";
        for (size_t i = 0; i < sizes.size(); i++) ofs << " ---: |";
        ofs << "\n";

        for (const auto& algo : algorithms) {
            ofs << "| " << algo.display_name << " |";
            for (int n : sizes) {
                auto it = std::find_if(records.begin(), records.end(), [&](const BenchmarkRecord& r) {
                    return r.dataset == key && r.size == n && r.algorithm_id == algo.id;
                });
                if (it == records.end()) ofs << " *(bo qua)* |";
                else ofs << " " << it->mean_ms << " |";
            }
            ofs << "\n";
        }

        ofs << "\n### " << dataset_display_name(ds) << " — Chi tiet tai n = 10,000\n\n";
        ofs << "| Thuat toan | Thoi gian (ms) | So phep so sanh | So phep hoan doi/ghi | Do sau stack (TCO) |\n";
        ofs << "| :--- | ---: | ---: | ---: | ---: |\n";
        for (const auto& algo : algorithms) {
            auto it = std::find_if(records.begin(), records.end(), [&](const BenchmarkRecord& r) {
                return r.dataset == key && r.size == 10000 && r.algorithm_id == algo.id;
            });
            if (it == records.end()) continue;
            ofs << "| " << algo.display_name << " | " << it->mean_ms
                << " | " << fmt_commas(it->comparisons)
                << " | " << fmt_commas(it->swaps)
                << " | " << it->max_stack_depth << " |\n";
        }
        ofs << "\n";
    }
}

inline std::vector<BenchmarkRecord> run_benchmarks(const std::filesystem::path& results_dir,
                                                   const std::filesystem::path& data_dir,
                                                   const std::function<void(const std::string&)>& log) {
    std::filesystem::create_directories(results_dir);
    save_sample_datasets(data_dir);

    auto algorithms = get_all_algorithms();
    std::vector<BenchmarkRecord> records;

    std::vector<int> standard_sizes = {1000, 2000, 5000, 10000};
    std::vector<int> extended_sizes = {25000, 50000};

    log("============================================================");
    log("  BAT DAU THUC NGHIEM SO SANH QUICKSORT, MERGESORT, HEAPSORT");
    log("  Ngon ngu: C++17 | BaseSeed = " + std::to_string(kBaseSeed));
    log("  StandardSizes (all 10 algos)   : 1000, 2000, 5000, 10000");
    log("  ExtendedSizes (non-O(n^2) only): 25000, 50000");
    log("============================================================");

    // Warmup CPU/cache
    for (const auto& algo : algorithms) {
        auto warm = generate_dataset(DatasetType::Random, 512);
        algo.run_fast(warm);
    }

    auto run_batch = [&](DatasetType ds, int n, int repeats, bool skip_quad) {
        auto base = generate_dataset(ds, n);
        auto expected = base;
        std::sort(expected.begin(), expected.end());

        std::ostringstream hdr;
        hdr << "  [n = " << std::setw(5) << n << ", repeats = " << repeats << "]";
        log(hdr.str());

        for (const auto& algo : algorithms) {
            if (skip_quad && algo.is_quadratic_worst_case) continue;

            int eff_repeats = (algo.is_quadratic_worst_case && n >= 10000 &&
                               (ds == DatasetType::Sorted || ds == DatasetType::Reversed))
                              ? 1 : repeats;

            std::vector<double> times;
            times.reserve(eff_repeats);
            for (int r = 0; r < eff_repeats; r++) {
                auto arr = base;
                auto t0 = std::chrono::steady_clock::now();
                algo.run_fast(arr);
                auto t1 = std::chrono::steady_clock::now();
                double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
                times.push_back(ms);

                if (r == 0 && arr != expected) {
                    throw std::runtime_error("Ket qua sai: " + algo.id);
                }
            }

            auto stats_arr = base;
            auto stats = algo.run_instrumented(stats_arr);
            if (stats_arr != expected) {
                throw std::runtime_error("Ket qua sai (stats): " + algo.id);
            }

            double sum = std::accumulate(times.begin(), times.end(), 0.0);
            BenchmarkRecord rec;
            rec.dataset = dataset_key(ds);
            rec.size = n;
            rec.algorithm_id = algo.id;
            rec.algorithm_name = algo.display_name;
            rec.short_name = algo.short_name;
            rec.repeats = eff_repeats;
            rec.mean_ms = sum / static_cast<double>(times.size());
            rec.min_ms = *std::min_element(times.begin(), times.end());
            rec.max_ms = *std::max_element(times.begin(), times.end());
            rec.comparisons = stats.comparisons;
            rec.swaps = stats.swaps;
            rec.max_stack_depth = stats.max_stack_depth;
            records.push_back(rec);

            std::ostringstream row;
            row << "    " << std::left << std::setw(13) << algo.short_name << std::right
                << " | time=" << std::setw(8) << std::fixed << std::setprecision(3) << rec.mean_ms << " ms"
                << " | cmp=" << std::setw(11) << fmt_commas(rec.comparisons)
                << " | swap=" << std::setw(11) << fmt_commas(rec.swaps)
                << " | depth=" << std::setw(3) << rec.max_stack_depth;
            log(row.str());
        }
    };

    for (auto ds : all_dataset_types()) {
        log("\n--- Dataset: " + dataset_display_name(ds) + " ---");
        for (int n : standard_sizes) {
            int repeats = (n <= 2000) ? 7 : 5;
            run_batch(ds, n, repeats, false);
        }
    }

    log("\n=== MO RONG KICH THUOC LON (n = 25000, 50000 - bo QS-Fixed tren Sorted/Reversed) ===");
    for (auto ds : all_dataset_types()) {
        log("\n--- Dataset (Extended): " + dataset_display_name(ds) + " ---");
        bool skip_quad = (ds == DatasetType::Sorted || ds == DatasetType::Reversed);
        for (int n : extended_sizes) {
            run_batch(ds, n, 3, skip_quad);
        }
    }

    save_csv(results_dir / "benchmark_results.csv", records);
    save_json(results_dir / "benchmark_results.json", records);
    save_markdown_tables(results_dir / "summary_tables.md", records);

    log("\n[OK] Da luu " + std::to_string(records.size()) + " dong ket qua vao thu muc: " + results_dir.string());
    return records;
}

} // namespace de5
