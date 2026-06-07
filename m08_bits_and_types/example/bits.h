// bits.h — register-style bit helpers + big-endian (de)serialization. Host-runnable.
#ifndef M08_EXAMPLE_BITS_H_
#define M08_EXAMPLE_BITS_H_

#include <cstdint>

namespace example {

// --- single-bit ops on a 32-bit register value ---
inline uint32_t SetBit(uint32_t reg, uint32_t n)    { return reg |  (1u << n); }
inline uint32_t ClearBit(uint32_t reg, uint32_t n)  { return reg & ~(1u << n); }
inline uint32_t ToggleBit(uint32_t reg, uint32_t n) { return reg ^  (1u << n); }
inline bool     TestBit(uint32_t reg, uint32_t n)   { return ((reg >> n) & 1u) != 0; }

// --- multi-bit field: `width` bits starting at `shift` ---
uint32_t ExtractField(uint32_t reg, uint32_t shift, uint32_t width);
uint32_t InsertField(uint32_t reg, uint32_t shift, uint32_t width, uint32_t value);

// --- big-endian pack/unpack of a uint16_t into/from a 2-byte buffer ---
void     PackBE16(uint16_t value, uint8_t out[2]);
uint16_t UnpackBE16(const uint8_t in[2]);

}  // namespace example

#endif  // M08_EXAMPLE_BITS_H_
