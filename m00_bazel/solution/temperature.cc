// temperature.cc — reference solution.

#include "solution/temperature.h"

namespace solution {

double CelsiusToFahrenheit(double celsius) {
  return celsius * 9.0 / 5.0 + 32.0;  // 9.0/5.0 forces floating-point division
}

bool IsWithinLimits(double value, double lo, double hi) {
  return value >= lo && value <= hi;
}

}  // namespace solution
