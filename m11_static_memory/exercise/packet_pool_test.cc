#include "exercise/packet_pool.h"
#include "gtest/gtest.h"
namespace {
TEST(PacketPool, AcquireDistinctThenNull) {
  exercise::PacketPool<3> pool;
  exercise::Packet* a = pool.Acquire();
  exercise::Packet* b = pool.Acquire();
  exercise::Packet* c = pool.Acquire();
  ASSERT_NE(a, nullptr); ASSERT_NE(b, nullptr); ASSERT_NE(c, nullptr);
  EXPECT_NE(a, b); EXPECT_NE(b, c); EXPECT_NE(a, c);
  EXPECT_EQ(pool.Acquire(), nullptr);   // exhausted
  EXPECT_EQ(pool.used(), 3u);
}
TEST(PacketPool, ReleaseReusable) {
  exercise::PacketPool<2> pool;
  exercise::Packet* a = pool.Acquire();
  exercise::Packet* b = pool.Acquire();
  EXPECT_EQ(pool.Acquire(), nullptr);
  pool.Release(a);
  EXPECT_EQ(pool.used(), 1u);
  exercise::Packet* c = pool.Acquire();
  EXPECT_NE(c, nullptr);
  EXPECT_NE(c, b);                       // didn't hand out b's live slot
  EXPECT_EQ(pool.used(), 2u);
}
TEST(PacketPool, CycleNeverExceedsCapacity) {
  exercise::PacketPool<2> pool;
  for (int i = 0; i < 100; ++i) {
    exercise::Packet* p = pool.Acquire();
    ASSERT_NE(p, nullptr);
    pool.Release(p);
  }
  EXPECT_EQ(pool.used(), 0u);
}
}  // namespace
