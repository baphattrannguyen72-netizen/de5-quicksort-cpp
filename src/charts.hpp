#pragma once

#include "benchmark.hpp"
#include "datasets.hpp"
#include "sorting.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace de5 {

namespace chart_detail {

inline std::string xml_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '&') out += "&amp;";
        else if (c == '<') out += "&lt;";
        else if (c == '>') out += "&gt;";
        else if (c == '"') out += "&quot;";
        else out.push_back(c);
    }
    return out;
}

inline std::string fmt1(double v) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << v;
    return oss.str();
}

inline std::string fmt_val(double v, double max_y, bool use_cmp) {
    std::ostringstream oss;
    if (use_cmp) {
        if (v >= 1e6) oss << std::fixed << std::setprecision(1) << (v / 1e6) << "M";
        else if (v >= 1e3) oss << std::fixed << std::setprecision(0) << (v / 1e3) << "K";
        else oss << std::fixed << std::setprecision(0) << v;
    } else {
        if (max_y >= 20.0) oss << std::fixed << std::setprecision(0) << v;
        else oss << std::fixed << std::setprecision(2) << v;
    }
    return oss.str();
}

inline std::map<std::string, std::string> algo_colors() {
    return {
        {"qs_fixed_lomuto", "#dc2626"},
        {"qs_fixed_hoare",  "#ea580c"},
        {"qs_rand_lomuto",  "#2563eb"},
        {"qs_rand_hoare",   "#0284c7"},
        {"qs_mot_lomuto",   "#7c3aed"},
        {"qs_mot_hoare",    "#9333ea"},
        {"qs_3way_rand",    "#059669"},
        {"qs_3way_mot",     "#0d9488"},
        {"mergesort",       "#d97706"},
        {"heapsort",        "#475569"},
    };
}

inline std::map<std::string, std::string> algo_dashes() {
    return {
        {"qs_fixed_lomuto", ""},
        {"qs_fixed_hoare",  "6,3"},
        {"qs_rand_lomuto",  ""},
        {"qs_rand_hoare",   "5,3"},
        {"qs_mot_lomuto",   ""},
        {"qs_mot_hoare",    "4,2"},
        {"qs_3way_rand",    ""},
        {"qs_3way_mot",     "6,2"},
        {"mergesort",       "8,3,2,3"},
        {"heapsort",        "2,3"},
    };
}

