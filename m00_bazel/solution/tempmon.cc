// tempmon.cc — reference solution binary (namespace `solution`).

#include <cstdio>

#include "solution/temperature.h"

int main() {
  const double sensor_c = 37.0;
  const double f = solution::CelsiusToFahrenheit(sensor_c);
  const bool ok = solution::IsWithinLimits(sensor_c, -40.0, 85.0);

  std::printf("sensor: %.1f C (%.1f F)\n", sensor_c, f);
  std::printf("within operating limits: %s\n", ok ? "YES" : "FAULT");
  return ok ? 0 : 1;
}
