#include "exercise/uart.h"
#include "gtest/gtest.h"
namespace {
TEST(Uart, WriteWhenReady) {
  exercise::UartRegs mock{};
  mock.status = exercise::kTxReady;   // pretend hardware is ready
  exercise::Uart u(&mock);
  u.Write(0xA5);
  EXPECT_EQ(mock.data, 0xA5u);
}
TEST(Uart, ReadWhenReady) {
  exercise::UartRegs mock{};
  mock.status = exercise::kRxReady;
  mock.data = 0x42;
  exercise::Uart u(&mock);
  EXPECT_EQ(u.Read(), 0x42u);
}
}  // namespace
