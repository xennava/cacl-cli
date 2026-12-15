
#include "kind.hpp"
#include "lexer.hpp"
#include "stack.hpp"
#include "utils.hpp"
#include <cstdint>
#include <cstdio>

struct Parenth {
  uint16_t index = 0;
  uint8_t deep = 0;
};

bool parserActive = true;

Stack<Parenth, 24> parenths;
Stack<uint16_t, 24> Powers;
void parser(const char *b, Stack<Token, MAX_TOK> &tokens) {
#ifndef NDEBUG
  if (!parserActive) {
    int64_t d = 0;
    strToInt(tokens.buffer[0], b, d);
    printf("ends: %ld", d);
    return;
  }
#endif

  Stack<Token, MAX_TOK> t;

  Token vnow = tokens.buffer[0];
  Token vnext;
  Token vprev = vnow;

  struct {
    uint8_t deep = 0;
  } ParserState;

  bool atEnd = false;
  for (int i = 0; i < tokens.size(); i++) {
    atEnd = (i == tokens.size() - 1);

    if (!atEnd)
      vnext = tokens.buffer[i + 1];

    TokenKind candidates = static_cast<TokenKind>(vnow.candidates);
    if (candidates == TokenKind::LPARENTH) {
      ParserState.deep++;
      parenths.push({static_cast<uint16_t>(i), ParserState.deep});
    }
    if (candidates == TokenKind::RPARENTH) {
      ParserState.deep--;
    }

    vprev = vnow;
    vnow = vnext;
  }
  for (auto &i : parenths) {
    printf("TokenIndex: %d, deep: %d\n", i.index, i.deep);
  }
  printf("endDeep: %d\n", ParserState.deep);
}
