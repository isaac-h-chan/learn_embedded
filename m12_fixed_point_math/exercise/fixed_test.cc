#include "exercise/fixed.h"
#include <cstdint>
#include "gtest/gtest.h"
namespace {
using exercise::Fixed;
TEST(Fixed, Convert) {
  EXPECT_NEAR(Fixed::FromInt(5).ToDouble(), 5.0, 1e-4);
  EXPECT_NEAR(Fixed::FromRaw(Fixed::kOne / 4).ToDouble(), 0.25, 1e-4);
}
TEST(Fixed, AddSub) {
  Fixed a = Fixed::FromInt(3);
  Fixed h = Fixed::FromRaw(Fixed::kOne / 2);
  EXPECT_NEAR(a.Add(h).ToDouble(), 3.5, 1e-4);
  EXPECT_NEAR(a.Sub(h).ToDouble(), 2.5, 1e-4);
}
TEST(Fixed, MulDiv) {
  Fixed a = Fixed::FromInt(3);
  Fixed h = Fixed::FromRaw(Fixed::kOne / 2);
  EXPECT_NEAR(a.Mul(h).ToDouble(), 1.5, 1e-4);
  EXPECT_NEAR(a.Div(h).ToDouble(), 6.0, 1e-4);
}
TEST(Fixed, MulLargeNoOverflow) {
  EXPECT_NEAR(Fixed::FromInt(1000).Mul(Fixed::FromRaw(Fixed::kOne / 2)).ToDouble(), 500.0, 1e-2);
}
TEST(Fixed, DivByZero) {
  EXPECT_EQ(Fixed::FromInt(5).Div(Fixed::FromRaw(0)).raw(), 0);
}
TEST(Fixed, SatAdd) {
  EXPECT_EQ(exercise::SatAdd(INT32_MAX, 5), INT32_MAX);
  EXPECT_EQ(exercise::SatAdd(INT32_MIN, -5), INT32_MIN);
  EXPECT_EQ(exercise::SatAdd(2, 3), 5);
}
}  // namespace
