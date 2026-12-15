#include "kind.hpp"

TokenKind getTokenKind(char c) {
  using enum TokenKind;
  if (c <= '9' && c >= '0') {
    return NUMBER;
  }
  switch (c) {
  case 'e':
    return EXPONENT;
  case '.':
    return DOT;
    break;
  case '+':
    return PLUS;
    break;
  case '-':
    return MINUS;
    break;
  case '*':
    return MULTIPLY;
  case '^':
    return POWER;
    break;
  case '/':
  case ':':
    return DIV;
  case '(':
    return LPARENTH;
    break;
  case ')':
    return RPARENTH;
    break;
  case '=':
    return EQUAL;
  case ' ':
    return WHITESPACE;
  default:
    return NONE;
    break;
  }
}
