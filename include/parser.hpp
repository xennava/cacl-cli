#pragma once

#include "kind.hpp"
#include "lexer.hpp"

extern void parser(const char *b, Stack<Token, MAX_TOK> &tokens);
