#include "solution/uart.h"
#include "gtest/gtest.h"
namespace {
TEST(Uart, WriteWhenReady) {
  solution::UartRegs mock{};
  mock.status = solution::kTxReady;
  solution::Uart u(&mock);
  u.Write(0xA5);
  EXPECT_EQ(mock.data, 0xA5u);
}
TEST(Uart, ReadWhenReady) {
  solution::UartRegs mock{};
  mock.status = solution::kRxReady;
  mock.data = 0x42;
  solution::Uart u(&mock);
  EXPECT_EQ(u.Read(), 0x42u);
}
}  // namespace
