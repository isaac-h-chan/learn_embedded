#include "exercise/watchdog.h"
#include "gtest/gtest.h"
namespace {

// Provided fake clock — you control time with Set().
class FakeClock : public exercise::IClock {
 public:
  uint32_t NowMs() const override { return now_; }
  void Set(uint32_t t) { now_ = t; }
 private:
  uint32_t now_ = 0;
};

// TODO: write tests here. Examples to cover (see README Part 2):
//
// TEST(Watchdog, NotTrippedImmediately) {
//   FakeClock clk;
//   exercise::Watchdog wd(clk, 100);
//   EXPECT_FALSE(wd.Tripped());
// }
//
// ... add the boundary test, the trip test, and the Pet-resets test ...

TEST(Watchdog, Placeholder) {
  FakeClock clk;
  exercise::Watchdog wd(clk, 100);
  EXPECT_FALSE(wd.Tripped());   // replace/expand with your real tests
}

}  // namespace
