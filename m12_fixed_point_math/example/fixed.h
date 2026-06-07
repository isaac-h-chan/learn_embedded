// fixed.h — Q16.16 fixed-point helpers (16 integer bits, 16 fractional), in a 32-bit int.
#ifndef M12_EXAMPLE_FIXED_H_
#define M12_EXAMPLE_FIXED_H_
#include <cstdint>
namespace example {

constexpr int     kFracBits = 16;
constexpr int32_t kOne = 1 << kFracBits;   // integer representing 1.0

inline int32_t FromInt(int32_t n) { return n << kFracBits; }
inline double  ToDouble(int32_t x) { return static_cast<double>(x) / kOne; }

inline int32_t Add(int32_t a, int32_t b) { return a + b; }   // same scale -> just add

// Multiply: scales multiply to 2^(2F); use 64-bit intermediate, then shift back.
inline int32_t Mul(int32_t a, int32_t b) {
  return static_cast<int32_t>((static_cast<int64_t>(a) * b) >> kFracBits);
}

// Divide: shift numerator up by F in 64-bit, then divide. Returns 0 if b == 0 (caller checks).
inline int32_t Div(int32_t a, int32_t b) {
  if (b == 0) return 0;
  return static_cast<int32_t>((static_cast<int64_t>(a) << kFracBits) / b);
}

// Saturating add: clamp at int32 limits instead of wrapping.
int32_t SatAdd(int32_t a, int32_t b);

}  // namespace example
#endif  // M12_EXAMPLE_FIXED_H_
