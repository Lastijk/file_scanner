#pragma once

#include <string>
#include <atomic>
#include <cstdint>
#include "export.h"

namespace scanner {

    struct SCANNER_API ScanReport {
        uint64_t totalFiles{0};
        uint64_t maliciousFiles{0};
        uint64_t errors{0};
    };

    class SCANNER_API Scanner {
    public:
        Scanner(const std::string& baseCsvPath, const std::string& logPath);
        ~Scanner();

        ScanReport scanDirectory(const std::string& rootPath);

    private:
        struct Impl;
        Impl* p;
    };
}


