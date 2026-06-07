#ifndef M12_SOLUTION_FIXED_H_
#define M12_SOLUTION_FIXED_H_
#include <cstdint>
namespace solution {
class Fixed {
 public:
  static constexpr int kFracBits = 16;
  static constexpr int32_t kOne = 1 << kFracBits;
  Fixed() : raw_(0) {}
  static Fixed FromInt(int32_t n) { return FromRaw(n << kFracBits); }
  static Fixed FromRaw(int32_t raw) { Fixed f; f.raw_ = raw; return f; }
  int32_t raw() const { return raw_; }
  double ToDouble() const { return static_cast<double>(raw_) / kOne; }
  Fixed Add(Fixed o) const { return FromRaw(raw_ + o.raw_); }
  Fixed Sub(Fixed o) const { return FromRaw(raw_ - o.raw_); }
  Fixed Mul(Fixed o) const {
    return FromRaw(static_cast<int32_t>((static_cast<int64_t>(raw_) * o.raw_) >> kFracBits));
  }
  Fixed Div(Fixed o) const {
    if (o.raw_ == 0) return FromRaw(0);
    return FromRaw(static_cast<int32_t>((static_cast<int64_t>(raw_) << kFracBits) / o.raw_));
  }
 private:
  int32_t raw_;
};
int32_t SatAdd(int32_t a, int32_t b);
}  // namespace solution
#endif  // M12_SOLUTION_FIXED_H_
