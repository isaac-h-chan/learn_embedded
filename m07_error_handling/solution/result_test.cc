#include "solution/parse.h"
#include "solution/result.h"
#include "gtest/gtest.h"
namespace {
TEST(Result, OkHoldsValue) {
  auto r = solution::Result<int, solution::Status>::Ok(42);
  EXPECT_TRUE(r.ok());
  EXPECT_EQ(r.value(), 42);
}
TEST(Result, ErrHoldsError) {
  auto r = solution::Result<int, solution::Status>::Err(solution::Status::kDivideByZero);
  EXPECT_FALSE(r.ok());
  EXPECT_EQ(r.error(), solution::Status::kDivideByZero);
}
TEST(Parse, CommandCode) {
  EXPECT_TRUE(solution::ParseCommandCode(1).ok());
  EXPECT_TRUE(solution::ParseCommandCode(100).ok());
  EXPECT_EQ(solution::ParseCommandCode(50).value(), 50);
  EXPECT_EQ(solution::ParseCommandCode(0).error(), solution::Status::kCodeTooLow);
  EXPECT_EQ(solution::ParseCommandCode(101).error(), solution::Status::kCodeTooHigh);
}
TEST(Parse, Divide) {
  EXPECT_EQ(solution::Divide(10, 2).value(), 5);
  EXPECT_FALSE(solution::Divide(1, 0).ok());
  EXPECT_EQ(solution::Divide(1, 0).error(), solution::Status::kDivideByZero);
}
}  // namespace
