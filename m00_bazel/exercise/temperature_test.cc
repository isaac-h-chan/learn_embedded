// temperature_test.cc — complete. Make these pass by implementing temperature.cc.

#include "exercise/temperature.h"

#include "gtest/gtest.h"

namespace {

TEST(TemperatureTest, CelsiusToFahrenheitKnownPoints) {
  // EXPECT_DOUBLE_EQ compares doubles with appropriate tolerance.
  EXPECT_DOUBLE_EQ(exercise::CelsiusToFahrenheit(0.0), 32.0);
  EXPECT_DOUBLE_EQ(exercise::CelsiusToFahrenheit(100.0), 212.0);
  EXPECT_DOUBLE_EQ(exercise::CelsiusToFahrenheit(37.0), 98.6);
}

TEST(TemperatureTest, WithinLimitsInside) {
  EXPECT_TRUE(exercise::IsWithinLimits(25.0, 0.0, 100.0));
}

TEST(TemperatureTest, WithinLimitsBoundariesInclusive) {
  EXPECT_TRUE(exercise::IsWithinLimits(0.0, 0.0, 100.0));
  EXPECT_TRUE(exercise::IsWithinLimits(100.0, 0.0, 100.0));
}

TEST(TemperatureTest, WithinLimitsOutside) {
  EXPECT_FALSE(exercise::IsWithinLimits(-1.0, 0.0, 100.0));
  EXPECT_FALSE(exercise::IsWithinLimits(150.0, 0.0, 100.0));
}

}  // namespace
