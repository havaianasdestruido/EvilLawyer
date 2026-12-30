// simple hack to make this obfuscate strings in compile time, so i dont have to bother remebering what X string was
#include <iostream>
#include <cstddef>
#include <utility>
#include <string>

constexpr char XOR_KEY = 0x5A; /* master encrypt key :0 actually since this is XOR encryption this can be bruteforced since theres only 256 combinations*/

constexpr char xorChar(char c, size_t pos) {
    return static_cast<char>(c ^ (XOR_KEY + pos));
}

template <size_t N>
struct ObfuscatedString {
    char data[N];

    constexpr ObfuscatedString(const char(&str)[N]) : data{} {
        for (size_t i = 0; i < N; ++i) {
            data[i] = xorChar(str[i], i);
        }
    }

    std::string decrypt() const {
        std::string result;
        result.reserve(N - 1);
        for (size_t i = 0; i < N - 1; ++i) {
            result += static_cast<char>(data[i] ^ (XOR_KEY + i));
        }
        return result;
    }
};

#define OBFSTR(s) ObfuscatedString<sizeof(s)>(s)

// fun fact: XOR can be decrypted by reencrypting the same string with the same key