#include "solution/ring_buffer.h"
#include "gtest/gtest.h"
namespace {
TEST(RingBuffer, FifoOrder) {
  solution::RingBuffer<int, 4> rb;
  EXPECT_TRUE(rb.empty());
  rb.Push(1); rb.Push(2); rb.Push(3);
  EXPECT_EQ(rb.size(), 3u);
  int v = 0;
  rb.Pop(&v); EXPECT_EQ(v, 1);
  rb.Pop(&v); EXPECT_EQ(v, 2);
  rb.Pop(&v); EXPECT_EQ(v, 3);
  EXPECT_TRUE(rb.empty());
}
TEST(RingBuffer, FullRefuses) {
  solution::RingBuffer<int, 2> rb;
  rb.Push(1); rb.Push(2);
  EXPECT_TRUE(rb.full());
  EXPECT_FALSE(rb.Push(3));
  int v = 0;
  rb.Pop(&v); EXPECT_EQ(v, 1);
}
TEST(RingBuffer, EmptyPopFails) {
  solution::RingBuffer<int, 2> rb;
  int v = 42;
  EXPECT_FALSE(rb.Pop(&v));
}
TEST(RingBuffer, WrapAround) {
  solution::RingBuffer<int, 3> rb;
  rb.Push(1); rb.Push(2); rb.Push(3);
  int v = 0;
  rb.Pop(&v); rb.Pop(&v);
  rb.Push(4); rb.Push(5);
  EXPECT_EQ(rb.size(), 3u);
  rb.Pop(&v); EXPECT_EQ(v, 3);
  rb.Pop(&v); EXPECT_EQ(v, 4);
  rb.Pop(&v); EXPECT_EQ(v, 5);
  EXPECT_TRUE(rb.empty());
}
}  // namespace