inline void save_grid_svg(const std::filesystem::path& output_path,
                          const std::string& title,
                          const std::string& subtitle,
                          const std::vector<BenchmarkRecord>& records,
                          const std::vector<AlgorithmDescriptor>& algos,
                          int max_size,
                          bool use_comparisons) {
    constexpr int W = 1200, H = 820;
    constexpr int pad_left = 40, pad_top = 92;
    constexpr int panel_w = 540, panel_h = 290, gap_x = 50, gap_y = 65;

    auto colors = algo_colors();
    auto dashes = algo_dashes();
    auto ds_list = all_dataset_types();

    std::ofstream ofs(output_path);
    ofs << "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " << W << " " << H
        << "\" width=\"" << W << "\" height=\"" << H << "\" font-family=\"Segoe UI, Arial, sans-serif\">\n";
    ofs << "<rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    ofs << "<text x=\"" << W / 2 << "\" y=\"34\" text-anchor=\"middle\" font-size=\"22\" font-weight=\"700\" fill=\"#0f172a\">"
        << xml_escape(title) << "</text>\n";
    ofs << "<text x=\"" << W / 2 << "\" y=\"58\" text-anchor=\"middle\" font-size=\"13\" fill=\"#475569\">"
        << xml_escape(subtitle) << "</text>\n";

    for (size_t p = 0; p < ds_list.size(); p++) {
        auto ds = ds_list[p];
        std::string key = dataset_key(ds);
        int col = static_cast<int>(p % 2), row = static_cast<int>(p / 2);
        int px = pad_left + col * (panel_w + gap_x) + 35;
        int py = pad_top + row * (panel_h + gap_y);

        std::vector<int> sizes;
        double max_y = 0.0;
        for (const auto& r : records) {
            if (r.dataset != key || r.size > max_size) continue;
            bool included = std::any_of(algos.begin(), algos.end(),
                                        [&](const AlgorithmDescriptor& a) { return a.id == r.algorithm_id; });
            if (!included) continue;
            if (std::find(sizes.begin(), sizes.end(), r.size) == sizes.end()) sizes.push_back(r.size);
            double v = use_comparisons ? static_cast<double>(r.comparisons) : r.mean_ms;
            if (v > max_y) max_y = v;
        }
        std::sort(sizes.begin(), sizes.end());
        if (sizes.empty()) continue;
        if (max_y <= 0.0) max_y = 1.0;
        max_y *= 1.12;

        ofs << "<rect x=\"" << px << "\" y=\"" << py << "\" width=\"" << panel_w << "\" height=\"" << panel_h
            << "\" fill=\"#f8fafc\" stroke=\"#cbd5e1\" stroke-width=\"1\" rx=\"4\"/>\n";
        ofs << "<text x=\"" << (px + panel_w / 2) << "\" y=\"" << (py - 10)
            << "\" text-anchor=\"middle\" font-size=\"15\" font-weight=\"600\" fill=\"#1e293b\">"
            << xml_escape(dataset_display_name(ds)) << "</text>\n";

        for (int t = 0; t <= 5; t++) {
            double val = max_y * t / 5.0;
            double y_pos = py + panel_h - (panel_h * t / 5.0);
            ofs << "<line x1=\"" << px << "\" y1=\"" << fmt1(y_pos) << "\" x2=\"" << (px + panel_w)
                << "\" y2=\"" << fmt1(y_pos) << "\" stroke=\"#e2e8f0\" stroke-width=\"1\"/>\n";
            ofs << "<text x=\"" << (px - 8) << "\" y=\"" << fmt1(y_pos + 4.0)
                << "\" text-anchor=\"end\" font-size=\"11\" fill=\"#475569\">"
                << fmt_val(val, max_y, use_comparisons) << "</text>\n";
        }

        for (size_t si = 0; si < sizes.size(); si++) {
            double x_pos = px + (sizes.size() == 1 ? panel_w / 2.0 : panel_w * si / static_cast<double>(sizes.size() - 1));
            ofs << "<line x1=\"" << fmt1(x_pos) << "\" y1=\"" << py << "\" x2=\"" << fmt1(x_pos)
                << "\" y2=\"" << (py + panel_h) << "\" stroke=\"#f1f5f9\" stroke-width=\"1\"/>\n";
            ofs << "<text x=\"" << fmt1(x_pos) << "\" y=\"" << (py + panel_h + 17)
                << "\" text-anchor=\"middle\" font-size=\"11\" fill=\"#475569\">"
                << fmt_commas(sizes[si]) << "</text>\n";
        }

        for (const auto& algo : algos) {
            std::string pts;
            std::string color = colors.count(algo.id) ? colors[algo.id] : "#334155";
            std::string dash = dashes.count(algo.id) ? dashes[algo.id] : "";
            int count = 0;

            for (size_t si = 0; si < sizes.size(); si++) {
                auto it = std::find_if(records.begin(), records.end(), [&](const BenchmarkRecord& r) {
                    return r.dataset == key && r.algorithm_id == algo.id && r.size == sizes[si];
                });
                if (it == records.end()) continue;
                double val = use_comparisons ? static_cast<double>(it->comparisons) : it->mean_ms;
                double x_pos = px + (sizes.size() == 1 ? panel_w / 2.0 : panel_w * si / static_cast<double>(sizes.size() - 1));
                double y_pos = py + panel_h - (val / max_y) * panel_h;
                if (count > 0) pts += " ";
                pts += fmt1(x_pos) + "," + fmt1(y_pos);
                count++;
                ofs << "<circle cx=\"" << fmt1(x_pos) << "\" cy=\"" << fmt1(y_pos) << "\" r=\"3.2\" fill=\"" << color << "\"/>\n";
            }

            if (count >= 2) {
                ofs << "<polyline fill=\"none\" stroke=\"" << color << "\" stroke-width=\"2.1\"";
                if (!dash.empty()) ofs << " stroke-dasharray=\"" << dash << "\"";
                ofs << " points=\"" << pts << "\"/>\n";
            }
        }
    }

    int legend_y = H - 38;
    int cols = 5;
    int item_w = (W - 60) / cols;
    for (size_t i = 0; i < algos.size(); i++) {
        const auto& algo = algos[i];
        int lx = 40 + static_cast<int>(i % cols) * item_w;
        int ly = legend_y + static_cast<int>(i / cols) * 20 - 10;
        std::string color = colors.count(algo.id) ? colors[algo.id] : "#334155";
        std::string dash = dashes.count(algo.id) ? dashes[algo.id] : "";
        ofs << "<line x1=\"" << lx << "\" y1=\"" << (ly - 4) << "\" x2=\"" << (lx + 24) << "\" y2=\"" << (ly - 4)
            << "\" stroke=\"" << color << "\" stroke-width=\"2.6\"";
        if (!dash.empty()) ofs << " stroke-dasharray=\"" << dash << "\"";
        ofs << "/>\n";
        ofs << "<text x=\"" << (lx + 30) << "\" y=\"" << ly << "\" font-size=\"11.5\" fill=\"#1e293b\">"
            << xml_escape(algo.display_name) << "</text>\n";
    }

    ofs << "</svg>\n";
}

