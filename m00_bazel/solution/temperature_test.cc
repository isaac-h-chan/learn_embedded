// temperature_test.cc — reference solution tests (namespace `solution`).

#include "solution/temperature.h"

#include "gtest/gtest.h"

namespace {

TEST(TemperatureTest, CelsiusToFahrenheitKnownPoints) {
  EXPECT_DOUBLE_EQ(solution::CelsiusToFahrenheit(0.0), 32.0);
  EXPECT_DOUBLE_EQ(solution::CelsiusToFahrenheit(100.0), 212.0);
  EXPECT_DOUBLE_EQ(solution::CelsiusToFahrenheit(37.0), 98.6);
}

TEST(TemperatureTest, WithinLimitsInside) {
  EXPECT_TRUE(solution::IsWithinLimits(25.0, 0.0, 100.0));
}

TEST(TemperatureTest, WithinLimitsBoundariesInclusive) {
  EXPECT_TRUE(solution::IsWithinLimits(0.0, 0.0, 100.0));
  EXPECT_TRUE(solution::IsWithinLimits(100.0, 0.0, 100.0));
}

TEST(TemperatureTest, WithinLimitsOutside) {
  EXPECT_FALSE(solution::IsWithinLimits(-1.0, 0.0, 100.0));
  EXPECT_FALSE(solution::IsWithinLimits(150.0, 0.0, 100.0));
}

}  // namespace
