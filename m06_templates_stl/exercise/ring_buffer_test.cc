#include "exercise/ring_buffer.h"
#include "gtest/gtest.h"
namespace {
TEST(RingBuffer, FifoOrder) {
  exercise::RingBuffer<int, 4> rb;
  EXPECT_TRUE(rb.empty());
  EXPECT_TRUE(rb.Push(1));
  EXPECT_TRUE(rb.Push(2));
  EXPECT_TRUE(rb.Push(3));
  EXPECT_EQ(rb.size(), 3u);
  int v = 0;
  EXPECT_TRUE(rb.Pop(&v)); EXPECT_EQ(v, 1);   // FIFO: oldest first
  EXPECT_TRUE(rb.Pop(&v)); EXPECT_EQ(v, 2);
  EXPECT_TRUE(rb.Pop(&v)); EXPECT_EQ(v, 3);
  EXPECT_TRUE(rb.empty());
}
TEST(RingBuffer, FullRefuses) {
  exercise::RingBuffer<int, 2> rb;
  EXPECT_TRUE(rb.Push(1));
  EXPECT_TRUE(rb.Push(2));
  EXPECT_TRUE(rb.full());
  EXPECT_FALSE(rb.Push(3));   // refuse, no corruption
  int v = 0;
  EXPECT_TRUE(rb.Pop(&v)); EXPECT_EQ(v, 1);
}
TEST(RingBuffer, EmptyPopFails) {
  exercise::RingBuffer<int, 2> rb;
  int v = 42;
  EXPECT_FALSE(rb.Pop(&v));
}
TEST(RingBuffer, WrapAround) {
  exercise::RingBuffer<int, 3> rb;
  // fill, drain partway, refill -> forces indices to wrap past the end
  rb.Push(1); rb.Push(2); rb.Push(3);
  int v = 0;
  rb.Pop(&v); EXPECT_EQ(v, 1);
  rb.Pop(&v); EXPECT_EQ(v, 2);
  EXPECT_TRUE(rb.Push(4));   // tail wraps
  EXPECT_TRUE(rb.Push(5));   // tail wraps again
  EXPECT_EQ(rb.size(), 3u);
  rb.Pop(&v); EXPECT_EQ(v, 3);
  rb.Pop(&v); EXPECT_EQ(v, 4);
  rb.Pop(&v); EXPECT_EQ(v, 5);
  EXPECT_TRUE(rb.empty());
}
}  // namespace
