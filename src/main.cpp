#include "benchmark.hpp"
#include "charts.hpp"
#include "datasets.hpp"
#include "leetcode.hpp"
#include "sorting.hpp"
#include "tests.hpp"

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace fs = std::filesystem;

static std::string trim_copy(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static std::string run_cmd_capture(const std::string& cmd) {
    std::string result;
#ifdef _WIN32
    FILE* pipe = _popen(cmd.c_str(), "r");
#else
    FILE* pipe = popen(cmd.c_str(), "r");
#endif
    if (!pipe) return "";
    char buf[256];
    while (fgets(buf, sizeof(buf), pipe) != nullptr) {
        result += buf;
    }
#ifdef _WIN32
    int rc = _pclose(pipe);
#else
    int rc = pclose(pipe);
#endif
    if (rc != 0) return "";
    return trim_copy(result);
}

static std::string try_git(const std::string& args) {
    std::vector<std::string> candidates = {
        "git " + args + " 2>NUL",
        "\"C:\\Program Files\\Git\\cmd\\git.exe\" " + args + " 2>NUL",
        "\"C:\\Program Files\\Microsoft Visual Studio\\18\\Insiders\\Common7\\IDE\\CommonExtensions\\Microsoft\\TeamFoundation\\Team Explorer\\Git\\cmd\\git.exe\" " + args + " 2>NUL",
        "\"C:\\Program Files\\Microsoft Visual Studio\\2022\\Community\\Common7\\IDE\\CommonExtensions\\Microsoft\\TeamFoundation\\Team Explorer\\Git\\cmd\\git.exe\" " + args + " 2>NUL",
    };
#ifndef _WIN32
    candidates = {"git " + args + " 2>/dev/null"};
#endif
    for (const auto& cmd : candidates) {
        std::string out = run_cmd_capture(cmd);
        if (!out.empty()) return out;
    }
    return "";
}

static std::string compiler_info() {
#if defined(_MSC_VER)
    std::ostringstream oss;
    oss << "MSVC " << _MSC_VER << " (C++17, Release /O2)";
    return oss.str();
#elif defined(__clang__)
    std::ostringstream oss;
    oss << "Clang " << __clang_major__ << "." << __clang_minor__ << " (C++17)";
    return oss.str();
#elif defined(__GNUC__)
    std::ostringstream oss;
    oss << "GCC " << __GNUC__ << "." << __GNUC_MINOR__ << " (C++17)";
    return oss.str();
#else
    return "C++17 Compiler";
#endif
}

static std::string current_timestamp() {
    std::time_t now = std::time(nullptr);
    std::tm tm_buf{};
#ifdef _WIN32
    localtime_s(&tm_buf, &now);
#else
    localtime_r(&now, &tm_buf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

static void print_environment(const std::function<void(const std::string&)>& log) {
    std::string commit = try_git("rev-parse HEAD");
    std::string branch = try_git("rev-parse --abbrev-ref HEAD");
    std::string status = try_git("status --short");

    unsigned int cores = std::thread::hardware_concurrency();
    double ram_gb = 0.0;
    std::string os_str = "Unknown OS";
#ifdef _WIN32
    os_str = "Microsoft Windows (x64)";
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (GlobalMemoryStatusEx(&mem)) {
        ram_gb = static_cast<double>(mem.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
    }
#elif defined(__linux__)
    os_str = "Linux";
#elif defined(__APPLE__)
    os_str = "macOS";
#endif

    log("============================================================");
    log("  THONG TIN MOI TRUONG & PHIEN BAN MA NGUON (COMMIT)");
    log("============================================================");
    log("  Thoi gian chay : " + current_timestamp());
    log("  He dieu hanh   : " + os_str);
    log("  So luong CPU   : " + std::to_string(cores) + " logical cores");
    if (ram_gb > 0.0) {
        std::ostringstream oss;
        oss << "  Bo nho RAM     : " << std::fixed << std::setprecision(1) << ram_gb << " GB";
        log(oss.str());
    }
    log("  Trinh bien dich: " + compiler_info());
    log("  Git Branch     : " + (branch.empty() ? "(chua khoi tao)" : branch));
    log("  Git Commit     : " + (commit.empty() ? "(chua khoi tao)" : commit));
    log(std::string("  Working Tree   : ") + (status.empty() ? "clean" : "modified"));
}

static fs::path find_project_root() {
    fs::path dir = fs::current_path();
    while (!dir.empty()) {
        if (fs::exists(dir / "CMakeLists.txt")) return dir;
        auto parent = dir.parent_path();
        if (parent == dir) break;
        dir = parent;
    }
    return fs::current_path();
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::string cmd = (argc > 1) ? argv[1] : "all";
    for (char& c : cmd) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

    fs::path root = find_project_root();
    fs::path data_dir = root / "data";
    fs::path results_dir = root / "results";
    fs::create_directories(results_dir);

    std::vector<std::string> log_lines;
    auto log = [&](const std::string& line) {
        std::cout << line << "\n";
        log_lines.push_back(line);
    };

    if (cmd == "env") {
        print_environment(log);
        return 0;
    }
    if (cmd == "test") {
        return de5::run_all_tests(true) == 0 ? 0 : 1;
    }
    if (cmd == "leetcode") {
        de5::leetcode::run_demo();
        return 0;
    }
    if (cmd == "charts") {
        auto csv_path = results_dir / "benchmark_results.csv";
        if (!fs::exists(csv_path)) {
            std::cerr << "[ERROR] Khong tim thay " << csv_path.string() << ". Hay chay benchmark truoc.\n";
            return 1;
        }
        auto records = de5::load_csv_records(csv_path);
        de5::generate_all_charts(results_dir, records);
        std::cout << "[OK] Da sinh 4 bieu do SVG trong: " << (results_dir / "charts").string() << "\n";
        return 0;
    }
    if (cmd == "benchmark") {
        print_environment(log);
        log("");
        de5::run_benchmarks(results_dir, data_dir, log);
        std::ofstream lf(results_dir / "run_log.txt");
        for (const auto& l : log_lines) lf << l << "\n";
        return 0;
    }
    if (cmd == "all") {
        print_environment(log);
        log("");
        int failed = de5::run_all_tests(false);
        log(std::string("[UNIT TESTS] ") + (failed == 0 ? "ALL PASSED" : "FAILED: " + std::to_string(failed))
            + " (10 thuat toan sap xep + 4 bai LeetCode)");
        if (failed != 0) return 1;
        log("");

        auto records = de5::run_benchmarks(results_dir, data_dir, log);
        de5::generate_all_charts(results_dir, records);
        log("[OK] Da sinh 4 bieu do SVG trong: " + (results_dir / "charts").string());
        log("");

        de5::leetcode::run_demo();

        std::ofstream lf(results_dir / "run_log.txt");
        for (const auto& l : log_lines) lf << l << "\n";
        std::cout << "\n[DONE] Log day du da luu tai: " << (results_dir / "run_log.txt").string() << "\n";
        return 0;
    }

    std::cout << "Cach dung: de5_quicksort [env|test|benchmark|charts|leetcode|all]\n";
    return 1;
}
