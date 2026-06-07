#include "solution/regfield.h"
#include "gtest/gtest.h"
namespace {
TEST(RegField, SetClearBits) {
  EXPECT_EQ(solution::SetBits(0x0, 0xF0), 0xF0u);
  EXPECT_EQ(solution::ClearBits(0xFF, 0x0F), 0xF0u);
}
TEST(RegField, FieldRoundTrip) {
  uint32_t r = 0xFFFFFFFFu;
  r = solution::WriteField(r, 8, 4, 0x5);
  EXPECT_EQ(solution::ReadField(r, 8, 4), 0x5u);
  EXPECT_EQ(solution::ReadField(r, 0, 8), 0xFFu);
  EXPECT_EQ(solution::ReadField(r, 16, 8), 0xFFu);
}
TEST(RegField, WriteFieldMasksOverflow) {
  uint32_t r = 0;
  r = solution::WriteField(r, 4, 4, 0xFF);
  EXPECT_EQ(solution::ReadField(r, 4, 4), 0xFu);
  EXPECT_EQ(solution::ReadField(r, 8, 4), 0x0u);
}
TEST(RegField, BE32) {
  uint8_t buf[4];
  solution::PackBE32(0x11223344, buf);
  EXPECT_EQ(buf[0], 0x11); EXPECT_EQ(buf[3], 0x44);
  EXPECT_EQ(solution::UnpackBE32(buf), 0x11223344u);
}
TEST(RegField, LE32) {
  uint8_t buf[4];
  solution::PackLE32(0x11223344, buf);
  EXPECT_EQ(buf[0], 0x44); EXPECT_EQ(buf[3], 0x11);
  EXPECT_EQ(solution::UnpackLE32(buf), 0x11223344u);
}
}  // namespace
