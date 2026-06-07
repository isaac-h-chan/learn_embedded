#include "example/swap.h"
#include "gtest/gtest.h"
namespace {
TEST(SwapTest, Ref) {
  int a = 1, b = 2;
  example::SwapRef(a, b);
  EXPECT_EQ(a, 2);
  EXPECT_EQ(b, 1);
}
TEST(SwapTest, Ptr) {
  int a = 5, b = 9;
  example::SwapPtr(&a, &b);
  EXPECT_EQ(a, 9);
  EXPECT_EQ(b, 5);
}
}  // namespace