inline void save_bar_svg(const std::filesystem::path& output_path,
                         const std::string& title,
                         const std::vector<BenchmarkRecord>& records,
                         const std::vector<AlgorithmDescriptor>& algos,
                         int target_size) {
    constexpr int W = 1200, H = 560;
    constexpr int pad_l = 70, pad_r = 30, pad_t = 80, pad_b = 110;
    int plot_w = W - pad_l - pad_r;
    int plot_h = H - pad_t - pad_b;

    auto colors = algo_colors();
    auto ds_list = all_dataset_types();

    double max_y = 0.0;
    for (const auto& r : records) {
        if (r.size != target_size) continue;
        bool inc = std::any_of(algos.begin(), algos.end(),
                               [&](const AlgorithmDescriptor& a) { return a.id == r.algorithm_id; });
        if (inc && r.mean_ms > max_y) max_y = r.mean_ms;
    }
    if (max_y <= 0.0) max_y = 1.0;
    max_y *= 1.15;

    std::ofstream ofs(output_path);
    ofs << "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " << W << " " << H
        << "\" width=\"" << W << "\" height=\"" << H << "\" font-family=\"Segoe UI, Arial, sans-serif\">\n";
    ofs << "<rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    ofs << "<text x=\"" << W / 2 << "\" y=\"38\" text-anchor=\"middle\" font-size=\"22\" font-weight=\"700\" fill=\"#0f172a\">"
        << xml_escape(title) << "</text>\n";
    ofs << "<text x=\"" << W / 2 << "\" y=\"60\" text-anchor=\"middle\" font-size=\"13\" fill=\"#475569\">"
        << "Truc Y: thoi gian chay trung binh (ms) — thap hon la nhanh hon (C++17 / MSVC -O2)</text>\n";

    ofs << "<rect x=\"" << pad_l << "\" y=\"" << pad_t << "\" width=\"" << plot_w << "\" height=\"" << plot_h
        << "\" fill=\"#f8fafc\" stroke=\"#cbd5e1\"/>\n";

    for (int t = 0; t <= 5; t++) {
        double val = max_y * t / 5.0;
        double y = pad_t + plot_h - plot_h * t / 5.0;
        ofs << "<line x1=\"" << pad_l << "\" y1=\"" << fmt1(y) << "\" x2=\"" << (pad_l + plot_w)
            << "\" y2=\"" << fmt1(y) << "\" stroke=\"#e2e8f0\"/>\n";
        ofs << "<text x=\"" << (pad_l - 8) << "\" y=\"" << fmt1(y + 4.0)
            << "\" text-anchor=\"end\" font-size=\"11.5\" fill=\"#475569\">"
            << std::fixed << std::setprecision(2) << val << "</text>\n";
    }

    double group_w = plot_w / static_cast<double>(ds_list.size());
    double inner_w = group_w - 36.0;
    double bar_w = inner_w / static_cast<double>(algos.size());

    for (size_t g = 0; g < ds_list.size(); g++) {
        auto ds = ds_list[g];
        std::string key = dataset_key(ds);
        double gx = pad_l + g * group_w + 18.0;
        ofs << "<text x=\"" << fmt1(gx + inner_w / 2.0) << "\" y=\"" << (pad_t + plot_h + 22)
            << "\" text-anchor=\"middle\" font-size=\"12.5\" font-weight=\"600\" fill=\"#1e293b\">"
            << xml_escape(dataset_display_name(ds)) << "</text>\n";

        for (size_t a = 0; a < algos.size(); a++) {
            const auto& algo = algos[a];
            auto it = std::find_if(records.begin(), records.end(), [&](const BenchmarkRecord& r) {
                return r.dataset == key && r.algorithm_id == algo.id && r.size == target_size;
            });
            if (it == records.end()) continue;
            double bh = (it->mean_ms / max_y) * plot_h;
            double bx = gx + a * bar_w + 2.0;
            double by = pad_t + plot_h - bh;
            std::string color = colors.count(algo.id) ? colors[algo.id] : "#334155";
            ofs << "<rect x=\"" << fmt1(bx) << "\" y=\"" << fmt1(by) << "\" width=\"" << fmt1(bar_w - 4.0)
                << "\" height=\"" << fmt1(bh) << "\" fill=\"" << color << "\" rx=\"2\"/>\n";
            std::ostringstream lbl;
            lbl << std::fixed << std::setprecision(2) << it->mean_ms;
            ofs << "<text x=\"" << fmt1(bx + (bar_w - 4.0) / 2.0) << "\" y=\"" << fmt1(by - 4.0)
                << "\" text-anchor=\"middle\" font-size=\"9\" fill=\"#334155\">" << lbl.str() << "</text>\n";
        }
    }

    int cols = 4;
    int item_w = (W - 80) / cols;
    for (size_t i = 0; i < algos.size(); i++) {
        const auto& algo = algos[i];
        int lx = 60 + static_cast<int>(i % cols) * item_w;
        int ly = H - 52 + static_cast<int>(i / cols) * 22;
        std::string color = colors.count(algo.id) ? colors[algo.id] : "#334155";
        ofs << "<rect x=\"" << lx << "\" y=\"" << (ly - 10) << "\" width=\"14\" height=\"12\" fill=\"" << color << "\" rx=\"2\"/>\n";
        ofs << "<text x=\"" << (lx + 20) << "\" y=\"" << ly << "\" font-size=\"11.5\" fill=\"#1e293b\">"
            << xml_escape(algo.display_name) << "</text>\n";
    }

    ofs << "</svg>\n";
}

} // namespace chart_detail

