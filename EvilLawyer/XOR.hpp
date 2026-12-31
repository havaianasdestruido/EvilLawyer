// XOR.hpp
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#ifndef XOR_SHADES
#define XOR_SHADES 256 //512 //1024 //1048576 //64 * 1024 // 64KB of shades, more than enough to make it impossible to brute-force the key
#endif

namespace detail {

    constexpr uint32_t fnv1a(const char* s, uint32_t hash = 2166136261u) {
        return (*s == 0) ? hash : fnv1a(s + 1, (hash ^ static_cast<uint8_t>(*s)) * 16777619u);
    }

    constexpr uint32_t kBuildSeed = fnv1a(__TIME__) ^ fnv1a(__DATE__) ^ fnv1a(__FILE__);

    constexpr uint8_t rotl8(uint8_t v, unsigned r) {
        r &= 7;
        return static_cast<uint8_t>((v << r) | (v >> ((8 - r) & 7)));
    }
    constexpr uint8_t rotr8(uint8_t v, unsigned r) {
        r &= 7;
        return static_cast<uint8_t>((v >> r) | (v << ((8 - r) & 7)));
    }

    constexpr uint8_t deriveKey(size_t shade, size_t pos, uint32_t seed) {
        uint32_t x = seed;
        x ^= static_cast<uint32_t>(shade) * 0x9E3779B1u;
        x ^= static_cast<uint32_t>(pos) * 0x85EBCA6Bu;
        x = (x ^ (x >> 15)) * 0xC2B2AE35u;
        x ^= (x >> 13);
        return static_cast<uint8_t>(x & 0xFF);
    }

    constexpr uint8_t applyShade(uint8_t v, size_t shade, size_t pos, uint32_t seed) {
        const uint8_t key = deriveKey(shade, pos, seed);
        const unsigned op = (shade + pos) % 3;
        switch (op) {
        case 0: return static_cast<uint8_t>(v ^ key);
        case 1: return rotl8(static_cast<uint8_t>(v + key), (key & 7) + 1);
        default: return static_cast<uint8_t>(rotr8(v, (key & 7) + 1) - key);
        }
    }

    constexpr uint8_t encodeByte(uint8_t c, size_t pos, uint32_t seed) {
        uint8_t v = c;
        for (size_t shade = 0; shade < XOR_SHADES; ++shade)
            v = applyShade(v, shade, pos, seed);
        return v;
    }

#if defined(_MSC_VER)
    __declspec(noinline)
#else
    __attribute__((noinline))
#endif
        inline uint8_t decodeByte(uint8_t c, size_t pos, uint32_t seed) {
        volatile uint8_t v = c;
        for (size_t shade = XOR_SHADES; shade-- > 0; ) {
            const uint8_t key = deriveKey(shade, pos, seed);
            const unsigned op = (shade + pos) % 3;
            uint8_t cur = v;
            switch (op) {
            case 0: cur = static_cast<uint8_t>(cur ^ key); break;
            case 1: cur = static_cast<uint8_t>(rotr8(cur, (key & 7) + 1) - key); break;
            default: cur = static_cast<uint8_t>(rotl8(static_cast<uint8_t>(cur + key), (key & 7) + 1)); break;
            }
            v = cur;
        }
        return v;
    }

} // namespace detail

template <size_t N> struct SecureStr; // forward decl: ObfuscatedString::decrypt() devolve isto

template <size_t N>
struct ObfuscatedString {
    uint8_t data[N];
    uint32_t seed;

