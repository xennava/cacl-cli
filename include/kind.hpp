#pragma once

#include <cstdint>

struct Token {
  uint32_t candidates = 0;
  uint16_t identifier = 0;
  uint8_t numkind = 0;
  uint8_t start = 0;
  uint8_t len = 0;
};

constexpr const char *TokenKindStr[] = {
    "NONE",     "NUMBER",     "PLUS",  "MINUS",     "MULTIPLY",
    "DIVIDE",   "POWER",      "EQUAL", "EXPONENT",  "LPARENTH",
    "RPARENTH", "WHITESPACE", "DOT",   "IDENTIFIER"};

enum class NumberKind : uint8_t {
  NONE = 0,
  FLOAT,
  DOUBLE,
  INTEGER,
};
#define TokenKind_LIST(X)                                                      \
  X(NONE)                                                                      \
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
  X(IDENTIFIER)

enum class TokenKind : uint32_t {
  NONE = 0,
  NUMBER = 1 << 1,
  PLUS,
  MINUS,
  MULTIPLY,
  DIV,
  POWER,
  EQUAL,
  EXPONENT,
  LPARENTH,
  RPARENTH,
  WHITESPACE,
  DOT,
  IDENTIFIER,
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
