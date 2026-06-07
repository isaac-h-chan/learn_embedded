#include "example/gpio.h"
#include "gtest/gtest.h"
namespace {
TEST(Gpio, OutputSetClear) {
  example::GpioRegs mock{};
  example::Gpio g(&mock);
  g.SetHigh(5);
  EXPECT_EQ(mock.output, (1u << 5));
  g.SetHigh(0);
  EXPECT_EQ(mock.output, (1u << 5) | 1u);
  g.SetLow(5);
  EXPECT_EQ(mock.output, 1u);
}
TEST(Gpio, ReadInput) {
  example::GpioRegs mock{};
  mock.input = (1u << 7);
  example::Gpio g(&mock);
  EXPECT_TRUE(g.ReadInput(7));
  EXPECT_FALSE(g.ReadInput(6));
}
}  // namespace
