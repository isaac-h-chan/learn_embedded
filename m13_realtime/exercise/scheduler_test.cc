#include "exercise/scheduler.h"
#include "gtest/gtest.h"
namespace {
void Inc(void* ctx) { (*static_cast<int*>(ctx))++; }
TEST(Scheduler, RunsByPeriod) {
  exercise::CyclicScheduler s;
  int a = 0, b = 0;
  EXPECT_TRUE(s.Add(Inc, &a, 1));
  EXPECT_TRUE(s.Add(Inc, &b, 3));
  for (int i = 0; i < 9; ++i) s.Tick();
  EXPECT_EQ(a, 9);
  EXPECT_EQ(b, 3);
  EXPECT_EQ(s.tick(), 9u);
}
TEST(Scheduler, RegistrationOrder) {
  exercise::CyclicScheduler s;
  static int order[2];
  static int idx;
  idx = 0;
  // two period-1 tasks: first-registered must run first
  s.Add([](void*){ order[idx++] = 1; }, nullptr, 1);
  s.Add([](void*){ order[idx++] = 2; }, nullptr, 1);
  s.Tick();
  EXPECT_EQ(order[0], 1);
  EXPECT_EQ(order[1], 2);
}
TEST(Scheduler, RejectsBadInput) {
  exercise::CyclicScheduler s;
  int x = 0;
  EXPECT_FALSE(s.Add(Inc, &x, 0));
  for (std::size_t i = 0; i < exercise::CyclicScheduler::kMaxTasks; ++i)
    EXPECT_TRUE(s.Add(Inc, &x, 1));
  EXPECT_FALSE(s.Add(Inc, &x, 1));   // table full
}
}  // namespace
