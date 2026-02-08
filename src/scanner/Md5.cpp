#include "Md5.h"

#include <cstring>
#include <iomanip>
#include <sstream>

namespace scanner {
static inline uint32_t F(uint32_t x, uint32_t y, uint32_t z) { return (x & y) | (~x & z); }
static inline uint32_t G(uint32_t x, uint32_t y, uint32_t z) { return (x & z) | (y & ~z); }
static inline uint32_t H(uint32_t x, uint32_t y, uint32_t z) { return x ^ y ^ z; }
static inline uint32_t I(uint32_t x, uint32_t y, uint32_t z) { return y ^ (x | ~z); }
static inline uint32_t rotateLeft(uint32_t x, uint32_t n) { return (x << n) | (x >> (32 - n)); }

Md5::Md5()
    : bitCount(0), state{0x67452301u, 0xefcdab89u, 0x98badcfeu, 0x10325476u}, buffer{}, finalized(false) {}

Md5::~Md5() = default;

void Md5::encode(uint8_t* output, const uint32_t* input, size_t len) {
    for (size_t i = 0, j = 0; j < len; i++, j += 4) {
        output[j]   = static_cast<uint8_t>(input[i] & 0xff);
        output[j+1] = static_cast<uint8_t>((input[i] >> 8) & 0xff);
        output[j+2] = static_cast<uint8_t>((input[i] >> 16) & 0xff);
        output[j+3] = static_cast<uint8_t>((input[i] >> 24) & 0xff);
    }
}

void Md5::decode(uint32_t* output, const uint8_t* input, size_t len) {
    for (size_t i = 0, j = 0; j < len; i++, j += 4) {
        output[i] = static_cast<uint32_t>(input[j]) |
                    (static_cast<uint32_t>(input[j+1]) << 8) |
                    (static_cast<uint32_t>(input[j+2]) << 16) |
                    (static_cast<uint32_t>(input[j+3]) << 24);
    }
}

void Md5::transform(const uint8_t block[64]) {
    uint32_t a = state[0];
    uint32_t b = state[1];
    uint32_t c = state[2];
    uint32_t d = state[3];
    uint32_t x[16];
    decode(x, block, 64);

    
    a = b + rotateLeft(a + F(b, c, d) + x[ 0] + 0xd76aa478u, 7);
    d = a + rotateLeft(d + F(a, b, c) + x[ 1] + 0xe8c7b756u, 12);
    c = d + rotateLeft(c + F(d, a, b) + x[ 2] + 0x242070dbu, 17);
    b = c + rotateLeft(b + F(c, d, a) + x[ 3] + 0xc1bdceeeu, 22);
    a = b + rotateLeft(a + F(b, c, d) + x[ 4] + 0xf57c0fafu, 7);
    d = a + rotateLeft(d + F(a, b, c) + x[ 5] + 0x4787c62au, 12);
    c = d + rotateLeft(c + F(d, a, b) + x[ 6] + 0xa8304613u, 17);
    b = c + rotateLeft(b + F(c, d, a) + x[ 7] + 0xfd469501u, 22);
    a = b + rotateLeft(a + F(b, c, d) + x[ 8] + 0x698098d8u, 7);
    d = a + rotateLeft(d + F(a, b, c) + x[ 9] + 0x8b44f7afu, 12);
    c = d + rotateLeft(c + F(d, a, b) + x[10] + 0xffff5bb1u, 17);
    b = c + rotateLeft(b + F(c, d, a) + x[11] + 0x895cd7beu, 22);
    a = b + rotateLeft(a + F(b, c, d) + x[12] + 0x6b901122u, 7);
    d = a + rotateLeft(d + F(a, b, c) + x[13] + 0xfd987193u, 12);
    c = d + rotateLeft(c + F(d, a, b) + x[14] + 0xa679438eu, 17);
    b = c + rotateLeft(b + F(c, d, a) + x[15] + 0x49b40821u, 22);

    
    a = b + rotateLeft(a + G(b, c, d) + x[ 1] + 0xf61e2562u, 5);
    d = a + rotateLeft(d + G(a, b, c) + x[ 6] + 0xc040b340u, 9);
    c = d + rotateLeft(c + G(d, a, b) + x[11] + 0x265e5a51u, 14);
    b = c + rotateLeft(b + G(c, d, a) + x[ 0] + 0xe9b6c7aau, 20);
    a = b + rotateLeft(a + G(b, c, d) + x[ 5] + 0xd62f105du, 5);
    d = a + rotateLeft(d + G(a, b, c) + x[10] + 0x02441453u, 9);
    c = d + rotateLeft(c + G(d, a, b) + x[15] + 0xd8a1e681u, 14);
    b = c + rotateLeft(b + G(c, d, a) + x[ 4] + 0xe7d3fbc8u, 20);
    a = b + rotateLeft(a + G(b, c, d) + x[ 9] + 0x21e1cde6u, 5);
    d = a + rotateLeft(d + G(a, b, c) + x[14] + 0xc33707d6u, 9);
    c = d + rotateLeft(c + G(d, a, b) + x[ 3] + 0xf4d50d87u, 14);
    b = c + rotateLeft(b + G(c, d, a) + x[ 8] + 0x455a14edu, 20);
    a = b + rotateLeft(a + G(b, c, d) + x[13] + 0xa9e3e905u, 5);
    d = a + rotateLeft(d + G(a, b, c) + x[ 2] + 0xfcefa3f8u, 9);
    c = d + rotateLeft(c + G(d, a, b) + x[ 7] + 0x676f02d9u, 14);
    b = c + rotateLeft(b + G(c, d, a) + x[12] + 0x8d2a4c8au, 20);

    
    a = b + rotateLeft(a + H(b, c, d) + x[ 5] + 0xfffa3942u, 4);
    d = a + rotateLeft(d + H(a, b, c) + x[ 8] + 0x8771f681u, 11);
    c = d + rotateLeft(c + H(d, a, b) + x[11] + 0x6d9d6122u, 16);
    b = c + rotateLeft(b + H(c, d, a) + x[14] + 0xfde5380cu, 23);
    a = b + rotateLeft(a + H(b, c, d) + x[ 1] + 0xa4beea44u, 4);
    d = a + rotateLeft(d + H(a, b, c) + x[ 4] + 0x4bdecfa9u, 11);
    c = d + rotateLeft(c + H(d, a, b) + x[ 7] + 0xf6bb4b60u, 16);
    b = c + rotateLeft(b + H(c, d, a) + x[10] + 0xbebfbc70u, 23);
    a = b + rotateLeft(a + H(b, c, d) + x[13] + 0x289b7ec6u, 4);
    d = a + rotateLeft(d + H(a, b, c) + x[ 0] + 0xeaa127fau, 11);
    c = d + rotateLeft(c + H(d, a, b) + x[ 3] + 0xd4ef3085u, 16);
    b = c + rotateLeft(b + H(c, d, a) + x[ 6] + 0x04881d05u, 23);
    a = b + rotateLeft(a + H(b, c, d) + x[ 9] + 0xd9d4d039u, 4);
    d = a + rotateLeft(d + H(a, b, c) + x[12] + 0xe6db99e5u, 11);
    c = d + rotateLeft(c + H(d, a, b) + x[15] + 0x1fa27cf8u, 16);
    b = c + rotateLeft(b + H(c, d, a) + x[ 2] + 0xc4ac5665u, 23);

    
    a = b + rotateLeft(a + I(b, c, d) + x[ 0] + 0xf4292244u, 6);
    d = a + rotateLeft(d + I(a, b, c) + x[ 7] + 0x432aff97u, 10);
    c = d + rotateLeft(c + I(d, a, b) + x[14] + 0xab9423a7u, 15);
    b = c + rotateLeft(b + I(c, d, a) + x[ 5] + 0xfc93a039u, 21);
    a = b + rotateLeft(a + I(b, c, d) + x[12] + 0x655b59c3u, 6);
    d = a + rotateLeft(d + I(a, b, c) + x[ 3] + 0x8f0ccc92u, 10);
    c = d + rotateLeft(c + I(d, a, b) + x[10] + 0xffeff47du, 15);
    b = c + rotateLeft(b + I(c, d, a) + x[ 1] + 0x85845dd1u, 21);
    a = b + rotateLeft(a + I(b, c, d) + x[ 8] + 0x6fa87e4fu, 6);
    d = a + rotateLeft(d + I(a, b, c) + x[15] + 0xfe2ce6e0u, 10);
    c = d + rotateLeft(c + I(d, a, b) + x[ 6] + 0xa3014314u, 15);
    b = c + rotateLeft(b + I(c, d, a) + x[13] + 0x4e0811a1u, 21);
    a = b + rotateLeft(a + I(b, c, d) + x[ 4] + 0xf7537e82u, 6);
    d = a + rotateLeft(d + I(a, b, c) + x[11] + 0xbd3af235u, 10);
    c = d + rotateLeft(c + I(d, a, b) + x[ 2] + 0x2ad7d2bbu, 15);
    b = c + rotateLeft(b + I(c, d, a) + x[ 9] + 0xeb86d391u, 21);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

void Md5::update(const uint8_t* data, size_t len) {
    if (finalized || len == 0) return;

    size_t bufferIndex = static_cast<size_t>((bitCount / 8) % 64);
    bitCount += static_cast<uint64_t>(len) * 8;

    size_t partLen = 64 - bufferIndex;
    size_t i = 0;

    if (len >= partLen) {
        std::memcpy(&buffer[bufferIndex], data, partLen);
        transform(buffer.data());
        for (i = partLen; i + 63 < len; i += 64) {
            transform(&data[i]);
        }
        bufferIndex = 0;
    }

    std::memcpy(&buffer[bufferIndex], &data[i], len - i);
}

std::string Md5::finalHex() {
    if (!finalized) {
        uint8_t padding[64] = {0x80};
        uint8_t lengthBytes[8];
        uint32_t bitsLow = static_cast<uint32_t>(bitCount & 0xffffffffu);
        uint32_t bitsHigh = static_cast<uint32_t>((bitCount >> 32) & 0xffffffffu);
        uint32_t lengthWords[2] = { bitsLow, bitsHigh };
        encode(lengthBytes, lengthWords, 8);

        size_t bufferIndex = static_cast<size_t>((bitCount / 8) % 64);
        size_t padLen = (bufferIndex < 56) ? (56 - bufferIndex) : (120 - bufferIndex);
        update(padding, padLen);
        update(lengthBytes, 8);
        finalized = true;
    }

    uint8_t digest[16];
    encode(digest, state.data(), 16);

    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    for (int i = 0; i < 16; ++i) {
        oss << std::setw(2) << static_cast<int>(digest[i]);
    }
    std::string hex = oss.str();
    for (auto& c : hex) c = static_cast<char>(std::tolower(c));
    return hex;
}

}