#include <cstdint>
#include <cstdio>
#include "example/fixed.h"
int main() {
  using namespace example;
  int32_t a = FromInt(3);            // 3.0
  int32_t half = kOne / 2;           // 0.5
  std::printf("3.0 + 0.5     = %.4f\n", ToDouble(Add(a, half)));
  std::printf("3.0 * 0.5     = %.4f\n", ToDouble(Mul(a, half)));
  std::printf("3.0 / 0.5     = %.4f\n", ToDouble(Div(a, half)));
  // Without the int64 intermediate, Mul of large values would overflow:
  int32_t big = FromInt(1000);
  std::printf("1000 * 0.5    = %.1f (needs wide intermediate)\n", ToDouble(Mul(big, half)));
  std::printf("SatAdd(MAX,MAX) = %d (clamped, not wrapped)\n", SatAdd(INT32_MAX, INT32_MAX));
  return 0;
}
