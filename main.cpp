#include <iostream>
#include <string>
#include <chrono>
#include <filesystem>
#include "src/scanner/Scanner.h"

namespace fs = std::filesystem;

static void print_usage() {
    std::cout << "Usage: scanner --base <base.csv> --log <report.txt> --path <dir>" << std::endl;
}

int main(int argc, char** argv) {
    std::string basePath;
    std::string logPath;
    std::string scanPath;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--base" && i + 1 < argc) {
            basePath = argv[++i];
        } else if (arg == "--log" && i + 1 < argc) {
            logPath = argv[++i];
        } else if (arg == "--path" && i + 1 < argc) {
            scanPath = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            print_usage();
            return 0;
        } else {
            std::cerr << "Unknown or incomplete argument: " << arg << std::endl;
            print_usage();
            return 1;
        }
    }

    if (basePath.empty() || logPath.empty() || scanPath.empty()) {
        print_usage();
        return 1;
    }

    try {
        auto start = std::chrono::steady_clock::now();

        scanner::Scanner scanner(basePath, logPath);
        scanner::ScanReport report = scanner.scanDirectory(scanPath);

        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

        std::cout << "Processed files: " << report.totalFiles << std::endl;
        std::cout << "Malicious files: " << report.maliciousFiles << std::endl;
        std::cout << "Errors: " << report.errors << std::endl;
        std::cout << "Elapsed ms: " << ms << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return 2;
    }

    return 0;
}