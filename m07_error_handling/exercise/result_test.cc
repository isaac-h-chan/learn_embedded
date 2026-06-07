#include "exercise/parse.h"
#include "exercise/result.h"
#include "gtest/gtest.h"
namespace {
TEST(Result, OkHoldsValue) {
  auto r = exercise::Result<int, exercise::Status>::Ok(42);
  EXPECT_TRUE(r.ok());
  EXPECT_EQ(r.value(), 42);
}
TEST(Result, ErrHoldsError) {
  auto r = exercise::Result<int, exercise::Status>::Err(exercise::Status::kDivideByZero);
  EXPECT_FALSE(r.ok());
  EXPECT_EQ(r.error(), exercise::Status::kDivideByZero);
}
TEST(Parse, CommandCode) {
  EXPECT_TRUE(exercise::ParseCommandCode(1).ok());
  EXPECT_TRUE(exercise::ParseCommandCode(100).ok());
  EXPECT_EQ(exercise::ParseCommandCode(50).value(), 50);
  EXPECT_EQ(exercise::ParseCommandCode(0).error(), exercise::Status::kCodeTooLow);
  EXPECT_EQ(exercise::ParseCommandCode(101).error(), exercise::Status::kCodeTooHigh);
}
TEST(Parse, Divide) {
  EXPECT_EQ(exercise::Divide(10, 2).value(), 5);
  EXPECT_FALSE(exercise::Divide(1, 0).ok());
  EXPECT_EQ(exercise::Divide(1, 0).error(), exercise::Status::kDivideByZero);
}
}  // namespace
