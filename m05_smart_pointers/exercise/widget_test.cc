#include "exercise/widget.h"
#include <memory>
#include "gtest/gtest.h"
namespace {
TEST(WidgetRegistry, AddAndFind) {
  exercise::WidgetRegistry reg;
  reg.Add(std::make_unique<exercise::Widget>(1));
  reg.Add(std::make_unique<exercise::Widget>(2));
  EXPECT_EQ(reg.Count(), 2u);
  ASSERT_NE(reg.Find(1), nullptr);
  EXPECT_EQ(reg.Find(1)->id(), 1);
  EXPECT_EQ(reg.Find(42), nullptr);
}
TEST(WidgetRegistry, RemoveFrees) {
  int before = exercise::Widget::LiveCount();
  exercise::WidgetRegistry reg;
  reg.Add(std::make_unique<exercise::Widget>(5));
  EXPECT_EQ(exercise::Widget::LiveCount(), before + 1);
  EXPECT_TRUE(reg.Remove(5));
  EXPECT_EQ(exercise::Widget::LiveCount(), before);  // freed
  EXPECT_FALSE(reg.Remove(5));                        // already gone
}
TEST(WidgetRegistry, DestructorFreesAll) {
  int before = exercise::Widget::LiveCount();
  {
    exercise::WidgetRegistry reg;
    reg.Add(std::make_unique<exercise::Widget>(1));
    reg.Add(std::make_unique<exercise::Widget>(2));
  }
  EXPECT_EQ(exercise::Widget::LiveCount(), before);  // no leak
}
}  // namespace
