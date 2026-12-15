#pragma once

#include <cstddef>

template <typename T, size_t Size> struct Stack {
  T buffer[Size];
  unsigned int count;

  T *begin() { return buffer; }
  T *end() { return buffer + count; }

  bool pop(T &v) {
    if (count == 0)
      return false;

    v = buffer[count];
    count--;
    return true;
  }
  bool push(const T v) {
    if (count == Size)
      return false;
    buffer[count] = v;
    count++;
    return true;
  }
  bool empty() { return count == 0; }
  bool full() { return count == Size; }
  size_t size() const { return Size; }
};
