#pragma once

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>

namespace de5 {

constexpr uint32_t kBaseSeed = 42u;

enum class DatasetType {
    Random = 0,
    Sorted = 1,
    Reversed = 2,
    Duplicates = 3
};

inline std::vector<DatasetType> all_dataset_types() {
    return {
        DatasetType::Random,
        DatasetType::Sorted,
        DatasetType::Reversed,
        DatasetType::Duplicates
    };
}

inline std::string dataset_display_name(DatasetType t) {
    switch (t) {
        case DatasetType::Random:     return "Ngau nhien (Random)";
        case DatasetType::Sorted:     return "Da sap xep (Sorted)";
        case DatasetType::Reversed:   return "Sap xep nguoc (Reversed)";
        case DatasetType::Duplicates: return "Nhieu trung lap (Duplicates)";
    }
    return "Unknown";
}

inline std::string dataset_key(DatasetType t) {
    switch (t) {
        case DatasetType::Random:     return "random";
        case DatasetType::Sorted:     return "sorted";
        case DatasetType::Reversed:   return "reversed";
        case DatasetType::Duplicates: return "duplicates";
    }
    return "unknown";
}

inline std::vector<int> generate_dataset(DatasetType t, int n, int seed_offset = 0) {
    std::vector<int> arr(static_cast<size_t>(n));
    uint32_t seed = kBaseSeed + static_cast<uint32_t>(seed_offset * 1000)
                  + static_cast<uint32_t>(t) * 97u + static_cast<uint32_t>(n);
    std::mt19937 rng(seed);

    switch (t) {
        case DatasetType::Random: {
            int max_val = std::max(10, n * 10) - 1;
            std::uniform_int_distribution<int> dist(0, max_val);
            for (int i = 0; i < n; i++) arr[i] = dist(rng);
            break;
        }
        case DatasetType::Sorted:
            for (int i = 0; i < n; i++) arr[i] = i;
            break;
        case DatasetType::Reversed:
            for (int i = 0; i < n; i++) arr[i] = n - i;
            break;
        case DatasetType::Duplicates: {
            std::uniform_int_distribution<int> dist(0, 9);
            for (int i = 0; i < n; i++) arr[i] = dist(rng);
            break;
        }
    }
    return arr;
}

inline void save_sample_datasets(const std::filesystem::path& data_dir) {
    std::filesystem::create_directories(data_dir);
    constexpr int kSampleSize = 100;

    for (auto t : all_dataset_types()) {
        auto sample = generate_dataset(t, kSampleSize);
        auto path = data_dir / ("sample_" + dataset_key(t) + "_n100.txt");
        std::ofstream ofs(path);
        for (size_t i = 0; i < sample.size(); i++) {
            if (i > 0) ofs << ' ';
            ofs << sample[i];
        }
        ofs << '\n';
    }

    std::ofstream manifest(data_dir / "manifest.txt");
    manifest << "# Dataset Manifest - De 5: QuickSort (C++17)\n"
             << "BaseSeed = " << kBaseSeed << "\n"
             << "SampleSize = " << kSampleSize << "\n"
             << "DatasetTypes:\n"
             << "  - random     : int[n], uniform in [0, 10*n)\n"
             << "  - sorted     : int[n], [0, 1, ..., n-1]\n"
             << "  - reversed   : int[n], [n, n-1, ..., 1]\n"
             << "  - duplicates : int[n], uniform in [0, 10) (10 distinct keys)\n"
             << "BenchmarkSizes:\n"
             << "  - Standard (all 10 algorithms): 1000, 2000, 5000, 10000\n"
             << "  - Extended (O(n log n) algorithms): 25000, 50000\n";
}

} // namespace de5
