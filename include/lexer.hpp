#pragma once

#include "kind.hpp"
#include "stack.hpp"
#include <cstddef>

#define MAX_TOK 32

extern void lexer(const char *b, size_t n);
extern void displayTokenKind();
extern Stack<Token, MAX_TOK> &getTokens();
