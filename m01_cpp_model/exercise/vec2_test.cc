#include "exercise/vec2.h"

#include "gtest/gtest.h"

namespace {

TEST(Vec2Test, Add) {
  exercise::Vec2 r = exercise::Add({1.0, 2.0}, {3.0, 4.0});
  EXPECT_DOUBLE_EQ(r.x, 4.0);
  EXPECT_DOUBLE_EQ(r.y, 6.0);
}

TEST(Vec2Test, Dot) {
  EXPECT_DOUBLE_EQ(exercise::Dot({1.0, 2.0}, {3.0, 4.0}), 11.0);  // 3 + 8
  EXPECT_DOUBLE_EQ(exercise::Dot({1.0, 0.0}, {0.0, 1.0}), 0.0);   // orthogonal
}

TEST(Vec2Test, LengthSquared) {
  EXPECT_DOUBLE_EQ(exercise::LengthSquared({3.0, 4.0}), 25.0);  // 9 + 16
}

}  // namespace
