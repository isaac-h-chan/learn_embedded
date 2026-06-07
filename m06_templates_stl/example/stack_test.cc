#include "example/containers.h"
#include "gtest/gtest.h"
namespace {
TEST(Stack, PushPopLifo) {
  example::Stack<int, 3> s;
  EXPECT_TRUE(s.empty());
  EXPECT_TRUE(s.Push(1));
  EXPECT_TRUE(s.Push(2));
  int v = 0;
  EXPECT_TRUE(s.Pop(&v));
  EXPECT_EQ(v, 2);          // LIFO
  EXPECT_TRUE(s.Pop(&v));
  EXPECT_EQ(v, 1);
  EXPECT_FALSE(s.Pop(&v));  // empty
}
TEST(Stack, FullRefuses) {
  example::Stack<int, 2> s;
  EXPECT_TRUE(s.Push(1));
  EXPECT_TRUE(s.Push(2));
  EXPECT_TRUE(s.full());
  EXPECT_FALSE(s.Push(3));  // refuses — no heap growth
  EXPECT_EQ(s.size(), 2u);
}
TEST(Clamp, Works) {
  EXPECT_EQ(example::Clamp(5, 0, 10), 5);
  EXPECT_EQ(example::Clamp(-1, 0, 10), 0);
  EXPECT_EQ(example::Clamp(99, 0, 10), 10);
}
}  // namespace
