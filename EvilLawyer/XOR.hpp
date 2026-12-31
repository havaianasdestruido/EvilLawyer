// XOR.hpp
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

// ============================================================
// Configuração
// ============================================================

// Número de camadas ("shades") aplicadas em sequência.
// Pode ser sobrescrito antes do include: #define XOR_SHADES 16
#ifndef XOR_SHADES
#define XOR_SHADES 10
#endif

// Seed de compilação: muda a cada build (baseado em __TIME__),
// então o binário gerado tem chaves diferentes a cada compilação.
namespace detail {

    constexpr uint32_t fnv1a(const char* s, uint32_t hash = 2166136261u) {
        return (*s == 0) ? hash : fnv1a(s + 1, (hash ^ static_cast<uint8_t>(*s)) * 16777619u);
    }

    // __TIME__ tem o formato "hh:mm:ss" — muda a cada compilação.
    constexpr uint32_t kBuildSeed = fnv1a(__TIME__) ^ fnv1a(__DATE__);

    // Rotação de bits em tempo de compilação (left/right).
    constexpr uint8_t rotl8(uint8_t v, unsigned r) {
        r &= 7;
        return static_cast<uint8_t>((v << r) | (v >> ((8 - r) & 7)));
    }
    constexpr uint8_t rotr8(uint8_t v, unsigned r) {
        r &= 7;
        return static_cast<uint8_t>((v >> r) | (v << ((8 - r) & 7)));
    }

    // Deriva uma chave de 8 bits diferente por (shade, posição), misturando a seed.
    constexpr uint8_t deriveKey(size_t shade, size_t pos) {
        uint32_t x = kBuildSeed;
        x ^= static_cast<uint32_t>(shade) * 0x9E3779B1u; // dispersão tipo golden-ratio
        x ^= static_cast<uint32_t>(pos) * 0x85EBCA6Bu;
        x = (x ^ (x >> 15)) * 0xC2B2AE35u;
        x ^= (x >> 13);
        return static_cast<uint8_t>(x & 0xFF);
    }

    // Cada shade escolhe uma operação diferente com base em (shade, pos),
    // não só uma chave diferente — isso impede que as camadas colapsem
    // em um único XOR equivalente.
    constexpr uint8_t applyShade(uint8_t v, size_t shade, size_t pos) {
        const uint8_t key = deriveKey(shade, pos);
        const unsigned op = (shade + pos) % 3; // alterna a operação por posição também

        switch (op) {
        case 0: return static_cast<uint8_t>(v ^ key);
        case 1: return rotl8(static_cast<uint8_t>(v + key), (key & 7) + 1);
        default: return static_cast<uint8_t>(rotr8(v, (key & 7) + 1) - key);
        }
    }

    // Inversa exata de applyShade — precisa bater operação por operação.
    constexpr uint8_t undoShade(uint8_t v, size_t shade, size_t pos) {
        const uint8_t key = deriveKey(shade, pos);
        const unsigned op = (shade + pos) % 3;

        switch (op) {
        case 0: return static_cast<uint8_t>(v ^ key);
        case 1: return static_cast<uint8_t>(rotr8(v, (key & 7) + 1) - key);
        default: return static_cast<uint8_t>(rotl8(static_cast<uint8_t>(v + key), (key & 7) + 1));
        }
    }

    constexpr uint8_t encodeByte(uint8_t c, size_t pos) {
        uint8_t v = c;
        for (size_t shade = 0; shade < XOR_SHADES; ++shade) {
            v = applyShade(v, shade, pos);
        }
        return v;
    }

    constexpr uint8_t decodeByte(uint8_t c, size_t pos) {
        uint8_t v = c;
        for (size_t shade = XOR_SHADES; shade-- > 0; ) {
            v = undoShade(v, shade, pos);
        }
        return v;
    }

} // namespace detail

// ============================================================
// Container ofuscado
// ============================================================

template <size_t N>
struct ObfuscatedString {
    char data[N];

    constexpr ObfuscatedString(const char(&str)[N]) : data{} {
        for (size_t i = 0; i < N; ++i) {
            data[i] = static_cast<char>(
                detail::encodeByte(static_cast<uint8_t>(str[i]), i));
        }
    }

    std::string decrypt() const {
        std::string result;
        result.reserve(N - 1);
        for (size_t i = 0; i < N - 1; ++i) {
            result += static_cast<char>(
                detail::decodeByte(static_cast<uint8_t>(data[i]), i));
        }
        return result;
    }
};

#define OBFSTR(s) ObfuscatedString<sizeof(s)>(s)