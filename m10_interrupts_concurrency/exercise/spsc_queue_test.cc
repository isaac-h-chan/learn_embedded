#include "exercise/spsc_queue.h"
#include <thread>
#include "gtest/gtest.h"
namespace {
TEST(Spsc, Basics) {
  exercise::SpscQueue<int, 4> q;
  int v = 0;
  EXPECT_FALSE(q.Pop(&v));
  EXPECT_TRUE(q.Push(1));
  EXPECT_TRUE(q.Push(2));
  EXPECT_TRUE(q.Push(3));     // capacity N-1 = 3
  EXPECT_FALSE(q.Push(4));    // full
  EXPECT_TRUE(q.Pop(&v)); EXPECT_EQ(v, 1);
  EXPECT_TRUE(q.Pop(&v)); EXPECT_EQ(v, 2);
  EXPECT_TRUE(q.Pop(&v)); EXPECT_EQ(v, 3);
  EXPECT_FALSE(q.Pop(&v));
}
TEST(Spsc, ConcurrentNoLoss) {
  constexpr int kN = 50000;
  exercise::SpscQueue<int, 128> q;
  long sum = 0;
  std::thread prod([&] { for (int i = 1; i <= kN; ++i) while (!q.Push(i)) {} });
  std::thread cons([&] { int v, got = 0; while (got < kN) if (q.Pop(&v)) { sum += v; ++got; } });
  prod.join(); cons.join();
  EXPECT_EQ(sum, static_cast<long>(kN) * (kN + 1) / 2);
}
}  // namespace
