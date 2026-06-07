#include "example/buffer.h"
#include <utility>
#include "gtest/gtest.h"
namespace {
TEST(Buffer, DeepCopyIsIndependent) {
  example::Buffer a(2);
  a.set(0, 5); a.set(1, 6);
  example::Buffer b = a;     // deep copy
  b.set(0, 100);
  EXPECT_EQ(a.at(0), 5);     // a unaffected -> truly independent
  EXPECT_EQ(b.at(0), 100);
}
TEST(Buffer, MoveEmptiesSource) {
  example::Buffer a(3);
  example::Buffer b = std::move(a);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_EQ(a.size(), 0u);   // source emptied
}
TEST(Buffer, CopyAssignDeep) {
  example::Buffer a(2);
  a.set(0, 7);
  example::Buffer b(5);
  b = a;                     // copy assignment
  b.set(0, 42);
  EXPECT_EQ(a.at(0), 7);     // independent
  EXPECT_EQ(b.size(), 2u);
}
}  // namespace
