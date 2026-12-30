#include <array>
#include <cstddef>

#define XOR_KEY 0x5A

constexpr char xorChar(char c, int pos) {
    return c ^ (XOR_KEY + pos);
}

// Gerador constexpr de array ofuscado
template <size_t N, size_t... I>
constexpr std::array<char, N> obfuscate(const char(&str)[N], std::index_sequence<I...>) {
    return { xorChar(str[I], I)... };
}

template <size_t N>
constexpr auto make_obfuscated(const char(&str)[N]) {
    return obfuscate(str, std::make_index_sequence<N>{});
}