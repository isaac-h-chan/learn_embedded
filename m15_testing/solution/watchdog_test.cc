#include "solution/watchdog.h"
#include "gtest/gtest.h"
namespace {
class FakeClock : public solution::IClock {
 public:
  uint32_t NowMs() const override { return now_; }
  void Set(uint32_t t) { now_ = t; }
 private:
  uint32_t now_ = 0;
};
TEST(Watchdog, NotTrippedImmediately) {
  FakeClock clk;
  solution::Watchdog wd(clk, 100);
  EXPECT_FALSE(wd.Tripped());
}
TEST(Watchdog, NotTrippedAtBoundary) {
  FakeClock clk;
  solution::Watchdog wd(clk, 100);   // petted at t=0
  clk.Set(100);                      // exactly timeout -> NOT > timeout
  EXPECT_FALSE(wd.Tripped());
}
TEST(Watchdog, TrippedAfterTimeout) {
  FakeClock clk;
  solution::Watchdog wd(clk, 100);
  clk.Set(101);
  EXPECT_TRUE(wd.Tripped());
}
TEST(Watchdog, PetResetsDeadline) {
  FakeClock clk;
  solution::Watchdog wd(clk, 100);
  clk.Set(90);
  EXPECT_FALSE(wd.Tripped());
  wd.Pet();                          // baseline now 90
  clk.Set(190);                      // 190 - 90 = 100, not > 100
  EXPECT_FALSE(wd.Tripped());
  clk.Set(191);
  EXPECT_TRUE(wd.Tripped());
}
}  // namespace
