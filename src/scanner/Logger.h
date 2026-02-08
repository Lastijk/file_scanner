#pragma once

#include <string>
#include <mutex>
#include <fstream>

namespace scanner {

class Logger {
public:
    explicit Logger(const std::string& logPath);
    ~Logger();

    void logFinding(const std::string& filePath, const std::string& md5Hex, const std::string& verdict);

private:
    std::mutex mutex;
    std::ofstream out;
};

}


