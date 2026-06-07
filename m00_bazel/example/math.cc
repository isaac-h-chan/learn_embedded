// math.cc — implementation of the `math` library declared in math.h.

#include "example/math.h"  // include our own header first — confirms it self-compiles.

namespace example {

int Add(int a, int b) { return a + b; }

int Clamp(int value, int lo, int hi) {
  if (value < lo) return lo;
  if (value > hi) return hi;
  return value;
}

}  // namespace example
