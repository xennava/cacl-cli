#include "kind.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "stack.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>

template <std::size_t T> void Execute(std::string &b, Stack<Token, T> &tokens) {
  using enum TokenKind;

  Token vnow = tokens.buffer[0];
  // Token vprev = vnow;

  TokenKind curToken = TokenKind::NONE;

  int64_t iva = 0;
  int64_t ivb = 0;
  struct {
    bool iva : 1 = false;
    bool ivb : 1 = false;
    bool padding : 6;
  } ivState;

  bool isOperate = false;

  switch (static_cast<TokenKind>(vnow.candidates)) {
  case TokenKind::NUMBER:
    strToInt(vnow, b, (ivState.iva) ? ivb : iva);
    if (ivState.iva)
      ivState.ivb = true;
    else
      ivState.iva = true;
    break;
  case TokenKind::PLUS:
    curToken = TokenKind::PLUS;
    break;
  case TokenKind::MINUS:
    curToken = TokenKind::MINUS;
    break;
  default:
    break;
  }

  if (ivState.iva && ivState.ivb) {
    switch (curToken) {
    case PLUS:
      iva += ivb;
      break;
    case MINUS:
      iva -= ivb;
      break;
    default:
      break;
    }
    ivb = 0;
    ivState.ivb = false;
    curToken = NONE;
  }

  if (isOperate) {
    iva += ivb;
    isOperate = false;
  }

  printf("end: %ld\n", iva);
}

int main(int argc, char *argv[]) {
  std::string expressionBuffer;
  {
    std::string tempExprBuf;
    std::getline(std::cin, tempExprBuf);
    for (const auto &v : tempExprBuf) {
      if (v == ' ')
        continue;
      expressionBuffer.push_back(v);
    }
  }

  lexer(expressionBuffer.c_str(), expressionBuffer.size());

  displayTokenKind();

  printf("\n%s\n\n\n", expressionBuffer.c_str());

  parser(expressionBuffer.c_str(), getTokens());

  return 0;
}
