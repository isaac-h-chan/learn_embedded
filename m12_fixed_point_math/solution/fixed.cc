#include "solution/fixed.h"
#include <cstdint>
namespace solution {
int32_t SatAdd(int32_t a, int32_t b) {
  int64_t s = static_cast<int64_t>(a) + b;
  if (s > INT32_MAX) return INT32_MAX;
  if (s < INT32_MIN) return INT32_MIN;
  return static_cast<int32_t>(s);
}
}  // namespace solution
