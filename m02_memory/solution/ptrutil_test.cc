#include "solution/ptrutil.h"
#include "gtest/gtest.h"
namespace {
TEST(PtrUtil, Swap) {
  int a = 3, b = 7;
  solution::Swap(a, b);
  EXPECT_EQ(a, 7);
  EXPECT_EQ(b, 3);
}
TEST(PtrUtil, LargerOfReturnsModifiableRef) {
  int a = 2, b = 9;
  solution::LargerOf(a, b) = 100;
  EXPECT_EQ(a, 2);
  EXPECT_EQ(b, 100);
}
TEST(PtrUtil, SumConst) {
  const int xs[] = {1, 2, 3, 4};
  EXPECT_EQ(solution::SumConst(xs, 4), 10);
  EXPECT_EQ(solution::SumConst(xs, 0), 0);
}
TEST(PtrUtil, ScaleAll) {
  int xs[] = {1, 2, 3};
  solution::ScaleAll(xs, 3, 10);
  EXPECT_EQ(xs[0], 10);
  EXPECT_EQ(xs[1], 20);
  EXPECT_EQ(xs[2], 30);
}
}  // namespace
