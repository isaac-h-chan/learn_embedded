// swap.cc — implementations.
#include "example/swap.h"

namespace example {

void SwapRef(int& a, int& b) {
  int tmp = a;
  a = b;
  b = tmp;
}

void SwapPtr(int* a, int* b) {
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

}  // namespace example
