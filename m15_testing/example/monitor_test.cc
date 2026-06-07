#include "example/monitor.h"
#include "gtest/gtest.h"
namespace {
// Fakes we control — no real hardware, fully deterministic.
class FakeClock : public example::IClock {
 public:
  uint32_t NowMs() const override { return now_; }
  void Set(uint32_t t) { now_ = t; }
 private:
  uint32_t now_ = 0;
};
class FakeSensor : public example::ISensor {
 public:
  int Read() const override { return value_; }
  void Set(int v) { value_ = v; }
 private:
  int value_ = 0;
};

TEST(Timeout, ExpiresAtDeadline) {
  FakeClock clk;
  example::Timeout t(clk, 100);
  clk.Set(99);
  EXPECT_FALSE(t.Expired());
  clk.Set(100);
  EXPECT_TRUE(t.Expired());   // boundary: >= deadline
}

class MonitorTest : public ::testing::Test {
 protected:
  FakeSensor sensor_;
};
TEST_F(MonitorTest, InBandNoFault) {
  sensor_.Set(50);
  example::SensorMonitor m(sensor_, 0, 100);
  EXPECT_TRUE(m.Sample());
  EXPECT_FALSE(m.fault());
}
TEST_F(MonitorTest, BoundariesInclusive) {
  example::SensorMonitor m(sensor_, 0, 100);
  sensor_.Set(0);   EXPECT_TRUE(m.Sample());
  sensor_.Set(100); EXPECT_TRUE(m.Sample());
  EXPECT_FALSE(m.fault());
}
TEST_F(MonitorTest, OutOfBandFaults) {
  sensor_.Set(150);
  example::SensorMonitor m(sensor_, 0, 100);
  EXPECT_FALSE(m.Sample());
  EXPECT_TRUE(m.fault());
}
}  // namespace
