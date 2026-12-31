// XOR.hpp
#pragma once
#include <cstddef>
#include <string>

// Número de camadas ("shades") de XOR aplicadas em sequência.
// Pode ser sobrescrito antes do include: #define XOR_SHADES 16
#ifndef XOR_SHADES
#define XOR_SHADES 16
#endif

// Chave base para cada shade — gera chaves diferentes por camada.
constexpr char XOR_KEY_BASE = 0x5A;

// Gera a chave da camada `shade` (0..XOR_SHADES-1), diferente entre si.
constexpr char shadeKey(size_t shade) {
    // multiplicador ímpar arbitrário só pra espalhar os bytes entre shades
    return static_cast<char>(XOR_KEY_BASE + shade * 0x2F + (shade << 3));
}

// Aplica uma única camada de XOR dependente de posição.
constexpr char xorChar(char c, size_t pos, size_t shade) {
    return static_cast<char>(c ^ (shadeKey(shade) + pos));
}

// Aplica todas as XOR_SHADES camadas em sequência sobre um caractere.
constexpr char xorAllShades(char c, size_t pos) {
    char v = c;
    for (size_t shade = 0; shade < XOR_SHADES; ++shade) {
        v = xorChar(v, pos, shade);
    }
    return v;
}

template <size_t N>
struct ObfuscatedString {
    char data[N];

    constexpr ObfuscatedString(const char(&str)[N]) : data{} {
        for (size_t i = 0; i < N; ++i) {
            data[i] = xorAllShades(str[i], i);
        }
    }

    std::string decrypt() const {
        std::string result;
        result.reserve(N - 1);
        for (size_t i = 0; i < N - 1; ++i) {
            // XOR é sua própria inversa: reaplicar as mesmas shades
            // na ordem inversa desfaz a cifra (associativo/comutativo,
            // mas mantemos a ordem inversa por clareza/consistência).
            char v = data[i];
            for (size_t s = XOR_SHADES; s-- > 0; ) {
                v = xorChar(v, i, s);
            }
            result += v;
        }
        return result;
    }
};

#define OBFSTR(s) ObfuscatedString<sizeof(s)>(s)