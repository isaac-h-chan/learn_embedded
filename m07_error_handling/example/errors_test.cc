#include "example/commands.h"
#include "gtest/gtest.h"
namespace {
TEST(Errors, StatusOk) {
  int out = 0;
  EXPECT_EQ(example::ValidateStatus(50, &out), example::Status::kOk);
  EXPECT_EQ(out, 50);
}
TEST(Errors, StatusBounds) {
  int out = 0;
  EXPECT_EQ(example::ValidateStatus(0, &out), example::Status::kCodeTooLow);
  EXPECT_EQ(example::ValidateStatus(101, &out), example::Status::kCodeTooHigh);
  EXPECT_EQ(example::ValidateStatus(50, nullptr), example::Status::kNullOut);
}
TEST(Errors, Optional) {
  EXPECT_TRUE(example::ValidateOptional(1).has_value());
  EXPECT_TRUE(example::ValidateOptional(100).has_value());
  EXPECT_FALSE(example::ValidateOptional(0).has_value());
  EXPECT_FALSE(example::ValidateOptional(101).has_value());
  EXPECT_EQ(*example::ValidateOptional(42), 42);
}
}  // namespace
