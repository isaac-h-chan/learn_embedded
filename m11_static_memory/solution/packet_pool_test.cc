#include "solution/packet_pool.h"
#include "gtest/gtest.h"
namespace {
TEST(PacketPool, AcquireDistinctThenNull) {
  solution::PacketPool<3> pool;
  auto* a = pool.Acquire(); auto* b = pool.Acquire(); auto* c = pool.Acquire();
  ASSERT_NE(a, nullptr); ASSERT_NE(b, nullptr); ASSERT_NE(c, nullptr);
  EXPECT_NE(a, b); EXPECT_NE(b, c); EXPECT_NE(a, c);
  EXPECT_EQ(pool.Acquire(), nullptr);
  EXPECT_EQ(pool.used(), 3u);
}
TEST(PacketPool, ReleaseReusable) {
  solution::PacketPool<2> pool;
  auto* a = pool.Acquire(); auto* b = pool.Acquire();
  EXPECT_EQ(pool.Acquire(), nullptr);
  pool.Release(a);
  EXPECT_EQ(pool.used(), 1u);
  auto* c = pool.Acquire();
  EXPECT_NE(c, nullptr); EXPECT_NE(c, b);
  EXPECT_EQ(pool.used(), 2u);
}
TEST(PacketPool, CycleNeverExceedsCapacity) {
  solution::PacketPool<2> pool;
  for (int i = 0; i < 100; ++i) { auto* p = pool.Acquire(); ASSERT_NE(p, nullptr); pool.Release(p); }
  EXPECT_EQ(pool.used(), 0u);
}
}  // namespace
