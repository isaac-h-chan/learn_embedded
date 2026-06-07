#include <cstdint>
#include <cstdio>
#include "example/bits.h"

int main() {
  uint32_t reg = 0;
  reg = example::SetBit(reg, 3);
  reg = example::SetBit(reg, 0);
  std::printf("reg after set bits 0,3 = 0x%08X (bit3=%d)\n", reg, example::TestBit(reg, 3));
  reg = example::ClearBit(reg, 3);
  std::printf("reg after clear bit3   = 0x%08X (bit3=%d)\n", reg, example::TestBit(reg, 3));

  // 3-bit "mode" field at bit 4
  reg = example::InsertField(reg, /*shift=*/4, /*width=*/3, /*value=*/0b101);
  std::printf("reg with mode=5 at bit4 = 0x%08X, extracted=%u\n",
              reg, example::ExtractField(reg, 4, 3));

  uint8_t buf[2];
  example::PackBE16(0x1234, buf);
  std::printf("0x1234 big-endian bytes = %02X %02X, unpack=0x%04X\n",
              buf[0], buf[1], example::UnpackBE16(buf));
  return 0;
}
