#pragma once

#include <string>
#include <unordered_map>

namespace scanner {

class HashDatabase {
public:
    explicit HashDatabase(const std::string& csvPath);

    std::string findVerdict(const std::string& md5Hex) const;

private:
    std::unordered_map<std::string, std::string> hashToVerdict;
};

}


