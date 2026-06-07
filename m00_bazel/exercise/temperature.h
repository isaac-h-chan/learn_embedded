// temperature.h — public interface of the `temperature` library.

#ifndef M00_EXERCISE_TEMPERATURE_H_
#define M00_EXERCISE_TEMPERATURE_H_

namespace exercise {

// Convert a temperature in degrees Celsius to degrees Fahrenheit.
// Formula: F = C * 9/5 + 32
// Example: CelsiusToFahrenheit(100.0) == 212.0
double CelsiusToFahrenheit(double celsius);

// Return true iff `value` is within the inclusive range [lo, hi].
// Example: IsWithinLimits(25.0, 0.0, 100.0) == true
//          IsWithinLimits(150.0, 0.0, 100.0) == false
bool IsWithinLimits(double value, double lo, double hi);

}  // namespace exercise

#endif  // M00_EXERCISE_TEMPERATURE_H_
