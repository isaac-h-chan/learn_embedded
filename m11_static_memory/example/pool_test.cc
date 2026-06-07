#include "example/pool.h"
#include "gtest/gtest.h"
namespace {
struct Item { int x; };
TEST(Pool, AcquireUpToCapacityThenNull) {
  example::Pool<Item, 2> p;
  Item* a = p.Acquire();
  Item* b = p.Acquire();
  EXPECT_NE(a, nullptr);
  EXPECT_NE(b, nullptr);
  EXPECT_NE(a, b);              // distinct slots
  EXPECT_EQ(p.Acquire(), nullptr);  // exhausted
  EXPECT_EQ(p.used(), 2u);
}
TEST(Pool, ReleaseMakesReusable) {
  example::Pool<Item, 1> p;
  Item* a = p.Acquire();
  EXPECT_EQ(p.Acquire(), nullptr);
  p.Release(a);
  EXPECT_EQ(p.used(), 0u);
  Item* b = p.Acquire();
  EXPECT_NE(b, nullptr);
}
}  // namespace
