// temperature.cc — implementation. FILL IN THE TODOs.

#include "exercise/temperature.h"

namespace exercise {

double CelsiusToFahrenheit(double celsius) {
  // TODO: return the Fahrenheit value. Formula: F = C * 9/5 + 32
  //       Careful: 9/5 in C++ is INTEGER division == 1. Use 9.0/5.0 (we cover this in m02).
  return 9.0/5 * celsius + 32.0;  // <- replace
}

bool IsWithinLimits(double value, double lo, double hi) {
  // TODO: return true iff lo <= value <= hi.
  return value >= lo && value <= hi;  // <- replace
}

}  // namespace exercise