    // constexpr, não consteval: "consteval" exige /std:c++20 (MSVC) ou
    // superior pra sequer ser reconhecido como palavra-chave. Sem isso,
    // o parser do MSVC lê "consteval" como um token desconhecido e
    // quebra o parsing do construtor inteiro (é esse o erro em cascata
    // que apareceu: "unknown override specifier" / "syntax error '('").
    // constexpr funciona desde C++11/14 e, combinado com a static
    // constexpr do macro OBFSTR abaixo, dá a MESMA garantia de compile
    // time sem depender de C++20.
    constexpr ObfuscatedString(const char(&str)[N], uint32_t callSeed) : data{}, seed(detail::kBuildSeed^ callSeed) {
        for (size_t i = 0; i < N; ++i)
            data[i] = detail::encodeByte(static_cast<uint8_t>(str[i]), i, seed);
    }

    void decrypt_into(char(&out)[N]) const {
        for (size_t i = 0; i < N; ++i)
            out[i] = static_cast<char>(detail::decodeByte(data[i], i, seed));
    }

    // Compat com o código antigo que chamava .decrypt(). Devolve SecureStr
    // (não std::string): converte implicitamente pra const char*, então
    // `printf("%s", x.decrypt())`, `std::string s = x.decrypt();` e
    // `auto s = x.decrypt(); s.c_str();` continuam compilando sem mudar
    // as chamadas. O que NÃO funciona igual: comparação com `==` direto
    // contra outra string (`x.decrypt() == "foo"`) — isso ia comparar
    // ponteiro, não conteúdo, com std::string. Com SecureStr isso ainda
    // compila (conversão implícita pra ponteiro + comparação de ponteiro
    // do C++), só que dá resultado errado sempre. Troca por
    // `strcmp(x.decrypt().c_str(), "foo") == 0` em qualquer lugar que
    // fizer esse tipo de comparação.
    SecureStr<N> decrypt() const;
};

template <size_t N>
struct SecureStr {
    char buf[N];

    explicit SecureStr(const ObfuscatedString<N>& obf) { obf.decrypt_into(buf); }

    ~SecureStr() {
        for (volatile char* p = buf; p < buf + N; ++p) *p = 0;
    }

    const char* c_str() const { return buf; }
    operator const char* () const { return buf; }

    // Permite `std::string s = x.decrypt();`. C++ só deixa 1 conversão
    // de usuário implícita por vez — encadear a operator const char*()
    // com o construtor de std::string não rola sozinho, por isso esse
    // operador existe à parte. Usar isto copia o texto plano pro heap
    // (mesmo problema do std::string original); prefere .c_str() direto
    // quando der.
    operator std::string() const { return std::string(buf); }

    SecureStr(const SecureStr&) = delete;
    SecureStr& operator=(const SecureStr&) = delete;

    // Move precisa existir (não deletado) pra `auto d = x.decrypt();` e
    // `return SecureStr<N>(*this);` funcionarem antes de C++17 (que é
    // quando copy elision virou garantida). Zera a origem pra nunca
    // existirem 2 cópias vivas do texto plano ao mesmo tempo.
    SecureStr(SecureStr&& other) noexcept {
        std::memcpy(buf, other.buf, N);
        for (volatile char* p = other.buf; p < other.buf + N; ++p) *p = 0;
    }
    SecureStr& operator=(SecureStr&&) = delete;
};

template <size_t N>
SecureStr<N> ObfuscatedString<N>::decrypt() const { return SecureStr<N>(*this); }

// A lambda + "static constexpr" é o que FORÇA compile time aqui: uma
// variável constexpr só compila se o inicializador for uma expressão
// constante. Se por algum motivo deixar de ser (ex. shades/ops mudarem
// pra algo não-constexpr), isto vira ERRO DE COMPILAÇÃO, não um
// silencioso "roda em runtime com a string em .rdata" como o bug
// original. __COUNTER__ dá seed própria pra cada string: recuperar o
// texto plano de uma não entrega a chave das outras.
#define OBFSTR(s) ([]() -> ObfuscatedString<sizeof(s)> { \
        static constexpr auto xor_obj = ObfuscatedString<sizeof(s)>(s, static_cast<uint32_t>(__COUNTER__ + 1) * 2654435761u); \
        return xor_obj; \
    }())