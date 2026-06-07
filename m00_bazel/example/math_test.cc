// math_test.cc — a cc_test using GoogleTest (gtest), the standard C++ test framework.
//
// You'll write hundreds of these. The pattern: TEST(SuiteName, CaseName) { ...asserts... }

#include "example/math.h"

#include "gtest/gtest.h"

namespace {

TEST(MathTest, AddBasics) {
  EXPECT_EQ(example::Add(2, 3), 5);
  EXPECT_EQ(example::Add(-1, 1), 0);
}

TEST(MathTest, ClampInsideRangeUnchanged) {
  EXPECT_EQ(example::Clamp(50, 0, 100), 50);
}

TEST(MathTest, ClampBelowReturnsLo) {
  EXPECT_EQ(example::Clamp(-5, 0, 100), 0);
}

TEST(MathTest, ClampAboveReturnsHi) {
  EXPECT_EQ(example::Clamp(150, 0, 100), 100);
}

}  // namespace

// Note: no main() here. @googletest//:gtest_main provides one that runs all TESTs.
