#pragma once

#include <cstdint>
#include <string>
#include <array>

namespace scanner {

    class Md5 {
    public:
        Md5();
        ~Md5();
        void update(const uint8_t* data, size_t len);
        void update(const char* data, size_t len) { update(reinterpret_cast<const uint8_t*>(data), len); }
        void update(const std::string& s) { update(reinterpret_cast<const uint8_t*>(s.data()), s.size()); }
        std::string finalHex();

    private:
        void transform(const uint8_t block[64]);
        void encode(uint8_t* output, const uint32_t* input, size_t len);
        void decode(uint32_t* output, const uint8_t* input, size_t len);

        uint64_t bitCount;
        std::array<uint32_t, 4> state;
        std::array<uint8_t, 64> buffer;
        bool finalized;
    };
}


