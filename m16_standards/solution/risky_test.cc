#include "solution/risky.h"
#include "gtest/gtest.h"
namespace {
TEST(Risky, SumFirstN) {
  const int xs[] = {1, 2, 3, 4};
  EXPECT_EQ(solution::SumFirstN(xs, 4), 10);
  EXPECT_EQ(solution::SumFirstN(xs, 0), 0);
  EXPECT_EQ(solution::SumFirstN(xs, -1), 0);
}
TEST(Risky, FindIndex) {
  const int xs[] = {10, 20, 30};
  EXPECT_EQ(solution::FindIndex(xs, 3, 20), 1);
  EXPECT_EQ(solution::FindIndex(xs, 3, 99), solution::kNotFound);
  EXPECT_EQ(solution::FindIndex(xs, 0, 10), solution::kNotFound);
}
}  // namespace
