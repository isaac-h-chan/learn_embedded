// tempmon.cc — a tiny temperature monitor binary. Complete; no edits needed.

#include <cstdio>

#include "exercise/temperature.h"

int main() {
  const double sensor_c = 37.0;
  const double f = exercise::CelsiusToFahrenheit(sensor_c);
  const bool ok = exercise::IsWithinLimits(sensor_c, -40.0, 85.0);  // typical IC range

  std::printf("sensor: %.1f C (%.1f F)\n", sensor_c, f);
  std::printf("within operating limits: %s\n", ok ? "YES" : "FAULT");
  return ok ? 0 : 1;
}
