#include "HashDatabase.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

namespace scanner {

static inline string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

HashDatabase::HashDatabase(const string& csvPath) {
    ifstream in(csvPath);
    if (!in.is_open()) {
        throw runtime_error("Failed to open base csv: " + csvPath);
    }
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        string::size_type pos = line.find(';');
        if (pos == string::npos) continue;
        string hash = trim(line.substr(0, pos));
        string verdict = trim(line.substr(pos + 1));
        if (!hash.empty() && !verdict.empty()) {
            transform(hash.begin(), hash.end(), hash.begin(), [](unsigned char c){ return (char)tolower(c); });
            hashToVerdict.emplace(hash, verdict);
        }
    }
}

string HashDatabase::findVerdict(const string& md5Hex) const {
    auto it = hashToVerdict.find(md5Hex);
    if (it == hashToVerdict.end()) return {};
    return it->second;
}

}



