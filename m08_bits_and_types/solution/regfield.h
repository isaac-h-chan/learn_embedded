#ifndef M08_SOLUTION_REGFIELD_H_
#define M08_SOLUTION_REGFIELD_H_
#include <cstdint>
namespace solution {
uint32_t SetBits(uint32_t reg, uint32_t mask);
uint32_t ClearBits(uint32_t reg, uint32_t mask);
uint32_t ReadField(uint32_t reg, uint32_t shift, uint32_t width);
uint32_t WriteField(uint32_t reg, uint32_t shift, uint32_t width, uint32_t value);
void     PackBE32(uint32_t value, uint8_t out[4]);
uint32_t UnpackBE32(const uint8_t in[4]);
void     PackLE32(uint32_t value, uint8_t out[4]);
uint32_t UnpackLE32(const uint8_t in[4]);
}  // namespace solution
#endif  // M08_SOLUTION_REGFIELD_H_
