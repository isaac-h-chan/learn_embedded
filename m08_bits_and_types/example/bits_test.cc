#include "example/bits.h"
#include "gtest/gtest.h"
namespace {
TEST(Bits, SingleBit) {
  uint32_t r = 0;
  r = example::SetBit(r, 5);
  EXPECT_TRUE(example::TestBit(r, 5));
  EXPECT_FALSE(example::TestBit(r, 4));
  r = example::ToggleBit(r, 5);
  EXPECT_FALSE(example::TestBit(r, 5));
  r = example::SetBit(r, 31);
  EXPECT_TRUE(example::TestBit(r, 31));
  r = example::ClearBit(r, 31);
  EXPECT_FALSE(example::TestBit(r, 31));
}
TEST(Bits, Field) {
  uint32_t r = 0xFFFFFFFFu;
  r = example::InsertField(r, 8, 4, 0x5);   // put 0101 at bits 8..11
  EXPECT_EQ(example::ExtractField(r, 8, 4), 0x5u);
  // surrounding bits untouched
  EXPECT_EQ(example::ExtractField(r, 0, 8), 0xFFu);
}
TEST(Bits, EndianRoundTrip) {
  uint8_t buf[2];
  example::PackBE16(0xBEEF, buf);
  EXPECT_EQ(buf[0], 0xBE);
  EXPECT_EQ(buf[1], 0xEF);
  EXPECT_EQ(example::UnpackBE16(buf), 0xBEEFu);
}
}  // namespace
