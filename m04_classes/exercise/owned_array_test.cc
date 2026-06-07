#include "exercise/owned_array.h"
#include <utility>
#include "gtest/gtest.h"
namespace {
TEST(OwnedArray, DeepCopyIndependent) {
  exercise::OwnedArray a(3);
  a.set(0, 11); a.set(1, 22); a.set(2, 33);
  exercise::OwnedArray b = a;     // copy ctor
  b.set(0, 999);
  EXPECT_EQ(a.at(0), 11);          // original unchanged
  EXPECT_EQ(b.at(0), 999);
  EXPECT_EQ(b.at(1), 22);          // values were copied
}
TEST(OwnedArray, CopyAssignDeepAndIndependent) {
  exercise::OwnedArray a(2);
  a.set(0, 7); a.set(1, 8);
  exercise::OwnedArray b(5);
  b = a;                           // copy assign
  EXPECT_EQ(b.size(), 2u);
  b.set(0, 100);
  EXPECT_EQ(a.at(0), 7);           // independent
}
TEST(OwnedArray, MoveEmptiesSource) {
  exercise::OwnedArray a(4);
  a.set(0, 5);
  exercise::OwnedArray b = std::move(a);   // move ctor
  EXPECT_EQ(b.size(), 4u);
  EXPECT_EQ(b.at(0), 5);
  EXPECT_EQ(a.size(), 0u);          // source emptied
}
TEST(OwnedArray, MoveAssign) {
  exercise::OwnedArray a(3);
  a.set(2, 42);
  exercise::OwnedArray b(1);
  b = std::move(a);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_EQ(b.at(2), 42);
  EXPECT_EQ(a.size(), 0u);
}
}  // namespace
