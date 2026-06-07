#include "example/bits.h"

namespace example {

uint32_t ExtractField(uint32_t reg, uint32_t shift, uint32_t width) {
  const uint32_t mask = (width >= 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);
  return (reg >> shift) & mask;
}

uint32_t InsertField(uint32_t reg, uint32_t shift, uint32_t width, uint32_t value) {
  const uint32_t mask = ((width >= 32) ? 0xFFFFFFFFu : ((1u << width) - 1u)) << shift;
  return (reg & ~mask) | ((value << shift) & mask);
}

void PackBE16(uint16_t value, uint8_t out[2]) {
  out[0] = static_cast<uint8_t>(value >> 8);    // high byte first (big-endian)
  out[1] = static_cast<uint8_t>(value & 0xFF);  // low byte
}

uint16_t UnpackBE16(const uint8_t in[2]) {
  return static_cast<uint16_t>((uint16_t(in[0]) << 8) | uint16_t(in[1]));
}

}  // namespace example
