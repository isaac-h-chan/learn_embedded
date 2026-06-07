#include "solution/regfield.h"
namespace solution {
static uint32_t FieldMask(uint32_t shift, uint32_t width) {
  uint32_t base = (width >= 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);
  return base << shift;
}
uint32_t SetBits(uint32_t reg, uint32_t mask) { return reg | mask; }
uint32_t ClearBits(uint32_t reg, uint32_t mask) { return reg & ~mask; }
uint32_t ReadField(uint32_t reg, uint32_t shift, uint32_t width) {
  uint32_t base = (width >= 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);
  return (reg >> shift) & base;
}
uint32_t WriteField(uint32_t reg, uint32_t shift, uint32_t width, uint32_t value) {
  uint32_t mask = FieldMask(shift, width);
  return (reg & ~mask) | ((value << shift) & mask);
}
void PackBE32(uint32_t value, uint8_t out[4]) {
  out[0] = static_cast<uint8_t>(value >> 24);
  out[1] = static_cast<uint8_t>(value >> 16);
  out[2] = static_cast<uint8_t>(value >> 8);
  out[3] = static_cast<uint8_t>(value);
}
uint32_t UnpackBE32(const uint8_t in[4]) {
  return (uint32_t(in[0]) << 24) | (uint32_t(in[1]) << 16) |
         (uint32_t(in[2]) << 8)  |  uint32_t(in[3]);
}
void PackLE32(uint32_t value, uint8_t out[4]) {
  out[0] = static_cast<uint8_t>(value);
  out[1] = static_cast<uint8_t>(value >> 8);
  out[2] = static_cast<uint8_t>(value >> 16);
  out[3] = static_cast<uint8_t>(value >> 24);
}
uint32_t UnpackLE32(const uint8_t in[4]) {
  return  uint32_t(in[0])        | (uint32_t(in[1]) << 8) |
         (uint32_t(in[2]) << 16) | (uint32_t(in[3]) << 24);
}
}  // namespace solution
