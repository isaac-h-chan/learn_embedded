#include "exercise/regfield.h"
namespace exercise {

uint32_t SetBits(uint32_t reg, uint32_t mask) {
  return reg;  // TODO
}
uint32_t ClearBits(uint32_t reg, uint32_t mask) {
  return reg;  // TODO
}
uint32_t ReadField(uint32_t reg, uint32_t shift, uint32_t width) {
  return 0;  // TODO
}
uint32_t WriteField(uint32_t reg, uint32_t shift, uint32_t width, uint32_t value) {
  return reg;  // TODO
}
void PackBE32(uint32_t value, uint8_t out[4]) {
  // TODO: out[0] = high byte ... out[3] = low byte
}
uint32_t UnpackBE32(const uint8_t in[4]) {
  return 0;  // TODO
}
void PackLE32(uint32_t value, uint8_t out[4]) {
  // TODO: out[0] = low byte ... out[3] = high byte
}
uint32_t UnpackLE32(const uint8_t in[4]) {
  return 0;  // TODO
}

}  // namespace exercise
