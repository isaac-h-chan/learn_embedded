#include "exercise/regfield.h"
#include "gtest/gtest.h"
namespace {
TEST(RegField, SetClearBits) {
  EXPECT_EQ(exercise::SetBits(0x0, 0xF0), 0xF0u);
  EXPECT_EQ(exercise::ClearBits(0xFF, 0x0F), 0xF0u);
}
TEST(RegField, FieldRoundTrip) {
  uint32_t r = 0xFFFFFFFFu;
  r = exercise::WriteField(r, 8, 4, 0x5);
  EXPECT_EQ(exercise::ReadField(r, 8, 4), 0x5u);
  EXPECT_EQ(exercise::ReadField(r, 0, 8), 0xFFu);   // neighbors intact
  EXPECT_EQ(exercise::ReadField(r, 16, 8), 0xFFu);
}
TEST(RegField, WriteFieldMasksOverflow) {
  uint32_t r = 0;
  r = exercise::WriteField(r, 4, 4, 0xFF);   // 0xFF too wide for 4 bits -> masked to 0xF
  EXPECT_EQ(exercise::ReadField(r, 4, 4), 0xFu);
  EXPECT_EQ(exercise::ReadField(r, 8, 4), 0x0u);   // didn't bleed into neighbor
}
TEST(RegField, BE32) {
  uint8_t buf[4];
  exercise::PackBE32(0x11223344, buf);
  EXPECT_EQ(buf[0], 0x11); EXPECT_EQ(buf[1], 0x22);
  EXPECT_EQ(buf[2], 0x33); EXPECT_EQ(buf[3], 0x44);
  EXPECT_EQ(exercise::UnpackBE32(buf), 0x11223344u);
}
TEST(RegField, LE32) {
  uint8_t buf[4];
  exercise::PackLE32(0x11223344, buf);
  EXPECT_EQ(buf[0], 0x44); EXPECT_EQ(buf[1], 0x33);
  EXPECT_EQ(buf[2], 0x22); EXPECT_EQ(buf[3], 0x11);
  EXPECT_EQ(exercise::UnpackLE32(buf), 0x11223344u);
}
}  // namespace