inline std::vector<BenchmarkRecord> load_csv_records(const std::filesystem::path& csv_path) {
    std::vector<BenchmarkRecord> out;
    std::ifstream ifs(csv_path);
    std::string line;
    std::getline(ifs, line); // header
    while (std::getline(ifs, line)) {
        if (line.empty()) continue;
        std::vector<std::string> cols;
        std::string cur;
        bool in_quotes = false;
        for (char c : line) {
            if (c == '"') in_quotes = !in_quotes;
            else if (c == ',' && !in_quotes) { cols.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        cols.push_back(cur);
        if (cols.size() < 12) continue;

        BenchmarkRecord r;
        r.dataset = cols[0];
        r.size = std::stoi(cols[1]);
        r.algorithm_id = cols[2];
        r.algorithm_name = cols[3];
        r.short_name = cols[4];
        r.repeats = std::stoi(cols[5]);
        r.mean_ms = std::stod(cols[6]);
        r.min_ms = std::stod(cols[7]);
        r.max_ms = std::stod(cols[8]);
        r.comparisons = std::stoll(cols[9]);
        r.swaps = std::stoll(cols[10]);
        r.max_stack_depth = std::stoi(cols[11]);
        out.push_back(r);
    }
    return out;
}

inline void generate_all_charts(const std::filesystem::path& results_dir,
                                const std::vector<BenchmarkRecord>& records) {
    auto chart_dir = results_dir / "charts";
    std::filesystem::create_directories(chart_dir);

    auto all_algos = get_all_algorithms();
    std::vector<AlgorithmDescriptor> fast_algos;
    for (const auto& a : all_algos) {
        if (!a.is_quadratic_worst_case) fast_algos.push_back(a);
    }

    chart_detail::save_grid_svg(
        chart_dir / "runtime_all_n10k.svg",
        "So sanh thoi gian chay (ms) — Tat ca 10 thuat toan C++17 (n = 1.000 .. 10.000)",
        "The hien ro su suy bien O(n^2) cua QuickSort chot co dinh tren Sorted/Reversed",
        records, all_algos, 10000, false);

    chart_detail::save_grid_svg(
        chart_dir / "runtime_nlogn_n50k.svg",
        "So sanh chi tiet nhom O(n log n) — C++17 toi n = 50.000",
        "Loai QS-Fixed de nhin ro Lomuto vs Hoare vs 3-Way vs MergeSort vs HeapSort",
        records, fast_algos, 50000, false);

    chart_detail::save_grid_svg(
        chart_dir / "comparisons_n10k.svg",
        "So sanh so phep so sanh (Comparisons) — C++17 (n = 1.000 .. 10.000)",
        "So sanh truc tiep voi ly thuyet O(n log n) va O(n^2)",
        records, all_algos, 10000, true);

    chart_detail::save_bar_svg(
        chart_dir / "bar_n50k_comparison.svg",
        "Thoi gian chay tai n = 50.000 (ms) tren 4 loai du lieu — C++17",
        records, fast_algos, 50000);
}

} // namespace de5
