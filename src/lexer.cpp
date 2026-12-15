#include "lexer.hpp"
#include "kind.hpp"
#include <cstddef>
#include <cstdio>
#include <cstring>

Stack<Token, MAX_TOK> tokens;
Stack<Token, MAX_TOK> &getTokens() { return tokens; }

void KWId_scan(const char *buf, BuiltinIdentifier &id, size_t &count) {
  for (const auto &item : KEYWORDS) {
    if (strncmp(buf, item.name, item.len) == 0) {
      id = item.id;
      count = item.len - 1;
      break;
    }
  }
}

int identifierHandler(const char *b, int &i, TokenKind &now,
                      BuiltinIdentifier &id) {
  using enum BuiltinIdentifier;

  size_t count = 0;
  BuiltinIdentifier _id = none;

  KWId_scan(b, _id, count);

  if (count == 0 && id == none)
    return 0;

  now = TokenKind::IDENTIFIER;
  id = _id;
  return count;
}

void lexer(const char *b, size_t n) {
  using enum TokenKind;

  Token t;
  TokenKind next = NONE, now = getTokenKind(b[0]);
  BuiltinIdentifier id = BuiltinIdentifier::none;
  bool save = true;
  bool atEnd = false;
  bool isContainDot = false;

  for (int i = 0; i < n; i++) {
    i += t.len = identifierHandler(b + i, i, now, id);

    atEnd = (i >= n - 1);
    t.candidates = static_cast<uint32_t>(now);

    char next_char = '\0';
    if (!atEnd)
      next_char = b[i + 1];

    next = getTokenKind(next_char);

    if (now == WHITESPACE || now == NONE) {
      now = next;
      continue;
    }

    t.len++;

    if (now == DOT && next == NUMBER)
      isContainDot = true;

    if ((now == NUMBER || now == DOT) && (next == DOT || next == NUMBER) &&
        !(now == DOT && next == DOT) && !atEnd) {
      save = false;
    } else {
      save = true;
    }

    printf("%-2d: %-3d | save: %d | atEnd: %d\n", i, now, save, atEnd);

    if (save) {
      if (now == NUMBER || now == DOT) {
        NumberKind numkind = NumberKind::NONE;
        if (isContainDot) {
          numkind = NumberKind::FLOAT;
          isContainDot = false;
        } else {
          numkind = NumberKind::INTEGER;
        }
        t.numkind = static_cast<decltype(t.numkind)>(numkind);
      }

      t.start = i - t.len + 1;
      t.identifier = static_cast<decltype(t.identifier)>(id);

      tokens.push(t);

      t.len = 0;
      t.start = i + 1;
      t.candidates = 0;
      save = true;
    }

    now = next;
  }
}

void displayTokenKind() {
  for (int i = 0; i < tokens.count; i++) {
    printf("TokenKind: %-12s | start: %d | len: %d\n",
           TokenKindStr[static_cast<int>(tokens.buffer[i].candidates)],
           tokens.buffer[i].start, tokens.buffer[i].len);
  }
}
