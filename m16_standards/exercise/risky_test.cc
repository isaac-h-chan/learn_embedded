#include "exercise/risky.h"
#include "gtest/gtest.h"
namespace {
TEST(Risky, SumFirstN) {
  const int xs[] = {1, 2, 3, 4};
  EXPECT_EQ(exercise::SumFirstN(xs, 4), 10);
  EXPECT_EQ(exercise::SumFirstN(xs, 0), 0);
  EXPECT_EQ(exercise::SumFirstN(xs, -1), 0);   // negative n must be safe -> 0
}
TEST(Risky, FindIndex) {
  const int xs[] = {10, 20, 30};
  EXPECT_EQ(exercise::FindIndex(xs, 3, 20), 1);
  EXPECT_EQ(exercise::FindIndex(xs, 3, 99), exercise::kNotFound);  // absent -> kNotFound, no OOB
  EXPECT_EQ(exercise::FindIndex(xs, 0, 10), exercise::kNotFound);
}
}  // namespace
