#pragma once

#include <cassert>
#include <cstdint>

struct Token {
  uint32_t candidates = 0;
  uint16_t identifier = 0;
  uint8_t numkind = 0;
  uint8_t start = 0;
  uint8_t len = 0;
};

enum class NumberKind : uint8_t {
  NONE = 0,
  FLOAT,
  DOUBLE,
  INTEGER,
};

#define TokenKind_LIST(X)                                                      \
  X(NUMBER)                                                                    \
  X(PLUS)                                                                      \
  X(MINUS)                                                                     \
  X(MULTIPLY)                                                                  \
  X(DIV)                                                                       \
  X(POWER)                                                                     \
  X(EQUAL)                                                                     \
  X(EXPONENT)                                                                  \
  X(LPARENTH)                                                                  \
  X(RPARENTH)                                                                  \
  X(WHITESPACE)                                                                \
  X(DOT)                                                                       \
  X(IDENTIFIER)

constexpr const char *TokenKindStr[] = {"NONE",
#define MAKE_STR(name) #name,
                                        TokenKind_LIST(MAKE_STR)
#undef MAKE_STR
};

enum TokenBitIndex : uint8_t {
#define MAKE_IDX(name) IDX_##name,
  TokenKind_LIST(MAKE_IDX)
#undef MAKE_IDX
      TOKEN_BIT_COUNT
};

static_assert(TOKEN_BIT_COUNT <= 32, "Jumlah TokenKind melebihi 32-bit");

enum class TokenKind : uint32_t {
  NONE = 0,
#define MAKE_FLAG(name) name = (1u << IDX_##name),
  TokenKind_LIST(MAKE_FLAG)
#undef MAKE_FLAG
};

#define Identifier_KEYWORD_LIST(X)                                             \
  X(none)                                                                      \
  X(sqrt)                                                                      \
  X(sin)                                                                       \
  X(cos)                                                                       \
  X(tan)                                                                       \
  X(asin)                                                                      \
  X(acos)                                                                      \
  X(atan)                                                                      \
  X(atan2)                                                                     \
  X(stdev_p)                                                                   \
  X(stdev_s)                                                                   \
  X(mean)                                                                      \
  X(modus)                                                                     \
  X(median)

enum class BuiltinIdentifier : uint16_t {
#define GEN_ENTRY(kw) kw,
  Identifier_KEYWORD_LIST(GEN_ENTRY)
#undef GEN_ENTRY
};

struct KeywordIdEntry {
  const char *name;
  uint8_t len;
  BuiltinIdentifier id;
};

constexpr KeywordIdEntry KEYWORDS[] = {
#define GEN_ENTRY(kw) {#kw, sizeof(#kw) - 1, BuiltinIdentifier::kw},
    Identifier_KEYWORD_LIST(GEN_ENTRY)
#undef GEN_ENTRY
};
#undef Identifier_KEYWORD_LIST

extern TokenKind getTokenKind(char c);
