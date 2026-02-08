#include "Logger.h"

#include <stdexcept>

namespace scanner {

    Logger::Logger(const std::string& logPath) : out(logPath, std::ios::out | std::ios::app) {
        if (!out.is_open()) {
            throw std::runtime_error("Failed to open log file: " + logPath);
        }
    }

    Logger::~Logger() {
        out.flush();
    }

    void Logger::logFinding(const std::string& filePath, const std::string& md5Hex, const std::string& verdict) {
        std::lock_guard<std::mutex> lock(mutex);
        out << filePath << ";" << md5Hex << ";" << verdict << "\n";
        out.flush();
    }
}



