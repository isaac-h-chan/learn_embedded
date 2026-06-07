#include "solution/widget.h"
#include <memory>
#include "gtest/gtest.h"
namespace {
TEST(WidgetRegistry, AddAndFind) {
  solution::WidgetRegistry reg;
  reg.Add(std::make_unique<solution::Widget>(1));
  reg.Add(std::make_unique<solution::Widget>(2));
  EXPECT_EQ(reg.Count(), 2u);
  ASSERT_NE(reg.Find(1), nullptr);
  EXPECT_EQ(reg.Find(1)->id(), 1);
  EXPECT_EQ(reg.Find(42), nullptr);
}
TEST(WidgetRegistry, RemoveFrees) {
  int before = solution::Widget::LiveCount();
  solution::WidgetRegistry reg;
  reg.Add(std::make_unique<solution::Widget>(5));
  EXPECT_EQ(solution::Widget::LiveCount(), before + 1);
  EXPECT_TRUE(reg.Remove(5));
  EXPECT_EQ(solution::Widget::LiveCount(), before);
  EXPECT_FALSE(reg.Remove(5));
}
TEST(WidgetRegistry, DestructorFreesAll) {
  int before = solution::Widget::LiveCount();
  {
    solution::WidgetRegistry reg;
    reg.Add(std::make_unique<solution::Widget>(1));
    reg.Add(std::make_unique<solution::Widget>(2));
  }
  EXPECT_EQ(solution::Widget::LiveCount(), before);
}
}  // namespace
