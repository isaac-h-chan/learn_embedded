#include "example/fixed.h"
#include <cstdint>
#include "gtest/gtest.h"
namespace {
TEST(Fixed, AddMulDiv) {
  using namespace example;
  EXPECT_NEAR(ToDouble(Add(FromInt(3), kOne / 2)), 3.5, 1e-4);
  EXPECT_NEAR(ToDouble(Mul(FromInt(3), kOne / 2)), 1.5, 1e-4);
  EXPECT_NEAR(ToDouble(Div(FromInt(3), kOne / 2)), 6.0, 1e-4);
}
TEST(Fixed, MulNeedsWideIntermediate) {
  using namespace example;
  // 1000 * 0.5 = 500; with 32-bit-only intermediate this overflows. Wide intermediate is OK.
  EXPECT_NEAR(ToDouble(Mul(FromInt(1000), kOne / 2)), 500.0, 1e-3);
}
TEST(Fixed, DivByZeroGuard) {
  using namespace example;
  EXPECT_EQ(Div(FromInt(5), 0), 0);   // sentinel, no UB
}
TEST(Fixed, SatAddClamps) {
  EXPECT_EQ(example::SatAdd(INT32_MAX, 100), INT32_MAX);
  EXPECT_EQ(example::SatAdd(INT32_MIN, -100), INT32_MIN);
  EXPECT_EQ(example::SatAdd(10, 20), 30);
}
}  // namespace
