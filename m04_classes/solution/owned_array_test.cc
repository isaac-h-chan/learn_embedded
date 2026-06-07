#include "solution/owned_array.h"
#include <utility>
#include "gtest/gtest.h"
namespace {
TEST(OwnedArray, DeepCopyIndependent) {
  solution::OwnedArray a(3);
  a.set(0, 11); a.set(1, 22); a.set(2, 33);
  solution::OwnedArray b = a;
  b.set(0, 999);
  EXPECT_EQ(a.at(0), 11);
  EXPECT_EQ(b.at(0), 999);
  EXPECT_EQ(b.at(1), 22);
}
TEST(OwnedArray, CopyAssignDeepAndIndependent) {
  solution::OwnedArray a(2);
  a.set(0, 7); a.set(1, 8);
  solution::OwnedArray b(5);
  b = a;
  EXPECT_EQ(b.size(), 2u);
  b.set(0, 100);
  EXPECT_EQ(a.at(0), 7);
}
TEST(OwnedArray, MoveEmptiesSource) {
  solution::OwnedArray a(4);
  a.set(0, 5);
  solution::OwnedArray b = std::move(a);
  EXPECT_EQ(b.size(), 4u);
  EXPECT_EQ(b.at(0), 5);
  EXPECT_EQ(a.size(), 0u);
}
TEST(OwnedArray, MoveAssign) {
  solution::OwnedArray a(3);
  a.set(2, 42);
  solution::OwnedArray b(1);
  b = std::move(a);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_EQ(b.at(2), 42);
  EXPECT_EQ(a.size(), 0u);
}
}  // namespace
