#include "Scanner.h"
#include "HashDatabase.h"
#include "Logger.h"
#include "Md5.h"

#include <filesystem>
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <fstream>
#include <atomic>

namespace fs = std::filesystem;

namespace scanner {

struct Scanner::Impl {
    HashDatabase db;
    Logger logger;

    explicit Impl(const std::string& baseCsv, const std::string& logPath)
        : db(baseCsv), logger(logPath) {}

    static std::string md5File(const fs::path& p, std::error_code& ec) {
        ec.clear();
        std::ifstream in(p, std::ios::binary);
        if (!in.is_open()) { ec = std::make_error_code(std::errc::permission_denied); return {}; }
        Md5 md5;
        const size_t BUF = 1 << 20;
        std::vector<char> buffer(BUF);
        while (in) {
            in.read(buffer.data(), buffer.size());
            std::streamsize got = in.gcount();
            if (got > 0) md5.update(buffer.data(), static_cast<size_t>(got));
        }
        return md5.finalHex();
    }
};

Scanner::Scanner(const std::string& baseCsvPath, const std::string& logPath)
    : p(new Impl(baseCsvPath, logPath)) {}

Scanner::~Scanner() { delete p; }

ScanReport Scanner::scanDirectory(const std::string& rootPath) {
    ScanReport report;

    std::atomic<bool> done{false};
    std::mutex qMutex;
    std::condition_variable cv;
    std::queue<fs::path> files;
    std::mutex reportMutex;

    std::thread producer([&](){
        std::error_code ec;
        for (fs::recursive_directory_iterator it(rootPath, fs::directory_options::skip_permission_denied, ec), end; it != end; it.increment(ec)) {
            if (ec) { std::lock_guard<std::mutex> lk(reportMutex); report.errors++; ec.clear(); continue; }
            if (it->is_regular_file(ec)) {
                if (ec) { std::lock_guard<std::mutex> lk(reportMutex); report.errors++; ec.clear(); continue; }
                std::lock_guard<std::mutex> lock(qMutex);
                files.push(it->path());
                cv.notify_one();
            }
        }
        done = true;
        cv.notify_all();
    });

    unsigned int threads = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> workers;
    workers.reserve(threads);

    for (unsigned int t = 0; t < threads; ++t) {
        workers.emplace_back([&, t]() {
            while (true) {
                fs::path path;
                {
                    std::unique_lock<std::mutex> lock(qMutex);
                    cv.wait(lock, [&]{ return !files.empty() || done.load(); });
                    if (files.empty()) {
                        if (done.load()) break;
                        else continue;
                    }
                    path = std::move(files.front());
                    files.pop();
                }

                std::error_code ec;
                std::string md5 = Impl::md5File(path, ec);
                if (ec) { std::lock_guard<std::mutex> lk(reportMutex); report.errors++; continue; }

                {
                    std::lock_guard<std::mutex> lk(reportMutex);
                    report.totalFiles++;
                }
                std::string verdict = p->db.findVerdict(md5);
                if (!verdict.empty()) {
                    std::lock_guard<std::mutex> lk(reportMutex);
                    report.maliciousFiles++;
                    p->logger.logFinding(path.string(), md5, verdict);
                }
            }
        });
    }

    producer.join();
    for (auto& th : workers) th.join();

    return report;
}

}


