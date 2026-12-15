#include "utils.hpp"

void strToInt(Token &a, const char *b, int64_t &v) {
  uint8_t &start = a.start;
  int end = a.start + a.len - 1;
  unsigned long big = 1;
  v = 0;
  do {
    char c = (b + end)[0];
    if (c == '-') {
      v = -v;
      break;
    }
    v += (static_cast<unsigned char>(c) - '0') * big;
    big *= 10;
  } while (end-- != start);
}
