#include "solution/vec2.h"
#include "gtest/gtest.h"
namespace {
TEST(Vec2Test, Add) {
  solution::Vec2 r = solution::Add({1.0, 2.0}, {3.0, 4.0});
  EXPECT_DOUBLE_EQ(r.x, 4.0);
  EXPECT_DOUBLE_EQ(r.y, 6.0);
}
TEST(Vec2Test, Dot) {
  EXPECT_DOUBLE_EQ(solution::Dot({1.0, 2.0}, {3.0, 4.0}), 11.0);
  EXPECT_DOUBLE_EQ(solution::Dot({1.0, 0.0}, {0.0, 1.0}), 0.0);
}
TEST(Vec2Test, LengthSquared) {
  EXPECT_DOUBLE_EQ(solution::LengthSquared({3.0, 4.0}), 25.0);
}
}  // namespace
