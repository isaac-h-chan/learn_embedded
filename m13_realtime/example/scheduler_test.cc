#include "example/scheduler.h"
#include "gtest/gtest.h"
namespace {
void Inc(void* ctx) { (*static_cast<int*>(ctx))++; }
TEST(Scheduler, RunsByPeriod) {
  example::CyclicScheduler s;
  int a = 0, b = 0;
  s.Add(Inc, &a, 1);
  s.Add(Inc, &b, 3);
  for (int i = 0; i < 9; ++i) s.Tick();
  EXPECT_EQ(a, 9);    // every tick
  EXPECT_EQ(b, 3);    // ticks 3,6,9
}
TEST(Scheduler, RejectsBadInput) {
  example::CyclicScheduler s;
  int x = 0;
  EXPECT_FALSE(s.Add(Inc, &x, 0));   // period 0 invalid
}
}  // namespace
